#pragma once
#include "division.hpp"
#include "lotus.inc"

struct Metamorphosis:Division{
    #include "lily.inc"
    int outerDust;
    Metamorphosis(){
        buildLily();
        Geo band;band.ring({},1.045f,2.56f,.00028f,Paint(W,.53f,.06f,.98f,28),224);
        outerDust=cast.make("~outer orbital dust",std::move(band));
    }
    void reservoir(float ripple,float depth=-.38f,int mood=7){
        palette(mood);s.skyMode=2;s.sun=unit(V{.38f,.216f,-.91f});s.halo=.32f;s.depth=.017f;
        s.env=.69f;s.exposed=.79f;s.shafts=.17f;
        pool(depth,ripple,W,.68f);
        skyline(P(0,-4.66,-7),44,14.3f,28,1.16f,.67f);
        mote(Y*1.34f,V{7,4,8},648,.0081f,.91f,pearl,.16f);
        s.point(0,V{-.41,.93,1.04},ice*2.8f,1.04);
        s.point(1,V{1.2,.51,-.4},violet*2.9f,1.36);
    }
    void circles(float radius,float y,V c,float energy){
        for(int j=0;j<4;j++){
            float r=radius-.13f*j;
            if(r>.021f)cast.show(halo,P(0,y+.006f,0)*RX(piF/2)*S(r),c,energy*(1-.23f*j)*sm(0,.48f,r));
        }
    }
    void drops(T tr,float progress,float energy,int count=98){
        Random r{336};for(int j=0;j<count;j++){
            float v=r.f(),l=r.f(.38f,1.18f);float angle=r.f()*tau;
            float size=r.f(.009f,.061f);float start=r.f(0,.19f);
            float f=std::max(0.f,(progress-start)*l);
            float y=4*(.17f+.79f*v)*f*(1-f);
            if(y<.006f)continue;
            V p=Y*y+spin(angle)*(.23f+f*(.7f+1.64f*v));
            cast.show(genome,tr*P(p)*S(size,size*(1+.46f*(1-f)),size),j%4?ice:pearl,energy);
        }
    }
    #include "breath.inc"
    void bloomNight(){
        if(shot==k_blue){
            palette(0);s.skyMode=0;s.key=rgb(0xb8e6ff);s.halo=.38;
            V box={0,4.34f-.52f*p,-1.03f};
            s.cam(V{.49f-1.27f*e,4.37f-1.74f*p,2.61f+7.13f*e},box,47+4*u,-8+23*p,.006f);
            arcade(P(0,0,11),5,.86f,.83f);floorway(P(0,0,12),34,8+14*twist,.59);
            apse(P(0,5,-9),.37f*t,1.22f);
            cube(P(box)*rot(.43f,.61f-.84f*twist,-.27f)*S(1.26f),1.26f+.41f*quick,.81f*(1-e));
            beamLight(box,2.1f);debris(P(box),374,1.83,8.61,t*.73f,.27,1.33f,2);
            vapor(box,11,1.16f);punct(1.2,1.71);return;
        }
        if(shot==k_outside){
            palette(7);s.sun=unit(V{.38f,.36f,-1});s.halo=.22f;
            pivot(Y*2,14.1f-2.63f*p,-.81f+1.17f*u,.21f+.42f*p,54,11-35*u,.005);
            cube(P(0,2,0)*rot(.21f,.13f*move,.34f)*S(1.653f),1.63f);
            T a=P(0,2,0)*RZ(.17f)*RX(piF*.5f);
            cast.show(bezel,a*RZ(move*.08f)*S(5.72f),W,.91);
            for(int j=0;j<12;j++){
                float theta=tau*j/12+t*.34f;
                float d=6.4f+.64f*(j%3);
                T tr=P(spin(theta)*d+Y*(1.78f+1.3f*sinf(theta*3)));
                island(tr,j,.81f+.536f*rnd(17*j),.01f,j%2);
                if(j%2==0)cast.show(tower[j%3],tr*S(.32f),W,1.33f);
            }
            pool(-1.24f,7.21f);skyline({},42,22,41,1.48f,1);
            beamLight(Y*2,2.54);vapor(Y*2,14,1.31);punct(.74f);return;
        }
        if(shot==k_jewel){
            palette(7);s.skyMode=2;
            {
                s.cam(V{.21f-.94f*e,.43f-.27f*p,1.61f+1.67f*u},V{.37f-.27f*u,.19f,.17f},39,12-32*p,.016f);
                T tr=RZ(.213f-.39f*p)*RY(.249f);
                cast.show(seal,tr*S(1.94f),W,1.06f+phr.pluck*.41f);
                cast.show(gear[1],P(0,0,-.47f)*S(1.71f)*RZ(-.06f*move));
                cast.show(meridian,P(0,0,.1f)*S(1.07f)*RZ(.19f*move));
            }
            beamLight(O,.73f,.51f);vapor(O,3.21f,.61f,sun,316);punct(.47f,.61f);return;
        }
        if(shot==k_captive){
            palette(7);pivot(O,4.54f+4.21f*e,-.86f+.46f*p,.18f-.43f*p,47,-8+19*u,.007f);
            T globe=RY(.51f)*RZ(-.37f+.41f*u);
            armillary(globe,.56f*b,.21f+.67f*p,1.34f,ice);
            cast.show(planet,globe*RY(.14f*b)*S(.837f),V{.19f,.47f,1},1.4f);
            cast.show(bezel,P(0,0,-1.2f)*RZ(-.19f*t)*S(2.45f),W,1.23f);
            cast.show(hollow,P(0,0,-1.53f)*RZ(.29f*t)*S(2.96f),W,.92f);
            for(int j=0;j<8;j++){
                T k=RZ(j*piF/4+.044f*b);
                cast.show(halo,k*RY(1.32f)*S(2.28f),j%2?ice:violet,.69f);
                cast.show(seal,k*P(0,2.24f,.03f)*S(.61f),W,1.17);
            }
            timeField(t*.43f,.67f,7);vapor(O,10,1.1);beamLight(O,1.13f,.47f);punct(.63f);return;
        }
        if(shot==k_wires){
            palette(8);
            s.cam(V{-1.62f+2.8f*p,.24f,4.31f-.78f*p},V{.17,0,0},39,16+17*u,.017f);
            clock(P(0,0,-3)*S(3.45f),t,.73,t);
            for(int j=0;j<5;j++){
                T a=RZ(j*1.23f+.051f*move)*P(0,5.09f+1.36f*e,.021f+j*.133f);
                cables(a,27,5.27f,1.23f*(1-p));
            }
            cast.show(heart,rot(.32f,t,.61f)*S(.531f),W,1.13f);beamLight(O,1,.81f);punct(.66f);return;
        }
        if(shot==k_sprout){
            palette(5);s.env=.39f;s.halo=.27f;s.skyMode=1;
            pivot(O,4.88f-1.57f*p,.83f-.71f*u,.04f+.46f*p,44,-17+26*e,.0121f);
            cube(rot(.13f,.53f*u,-.09f),1.21f,.071f+.09f*e);
            for(int j=0;j<20;j++){
                float scale=sm(.023f*j,.57f+.021f*j,u);
                T k=RZ(j*2.39996f)*P(0,1.02f,.36f+rnd(j)*.61f)*RX(.47f)*RY(j);
                if(scale>.006)cast.show(fern[j%3==0],k*S(.89f*scale));
            }
            beamLight(O,1.23f);vapor(O,6);punct(.71);return;
        }
        // 从正圆看见暗星，星环侧翻后再向它俯冲。星体四周留出真实的真空带。
        float part=(t*60.f-5479.f)/120.f;
        palette(2);s.skyMode=2;s.halo=.42f;s.env=.69f;
        float start=sm(-.19f,.77f,part),dive=sm(.24f,1.28f,part);
        V eye={-.61f+1.21f*sm(.07f,1.18f,part),1.47f-.91f*start,7.12f-2.71f*part-2.73f*dive};
        s.cam(eye,V{-.051f,.057f,0},42+2.31f*part,-23+38*sm(-.17f,1.13f,part),.0053f,len(eye)-.23f);
        T turning=RZ(-.34f+.79f*part);
        float tilt=.14f+1.19f*sm(-.06f,.94f,part);
        T rings=turning*RZ(-.32f)*RX(tilt);
        cast.show(blackPearl,turning*RY(.31f*b),V{.56f,.81f,.98f},1.06f);
        cast.show(outerDust,rings*RZ(.327f*b)*S(1.09f),pearl,1.19f,.39f,0,.49f*b);
        for(float h:{1.38f,1.71f,2.16f,2.49f})
            cast.show(halo,rings*S(h),h>1.7f?ice:pearl,.54f);
        cast.show(meridian,rings*S(2.77f)*RZ(.17f*b),W,1.13f);
        cast.show(halo,turning*S(1.012f),ice,1.48f);
        cast.show(halo,turning*S(1.049f),pearl,.62f);
        cast.show(rose,P(0,.11f,-3.64f)*RZ(-.062f*b)*S(3.86f),W,.51f);
        cast.show(bezel,P(0,.11f,-3.84f)*RZ(.097f*b)*S(4.13f),W,.78f);
        beamLight(O,.67f,.51f);vapor(O,4.11f,.53f,sun,316);s.impact=.02f*heat;
    }
};
