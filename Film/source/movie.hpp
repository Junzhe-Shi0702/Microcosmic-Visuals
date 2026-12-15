#pragma once
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
#include <libavutil/opt.h>
}
#include <iostream>
struct Movie{
    int width,height,sourceHeight,fps;
    AVFormatContext *file=nullptr;
    AVCodecContext *c=nullptr;
    AVStream *stream=nullptr;
    AVFrame *frame=nullptr;
    AVPacket *pkt=nullptr;
    SwsContext *sws=nullptr;
    void ok(int r){if(r<0){char err[256];av_strerror(r,err,sizeof(err));throw std::runtime_error(err);}}
    Movie(string path,int w,int h,int fps,int bitrate,bool software,int sourceW=0,int sourceH=0):width(w),height(h),sourceHeight(sourceH?sourceH:h),fps(fps){
        av_log_set_level(AV_LOG_ERROR);
        ok(avformat_alloc_output_context2(&file,nullptr,"mp4",path.c_str()));
        const AVCodec* coder=avcodec_find_encoder_by_name(software?"libx264":"h264_videotoolbox");
        if(!coder)throw std::runtime_error("没有 H.264 编码器");
        stream=avformat_new_stream(file,nullptr);
        c=avcodec_alloc_context3(coder);
        c->width=w;c->height=h;
        c->time_base=AVRational{1,fps};c->framerate={fps,1};
        c->gop_size=fps*2;c->max_b_frames=0;c->thread_count=1;c->pix_fmt=AV_PIX_FMT_YUV420P;
        c->color_primaries=AVCOL_PRI_BT709;c->color_trc=AVCOL_TRC_BT709;
        c->colorspace=AVCOL_SPC_BT709;c->color_range=AVCOL_RANGE_MPEG;
        c->profile=AV_PROFILE_H264_HIGH;
        if(file->oformat->flags&AVFMT_GLOBALHEADER)c->flags|=AV_CODEC_FLAG_GLOBAL_HEADER;
        if(software){av_opt_set(c->priv_data,"crf",bitrate>20000?"15":"18",0);av_opt_set(c->priv_data,"preset","veryfast",0);}
        else {c->bit_rate=bitrate*1000;av_opt_set(c->priv_data,"realtime","0",0);}
        ok(avcodec_open2(c,coder,nullptr));
        ok(avcodec_parameters_from_context(stream->codecpar,c));
        stream->time_base=c->time_base;stream->avg_frame_rate={fps,1};
        ok(avio_open(&file->pb,path.c_str(),AVIO_FLAG_WRITE));
        ok(avformat_write_header(file,nullptr));
        frame=av_frame_alloc();pkt=av_packet_alloc();
        frame->width=w;frame->height=h;frame->format=c->pix_fmt;
        frame->color_primaries=c->color_primaries;frame->colorspace=c->colorspace;
        frame->color_trc=c->color_trc;frame->color_range=c->color_range;
        ok(av_frame_get_buffer(frame,32));
        sws=sws_getContext(sourceW?sourceW:w,sourceHeight,AV_PIX_FMT_BGRA,w,h,c->pix_fmt,(sourceW?SWS_LANCZOS:SWS_BICUBIC)|SWS_ACCURATE_RND,nullptr,nullptr,nullptr);
        const int* coeff=sws_getCoefficients(SWS_CS_ITU709);
        ok(sws_setColorspaceDetails(sws,coeff,1,coeff,0,0,1<<16,1<<16));
    }
    void send(AVFrame *picture){
        ok(avcodec_send_frame(c,picture));
        while(true){
            int r=avcodec_receive_packet(c,pkt); if(r==AVERROR(EAGAIN)||r==AVERROR_EOF)break;
            ok(r);pkt->stream_index=stream->index;if(pkt->duration==0)pkt->duration=1;
            av_packet_rescale_ts(pkt,c->time_base,stream->time_base);
            ok(av_interleaved_write_frame(file,pkt));av_packet_unref(pkt);
        }
    }
    void add(void *bytes,int stride,int i){
        ok(av_frame_make_writable(frame));const uint8_t* src[4]={(uint8_t*)bytes};int lines[]={stride,0,0,0};
        ok(sws_scale(sws,src,lines,0,sourceHeight,frame->data,frame->linesize));
        frame->pts=i;send(frame);
    }
    ~Movie(){
        send(nullptr);ok(av_write_trailer(file));avio_closep(&file->pb);
        sws_freeContext(sws);avcodec_free_context(&c);avformat_free_context(file);av_packet_free(&pkt);av_frame_free(&frame);
    }
};
