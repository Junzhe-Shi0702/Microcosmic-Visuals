#include <metal_stdlib>
using namespace metal;
constant float PI=3.14159265359,TAU=6.28318530718;
struct Frame{
    float4x4 vp,light;
    float4 eye,axisX,axisY,axisZ;
    float4 sun,sky,horizon,fog,accent,key;
    float4 lamp[3],radiance[3];
    float4 lens,fx,grade,dir,overlay,beat,curve,res,special,drums,ages,glow;
};
struct Vertex{float4 p,n,c,m;};
struct Item{float4 x,y,z,p,tint,extra;};
struct Interp{
    float4 position [[position]];
    float3 world;
    float3 normal;
    float2 uv;
    float3 local;
    float4 color [[flat]];
    float4 mat [[flat]];
    float4 extra [[flat]];
};
constexpr sampler wrapS(coord::normalized,address::repeat,filter::linear,mip_filter::linear);
constexpr sampler clampS(coord::normalized,address::clamp_to_edge,filter::linear);
constexpr sampler shadowS(coord::normalized,address::clamp_to_edge,filter::linear,compare_func::less_equal);
float sq(float x){return x*x;}
float p4(float x){return sq(sq(x));}
float p5(float x){return p4(x)*x;}
float luma(float3 x){return dot(x,float3(.2126,.7152,.0722));}
float2 nd(float2 uv){return (uv-.5)*float2(2.,-2.);}
float2 st(float2 p){return p*float2(.5,-.5)+.5;}
float noise(float2 p){return fract(52.982*fract(dot(p,float2(.06711056,.00583715))));}
float hash(float2 v){float3 x=fract(v.xyx*float3(.1031,.1030,.0973));x+=dot(x,x.yzx+33.33);return fract((x.x+x.y)*x.z);}
float3 ray(float2 p,constant Frame& f){return normalize(f.axisZ.xyz+p.x*f.axisX.w*f.axisX.xyz+p.y*f.axisY.w*f.axisY.xyz);}
float3 safe(float3 x){return select(float3(0),clamp(x,0.f,90.f),isfinite(x));}
float ns(texture2d<float> tex,float2 p){return tex.sample(wrapS,p,level(0)).r;}
float fbm(texture2d<float> tex,float2 p){
    float2x2 rot=float2x2(float2(1.616,1.212),float2(-1.212,1.616));
    float k=.52*ns(tex,p);
    p=rot*p+.32;k+=.26*ns(tex,p);
    p=rot*p-.28;k+=.133*ns(tex,p);
    p=rot*p-.28;k+=.066*ns(tex,p);
    return k+.033*ns(tex,rot*p);
}
float triNoise(texture2d<float> tex,float3 p){
    return ns(tex,p.xy+float2(.43,-.23)*p.z)*.61+ns(tex,p.zy+float2(.2,.8)*p.x)*.39;
}
float3 whaleCurve(float3 p,float4 motion){
    float t=motion.x,fin=smoothstep(1.29,4.37,abs(p.z))*(1.-smoothstep(1.24,2.19,p.x));
    float h=smoothstep(-2.6,5.54,p.x);
    float phase=t-.51*p.x;
    float tail=smoothstep(3.69,5.2,p.x);
    float x=p.x-.12*tail*cos(phase);
    float y=p.y+motion.z*(1.31*h*sin(phase)+.26*h*cos(.7*t)-.14*cos(.7*t)+.73*fin*sin(t*.71+p.z*.16));
    float z=p.z+.29*h*sin(.71*phase+t*.26);
    return float3(x,y,z);
}
vertex float4 shadowVertex(uint iv [[vertex_id]],uint ii [[instance_id]],const device Vertex *vs [[buffer(0)]],const device Item *items [[buffer(1)]],constant Frame& f [[buffer(2)]]){
    Item a=items[ii];
    float3 p=vs[iv].p.xyz;
    if(a.extra.w>8.5)p=whaleCurve(p,a.extra);
    return f.light*float4(a.x.xyz*p.x+a.y.xyz*p.y+a.z.xyz*p.z+a.p.xyz,1);
}
vertex Interp mainVertex(uint iv [[vertex_id]],uint ii [[instance_id]],const device Vertex *vs [[buffer(0)]],const device Item *items [[buffer(1)]],constant Frame& f [[buffer(2)]]){
    Vertex v=vs[iv];Item a=items[ii];
    float3x3 b=float3x3(a.x.xyz,a.y.xyz,a.z.xyz);
    float3x3 inv=float3x3(cross(b[1],b[2]),cross(b[2],b[0]),cross(b[0],b[1]));
    float3 pt=v.p.xyz;
    float3 n=v.n.xyz;
    if(a.extra.w>8.5){
        float3 q=whaleCurve(pt,a.extra);
        float3 x=whaleCurve(pt+float3(.002,0,0),a.extra)-q;
        float3 y=whaleCurve(pt+float3(0,.002,0),a.extra)-q;
        float3 z=whaleCurve(pt+float3(0,0,.002),a.extra)-q;
        n=normalize(n.x*cross(y,z)+n.y*cross(z,x)+n.z*cross(x,y));
        pt=q;
    }
    float3 p=b*pt+a.p.xyz;
    Interp o;
    o.position=f.vp*float4(p,1);
    o.world=p;o.local=v.p.xyz;
    o.normal=normalize(inv*n);
    o.uv=float2(v.p.w,v.n.w);o.color=v.c;o.mat=v.m;
    o.color.xyz*=a.tint.xyz;o.mat.z*=a.tint.w;o.extra=a.extra;
    return o;
}
struct SkyV{float4 position [[position]];float2 clip;};
vertex SkyV skyVertex(uint iv[[vertex_id]]){
    float2 v=float2(iv==1?3.:-1.,iv==2?3.:-1.);
    return {float4(v,1,1),v};
}
float3 stars(float2 uv,float sc,float threshold){
    float2 g=floor(uv*sc),s=fract(uv*sc)-.5;
    float v=hash(g);
    float2 q=s+.64*(float2(fract(v*113.),fract(v*613.))-.5);
    float a=smoothstep(threshold,1.,v)*exp2(-dot(q,q)*(250.+200.*v));
    return mix(float3(.48,.75,1),float3(1,.85,.6),fract(v*1000.))*a*3.;
}
float3 skyField(float3 rd,constant Frame& f,texture2d<float> tex){
    float t=f.eye.w;float3 sun=f.sun.xyz;
    float d=max(.0,dot(rd,sun)),r=length(rd-sun);
    float3 H=f.horizon.xyz,S=f.sky.xyz,K=f.key.xyz;
    float high=saturate(rd.y*.78+.23);
    float2 q=rd.xy/(.82+abs(rd.z)*.57)+rd.z*float2(.19,-.09);
    float3 color=mix(H,S,smoothstep(-.235,.78,rd.y));
    float mode=f.accent.w;
    if(mode<.5){ // 流动云海
        float2 c=rd.xz/(.14+abs(rd.y+.12)*.8)*.024+float2(t*.00043,.24);
        float cloud=fbm(tex,c);
        float body=smoothstep(.32,.68,cloud);
        float edge=smoothstep(.05,.24,abs(rd.y+.035));
        float h=fbm(tex,c+normalize(sun.xz+1e-4)*.0016);
        float rim=max(0.,cloud-h)*3.6;
        color=mix(color,(mix(.26*S,.95*H,.32+.4*d)+K*(.12+2.*p4(d))*rim),body*edge*f.key.w);
        color=mix(color,.65*f.fog.xyz+.35*H,smoothstep(.08,.6,-rd.y));
        color+=H*.24*exp(-9.*abs(rd.y-.02));
    }else if(mode<1.5){ // 地下的深处
        float cloud=fbm(tex,q*.14+t*.00072);
        color=mix(S,H,saturate(d*d*.56+max(0.,rd.y)*.35))*(.13+cloud*.45*f.key.w);
        color*=.45+.55*smoothstep(-.7,.65,rd.y);
    }else{ // 星云，月蚀
        float n=fbm(tex,q*.074+t*.00033);
        float dust=fbm(tex,q*.14+n*.064+float2(t*.00031,.1));
        float milky=exp(-sq((q.y+.29*q.x+.1+.48*(n-.5))/.27));
        color=S*(.35+n*.5)+H*(.03+.8*milky)*smoothstep(.28,.81,n)*(.15+2.6*dust*dust);
        color+=f.accent.xyz*(.25+.29*dust)*milky*sq(smoothstep(.38,.8,dust));
        color+=stars(q,105.,.932)+stars(q,46.,.973);
        if(mode>2.5){
            float2 v=rd.xz/(.09+abs(rd.y+.3))*.035+float2(.13,t*.0015);
            float disk=smoothstep(.06,.54,-rd.y);
            color=mix(color,H*(.08+.86*fbm(tex,v)),disk);
        }
    }
    // 日轮和日冕，遮挡随主光方向变化。
    float ec=f.dir.w;
    color+=K*f.horizon.w*(.19*p4(d)+.44*pow(d,24.)+1.2*pow(d,135.)+3.1*pow(d,1000.));
    if(ec>.0001){
        float a=atan2(rd.y-sun.y,rd.x-sun.x);
        float ring=exp2(-abs(r-ec)*58.)+.8*exp2(-abs(r-ec)*260.);
        float wisps=ns(tex,float2(.08*cos(a),.08*sin(a))+t*.00035);
        float width=(.04+.19*wisps);
        color+=K*(exp2(-abs(r-ec)/width)*(.35+2.7*sq(wisps))+ring*5.)*f.horizon.w;
        color=mix(S*(.05+.27*smoothstep(.4*ec,ec,r)),color,smoothstep(ec-.0025,ec+.0005,r));
    }else color+=K*(1.-smoothstep(.014,.019,r))*f.horizon.w*8.;
    return color*f.sky.w;
}
fragment half4 skyFragment(SkyV v[[stage_in]],constant Frame& f[[buffer(2)]],texture2d<float> tex[[texture(1)]]){
    float3 rd=ray(v.clip,f);
    return half4(half3(safe(skyField(rd,f,tex))),half(450.));
}
float shadowAt(float3 p,float3 n,float sunDot,depth2d<float> sh,constant Frame& f){
    float3 coord=(f.light*float4(p+n*(f.axisZ.w*.00067),1)).xyz;
    float2 uv=st(coord.xy);float fade=smoothstep(.88,1.,max(abs(coord.x),abs(coord.y)));
    if(fade>.999||coord.z<=0||coord.z>=1.)return 1;
    float depth=coord.z-(.000066+.000083*(1.-sunDot));
    float h=1.18/float(sh.get_width());
    float lit=sh.sample_compare(shadowS,uv+float2(h,h*.3),depth)+sh.sample_compare(shadowS,uv+float2(-h,-h*.3),depth)+
        sh.sample_compare(shadowS,uv+float2(h*.3,-h),depth)+sh.sample_compare(shadowS,uv+float2(-h*.3,h),depth);
    return mix(.16+.21*lit,1.,fade);
}
// 解析反射环境。侧窗和高处的窄条天光分开，以保留小金属件的明暗边缘。
float3 envReflection(float3 r,float rough,constant Frame& f){
    float3 a=f.sky.xyz,b=f.horizon.xyz,k=f.key.xyz;
    float v=rough*.25;
    float band=1.-smoothstep(.02,.063+v,abs(r.y-.24));
    float sides=smoothstep(.5,.85,abs(r.x));
    float tube=1.-smoothstep(.01,.045+v*.53,abs(dot(r,normalize(float3(.4,-.34,.78)))-.35));
    float3 base=mix(a*.33,b*.6,saturate(1.-abs(r.y-.18)*1.6));
    float win=smoothstep(.41,.9,r.y)*(.52+.48*sides);
    float3 e=base+.36*k*win+mix(b,k,.65)*band*(.3+1.35*sides)+(.4*k+.6*f.accent.xyz)*tube*1.45;
    return e*(.26+f.sky.w*.74);
}
float3 directBRDF(float3 l,float3 v,float3 n,float3 kd,float3 f0,float r,float nv){
    float nl=saturate(dot(n,l));
    float3 h=normalize(v+l);
    float nh=saturate(dot(n,h)),vh=saturate(dot(v,h));
    float a2=max(.0007,p4(r));float D=a2/(PI*sq(nh*nh*(a2-1.)+1.));
    float g=.5/max(.0001,nl*sqrt(nv*nv*(1.-a2)+a2)+nv*sqrt(nl*nl*(1.-a2)+a2));
    float3 spec=f0+(1.-f0)*p5(1.-vh);
    return (kd*.31831+spec*min(D*g,31.))*nl;
}
float3 irisColor(float x){return .52+.48*cos(TAU*(float3(.0,.33,.67)+x));}
float vein(float x,float w){return 1.-smoothstep(w,w+max(fwidth(x),.002),abs(x));}
fragment half4 mainFragment(Interp v[[stage_in]],constant Frame& f[[buffer(2)]],depth2d<float> sh[[texture(0)]],texture2d<float> tex[[texture(1)]],texture2d<float> mirrorTex[[texture(2)]]){
    if(f.special.y<-.5 && v.world.y<f.special.x-.02)discard_fragment();
    float3 pos=v.world,local=v.local,normal=normalize(v.normal),delta=f.eye.xyz-pos;
    float dist=length(delta);float3 V=delta/max(.0001,dist);
    if(dot(normal,V)<0.)normal=-normal;
    float2 uv=v.uv;float t=f.eye.w;
    float3 c=v.color.xyz;
    float rough=v.mat.x,metal=v.mat.y,emit=v.mat.z;
    int type=int(v.color.w+.5);
    float thin=0.,glint=0.;
    float3 e=c;
    float3 detail=local*.17+v.extra.y;
    float m=triNoise(tex,detail*.14),mm=triNoise(tex,detail*1.7),u=uv.x,w=uv.y;
    float g=triNoise(tex,detail*9.5);
    float nv=saturate(dot(normal,V));
    if(type==29){
        // 字标的顶面以电镀银、浅金和深蓝色的多层釉色呈现。侧面受场景灯光影响。
        float x=v.uv.x,y=v.uv.y;
        float band=y-.038*x+.044*cos(x*.686)-.088*(v.extra.x-.5);
        float halo=.97*exp2(-sq((x-14.3*(v.extra.x-.5)-.61*y)*.85));
        float optical=.023*cos(x*.98+y*1.4)+.071*(mm-.5);
        float3 ivory=float3(1.17,1.33,1.63);
        float3 warm=float3(1.82,.986,.291);
        float3 frost=float3(.42,1.19,2.18);
        float fade=1.-smoothstep(-1.14,.37,band+optical);
        float edge=smoothstep(.67,1.54,band);
        float3 shine=mix(ivory,float3(2.01,1.74,1.319),edge);
        shine=mix(shine,float3(.162,.497,1.28),fade);
        float edgeCut=band+.207*cos(1.18*x+.4)+.261;
        shine*=.64+.36*smoothstep(-.81,.36,edgeCut);
        shine+=float3(.41,.29,.157)*exp2(-sq((edgeCut-.37)*17.));
        shine=mix(shine,shine*float3(1.13,.84,.56),smoothstep(.84,1.57,band));
        float ring=exp2(-sq((band+.548+.17*nv)*14.));
        float arc=exp2(-sq((band-.893)*17.));
        shine+=.26*arc*warm+float3(.58,.76,1.1)*ring;
        shine*=.86+.22*nv+.073*cos(1.7*x-3.2*band)+.033*g;
        if(v.mat.w>.5)shine=warm*(1.53+.64*cos(x*1.76+4.7*y));
        if(v.mat.w>1.5)shine=frost*1.72;
        if(v.mat.w>2.5)shine=mix(ivory,warm,.33)*1.08;
        float3 ink=shine*(1.+.83*halo)+halo*float3(.63,.47,.239);
        ink*=emit*smoothstep(.03,.931,nv)*c;
        return half4(half3(safe(ink)),half(max(.02,dot(-delta,f.axisZ.xyz))));
    }else if(type==24){
        float2 q=local.xy;
        float r=length(q);
        if(r>1.)discard_fragment();
        float a=atan2(q.y,q.x)-v.extra.z;
        float arm=a-4.12*log(.118+r);
        float2 spin=float2(cos(a),sin(a))*r;
        float n0=fbm(tex,spin*.074+t*.0009);
        float n1=fbm(tex,spin*.228+n0*.038);
        float n2=fbm(tex,spin*.891+.071*n1+.11*n0);
        float n3=ns(tex,spin*3.147+n1*.114);
        float ridges=sin(arm+.59*(n0-.47)+.41*(n1-.5));
        float cloud=exp2(-sq(ridges*3.64))+.23*exp2(-sq(2.01*ridges));
        float swirl=exp2(-sq(7.*sin(arm+.21*cos(3.3*arm)+.61*n1)));
        float edge=1.-smoothstep(.576,1.,r);
        float bar=exp(-13.*r);
        float arms=(.46+.54*cloud)*smoothstep(.12,.92,n0+n1*.33);
        float gas=pow(max(0.,.41*n1+.39*n2+.20*n3),3.3);
        float knot=sq(smoothstep(.29,.79,n1*.21+n2*.79))*(.33+1.31*n3);
        float lane=smoothstep(.29,.63,n1+.17*n2);
        float embers=saturate(v.extra.x);
        float3 blue=mix(float3(.017,.21,.98),float3(.97,.16,.026),embers);
        float3 pink=mix(float3(.41,.023,.57),float3(.67,.043,.137),embers);
        float3 hot=mix(float3(.39,.86,1.0),float3(1.,.64,.17),embers);
        float3 norm=mix(blue,pink,smoothstep(.26,.81,n0+.135*n2));
        float3 backdrop=skyField(-V,f,tex)*.73;
        float3 froth=(norm*(.22+.9*gas+.47*lane)+hot*(.37*gas+.04*swirl))*arms;
        froth+=(blue*.36+hot*(.13+gas*1.14))*cloud*(.27+lane)*(.62+1.17*knot);
        froth+=hot*(smoothstep(.42,.81,gas)*2.+knot*1.03)*cloud;
        froth*=(.16+.84*lane)*(.49+.51*cloud);
        float3 nursery=stars(spin,147.,.76)+stars(spin+.37,93.,.89)+stars(spin*.13,412.,.96);
        froth+=nursery*(.11+3.81*cloud)*(.37+gas*2.4);
        froth+=mix(hot,float3(1.,.911,.791),.73)*bar*(1.54+2.68*lane);
        froth+=float3(1.,.697,.42)*exp(-53.*r)*17.;
        froth+=hot*(.46+1.22*cloud)*exp(-35.*abs(r-.15-f.ages.x*2.86))*f.drums.w*(1.-smoothstep(.13,.36,f.ages.x));
        froth*=1.-v.extra.y*(1.-smoothstep(.124,.49,r));
        float3 rgb=backdrop+froth*edge*emit*(.86+.27*f.glow.z+.18*f.drums.x);
        return half4(half3(safe(rgb)),half(max(.02,dot(-delta,f.axisZ.xyz))));
    }else if(type==25||type==26){
        float layer=triNoise(tex,local*.033+t*.0013);
        float swell=triNoise(tex,local*.081+.031*layer-.0017*t);
        float filigree=triNoise(tex,local*.173+.029*swell);
        float fleck=triNoise(tex,local*.921+.151*layer);
        float glow=exp2(-54.*abs(.66*layer+.34*swell-.53));
        float base=smoothstep(-1.47,1.7,local.y);
        float ridge=.38+.62*smoothstep(.23,.73,filigree);
        float3 glacial=mix(float3(.094,.51,.72),float3(.004,.023,.12),base);
        glacial=mix(glacial,float3(.025,.37,.83),.67*smoothstep(.41,.82,swell));
        float3 stars=float3(.154,.7,1.5)*(.54*glow+.71*pow(fleck,14.))*(.27+filigree);
        if(type==25){
            c=glacial*(.39+ridge*.74);
            e=glacial*.26+stars*.77+float3(.14,.73,.87)*(.56+.54*swell)*pow(1.-nv,3.3);
            thin=.27;
        }else{
            c=c*(.21+.41*ridge+.13*glow);
            e=c*(.37+.73*pow(1.-nv,2.5))+.14*stars;
        }
        rough=.25+.19*fleck;
        normal=normalize(normal+.069*(float3(mm,filigree,g)-.5));
    }else if(type==27){
        float horizon=pow(1.-nv,2.1),fres=pow(1.-nv,5.1);
        float2 sky=local.xy*.17+local.z*float2(.143,.07);
        float fog=fbm(tex,sky*.61+t*.0011);
        float nebula=fbm(tex,sky*.92+.16*fog+.41);
        float3 beams=stars(sky,341.,.91)*1.61+stars(sky,166.,.94);
        float3 bright=mix(c,float3(1.,.86,.59),.22);
        e=bright*(.76*horizon+fres*2.56)+beams*.55;
        e+=c*.17*smoothstep(.47,.89,nebula)*(.16+.83*fog);
        c=float3(.003,.006,.014);metal=.91;rough=.108;
    }else if(type==28){
        float a=atan2(local.y,local.x)+v.extra.z*.13;
        float rad=length(local.xy);
        float r=rad-.87;
        float2 z=float2(rad*.091,.059*sin(a)+.039*cos(a*2.));
        float eddy=fbm(tex,z+float2(.007*cos(t),v.extra.z*.002));
        float layer=ns(tex,float2(rad*1.16+.031*eddy,.073*cos(a+eddy)));
        float ring=pow(abs(cos(181.*r+3.17*eddy)),8.);
        float foam=pow(saturate(.31+.37*cos(a-.61*r)+.42*eddy),2.3);
        float band=exp(-abs(r)*1.93)*(.63+1.33*layer+.61*ring)*(1.-smoothstep(.71,1.89,r));
        if(r>.14 && layer+ring*.09+foam*.21<.68*smoothstep(.11,1.36,r))discard_fragment();
        float3 lava=mix(c,float3(1.,.91,.71),foam*.62+layer*.19);
        e=lava*band*(1.05+.77*foam)+lava*exp(-23.*abs(r-.21))*1.8;
        c=c*.29;metal=.64;thin=.5;
    }else if(type==1){ // 蚀刻，细划痕和金箔
        float grain=ns(tex,detail.xy*float2(.19,8.14)+detail.z);
        c*=.73+m*.38+.17*mm;
        rough=clamp(rough+.16*(grain-.55)+.14*(m-.52),.10,.73);
        c=mix(c,c.bgr*.55,smoothstep(.81,.94,m)*smoothstep(.4,.8,mm)*.52);
        normal=normalize(normal+.038*(float3(mm,g,grain)-.5));
    }else if(type==2||type==13||type==11){
        float marble=triNoise(tex,detail*.67+m*.115+mm*.042);
        float crack=1.-smoothstep(.003,.022,abs(marble-.5));
        c*=.54+.45*m+.24*g+.21*mm;
        if(type==2)c=mix(c,c*float3(.5,.31,.2),crack*.4);
        if(type==13)c*=.28+.8*marble+.41*mm;
        if(type==11)c+=float3(.29,.13,.03)*crack;
        normal=normalize(normal+(type==13?.3:.11)*(float3(g,mm,marble)-.5));
        rough+=.16*(m-.58);
    }else if(type==3||type==15||type==10||type==16){
        float3 r=refract(-V,normal,.68);
        float q=triNoise(tex,local*.11+r*.038+.029*m+t*.00085);
        float h=triNoise(tex,local*.24-r*.06+.04*q);
        float caustic=exp2(-63.*abs(q+h-1.08));
        float fres=pow(1.-nv,2.25);
        float3 pat=mix(c,c.brg,.125+.18*h);
        e=pat*(.15+sq(h)*2.+fres*1.9)+caustic*mix(c,float3(1),.37)*1.8;
        if(type==15){
            float core=pow(nv,7.);
            e+=mix(c,float3(1),.66)*core*(.65+2.5*q);
        }
        if(type==10)e+=.64*irisColor(.7+q*.3+nv*.45)*(h+fres);
        c=pat*(.21+q*.63+fres);
        normal=normalize(normal+.025*(float3(g,mm,q)-.5));
    }else if(type==5){ // 彩窗翅面，眼状纹与鳞粉
        float rim=vein(w-.045,.045)+vein(w-.962,.04)+vein(u-.977,.027);
        float panel=w*9.+.18*sin(u*PI)+v.mat.w*.4;
        float mid=abs(fract(panel)-.5);
        float lead=vein(mid-.5,.018+.023*u);
        float arch=abs(u-.83+.095*sq(mid*2.));
        float2 dr=(uv-float2(.714,.48))*float2(1.15,1.65);
        float eye=length(dr);
        float spot=(1.-smoothstep(.15,.169,eye));
        float line=vein(eye-.187,.012)+vein(eye-.135,.006)+vein(arch,.012);
        float scales=ns(tex,uv*float2(1.9,1.2));
        float3 irid=irisColor(.46+.18*(1.-nv)+.11*sin(w*4.+u*2.+t*.34)+v.extra.x+.05*m);
        float3 enamel=mix(c,irid,.43)*(.45+.95*scales+.4*mm);
        float autumn=smoothstep(.176,.469,v.extra.x);
        float3 amber=mix(float3(.92,.174,.036),float3(1.,.761,.216),saturate(.5+.43*cos(9.*u-4.*w)));
        amber*=.44+scales*.76+.37*mm;
        enamel=mix(enamel,amber,autumn);
        enamel=mix(enamel,float3(.02,.01,.052),saturate(.64*rim+lead+spot*.87));
        enamel=mix(enamel,float3(1,.61,.185),saturate(line+lead*.18));
        float flare=exp2(-sq((u-fract(v.extra.z)*1.27)/.083));
        c=enamel;
        e=c*(.39+flare*1.6+1.7*sq(1.-nv))+.22*line*float3(1,.78,.33);
        thin=.82;
    }else if(type==31){
        // 睡莲表皮。丝脉从花托往外分流，杯口比叶根薄，受背光时透出细亮边。
        float edge=abs(2.*w-1.);
        float height=clamp(v.mat.w,0.,3.);
        float id=v.extra.y;
        float axis=(2.*w-1.)*(.81+.23*u);
        float rib=axis*18.7+.22*sin(4.11*u+id)+.16*sin(5.82*axis-3.1*u);
        float fibre=pow(abs(cos(rib)),12.);
        float pore=pow(abs(cos(rib*3.46+.31*sin(u*4.123))),19.);
        float seam=vein(axis,.011);
        float blush=smoothstep(.32,.963,u+.06*edge+.07*sin(2.176*id)-.043*height);
        float throat=1.-smoothstep(.053,.51,u+.21*height/3.);
        float rim=pow(edge,8.);
        float3 silk=mix(float3(1.,.807,.846),float3(.82,.14,.371),blush);
        float3 daylight=mix(float3(1.,.921,.687),float3(1.,.49,.461),blush);
        float3 skin=mix(silk,daylight,v.extra.x);
        skin=mix(skin,float3(.971,.427,.096),.84*throat);
        if(v.extra.w>3.)skin=float3(.45,.711,.472);
        skin*=.79+.067*fibre+.063*pore+.122*seam+.131*g+.21*rim;
        c*=skin;
        if(v.mat.w>3.9)c=skin*.83;
        e=c*(.68+.54*blush+.37*fibre)+.19*rim*float3(.99,.36,.22);
        rough=.389-.087*seam-.056*fibre;
        thin=.61+.16*blush;
        normal=normalize(normal+.017*(float3(m,g,mm)-.5)+.016*sin(2.*rib)*float3(normal.z,.1,-normal.x));
    }else if(type==6||type==7||type==12){
        float edge=abs(w-.5)*2.;
        float veinA=vein(w-.5,.006);
        float rib=vein(fract(u*15.-1.61*edge-.28*sq(edge))-.5,.038);
        float stripe=pow(abs(cos((w-.5)*17.+.2*sin(u*5.))),14.);
        float3 silk=type==6?mix(float3(1,.48,.068),c,smoothstep(.01,.4,u)):c;
        float filigree=type==7?.18*rib+.4*veinA:.105*stripe+.21*pow(edge,5.);
        c=silk*(.58+.45*m+.18*g+.14*mm+.24*u)+silk*filigree;
        thin=type==6?.9:.49;e=c*(.35+.8*edge);
        if(type==6 && v.extra.w>.5){
            float fold=.28+.59*smoothstep(.04,.94,u)+.11*stripe;
            float3 dye=mix(float3(.47,.118,.04),float3(1.0,.93,.82),smoothstep(.038,.64,u));
            c*=fold*dye*(.69+.26*stripe+.63*veinA+.16*pow(edge,5.));
            thin=.47;
            e=c*(.21+.37*edge)+float3(1.,.55,.14)*(.63*veinA+.087*rib);
        }
        normal=normalize(normal+.032*(float3(m,g,mm)-.5));
    }else if(type==8){
        float2 q=local.xz;
        float2 step=float2(.002,0);
        float2 a=q*.048+float2(-.005,.003)*t;
        float wave=ns(tex,a);
        float2 slopes=float2(ns(tex,a+step.xy)-wave,ns(tex,a+step.yx)-wave);
        float r=length(q);e=0.;
        float ring=(r-v.extra.z);
        float edge=exp2(-abs(ring)*2.9);
        slopes+=normalize(q+1e-4)*cos(ring*15.)*edge*.83;
        if(f.drums.w>.03 && f.ages.x<.39){
            float2 offset=local.xz-(f.eye.xz+f.axisZ.xz*min(f.lens.x,12.));
            float lag=length(offset)-.3-f.ages.x*13.1;
            float ripple=exp(-5.*abs(lag))*cos(22.*lag)*f.drums.w*(1.-smoothstep(.16,.39,f.ages.x));
            slopes+=normalize(offset+.0001)*ripple*.67;
            e+=float3(.2,.63,.97)*max(0.,ripple)*1.65;
        }
        normal=normalize(normal+float3(slopes.x,.0,slopes.y)*.54);
        e+=c*(edge*4.+.18);
    }else if(type==19||type==21){
        // 行星表面使用球面局部坐标，条纹随自转一起经过晨昏线。
        float3 xyz=normalize(local);
        float drift=triNoise(tex,xyz*.107+t*.00016);
        float bands=fbm(tex,float2(xyz.x*.12+xyz.z*.16,xyz.y*.58+.018*drift));
        float dust=fbm(tex,float2(xyz.z*.061+.014*m,xyz.y*.91+.021*bands+.012*drift));
        float d=dot(normal,f.sun.xyz);
        float line=1.-smoothstep(.001,.039,abs(dust-.54));
        float rim=pow(1.-nv,3.5);
        float rim2=pow(1.-nv,10.);
        float3 planet=mix(c*.065,c*(.12+.93*dust),smoothstep(.22,.74,bands));
        c=planet*(.11+.96*smoothstep(-.27,.52,d))+.065*line*c;
        e=mix(f.key.xyz,f.accent.xyz,.39)*(rim*.75+1.25*rim2)+.16*planet*dust;
        if(type==21){
            // 对流胞与喷流共享球面流场。低频团块向下卷，窄的磁力线贴着球面展开。
            float3 flow=xyz*.046+t*float3(.00088,-.00051,.00037);
            float3 conv=float3(triNoise(tex,flow),triNoise(tex,flow.yzx+.249),triNoise(tex,flow.zxy-.168));
            float3 cell=1.87*flow+.041*(conv-.5);
            float a0=triNoise(tex,cell),a1=triNoise(tex,cell.yzx*2.18+.112+.039*a0);
            float3 vtx=cell*2.77+float3(.038*a1,-.049*a0,.019*conv.z);
            float a2=triNoise(tex,vtx*1.84),a3=triNoise(tex,vtx.yxz*5.07+.047*a2);
            float a4=triNoise(tex,xyz*3.4+.37*conv+.037*a3);
            float whirl=.51*a0+.26*a1+.15*a2+.08*a3;
            float temp=smoothstep(.28,.75,whirl*.78+.17*a3+.10*a4);
            float arc=exp2(-83.*abs(.54-whirl-.029*a4))*(.7+.7*a2);
            float filaments=pow(abs(sin(whirl*87.+a4*1.3)),7.)*a2;
            float cold=smoothstep(.17,.64,v.color.b-v.color.r);
            float redshift=saturate(1.-v.color.g*2.37);
            float3 ember=mix(mix(float3(.49,.048,.008),float3(.49,.008,.003),redshift),float3(.008,.066,.47),cold);
            float3 plasma=mix(mix(float3(1.,.456,.054),float3(1.,.132,.012),redshift),float3(.058,.664,1.),cold);
            float3 hot=mix(float3(1.,.814,.43),float3(.54,1.,1.),cold);
            c=.064*v.color.xyz;
            e=mix(ember,plasma,temp)*(.21+.93*temp+.29*a4+.4*filaments);
            e+=hot*(1.11*arc+.37*pow(temp,5.))*(.57+.78*a3);
            e+=plasma*(.32+1.39*rim)*sq(1.-nv)+hot*(2.1*rim2+.21*rim);
            e*=.622+.061*cold;
            metal=.01;rough=.87;
        }
    }else if(type==20){
        float h=length(local.xy);
        float band=ns(tex,float2(h*.79,h*.16));
        float micro=ns(tex,float2(h*2.5,.13));
        float stripes=.5+.5*cos(h*267.);
        float gap=smoothstep(.012,.031,abs(h-1.755))*smoothstep(.021,.043,abs(h-2.13));
        if(gap<.12 || band<.096)discard_fragment();
        c*=gap*(.18+band*.47+.23*micro+.14*stripes);
        e=c*(.28+.97*micro+.45*stripes);
        thin=.36;
    }else if(type==30){
        float edge=2.*abs(w-.5);
        float center=exp2(-sq(14.*edge));
        float tip=smoothstep(.18,1.,u);
        float lamina=.5+.5*cos(75.*u-3.*edge+1.4*mm);
        float band=exp(-sq(9.*(u-.48*edge+.038*v.extra.x-.4)));
        float3 deep=float3(.003,.044,.068);
        float3 shallow=float3(.043,.678,.845);
        float3 mid=float3(.006,.237,.369);
        float3 gold=float3(.94,.383,.061);
        float3 pearl=float3(.49,1.,.868);
        float layer=v.extra.x;
        float back=layer>1.5?.41:1.;
        bool warm=layer>.5&&layer<1.5;
        float3 enamel=mix(deep,mid,.2+.6*u+.37*m);
        enamel=mix(enamel,shallow,.16*lamina+.37*edge+.13*mm);
        enamel=mix(enamel,pearl,.21*band+.23*tip+.08*g);
        if(warm)enamel=mix(float3(.18,.041,.002),gold,.17*lamina+.49*tip+.19*edge+.16*band);
        c=enamel*back;
        rough=.142+.096*mm;metal=warm?.79:.53;
        float seam=exp2(-sq((edge-.713)*63.));
        e=c*(.19+.74*band+.6*sq(edge)+.31*tip)+
             mix(pearl,gold,warm?.91:.09)*(.081*center+.68*seam)*back;
        thin=.23;
        normal=normalize(normal+.011*(float3(g,m,mm)-.5));
    }else if(type==22){
        float3 tint=irisColor(.46+.43*nv+.21*m+.15*mm+t*.045);
        c=mix(c,tint,.46);
        e=c*(.19+1.76*pow(1.-nv,2.7))+.58*tint*exp2(-72.*abs(m-mm));
        thin=.62;
    }else if(type==23){
        c*=.97+.051*mm;
        e=c*exp(-7.*abs(w-.75));
    }else if(type==17){
        float pane=abs(fract(uv.x*6.)-.5)+abs(fract(uv.y*13.)-.5);
        e=mix(c,c.bgr,.4*m)*(.21+mm*1.4)*smoothstep(.03,.1,abs(pane-.5));
        thin=.65;
    }
    nv=clamp(dot(normal,V),.001,1.);
    float3 R=reflect(-V,normal);
    float3 spec=mix(float3(.043),c,metal);
    float3 diff=c*(1.-metal);
    float3 fres=spec+(max(float3(1.-rough),spec)-spec)*p5(1.-nv);
    float3 a=envReflection(R,rough,f);
    float3 ambient=mix(f.sky.xyz,f.horizon.xyz,.16+.38*saturate(dot(normal,f.sun.xyz)));
    float3 fill=(.55*ambient+.18*f.key.xyz+.045*f.accent.xyz)*(.46+.54*saturate(normal.y*.63+.5));
    float3 col=diff*fill*(.32+.86*f.sky.w)+a*fres*(1.12-.61*rough);
    float shadow=shadowAt(pos,normal,saturate(dot(normal,f.sun.xyz)),sh,f);
    float3 sunbeam=f.key.xyz*f.sun.w*shadow;
    col+=sunbeam*(directBRDF(f.sun.xyz,V,normal,diff,spec,rough,nv)+thin*c*.44*saturate(dot(-normal,f.sun.xyz)));
    float edgeLight=sq(1.-nv)*(.14+.85*saturate(-R.x+.13));
    col+=edgeLight*(f.accent.xyz*.42+.06*f.key.xyz)*(.42+metal);
    for(int j=0;j<3;j++){
        float3 d=f.lamp[j].xyz-pos;float r=f.lamp[j].w;
        float att=1./(1.+dot(d,d)/max(.0001,r*r));float3 L=normalize(d+float3(1e-6));
        col+=att*f.radiance[j].xyz*(directBRDF(L,V,normal,diff,spec,max(.24,rough),nv)+thin*.33*c*abs(dot(normal,L)));
    }
    if(type==8){
        float2 screen=v.position.xy*f.res.zw;
        float2 warp=normal.xz*float2(.061,.092)*(.64+.37*nv);
        float3 reflected=mirrorTex.sample(clampS,screen+warp).rgb;
        col=mix(.41*col,reflected,.36+.51*pow(1.-nv,1.15));
        e=e*.23;
    }
    if(type==18)col*=.25;
    if(type==1 || type==3 || type==5 || type==17 || type==18 || type==23){
        float rad=length(v.world-f.eye.xyz)-f.lens.x;
        float ray=exp(-8.*abs(rad/(.5+f.lens.x)-f.ages.z*3.11+.23));
        col+=(.19+1.6*ray)*f.drums.z*fres*(.52+.48*metal)*float3(.68,.86,1.);
        emit*=1.+f.drums.z*(.13+.74*ray)+f.drums.y*.19;
    }
    col+=max(0.,emit)*e;
    float sunView=saturate(dot(-V,f.sun.xyz));
    float density=f.fog.w*dist;
    float fog=1.-exp2(-density*(type==8?.37:1.04-.21*V.y));
    float3 afar=f.fog.xyz*(.58+.52*sunView)+f.key.xyz*f.horizon.w*(.42*pow(sunView,6.)+1.54*pow(sunView,45.));
    col=mix(col,afar,fog);
    if(f.special.w>.98 && f.special.w<1.02 && f.special.x>0.){
        // 立体标志前移后收暗后方的机械，压低中轴蓝宝石对文字的干扰。
        float surround=smoothstep(.32,2.64,length(pos.xy));
        col*=1.-f.special.x*(.906-.49*surround)*(1.-smoothstep(.43,1.24,pos.z));
    }
    float z=max(.02,dot(-delta,f.axisZ.xyz));
    return half4(half3(safe(col)),half(z));
}

// 镜头。景深使用线性深度，不让远处高光溢过前景轮廓。
kernel void lensPass(texture2d<float> src[[texture(0)]],texture2d<float,access::read_write> accum[[texture(1)]],depth2d<float> sh[[texture(2)]],
                     constant Frame& f[[buffer(0)]],constant float4& sampling[[buffer(1)]],uint2 xy[[thread_position_in_grid]]){
    if(any(xy>=uint2(f.res.xy)))return;
    float2 uv=(float2(xy)+.5)*f.res.zw;
    float4 c=src.read(xy);
    float z=c.w,focus=f.lens.x;
    float coc=min(.023,abs(1.-focus/z)*f.lens.y);
    float2 px=float2(f.res.y*f.res.z,1.);
    float3 color=c.xyz;
    float ao=0,seed=noise(float2(xy)+sampling.z*4.);
    float2 vec=float2(cos(seed*TAU),sin(seed*TAU));
    float2x2 rotate=float2x2(float2(-.73737,.67549),float2(-.67549,-.73737));
    if(z<410){
        for(int i=0;i<7;i++){
            vec=rotate*vec;
            float d=src.sample(clampS,uv+px*vec*(.0014+float(i)*.0019)).w;
            float q=(z-d)/max(.05,z);
            ao+=smoothstep(.0004,.009,q)*(1.-smoothstep(.029,.14,q));
        }
    }
    if(coc*f.res.y>.61){
        float wt=1.;
        int count=int(sampling.w);
        for(int i=0;i<count;i++){
            float r=sqrt((float(i)+.42)/float(count));
            vec=rotate*vec;
            float4 h=src.sample(clampS,uv+vec*px*coc*r);
            float w=1.-smoothstep(.024,.14,(z-h.a)/z)*(1.-smoothstep(.13,.68,abs(1.-focus/h.a)));
            float k=w*(1.+.19*min(luma(h.rgb),7.));
            color+=k*h.rgb;wt+=k;
        }
        color/=wt;
    }
    color*=1.-min(ao*.061,.36);
    if(f.special.w<.5 && f.special.z>0. && abs(f.ages.w)>.001){
        // 摄影机深度遮罩：压低主星背后的局部辉光，经过前景物时，衍射线也随遮挡消失。
        float2 point=(uv-f.glow.xy)*float2(1.77777778,1.);
        float rad2=dot(point,point);
        if(rad2<.033){
            float power=abs(f.ages.w);
            float d=z/f.special.z;
            float occ=smoothstep(.88,.982,d);
            float bkg=smoothstep(1.017,1.18,d);
            float d1=exp2(-rad2*222.);
            float rim=exp2(-rad2*954.);
            color*=1.-min(.75,power*.64)*bkg*(.49*d1+.51*rim);
            float3 flame=f.ages.w<0.?float3(.067,.697,1.24):float3(1.3,.597,.113);
            float lancet=exp2(-abs(point.y-.049*point.x)*392.-abs(point.x)*24.)+
                         .41*exp2(-abs(point.x+.071*point.y)*519.-abs(point.y)*53.);
            // 高亮仅加在球心和衍射线。越过塔柱时，用同一深度条件截断白芯和辉光。
            float3 core=float3(1.,.969,.932)*exp2(-rad2*5351.)*4.35;
            color+=occ*power*(core+flame*(.36*rim+.19*exp2(-rad2*2506.)+2.41*lancet));
        }
    }
    if(f.special.w>1.5){
        // 字标后方的一小块负补光。保留钟盘与星云在暗部的纹理。
        float2 p=uv-float2(f.special.x,f.special.z);
        float line=p.y+f.ages.w*p.x;
        float feather=smoothstep(.29,.466,abs(p.x));
        float shade=(1.-smoothstep(.087,.275,abs(line)))*(1.-feather);
        float occ=smoothstep(6.41,6.96,z);
        float q=occ*shade;
        color=mix(color,color*float3(.081,.10,.16)+float3(.001,.001,.0037),q);
    }
    if(f.grade.z>0){
        // 对太阳深度图作短段体积积分，浮尘中的光随廊柱遮挡而断开。
        float2 p=nd(uv);
        float3 rd=ray(p,f);float phase=saturate(dot(rd,f.sun.xyz));
        float span=f.axisZ.w,dist=min(z/max(.25,dot(rd,f.axisZ.xyz)),span*2.9);
        float3 q=(f.light*float4(f.eye.xyz,1.)).xyz;
        float3 step=(f.light*float4(rd*dist/14.,0.)).xyz;
        q+=step*seed;float sum=0;
        for(int i=0;i<14;i++){
            float2 v=st(q.xy);
            float test=sh.sample_compare(shadowS,v,q.z-.00023);
            float edge=smoothstep(.72,.99,max(abs(q.x),abs(q.y)));
            sum+=mix(test,.16,edge);
            q+=step;
        }
        float w=(1.-exp(-dist*f.fog.w))*f.grade.z*(.13+pow(phase,9.)*2.6+.57*phase);
        color+=w*f.key.xyz*sum*.07142857*f.horizon.w;
    }
    float3 outColor=safe(color)*sampling.y;
    if(sampling.x>.5)outColor+=accum.read(xy).rgb;
    accum.write(float4(outColor,1.),xy);
}
kernel void downPass(texture2d<float> src[[texture(0)]],texture2d<float,access::write> dest[[texture(1)]],constant float4& opt[[buffer(0)]],uint2 xy[[thread_position_in_grid]]){
    uint2 size=uint2(dest.get_width(),dest.get_height());if(any(xy>=size))return;
    float2 uv=(float2(xy)+.5)/float2(size);float2 p=.64/float2(size);
    float3 a=src.sample(clampS,uv).rgb*4.;
    a+=src.sample(clampS,uv+p).rgb+src.sample(clampS,uv-p).rgb;
    a+=src.sample(clampS,uv+float2(p.x,-p.y)).rgb+src.sample(clampS,uv+float2(-p.x,p.y)).rgb;
    a*=.125;
    if(opt.x>0){
        float lum=max(.0001,luma(a));
        a*=.13+.87*smoothstep(.35,1.85,lum);
        a*=min(1.,10./lum);
    }
    dest.write(float4(a,1.),xy);
}
float3 film(float3 c){
    c=max(c,0.);
    return saturate((c*(2.51*c+.03))/(c*(2.43*c+.59)+.14));
}
float3 encode709(float3 x){return select(1.099*pow(max(x,0.),float3(.45))-.099,4.5*x,x<.018);}
float3 sample3(texture2d<float> tex,float2 uv,float2 aberr){
    return float3(tex.sample(clampS,uv+aberr).r,tex.sample(clampS,uv).g,tex.sample(clampS,uv-aberr).b);
}
kernel void finishPass(texture2d<float> src[[texture(0)]],texture2d<float> b1[[texture(1)]],texture2d<float> b2[[texture(2)]],
              texture2d<float> b3[[texture(3)]],texture2d<float> b4[[texture(4)]],texture2d<float> b5[[texture(5)]],texture2d<float> b6[[texture(6)]],
              texture2d<float,access::write> dest[[texture(7)]],constant Frame& f[[buffer(0)]],uint2 xy[[thread_position_in_grid]]){
    if(any(xy>=uint2(f.res.xy)))return;
    float2 o=(float2(xy)+.5)*f.res.zw;
    float2 p=nd(o);
    float r=dot(p,p);
    float t=f.eye.w,g=f.overlay.y;
    float2 uv=o+p*r*.00142;
    float2 fromCore=o-f.glow.xy;
    float2 iso=fromCore*float2(1.777778,1.);
    float dr=length(iso);
    float shock=0.;
    if(f.drums.w>.001 && f.ages.x<.296){
        float phase=f.ages.x;
        float lag=dr-(.104+phase*(4.84-5.34*phase));
        shock=exp2(-abs(lag)*67.)*f.drums.w*(1.-smoothstep(.113,.295,phase));
        // 声波只改变反射和高光，不偏折摄影机视野。
    }
    float damage=0;
    if(g>.001){
        float index=floor(t*29.999);
        float v=hash(float2(floor(o.y*17.),index));
        float h=hash(float2(floor(o.y*83.),index));
        damage=(v-.5)*step(.66,abs(v-.5)*2.)+.18*(h-.5)*step(.8,h);
        uv.x+=damage*g*.112*(.23+.77*smoothstep(.18,.71,length(p)));
        if(g>.65&&h>.93)uv.y+=.006*g;
    }
    float2 aberr=(uv-.5)*f.fx.y*(.32+r)+float2(.016*g*(.21+damage),0);
    float3 rgb=sample3(src,uv,aberr);
    if(f.overlay.z>.001){
        float2 d=(uv-.5)*f.overlay.z*.045;
        float3 e=rgb;
        for(int j=1;j<=7;j++)e+=src.sample(clampS,uv-float(j)*d*.18).rgb;
        rgb=mix(rgb,e*.125,saturate(f.overlay.z*.76));
    }
    float3 bloom=b1.sample(clampS,uv).rgb*.14+b2.sample(clampS,uv).rgb*.22+b3.sample(clampS,uv).rgb*.31+
            b4.sample(clampS,uv).rgb*.34+b5.sample(clampS,uv).rgb*.42+b6.sample(clampS,uv).rgb*.53;
    float3 streak=0.;
    if(f.fx.x>.002){
        for(int i=-7;i<=7;i++)streak+=b4.sample(clampS,uv+float2(float(i)*.0131,.0)).rgb*(1.-abs(float(i))*.105);
        streak*=.145;
    }
    rgb+=bloom*f.lens.w+streak*f.fx.x;
    if(shock>.0001)rgb+=shock*(.42*rgb+.25*bloom+.024*float3(.61,.81,1.));
    if(f.drums.y>.001){
        float slash=exp2(-abs(iso.y-iso.x*.053)*102.)*(1.-smoothstep(.17,.78,dr));
        rgb+=f.drums.y*slash*(.23*f.key.xyz+.17*bloom);
    }
    float v=1.-smoothstep(.21,1.93,r)*f.fx.z;
    rgb*=v*f.lens.z;
    rgb+=f.overlay.w*(.13+.28*bloom+.12*f.key.xyz)*(1.-.36*r);
    float lum=luma(rgb);
    rgb=mix(float3(lum),rgb,f.grade.y);
    float peak=max(max(rgb.r,rgb.g),rgb.b);
    if(f.special.w<.5){
        // 只压高亮，不把白色辉光染到邻近的暗部。
        rgb=mix(rgb,float3(peak),.173*smoothstep(4.7,18.,peak));
        float rad=max(0.,luma(rgb)-.481);
        rgb*=1./(1.+.19*rad);
    }else rgb=mix(rgb,float3(peak),.34*smoothstep(3.,16.,peak));
    rgb=film(rgb*.88);
    rgb=mix(rgb,float3(luma(rgb)),f.curve.x);
    float grain=(noise(float2(xy)+floor(t*60.)*float2(5.7,1.931))-.5);
    float3 c=encode709(rgb);
    c=(c-.4)*f.grade.x+.4;
    c+=grain*f.fx.w*(.010+.009*(1.-luma(c)));
    if(f.curve.y>.001){
        float a=smoothstep(f.curve.y-.0025,f.curve.y+.0025,min(o.y,1.-o.y));c*=a;
    }
    dest.write(float4(saturate(c*f.grade.w),1.),xy);
}
