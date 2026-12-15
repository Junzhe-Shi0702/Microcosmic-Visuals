#pragma once
#include "stage.hpp"
#include "luna.hpp"

// 统一世界单位。拍位 b=0 对应第一小节强拍，吸附镜头切点，保留采样时刻的真实运动。
struct Studio:Horology,Luna {
    Cast cast;
    float t=0,b=0,at=0,beat=0,kick=0,quick=0,attack=0;
    Music audio{};
    Stage s;
    Studio(){buildMechanics(cast);buildLuna(cast);}
    void start(float time,float center,Music a){
        cast.reset();s=Stage{};t=time;b=3*t-7.95f;at=(roundf(center*60)-159)/20.f;
        audio=a;beat=expf(-frac(at)*5.7f);kick=sat(a.kick);attack=sat(a.attack);
        quick=sat(a.hat*.49f+a.tone*.28f);
    }
    void palette(int id){
        s.exposed=.86;s.bloom=.135;s.streak=.032;s.fringe=.00057;s.contrast=1.083;s.vignette=.46;
        s.sky=rgb(0x060e23);s.horizon=rgb(0x166589);s.fog=rgb(0x16517a)*.65f;s.accent=ice;
        s.sun=unit(V{.54f,.64f,-.79f});s.key=rgb(0xffe3ad);s.keyPower=4.95;s.env=.72;
        s.depth=.026;s.skyMode=1;s.shafts=.28;s.halo=.41;s.brilliance=1.1;
        if(id==1){ // 暮金
            s.sky=rgb(0x2f3858);s.horizon=rgb(0xf18b49)*.63f;s.fog=rgb(0xab5c38)*.42f;s.key=rgb(0xffd191);
            s.sun=unit(V{-.4f,.39f,-.99f});s.halo=.87;s.env=.86;s.keyPower=5.8;s.skyMode=0;s.depth=.031;s.accent=rgb(0x4991ae);
        }else if(id==2){ // 日蚀
            s.sky=rgb(0x07071a);s.horizon=rgb(0x4d2378);s.fog=rgb(0x2b2252);
            s.sun=unit(V{-.114f,.16f,-.93f});s.key=rgb(0xffaf7c);s.env=.9;s.accent=violet;s.skyMode=2;s.eclipse=.146;s.halo=.72;s.depth=.016;
        }else if(id==3){ // 冰川
            s.sky=rgb(0x041128);s.horizon=rgb(0x418eaf);s.fog=rgb(0x2c87a1)*.38f;s.key=rgb(0xb2efff);
            s.sun=unit(V{-.29f,.37f,-.98f});s.skyMode=0;s.halo=.88;s.accent=rgb(0xff9f51);
        }else if(id==4){ // 红铜
            s.sky=rgb(0x170817);s.horizon=rgb(0xbf4026)*.39f;s.fog=rgb(0x93242c)*.31f;s.key=rgb(0xff703a);
            s.sun=unit(V{-.22f,.29f,-.94f});s.accent=red;s.keyPower=7.7f;s.halo=.76;s.depth=.041;s.brilliance=1.23;
        }else if(id==5){ // 翡翠
            s.sky=rgb(0x02192a);s.horizon=rgb(0x55a99a)*.63f;s.fog=rgb(0x256959)*.65f;
            s.sun=unit(V{.16f,.53f,-.78f});s.key=rgb(0xfff1af);s.env=.77;s.skyMode=0;s.depth=.032f;s.shafts=.58;s.halo=.97;
        }else if(id==6){ // 珍珠
            s.sky=rgb(0x405e85);s.horizon=rgb(0xffebd1);s.fog=rgb(0xccbfc2)*.68f;s.key=rgb(0xffebc3);
            s.sun=unit(V{.28f,.39f,-.9f});s.env=.88;s.skyMode=0;s.halo=.67;s.keyPower=4.6;s.accent=rgb(0x54bad2);s.depth=.028;
        }else if(id==7){ // 暗夜
            s.sky=rgb(0x06091d);s.horizon=rgb(0x37307f)*.76f;s.fog=rgb(0x351d62)*.63f;s.key=rgb(0x7acaff);
            s.sun=unit(V{.37f,.31f,-.89f});s.skyMode=2;s.halo=.32;s.keyPower=4.2;s.accent=rgb(0x894bff);s.depth=.018;
        }else if(id==8){ // 群青
            s.sky=rgb(0x060719);s.horizon=rgb(0x231a77)*.69f;s.fog=rgb(0x171f52)*.76f;s.key=rgb(0xedbbff);
            s.sun=unit(V{-.34f,.35f,-.96f});s.skyMode=1;s.halo=.61;s.accent=rgb(0x6794ff);s.depth=.033;
        }
    }
    void mote(V center,V halfExtent,int count,float size,float intensity,V color=pearl,float motion=.19f,unsigned seed=339){
        Random r{seed};for(int i=0;i<count;i++){
            V p=r.cube();float a=r.f(.17f,.95f);float z=r.f(.3f,1.21f);float j=r.f();
            p.y=2*frac(.5f+p.y*.5f+t*motion*(.33f+a)/halfExtent.y)-1;
            p.x+=.087f*sinf(a*30.f+t*motion);
            p=center+p*halfExtent;
            float energy=intensity*mix(.26f,2.f,sq(j))*(.55f+.45f*sq(sinf(t*.83f+a*87.f)));
            cast.show(dust,P(p)*S(size*z*(.27f+j*j)),color,energy);
        }
    }
    void debris(T tr,int count,float lo,float hi,float speed,float radius,float power,int palette=0,unsigned seed=456){
        Random r{seed};for(int j=0;j<count;j++){
            float d=r.f(lo,hi);
            V p=r.dir();float a=r.f(0,tau);
            float v=r.f(.17,1.26),q=r.f(),k=r.s();
            float size=radius*(.13f+q*q*q);
            p=p*d+Y*(speed*.17f*k);
            T move=RY(speed*.21f*k)*P(p)*rot(a+v*speed,k*speed+q*1.4f,a+.37f*speed);
            V tint=palette==1?V{1.36f,.47f,.34f}:palette==2?V{.37f,.68f,1.2f}:W;
            cast.show(shard[(j%9<5)?j%5:j%2],tr*move*S(size*r.f(.23f,.93f),size*1.64f,size),tint,power*(.45f+v));
        }
    }
    void clock(T xf,float angle,float energy=1,float second=0,bool works=true){
        cast.show(dial,xf,W,energy);
        cast.show(hands[0],xf*P(0,0,.148)*RZ(-angle-.78f),W,energy);
        cast.show(hands[1],xf*P(0,0,.181)*RZ(-angle/12.f+1.21f),W,energy);
        cast.show(hands[2],xf*P(0,0,.217)*RZ(second-angle*2.1f),W,energy);
        if(!works)return;
        cast.show(gear[2],xf*P(0,0,-.069)*RZ(angle*.61f)*S(.445f),W,energy);
        cast.show(gear[0],xf*P(.35,-.17,-.132)*RZ(-angle)*S(.279f),W,energy);
        cast.show(gear[1],xf*P(-.342,.18,-.113)*RZ(-angle*.69f)*S(.32f),W,energy);
        cast.show(gear[2],xf*P(-.08,-.48,-.14)*RZ(angle*.92f)*S(.186f),W,energy);
    }
    void cube(T tr,float energy,float opening=0,float pull=0,float core=1,V tint=W,bool frontSeal=true){
        // 面板逐行离轨，解锁后绕露出的晶体旋转。
        float op=sat(opening),hold=1-sm(.33f,.98f,op);
        if(hold>.009f)cast.show(cage,tr*S(hold),W,energy);
        Random r{3842};
        for(int j=0;j<6;j++){
            T side=(j<4?RY(j*piF*.5f):RX((j==4?1:-1)*piF*.5f));
            float a=sm(.0f,.72f,op);
            T socket=tr*side*P(0,0,1.037f+a*1.9f)*RZ(piF*a*.5f)*S(1.f-sm(.32f,1.f,op)*.99f);
            if((frontSeal||j!=0)&&(a<1||op<.997f))cast.show(seal,socket,tint,energy);
            for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++){
                if(!x&&!y)continue;
                int id=(abs(x)+abs(y)==1)?2:(abs(x)==2&&abs(y)==2)?0:((x+y+j)%2?3:1);
                float offset=r.f(),k=r.f(),z=r.f();
                float release=sm(.0f+.29f*offset,.83f+.16f*offset,op);
                V base={x*.372f,y*.372f,.815f};
                float displace=release*(.89f+3.6f*k);
                V p=base*(1+1.6f*release)+Z*(displace+pull*(.25f+.75f*z));
                float twist=release*(k-.5f)*6.8f;
                T a=tr*side*RZ(release*(z-.5f)*1.68f)*P(p)*rot(twist,release*4.78f,twist*.21f+piF*.5f*((j+x)&1))*S(1-.76f*sq(release));
                cast.show(panel[id],a,tint,energy*(.57f+.48f*k),0,offset);
            }
        }
        if(core>.001f)cast.show(heart,tr*RY(t*1.16f)*S(.735f*core),tint,energy*1.17f);
    }
    void cageRings(T tr,float angle,float scale,float energy,bool detailed=true){
        cast.show(bezel,tr*rot(.26f,.22f+angle*.41f,angle)*S(scale),W,energy);
        cast.show(gear[0],tr*rot(-.78f+.31f*sinf(angle),-.8f,-angle*.57f)*S(scale*1.22f),W,energy);
        cast.show(bezel,tr*rot(1.21f+angle*.57f,.412f,-angle)*S(scale*1.54f),W,energy);
        if(detailed){
            cast.show(halo,tr*rot(.91f,.4f+angle,.18f)*S(scale*1.4f),ice,.66f*energy);
            cast.show(halo,tr*rot(1.172f,.7f+angle,.19f)*S(scale*1.47f),sun,.77f*energy);
            for(int j=0;j<12;j++){
                T v=tr*rot(1.172f,.7f+angle,.19f)*RZ(tau*j/12)*P(scale*1.47f,0,0);
                cast.show(orb,v*S(.021f*scale),j%3?ice:sun,energy);
            }
        }
    }
    void swarm(T xf,int count,float radius,float distance,float travel,float size,float energy,unsigned seed=92){
        Random gen{seed};
        for(int j=0;j<count;j++){
            float a=gen.f(0,tau),p=gen.s(),z=gen.f(),q=gen.f(),k=gen.f(.27f,1.1f);
            float x=frac(z+travel*k)*2-1;
            float phi=a+.51f*x+1.08f*travel;
            V pos=polar(phi)*(radius*(.43f+.68f*q))+Z*(distance*x);
            pos.y+=p*.47f*radius;
            T fly=xf*P(pos)*RZ(phi+piF*.5f)*RX(.58f+.34f*sinf(t*1.3f+a))*RY(p*.35f)*S(size*(.21f+k*.84f));
            moth(cast,fly,a+t*(8.6f+q*6.41f),1,q,energy,1,z+travel);
        }
    }
};
