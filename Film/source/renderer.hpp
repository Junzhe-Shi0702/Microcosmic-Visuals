#pragma once
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <CoreGraphics/CoreGraphics.h>
#import <ImageIO/ImageIO.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include "stage.hpp"
#include "montage.hpp"

static void metalError(NSError* error){
    if(error){const char* x=[[error localizedDescription] UTF8String];throw std::runtime_error(x?x:"Metal 错误");}
}
struct GPUShape {
    id<MTLBuffer> vertices,indices;
    unsigned count;
};
using Tex=id<MTLTexture>;
using Buffer=id<MTLBuffer>;
using Cmd=id<MTLCommandBuffer>;
struct Renderer {
    int w,h,shadowSize,quality,stride;
    id<MTLDevice> dev;
    id<MTLCommandQueue> queue;
    id<MTLLibrary> lib;
    id<MTLDepthStencilState> depthState;
    id<MTLRenderPipelineState> depthPS,colorPS,skyPS;
    id<MTLComputePipelineState> lensPS,downPS,finishPS,joinPS;
    Tex exitPlate,enterPlate;
    Tex depth,scene,accum,shadow,noiseMap,finished,mirrorDepth,mirrorColor;
    Tex levels[6];
    vector<GPUShape> models;
    struct Batch {Buffer instances;vector<size_t> offsets;};
    vector<Batch> batches;
    Buffer readback;
    Tex texture(MTLPixelFormat fmt,int x,int y,MTLTextureUsage usage=MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead,bool shared=false){
        MTLTextureDescriptor* ds=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:x height:y mipmapped:NO];
        ds.usage=usage;ds.storageMode=shared?MTLStorageModeShared:MTLStorageModePrivate;
        auto tex=[dev newTextureWithDescriptor:ds];if(!tex)throw std::runtime_error("纹理分配失败");return tex;
    }
    id<MTLRenderPipelineState> pipeline(NSString* vs,NSString* fs){
        MTLRenderPipelineDescriptor* d=[MTLRenderPipelineDescriptor new];
        d.vertexFunction=[lib newFunctionWithName:vs];
        if(fs){
            d.fragmentFunction=[lib newFunctionWithName:fs];
            d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA16Float;
        }
        d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
        NSError *err=nil;auto p=[dev newRenderPipelineStateWithDescriptor:d error:&err];if(!p)metalError(err);return p;
    }
    id<MTLComputePipelineState> compute(NSString *name){
        NSError *err=nil;
        auto ps=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];if(!ps)metalError(err);return ps;
    }
    Buffer upload(const void* p,size_t size){return [dev newBufferWithBytes:p length:size options:MTLResourceStorageModeShared];}
    Renderer(int width,int height,int q):w(width),h(height),quality(q){
        dev=MTLCreateSystemDefaultDevice(); if(!dev)throw std::runtime_error("无可用的 Metal 设备");
        queue=[dev newCommandQueue];
        NSError *err=nil;
        NSString* code=[NSString stringWithContentsOfFile:@"Film/source/light.metal" encoding:NSUTF8StringEncoding error:&err];metalError(err);
        NSString* matte=[NSString stringWithContentsOfFile:@"Film/source/masks.metal" encoding:NSUTF8StringEncoding error:&err];metalError(err);
        code=[[code stringByAppendingString:@"\n"] stringByAppendingString:matte];
        MTLCompileOptions *opt=[MTLCompileOptions new];
        opt.fastMathEnabled=NO;
        lib=[dev newLibraryWithSource:code options:opt error:&err];if(!lib)metalError(err);
        shadowSize=q==0?1024:q==1?1536:q==2?2048:3072;
        depthPS=pipeline(@"shadowVertex",nil);colorPS=pipeline(@"mainVertex",@"mainFragment");skyPS=pipeline(@"skyVertex",@"skyFragment");
        MTLDepthStencilDescriptor* state=[MTLDepthStencilDescriptor new];state.depthCompareFunction=MTLCompareFunctionLessEqual;
        state.depthWriteEnabled=YES;depthState=[dev newDepthStencilStateWithDescriptor:state];
        joinPS=compute(@"cutComposite");
        lensPS=compute(@"lensPass");downPS=compute(@"downPass");finishPS=compute(@"finishPass");
        auto rt=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
        depth=texture(MTLPixelFormatDepth32Float,w,h,MTLTextureUsageRenderTarget);scene=texture(MTLPixelFormatRGBA16Float,w,h,rt);
        shadow=texture(MTLPixelFormatDepth32Float,shadowSize,shadowSize,rt);
        mirrorDepth=texture(MTLPixelFormatDepth32Float,w/2,h/2,MTLTextureUsageRenderTarget);
        mirrorColor=texture(MTLPixelFormatRGBA16Float,w/2,h/2,rt);
        accum=texture(MTLPixelFormatRGBA16Float,w,h);finished=texture(MTLPixelFormatBGRA8Unorm,w,h);
        for(int j=0;j<6;j++)levels[j]=texture(MTLPixelFormatRGBA16Float,std::max(w>>(1+j),1),std::max(h>>(1+j),1));
        stride=(w*4+255)&~255;readback=[dev newBufferWithLength:stride*h options:MTLStorageModeShared];
        static constexpr int sz=512;
        noiseMap=texture(MTLPixelFormatR8Unorm,sz,sz,MTLTextureUsageShaderRead,true);
        vector<uint8_t> pix(sz*sz);
        for(int j=0;j<sz;j++)for(int i=0;i<sz;i++){
            auto n=[](int x,int y){return rnd((x&63)+((y&63)<<6)+318);};
            int ix=i/8,iy=j/8;float fx=sm(i%8*.125f),fy=sm(j%8*.125f);
            float a=mix(mix(n(ix,iy),n(ix+1,iy),fx),mix(n(ix,iy+1),n(ix+1,iy+1),fx),fy);
            pix[i+sz*j]=lroundf(255*a);
        }
        [noiseMap replaceRegion:MTLRegionMake2D(0,0,sz,sz) mipmapLevel:0 withBytes:pix.data() bytesPerRow:sz];
        fprintf(stderr,"%s / %d×%d / %d 阴影图\n",dev.name.UTF8String,w,h,shadowSize);
    }
    void load(const Cast& sceneGraph){
        models.clear();
        for(const auto& obj:sceneGraph.all){
            const auto& g=obj.geo;if(g.v.empty())throw std::runtime_error("空模型 "+obj.name);
            models.push_back({upload(g.v.data(),g.v.size()*sizeof(Vertex)),upload(g.idx.data(),g.idx.size()*4),unsigned(g.idx.size())});
        }
    }
    Batch& update(const Cast& graph,int order){
        if(order>=int(batches.size()))batches.resize(order+1);
        Batch& b=batches[order];size_t count=0;
        b.offsets.resize(graph.all.size());
        for(int i=0;i<graph.all.size();i++){b.offsets[i]=count;count+=graph.all[i].inst.size()*sizeof(Item);}
        if(!b.instances||b.instances.length<count)b.instances=[dev newBufferWithLength:count+65536 options:MTLResourceStorageModeShared];
        char* base=(char*)b.instances.contents;
        for(int i=0;i<graph.all.size();i++){
            const auto& obj=graph.all[i];if(!obj.inst.empty())memcpy(base+b.offsets[i],obj.inst.data(),obj.inst.size()*sizeof(Item));
        }
        return b;
    }
    void draw(Cmd cmd,const Cast& graph,const Frame& f,Batch& b,bool light,bool mirror=false){
        auto rp=[MTLRenderPassDescriptor renderPassDescriptor];
        rp.depthAttachment.texture=light?shadow:(mirror?mirrorDepth:depth);
        rp.depthAttachment.clearDepth=1.;rp.depthAttachment.loadAction=MTLLoadActionClear;
        rp.depthAttachment.storeAction=light?MTLStoreActionStore:MTLStoreActionDontCare;
        if(!light){rp.colorAttachments[0].texture=mirror?mirrorColor:scene;rp.colorAttachments[0].loadAction=MTLLoadActionClear;
            rp.colorAttachments[0].clearColor=MTLClearColorMake(0,0,0,500);rp.colorAttachments[0].storeAction=MTLStoreActionStore;}
        auto enc=[cmd renderCommandEncoderWithDescriptor:rp];
        [enc setDepthStencilState:depthState];[enc setCullMode:MTLCullModeNone];
        [enc setRenderPipelineState:light?depthPS:colorPS];
        [enc setVertexBytes:&f length:sizeof(Frame) atIndex:2];
        if(!light){
            [enc setFragmentBytes:&f length:sizeof(Frame) atIndex:2];[enc setFragmentTexture:shadow atIndex:0];[enc setFragmentTexture:noiseMap atIndex:1];[enc setFragmentTexture:mirror?noiseMap:mirrorColor atIndex:2];
        }else [enc setDepthBias:.6 slopeScale:1.2 clamp:.00064];
        for(int i=0;i<graph.all.size();i++){
            auto& obj=graph.all[i];size_t n=obj.inst.size();if(!n)continue;
            if(light&&obj.name[0]=='~')continue;
            if(mirror&&obj.name=="~pond")continue;
            const auto& g=models[i];
            [enc setVertexBuffer:g.vertices offset:0 atIndex:0];[enc setVertexBuffer:b.instances offset:b.offsets[i] atIndex:1];
            [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:g.count indexType:MTLIndexTypeUInt32 indexBuffer:g.indices indexBufferOffset:0 instanceCount:n];
        }
        if(!light){[enc setRenderPipelineState:skyPS];[enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];}
        [enc endEncoding];
    }
    void dispatch(id<MTLComputeCommandEncoder> c,Tex tex){
        [c dispatchThreads:MTLSizeMake(tex.width,tex.height,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[c endEncoding];
    }
    void sample(Cmd cmd,const Cast& graph,const Frame& f,int i,int count){
        Batch& b=update(graph,i);
        draw(cmd,graph,f,b,true);
        if(f.special.y>.5f){
            Frame reflect=f;float plane=f.special.x;
            reflect.special.y=-1;
            M flip=matrix_identity_float4x4;flip.columns[1].y=-1;flip.columns[3].y=2*plane;
            reflect.vp=simd_mul(f.vp,flip);reflect.eye.y=2*plane-f.eye.y;
            reflect.axisX.y*=-1;reflect.axisY.y*=-1;reflect.axisZ.y*=-1;
            draw(cmd,graph,reflect,b,false,true);
        }
        draw(cmd,graph,f,b,false);
        auto c=[cmd computeCommandEncoder];[c setComputePipelineState:lensPS];
        [c setTexture:scene atIndex:0];[c setTexture:accum atIndex:1];[c setTexture:shadow atIndex:2];
        Q a={float(i),1.f/count,float(i),quality==0?8.f:quality==1?14.f:quality==2?21.f:34.f};
        [c setBytes:&f length:sizeof(f) atIndex:0];[c setBytes:&a length:sizeof(a) atIndex:1];dispatch(c,accum);
    }
    void post(Cmd cmd,const Frame& f,Tex destination=nil){
        for(int i=0;i<6;i++){
            auto c=[cmd computeCommandEncoder];[c setComputePipelineState:downPS];
            [c setTexture:i?levels[i-1]:accum atIndex:0];[c setTexture:levels[i] atIndex:1];
            Q a={i==0?1.f:0.f,0,0,0};[c setBytes:&a length:sizeof(a) atIndex:0];dispatch(c,levels[i]);
        }
        auto c=[cmd computeCommandEncoder];[c setComputePipelineState:finishPS];
        [c setTexture:accum atIndex:0];for(int i=0;i<6;i++)[c setTexture:levels[i] atIndex:i+1];
        [c setTexture:(destination?destination:finished) atIndex:7];[c setBytes:&f length:sizeof(Frame) atIndex:0];
        dispatch(c,finished);
        if(destination){
            [cmd commit];[cmd waitUntilCompleted];
            if(cmd.status==MTLCommandBufferStatusError)metalError(cmd.error);
        }else transferOut(cmd);
    }
    void transferOut(Cmd cmd){
        auto transfer=[cmd blitCommandEncoder];
        [transfer copyFromTexture:finished sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0) sourceSize:MTLSizeMake(w,h,1)
            toBuffer:readback destinationOffset:0 destinationBytesPerRow:stride destinationBytesPerImage:stride*h];
        [transfer endEncoding];[cmd commit];[cmd waitUntilCompleted];if(cmd.status==MTLCommandBufferStatusError)metalError(cmd.error);
    }
    void preparePlates(){
        if(!exitPlate)exitPlate=texture(MTLPixelFormatBGRA8Unorm,w,h);
        if(!enterPlate)enterPlate=texture(MTLPixelFormatBGRA8Unorm,w,h);
    }
    void join(const Match& m,int frame){
        Cmd cmd=[queue commandBuffer];
        JoinUniform u={Q{m.progress,float(m.link.matte),frame/60.f,m.link.softness},
                       Q{m.link.x,m.link.y,m.link.angle,float(w)/h},to4(rgb(m.link.tint),float(h))};
        auto c=[cmd computeCommandEncoder];[c setComputePipelineState:joinPS];
        [c setTexture:exitPlate atIndex:0];[c setTexture:enterPlate atIndex:1];[c setTexture:noiseMap atIndex:2];
        [c setTexture:finished atIndex:3];[c setBytes:&u length:sizeof(u) atIndex:0];dispatch(c,finished);transferOut(cmd);
    }
    template<typename Fn>void render(Fn fn,int samples,float frame,float shutter,Tex destination=nil){
        Cmd cmd=[queue commandBuffer];Frame main{};
        for(int i=0;i<samples;i++){
            float u=(i+.5f)/samples-.5f;
            V2 jitter={u,frac(.5f+float(2*i+1-samples)*.309016994f)-.5f};
            if(samples==2)jitter=V2{u,-u};
            if(samples==8){
                // 八个子帧的时间顺序与像素内的采样位置去相关，避免细线横移时混叠。
                constexpr V2 offsets[8]={{-1,3},{7,-7},{-7,-1},{3,7},{1,-3},{-5,5},{-3,-5},{5,1}};
                jitter=offsets[i];jitter/=16;
            }
            float t=frame/60.f;
            auto data=fn(t+u*shutter/60.f,t,jitter);
            sample(cmd,*data.first,data.second,i,samples);
            if(i==samples/2)main=data.second;
        }
        post(cmd,main,destination);
    }
    void image(string path){
        NSString *s=[NSString stringWithUTF8String:path.c_str()];
        NSURL *url=[NSURL fileURLWithPath:s];
        auto space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
        auto ctx=CGBitmapContextCreate(readback.contents,w,h,8,stride,space,uint32_t(kCGBitmapByteOrder32Little)|uint32_t(kCGImageAlphaNoneSkipFirst));
        auto img=CGBitmapContextCreateImage(ctx);
        bool png=[s.pathExtension.lowercaseString isEqualToString:@"png"];
        auto dst=CGImageDestinationCreateWithURL((__bridge CFURLRef)url,png?CFSTR("public.png"):CFSTR("public.jpeg"),1,nullptr);
        if(!dst)throw std::runtime_error("不能创建 "+path);
        NSDictionary* opts=@{(__bridge NSString*)kCGImageDestinationLossyCompressionQuality:@(.949)};
        CGImageDestinationAddImage(dst,img,(__bridge CFDictionaryRef)opts);
        if(!CGImageDestinationFinalize(dst))throw std::runtime_error("保存失败 "+path);
        CFRelease(dst);CGImageRelease(img);CGContextRelease(ctx);CGColorSpaceRelease(space);
    }
};
