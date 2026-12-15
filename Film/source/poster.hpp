#pragma once
#include "film.hpp"
// 原创剧照。使用正片的几何与着色，改用静物摄影机、透视和灯光。
struct KeyArt : Film {
    int coverClock=-1;
    void setup(){coverClock=cast.make("hours in orbit",makeFace(true));}
    Stage constellationCover(int pose){
        palette(7);
        bool star=pose==8||pose==11||pose==12;
        bool full=pose==9||pose==10;
        bool tilt=pose==10||pose==12||pose==15;
        s.cam(V{0,0,10},O,42,0,.0031f,6.8f);
        s.skyMode=2;s.halo=.04f;s.depth=.013f;s.clouds=1.3f;
        s.sun=unit(V{-.54f,.71f,-.81f});s.key=rgb(0xffc78b);s.keyPower=4.71f;
        s.sky=rgb(0x090d21);s.horizon=rgb(0x392750);
        s.span=18;s.env=.79f;s.streak=.039f;s.exposed=.79f;s.bloom=.086f;s.vignette=.34f;s.grain=.48f;
        s.fringe=.00033f;s.contrast=1.061f;s.brilliance=1.14f;
        V site={tilt?2.14f:2.54f,tilt?1.21f:1.18f,-1.61f};
        T frame=P(site)*RZ(tilt?-.44f:.47f)*RY(tilt?.18f:-.227f)*RX(.328f);
        float radius=tilt?6.16f:5.27f;
        cast.show(coverClock,frame*S(radius),W,1.31f);
        cast.show(hollow,frame*P(0,0,-1.02f)*RZ(-.31f)*S(radius*1.37f),W,.76f);
        cast.show(bezel,frame*P(0,0,-.54f)*RZ(.62)*S(radius*1.147f),W,1.21f);
        spiralSpace(frame*P(0,0,-.41f)*RX(.074f),radius*.871f,tilt?.27f:-2.061f,.061f,star?1.33f:1.63f,2751);
        for(int i=0;i<4;i++){
            T layer=frame*RZ(i*1.36f-.63f)*RY(.21f*sinf(i*1.67f))*RX(.32f);
            cast.show(meridian,layer*S(radius*(1.126f+.061f*i)),W,.939f);
            cast.show(halo,layer*S(radius*(1.137f+.062f*i)),i%2?sun:ice,.47f);
        }
        belt(frame*RZ(-.27f)*RX(.51f),.56f,radius*1.27f,451,.331f,V{.86f,.72f,.96f},773);
        if(!star){
            T item=P(tilt?1.91f:2.14f,tilt?1.33f:1.31f,1.93f)*RZ(tilt?-.27f:.21f)*RY(tilt?-.54f:.63f)*RX(.46f)*S(tilt?.974f:1.025f);
            cube(item,1.54f,.041f);
            s.point(2,item.p+V{-1,1,2.61f},sun*4.28f,2.316f);
        }
        if(pose==11)leviathan(cast,P(1.53f,.94f,1.27f)*RZ(-.15f)*RY(.114f)*RX(.53f)*S(.609f),1.34f,1.39f);
        cast.show(gear[0],P(-5.97f,3.19f,1.33f)*rot(.65f,-.41f,-.13f)*S(2.31f),W,.78f);
        cast.show(gear[1],P(5.21f,-3.41f,1.64f)*rot(-.52f,.34f,-.33f)*S(2.67f),W,1.1f);
        cast.show(gear[0],P(-5.4f,-3.21f,.41f)*rot(.29f,-.37f,.13f)*S(1.73f),W,.53f);
        mote(O,V{11,7,7},1726,.007f,.69f,pearl,.74f);vapor(O,12,.83f,pearl,241);
        s.point(1,V{-2.81f,2.87f,1.46f},sun*6.6f,2.21f);s.point(0,V{3.83f,-.49f,1.77f},ice*3.81f,2.34f);
        T tr=P(full?-.13f:-1.01f,full?-.981f:-1.013f,3.87f)*RZ(tilt?.14f:.109f)*RY(tilt?.121f:-.069f)*RX(.061f)*S(full?.518f:.459f);
        if(pose>=13){
            // 细小的彗尾把魔方的轮廓从旋涡中引出来。
            for(int i=0;i<3;i++){
                T t=P(2.074f,1.31f,1.761f)*RZ(pose==13?.247f:pose==15?-.46f:.458f)*RX(pose==13?1.19f:1.107f);
                auto path=[&](float u){
                    float phi=1.64f-.673f*i+(u-1.f)*(pose==13?4.1f:4.61f);
                    float radius=2.17f+.117f*i+.81f*(1-u);
                    return t.pt(V{radius*cosf(phi),radius*sinf(phi),.116f*sinf(u*3.41f+1.26f*i)});
                };
                V c=i==0?ice:i==1?pearl:sun;
                trail(path,1,1,i?.007f:.012f,c,i?1.67f:1.91f,137,1);
                cast.show(vane,P(path(1))*RZ(.132f)*S(i?.064f:.104f),c,1.37f);
                Random r{unsigned(1724+i)};
                for(int j=0;j<147;j++){
                    float a=r.f(),h=(1-a)*.18f+.029f;
                    V p=path(a)+V{r.s(),r.s(),r.s()}*h;
                    cast.show(dust,P(p)*S(r.f(.001f,.014f)),c,r.f(.41f,1.76f));
                }
            }
            if(pose!=13){
                tr=P(-.81f,-.934f,3.97f)*RZ(.107f)*RY(.059f)*RX(.061f)*S(.462f);
                s.point(2,V{1.31f,2.61f,3.57f},sun*6.46f,1.92f);
            }
        }
        script(cast,tr,1,0,tilt?.286f:.603f,1.043f,.218f);
        s.other={full?.48f:.379f,0,.713f,2.f};s.ages.w=tilt?.251f:.19f;
        return s;
    }
    Stage arrange(float seconds,Music sig,int pose){
        prepare(seconds,seconds,sig);
        return constellationCover(pose);
    }
};
