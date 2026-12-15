#pragma once
#include "geometry.hpp"

struct Music {
    float bass,lead,air,attack,kick,tone,hat,flow;
};
struct Sound {
    vector<Music> data;
    // 本演示只有重复测试信号。它直接驱动模型参数，不产生声音。
    Sound():data(9582){
        for(int i=0;i<9582;i++){
            float k=expf(-(i%24)*.28f),h=expf(-(i%12)*.41f);
            float tide=.5f+.43f*sinf(i*.021f);
            data[i]={.43f+.16f*k,tide,.22f,.61f*k,k,.19f*tide,h,i/420.f};
        }
    }
    Music at(float seconds)const{return data[std::clamp(int(roundf(60*seconds)),0,9581)];}
};
struct Frame {
    M vp,light;
    Q eye,axisX,axisY,axisZ;
    Q sun,sky,horizon,fog,accent,key;
    Q lamp[3],radiance[3];
    Q lens,fx,grade,dir,overlay,beat,curve,res,special,drums,ages,glow;
};
struct Stage {
    V eye={0,0,7},look=O;
    float fov=42,bank=0,focus=-1,aperture=.1f;
    V sun=unit(V{.5f,.56f,-.7f}),sky=rgb(0x243d63),horizon=rgb(0xfcc982),fog=rgb(0x588298),accent=ice,key=rgb(0xffeed0);
    V lamp[3]={},radiance[3]={};
    float lr[3]={1,1,1};
    V aimShadow=O;
    float span=12,keyPower=4.1f,env=1,depth=.035f,halo=1,skyMode=0,clouds=1;
    float exposed=1,bloom=.215f,streak=.06f,vignette=.32f,grain=1,fringe=.0007f,contrast=1,brilliance=1,shafts=.31f;
    float fade=1,glitch=0,echo=0,impact=0,mono=0,curtain=0,eclipse=0;
    Q other={0,0,0,0},drums={},ages={},glow={};
    void point(int j,V pos,V c,float radius){lamp[j]=pos;radiance[j]=c;lr[j]=radius;}
    void cam(V from,V to,float wide,float tilt=0,float aperture_=0,float Focus=-1){
        eye=from;look=to;fov=wide;bank=tilt*deg;aperture=aperture_;focus=Focus;
    }
    Frame pack(int w,int h,float time,V2 jitter,const Music& audio)const{
        Frame u{};
        float k=tanf(fov*deg*.5f),aspect=float(w)/h;
        V d=unit(look-eye);T cam=face(-d)*RZ(bank);
        Q rx=to4(cam.x,-dot(eye,cam.x)),ry=to4(cam.y,-dot(eye,cam.y)),rz=to4(d,-dot(eye,d));
        Q row={0,0,0,1};
        constexpr float front=.027f,back=2000;
        u.vp=rows(rx/(aspect*k)+rz*(2*jitter.x/w),ry/k+rz*(2*jitter.y/h),(rz-row*front)*(back/(back-front)),rz);
        T light=face(unit(sun));
        auto axis=[&](V n,float r){return to4(n,-dot(aimShadow,n))/r;};
        u.light=rows(axis(light.x,span),axis(light.y,span),axis(-light.z,span*5.6f)+row*.5f,row);
        u.eye=to4(eye,time);
        u.axisX=to4(cam.x,aspect*k);u.axisY=to4(cam.y,k);u.axisZ=to4(d,span);
        u.sun=to4(unit(sun),keyPower);u.sky=to4(sky,env);u.horizon=to4(horizon,halo);
        u.fog=to4(fog,depth);u.accent=to4(accent,skyMode);u.key=to4(key,clouds);
        for(int i=0;i<3;i++){u.lamp[i]=to4(lamp[i],lr[i]);u.radiance[i]=to4(radiance[i]);}
        u.lens={focus>0?focus:len(look-eye),aperture,exposed,bloom};u.fx={streak,fringe,vignette,grain};
        u.grade={contrast,brilliance,shafts,fade};
        u.dir={dot(u.sun.xyz,cam.x)/(aspect*k),dot(u.sun.xyz,cam.y)/k,dot(u.sun.xyz,d),eclipse};
        u.overlay={0,glitch,echo,impact};
        u.beat={audio.attack,audio.kick,audio.tone,audio.hat};
        u.curve={mono,curtain,audio.bass,audio.flow};
        u.res={float(w),float(h),1.f/w,1.f/h};
        u.special=other;u.drums=drums;u.ages=ages;u.glow=glow;
        return u;
    }
};
