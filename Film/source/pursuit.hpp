#pragma once
#include "overture.hpp"

struct Pursuit:Overture{
    void cathedralRun(float z,float length,float rise,int light,float speed,float amount,bool carry=true){
        palette(light);
        s.aimShadow=V{0,4,z-12};s.span=24;s.depth=.034f;
        s.sun=unit(V{light==1?.42f:-.49f,.33f,-1});
        int bays=int(ceilf(length/6.f))+5;
        arcade(P(0,0,4),bays,.19f,light==1?.0f:.74f,1.12f+.31f*quick);
        float wave=5-z+5*amount;
        floorway(P(0,0,6),6*bays+4,wave,rise);
        apse(P(0,6,4.f-6*bays),.89f*t,1.53f+accent,true);
        for(int j=0;j<bays;j++){
            float intensity=expf(-sq((6*j+z-7)/4.1f));
            for(float sign:{-1.f,1.f}){
                T rail=P(sign*4.06f,.13,1-6*j);
                cast.show(spark,rail*S(.024,.028,5.92),light==1?ice:sun,.37f+intensity*2.3f);
                cast.show(spark,rail*P(0,6.6f,0)*S(.017,.03,5.92),light==1?sun:ice,.38f+intensity*1.53f);
            }
        }
        auto run=[&](float f){
            float h=f-b;
            return V{.98f*sinf(f*.76f),2.8f+.53f*sinf(f*.58f),z-speed*h-6.11f-.6f*sinf(f*.27f)};
        };
        V target=run(b);
        if(carry){
            cube(P(target)*rot(.53f,b*.36f,-.28f+.13f*sinf(.44f*b))*S(.78f),1.37f+.76f*heat,.0f,accent*.061f);
            for(int j=0;j<2;j++)trail([&,j](float f){return run(f)+polar(f*.65f+j*piF)*.53f;},b,.92f,.021f,j?sun:ice,1.3f,27);
            beamLight(target,1.7f);
        }
        s.point(2,V{0,1.83f,z-2.9f},(light==1?sun:ice)*(1.45f+2.f*heat),2.34f);
        shower(P(0,3,z+1),217,5.82f,25,6.f-z,.61f,1.43f,light==1?sun:ice);
        mote(V{0,4,z-9},V{5,4,14},768,.012,1.34);
        punct(1.08f,1.23f);
    }
    void runWell(float step,int light,bool jewel=true,int ringCount=9,float aperture=.43f){
        palette(light);
        float z=4.3f-step;
        s.aimShadow=V{0,0,z-9};s.span=25;s.depth=.049f;
        s.sun=unit(V{-.21f,-.063f,-.97f});s.halo=light==4?.57f:.36f;
        for(int j=0;j<ringCount;j++){
            float angle=(j%2?1:-1)*(.132f*move+.16f*j);
            float r=4.17f+aperture*sinf(.78f*j+t*1.32f);
            T q=P(0,0,4.f-j*5.3f)*RZ(angle*.316f)*RX(.16f*sinf(.94f*j+.64f*b));
            float flare=expf(-sq((step-5.3f*j+4.12f)/3.61f));
            if(j%3==1){
                cast.show(hollow,q*P(0,0,-.3f)*RZ(angle)*S(1.25f*r),W,.9f+accent);
            }else {
                cast.show(bezel,q*RZ(angle)*S(r),W,.6f+3.4f*flare);
                cast.show(halo,q*P(0,0,.13)*S(.827f*r),j%2?ice:sun,.53f+1.72f*flare);
            }
            for(int i=0;i<16;i++){
                T p=q*RZ(tau*i/16)*P(r+.37f,0,-1.32f);
                cast.show(bar,p*S(.124,.135,3.26));
                if(!(i%2))cast.show(spark,p*P(-.11,0,.07)*S(.026,.036,2.87),i%4?ice:sun,.26f+1.42f*flare);
            }
        }
        if(at<300)spiralStair(P(0,0,z-14),step*.041f,.71,62,3);
        else {
            for(int j=0;j<10;j++)for(int d:{-1,1}){
                T q=P(0,0,3.0f-5.4f*j)*RZ(.48f*j+.072f*move)*P(d*5.21f,0,0)*RY(piF/2);
                cast.show(rose,q*S(2.53f),W,.71f);
                if(light==2)cast.show(gear[0],q*P(0,0,.417f)*RZ(.073f*move)*S(2.18f),W,.96f);
            }
        }
        T source=P(0,0,3.f-5.3f*ringCount);
        clock(source*S(4.36f),move*.48f,1.32,move*1.7f);
        if(jewel){
            V core={.56f*sinf(b*.55f),.56f*cosf(b*.55f),z-4.6f};
            cast.show(heart,P(core)*rot(b*.58f,t,.7f+b*.49f)*S(.81f),W,.93f+quick*.43f);
            beamLight(core,1.43f);
        }
        shower(P(0,0,z+.3f),278,5.72f,22,step,.67f,1.01f,light==4?red:ice);
        debris(P(0,0,z-6),171,3.71f,8.49f,t*1.3f,.23f,1.08f);
    }
    void pursuit(){
        if(shot==k_launch){
            float z=4.16f-44.f*twist;
            cathedralRun(z,46,1.46f,0,5.5f,1);
            V eye={.671f*sinf(.81f*b-.83f),1.08f+.44f*e+.13f*sinf(1.43f*b),z};
            s.cam(eye,V{.54f*sinf(.72f*b),3.16f+.19f*sinf(b),z-11.1f},63.6f-6*p,-10+17*p+3.8f*sinf(.81f*b),.003f,6.9f);
            s.echo+=.063f+.13f*kick;
            return;
        }
        if(shot==k_tracking){
            palette(1);float z=-17.6f*twist;
            arcade(P(0,0,6),7,.41f,0,.91f);floorway(P(0,0,6),45,6-z,.97f);
            s.cam(V{3.81f-.48f*p,2.83f+1.27f*p,z+1.41f},V{-.41,2.87f,z-1.86f},52,-11.f+9.f*u,.009f);
            s.sun=unit(V{-.84f,.47f,-.412f});s.span=24;s.aimShadow=V{0,3,z-3};
            V box={-.63f,2.71f+.39f*sinf(1.2f*b),z-1.83f};
            cube(P(box)*rot(.36f,.746f*t,.09f*b)*S(.89f),1.16f+.71f*accent);
            trail([&](float f){return V{-.71f,2.72f+.39f*sinf(f*1.2f),z-1.83f+(b-f)*4.66f};},b,1.45f,.021f,ice,2.02f,34,3);
            debris(P(box),111,1.47f,4.83f,t*1.44f,.23f,1.26f);beamLight(box);vapor(box,12);punct(.72f);return;
        }
        if(shot==k_aerial){
            palette(3);float z=1.16f-22.8f*u;
            s.cam(V{-.91f+1.93f*p,9.83f-3.54f*p,z+2.73f},V{0,.61f,z-.94f},52,27-61*p,.0064f);
            s.aimShadow=V{0,1,z-4};s.span=18;
            floorway(P(0,.12,12),51,12-z,1.87f,.53f*glide);
            for(float x:{-1.f,1.f})for(int j=0;j<8;j++){
                cast.show(gear[j%3],P(x*6.37f,-.8f,8-5.45f*j)*RX(piF/2)*RZ((j%2?1:-1)*t)*S(2.53f));
            }
            V pos={.73f*cosf(.83f*b),2.31f,z+.41f};
            cube(P(pos)*rot(.39f*b,.43f,.16f*b)*S(.79f),1.63f);beamLight(pos);
            debris(P(pos),211,1.9f,5.4f,b*.57f,.37f,1.17f);punct(.91f);return;
        }
        if(shot==k_run||shot==k_bend){
            bool rotate=shot==k_bend;
            float z=3.82f-4.93f*(move-64);
            cathedralRun(z,49,1.12f,rotate?8:1,4.93f,1);
            V eye={.61f*cosf(b*.8f),1.71f+(rotate?2.83f*p:.43f*u),z};
            s.cam(eye,V{0,2.96f,z-7.41f},57.6f+5*glide,rotate?12.f+154.f*p:-11.f+23.f*e,.0036f,6.61);
            s.echo+=.11f*quick;return;
        }
        if(shot==k_ringing){
            palette(4);s.cam(V{-.9f+1.47f*u,-.17f,3.11f-.72f*glide},V{0,.15f,.06f},43,163+42*p,.011);
            cast.show(gear[0],P(-1.16f,.41f,0)*RZ(-.78f*move)*S(1.47f));
            cast.show(gear[1],P(1.18f,-.49f,.013f)*RZ(1.17f*move)*S(.92f));
            cast.show(gear[2],P(.87f,1.24f,-.13f)*RZ(-.87f*move)*S(.732f));
            wheels(P(0,0,-1.16f),11,.83f*move);
            for(int i=0;i<173;i++){
                float a=rnd(i+68)*tau;
                float q=frac(rnd(i+136)+t*1.08f);
                V k=polar(a)*(q*1.7f)+Z*(q*.91f);
                cast.show(beam,P(k)*RZ(a-piF*.5f)*S(.164f,.074f+.27f*q,.1f),i%3?sun:pearl,(1-q)*1.24f);
            }
            s.point(0,V{.1,.1,.68},sun*(3.87f+3.f*heat),1.09);s.glitch=.12f*quick;punct(.72f);return;
        }
        if(shot==k_fall){
            float d=19*glide;runWell(d,4,false,8);
            s.cam(V{.27f*sinf(t),.47f,4.3f-d},V{0,0,-10-d},62,205.f+146.f*e,.005f,8.3);
            s.echo=.31f*glide;punct(.9f);return;
        }
        if(shot==k_glider||shot==k_high){
            float d=(move-80)*4.141f;
            runWell(d,shot==k_high?3:7,true,11,1.13f);
            float r=shot==k_high?.31f+1.11f*e:.36f;
            s.cam(V{r*sinf(.83f*b),r*cosf(.83f*b),4.3f-d},V{0,0,-1-d},63.4f,-9+(.28f*b-22.4f)*21+7.14f*sinf(b*.71f),.0031f,5.71f);
            punct(1.18f,.8f);return;
        }
        if(shot==k_tick){
            palette(0);s.cam(V{.632f-.46f*u,.61f-.21f*p,4.4f-2.47f*glide},V{0,.3,0},37,42-51*u,.0091f);
            clock(RY(-.35f)*S(1.678f),.74f-.054f*move,1.33f,2.12f*twist);
            seconds(Z*.11f,1.683f,-move*3.76f,1);
            wheels(P(0,0,-1),11,move*.43f);
            beamLight(O);vapor(O,6);punct(.66f);return;
        }
        if(shot==k_recoil){
            palette(7);
            pivot(O,4.52f+4.39f*e,.78f-1.11f*p,.18f-.49f*e,46,-8-53*p,.0066f);
            cube(rot(.42f,.32f*move,.16f*(b-92)),1.43f,.04f+.11f*heat);
            cageRings({},t*.58f,2.34f,1.21f);
            debris({},271,2.61f,7.93f,t*1.81f,.31f,1.47f);
            beamLight(O);s.glitch=.16f*quick;s.echo=.12f*(1-p);punct(.74f);return;
        }
        if(shot==k_gate||shot==k_cannon){
            float d=3.41f*(move-96);
            palette(shot==k_gate?0:8);
            V eye={1.19f*sinf(.72f*b),.61f*cosf(.61f*b),4.16f-d};
            s.cam(eye,V{0,0,-7.35f-d},65.19f,-62+7.72f*(b-96)+8.21f*cosf(.79f*b),.0027f,8.18f);
            s.span=27;s.aimShadow=V{0,0,-6-d};
            machine({},7,d+4.6f,1.1f,0);
            for(int i=0;i<8;i++){
                T a=P(0,0,-6.42f*i)*RZ(.13f*i-.039f*move);
                cast.show(bezel,a*S(4.61f),W,1+heat*1.31f);
                cast.show(halo,a*S(3.74f),ice,.59f+accent);
            }
            shower(P(0,0,eye.z),402,6.5f,27,d,.72f+heat*.81f,1.29f);
            V q={-.451f*sinf(b),.622f*cosf(.61f*b),eye.z-6.14f};
            cube(P(q)*rot(.29f*b,.247f*b,.11f*b)*S(.893f),1.28f+.54f*quick,.13f+.18f*sm(97,104,b));
            beamLight(q,1.65f);punct(1.04f,1.24f);s.echo+=.11f;return;
        }
        if(shot==k_steel||shot==k_spoke){
            palette(shot==k_spoke?4:8);
            float a=sm(104,108,b);
            pivot(O,6.6f-3.27f*a,.48f+.62f*a,.15f-.42f*a,47,-13.f+82.f*a,.0077f);
            cube(rot(.38f,-.24f*move,-.27f),1.72f,.247f+.13f*a,.089f*attack);
            timeField(t,1.01f,7);debris({},249,2.33f,6.62f,t*1.51f,.284f,1.31f);
            beamLight(O);s.glitch=.24f*quick;punct(.62f);return;
        }
        if(shot<=k_syncF){
            int j=int(shot)-k_syncA;
            palette(j%2?8:0);float k=j*.161f+.092f*u;
            pivot(O,4.86f-.43f*k,-.493f+1.87f*k,.14f-.29f*k,38,7+9*j,.0061f);
            T q=rot(.32f+.36f*k,.184f,.06f*j);
            cube(q,1.29f,.28f+.39f*k,.056f*heat);
            cast.show(iris,P(0,0,-3)*RZ(k)*S(5.23f));
            reveal(O,.49f);beamLight(O);punct(.34f,.31f);s.glitch=.41f*(1-p);s.mono=j==4?.61f:.07f;return;
        }
        palette(shot==k_break1?2:7);
        pivot(O,shot==k_break1?4.31f+3.41f*e:7.81f-.81f*u,1.53f+.17f*u,.11f,44,51+14*u,.006f);
        cube(rot(.49f,.17f,.49f),.93f+attack,.67f-.27f*sm(111,113,b));
        debris({},237,1.94f,5.54f,move*.26f,.366f,.77f);
        reveal(O,.48f);beamLight(O);s.exposed=shot==k_exhale?.44f:.71f;s.glitch=.41f*(1-p);s.echo=.43f*(1-e);
    }
};
