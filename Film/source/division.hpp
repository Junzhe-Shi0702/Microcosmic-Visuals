#pragma once
#include "pursuit.hpp"

struct Division:Pursuit{
    void shardField(T basis,float age,float spinRate,float radius,int count,int style,int seed=194){
        Random gen{unsigned(seed)};
        for(int j=0;j<count;j++){
            V dir=gen.dir();
            float x=gen.f(),y=gen.f(),v=gen.f(),z=gen.f();
            float travel=sm(.0f,.98f,age*.82f+.13f*x);
            float d=.72f+radius*(.62f+.58f*y)*(.13f+travel*1.21f);
            V pos=RY(spinRate*(.41f+.65f*y)).v(dir*d);
            float scale=(.041f+.47f*sq(x))*(1-.41f*age);
            T tr=basis*P(pos)*rot(z*tau+age*4.f,y*tau+spinRate,age*7.81f+x)*S(scale);
            if(j%9==1)cast.show(coreBox,tr,style==0?ice:sun,.67f+quick);
            else if(j%4==0)cast.show(tile,tr*S(.58f,1.1f,1.41f),W);
            else cast.show(shard[(j%10<=4)?j%5:0],tr*S(.7f,1.86f,1.14f),W,.67f+heat*.6f);
        }
    }
    void forging(T tr,float amp,int theme,float angle){
        V a=theme?sun:ice;
        for(int j=0;j<6;j++){
            float theta=j*tau/6+.14f*angle;
            T p=tr*RZ(theta)*P(0,3.33f+.131f*sinf(.5f*b+j),0)*RY(.63f)*RZ(theta);
            cast.show(seal,p*S(1.67f),W,.88f+amp);
            cast.show(gear[2],p*P(0,0,-.21f)*RZ(angle*(j%2?-1:1))*S(.999f),W,.79f+amp);
            cast.show(halo,p*S(1.24f),a,.67f+amp);
            cast.show(rod,tr*RZ(theta)*P(0,2.14f,0)*RX(piF*.5f)*S(.009f,.009f,1.61f),a,amp);
        }
    }
    void fission(){
        if(shot==k_fracture){
            palette(7);s.sun=unit(V{-.29f,.21f,-1});s.halo=.48;
            pivot(O,5.33f+5.44f*e,.87f-.93f*e,-.17f+.37f*p,48,57-71*p,.008f);
            T q=rot(.41f-.29f*u,.29f+1.4f*twist,.47f-.94f*twist);
            cube(q,1.26f+.61f*heat,.34f+.66f*e,0,1+.83f*e);
            shardField({},e,t*.73f,6.24f,493,0);
            reveal(O,.49f+.57f*sm(.0f,.22f,u));
            s.point(0,V{0,1,1},ice*(3.61f+3*heat),2.21f);
            s.point(1,V{-3,0,1},violet*5.81f,2.36f);
            cast.show(halo,RY(.43f)*S(1.11f+9.17f*e),ice,2.83f*(1-e));
            corona(RZ(-t),188,1.56f+4.14f*e,.26f,.74f+accent,ice);
            s.echo=.46f*(1-p);s.glitch=.287f*hit+.14f*sub;punct(1.44f,1.43f);return;
        }
        if(shot==k_rotor){
            palette(8);pivot(O,9.91f-3.27f*glide,-.19f-.69f*p,.33f+.34f*p,52,-16-47*p,.004f);
            T q=RX(-.24f)*RZ(-.32f*t);
            forging(q,accent,0,move*.43f);cast.show(heart,q*RY(1.1f*t)*S(1.21f),W,.86f+quick*.64f);
            cast.show(hollow,q*P(0,0,-.46f)*S(4.13f)*RZ(.184f*move),W,1.13f);
            cast.show(bezel,q*P(0,0,-.8f)*S(5.36f)*RZ(-.086f*move),W,1.26f);
            debris(q,330,1.8f,8.11f,t*.88f,.233f,1.16f,2);beamLight(O,1.73f);punct(.72f);return;
        }
        if(shot==k_emerald){
            palette(0);s.key=rgb(0xbaffef);s.sun=unit(V{-.6f,.37f,-.832f});
            s.cam(V{-.69f+1.47f*u,.33f,2.87f-1.3f*glide},V{.18f-.27f*u,.18f-.31f*u,0},34,21+37*u,.013f);
            cast.show(heart,rot(.34f,.21f*move,-.47f)*S(1.21f),V{.33,.91,.73},.58f+.24f*quick);
            cast.show(bezel,RX(.41f)*RZ(t)*S(1.3f),W,.61f);
            vapor(O,3,.84f,mint,709);beamLight(O,.71f,.67f);s.fringe=.00213f;s.echo=.14f*glide;return;
        }
        if(shot==k_helix){
            palette(7);
            float y=-4.81f+8.38f*twist;
            V target={.43f*sinf(.74f*b),y,.0};
            pivot(target,7.346f-1.17f*e,.84f+1.34f*u,-.29f+.47f*p,48,-17+37*p,.0074f);
            helix({},.44f*move,.451f+.56f*e,1.071f+.44f*attack,.18f,88);
            for(int i=0;i<8;i++)cast.show(halo,P(0,-8+2.18f*i,0)*RX(piF*.5f)*S(3.49f),i%2?ice:violet,.37f+.61f*beat);
            shardField(P(0,y,0),.71f,t*.37f,7.47f,384,0,102);
            s.point(0,target+Z*1.4f,ice*6.31f,1.91f);s.point(1,target-Z*2,violet*5.16f,2.17f);
            vapor(target,10,1.22f);punct(.68f,.79f);return;
        }
        if(shot==k_thread){
            palette(8);float z=9.46f-12.28f*e;
            s.cam(V{.38f*sinf(move*.36f),.39f*cosf(move*.36f),z},V{.24f,.18f,z-8.1f},66,36+91*p,.0036f,5.11f);
            helix(RX(-piF/2)*S(1.16f),.21f*move,1,1.17f,.65f,145,.203f,true);
            cast.show(rose,P(0,0,-20)*RZ(-t*.66f)*S(6.84f),W,1.37f);
            shower(P(0,0,z),201,5.61f,23,13*u,.621f,1.03f,ice);
            s.point(0,V{0,0,z-3.1f},violet*3.41f,1.78f);
            s.echo=.11f+.17f*heat;punct(.71f);return;
        }
        if(shot==k_sidewire){
            palette(0);float px=-4.21f+8.57f*twist;
            s.cam(V{px-1.93f,1.41f,5.79f},V{px,0,0},46,13-21*u,.0091f);
            T h=RZ(-piF/2)*RY(.39f);
            helix(h,b*.37f,1.f,1.23f,.04f,79);
            cast.show(ribbon,P(0,-.87,-4)*RZ(-.083f)*RX(t*.4f),V{.27,.51,1},.61);
            for(int i=0;i<6;i++)cast.show(facade[i%2],P((i-2.5)*3.7,-4.81f,-5.1f)*S(3.57,4.28,4));
            debris(P(0,0,-3),263,3,12,t*.95f,.22f,1.21f,2);beamLight(X*px,1.26f);vapor(O,11);punct(.72f);return;
        }
        if(shot==k_unzip){
            palette(8);s.cam(V{-.78f+.82f*u,-1.28f+3.12f*glide,6.38f-2.8f*glide},V{0,-.14f+1.82f*u,0},51,36-54*p,.006);
            helix(RZ(.37f),-.73f*move,1,1.31f,e*1.98f,82,.218f,false,true);
            cast.show(heart,P(0,.28f+1.27f*p,.37f)*rot(.31f,-.64f*move,.42f)*S(.84f*e+.11f),W,1.23f);
            shardField({},p,.57f*move,5.41f,267,0);reveal(V{0,.28f+1.27f*p,.37f},.53f*e);
            s.glitch=.143f*quick;beamLight(Y,1.27f);punct(.67f);return;
        }
        if(shot==k_molten){
            palette(4);float z=4.46f-27.4f*twist;
            s.cam(V{-.82f+.38f*cosf(b),.39f*sinf(t),z},V{.43f,.39f,z-9.61f},59,31-52*p,.004f,6.41);
            s.span=27;s.aimShadow=Z*(z-9);s.skyMode=1;
            machine({},8,7-z,1.11f,1,573);
            V target={.42f*cosf(b),.47f*sinf(.7f*b),z-6.13f};
            cast.show(heart,P(target)*rot(.71f,-.6f*move,.81f)*S(1.14f),V{1,.86,.54},.93f);
            for(int j=0;j<7;j++){
                T k=P(0,0,-5.82f*j)*RZ(j+move*.08f);
                cast.show(halo,k*S(3.2f),sun,1.23f);
                feathers(k,21,.27f*move,1,3.67f,.54f,.413f);
            }
            shower(P(0,0,z),370,5.6f,28,5-z,.94f,.97f,sun);
            s.point(0,target,red*8.63f,3.87);punct(.93f,.91f);return;
        }
        if(shot==k_core){
            palette(4);s.skyMode=2;s.env=.46;s.sun=unit(V{.27,.16,-.98});
            pivot(O,6.1f-1.23f*e,.68f+.86f*p,.19f-.39f*p,46,-21-41*u,.0074f);
            cast.show(star,RY(.49f*t)*S(1.53f),red,.88f+.37f*accent);
            cast.show(gear[2],rot(.61f,1.23f,-.13f*move)*S(2.72f),W,.67f);
            cast.show(hollow,rot(-.37f,.73f,.29f*move)*S(2.47f),W,.71);
            corona(RY(.81f)*RZ(t),184,1.49f,.26f,1.72f,red);
            debris({},327,1.82f,6.42f,t*1.6f,.17f,1.04f,1);
            s.point(0,O,red*8,2.6);s.point(1,X*3,ice*3,1.16);punct(.79f);return;
        }
        if(shot==k_skeleton){
            palette(4);s.cam(V{-1.24f+2.78f*u,.32,5.31f-1.26f*u},O,44,17-26*p,.0081f);
            cast.show(heart,rot(.38f,u*2.71f,.48f+u)*S(1.12f),V{.79,.84,1},1.24f);
            for(int j=0;j<6;j++){
                T q=RZ(j*tau/6+t*.27f)*P(0,7.89f+1.87f*glide,0);
                cables(q,29,6.91f,.47f*(1-p),1);
                cast.show(seal,q*P(0,-6.84f,.03f)*S(.97f),W,.78f);
            }
            cast.show(rose,P(0,0,-4)*RZ(-t*.271f)*S(6.22f),V{1,.21,.18},.54);
            debris({},230,1.84f,6.22f,move*.43f,.31f,1.12f,1);
            beamLight(O);s.glitch=.091f*quick;punct(.78f);return;
        }
        if(shot==k_spiral||shot==k_collapse){
            // 贯穿十拍的同一座星井。第七拍接通侧灯，阶梯、焦点和旋转的轴心都不换。
            float phase=(t*60.f-3319.f)/200.f;
            float step=31.26f*phase*(1.24f-.24f*phase);
            float z=4.3f-step;
            palette(2);
            s.aimShadow=V{0,0,z-8.8f};s.span=27;s.depth=.044f;
            s.sun=unit(V{-.21f,-.063f,-.97f});s.halo=.34f;
            float roll=18.f-158.f*phase+11.f*sinf(tau*phase);
            s.cam(V{.47f*sinf(t),.31f*cosf(t),z},V{0,0,z-13.3f},62,roll,.0037f,8.3f);
            float swell=sm(.492f,.852f,phase);
            float ignite=sm(.58f,.625f,phase)*(1-sm(.635f,.773f,phase));
            for(int j=0;j<8;j++){
                float angle=(j%2?1:-1)*(.116f*move+.153f*j);
                float rad=4.42f+.46f*sinf(.78f*j+1.12f*t);
                T q=P(0,0,4-j*5.29f)*RZ(.316f*angle)*RX(.097f*sinf(.94f*j+.38f*b));
                float crest=expf(-sq((step-5.29f*j+4.12f)/4.61f));
                float fired=sm(.314f+.043f*j,.46f+.043f*j,phase);
                float rail=expf(-sq((phase-.349f-.043f*j)*19.f));
                if(j%3==1)cast.show(hollow,q*P(0,0,-.3f)*RZ(angle)*S(1.22f*rad),W,.83f+.81f*crest);
                else{
                    cast.show(bezel,q*RZ(angle)*S(rad),W,.63f+2.83f*crest);
                    cast.show(halo,q*P(0,0,.13)*S(.827f*rad),j%2?ice:sun,.51f+1.03f*crest);
                }
                for(int i=0;i<16;i++){
                    T p=q*RZ(tau*i/16)*P(rad+.37f,0,-1.32f);
                    cast.show(bar,p*S(.124,.135,3.26));
                    if(!(i%2))cast.show(spark,p*P(-.11,0,.07)*S(.026,.036,2.87),i%4?ice:sun,.26f+1.42f*crest);
                    cast.show(spark,p*P(0,.074f,.091f)*S(.083f,.031f,2.91f),red,.024f+1.78f*fired+2.12f*rail);
                }
                cast.show(meridian,q*P(0,0,-1.91f)*RZ(-.26f*angle)*S(rad*.91f),sun,.42f+.57f*fired+2.31f*rail);
            }
            spiralStair(P(0,0,-14.61f),.31f+.29f*phase,.61f,57,3);
            T starbase=P(0,0,-39);
            cast.show(star,starbase*RY(.27f*(t-55.31f))*S(4.17f),sun,1.66f+.37f*ignite);
            cast.show(hollow,starbase*P(0,0,-1.13f)*RZ(.18f*move)*S(6.72f),W,.87f+.62f*swell);
            s.point(0,V{-.41f,.11f,z-6.87f},red*(1.31f+23.71f*swell+8.41f*ignite),4.2f);
            s.point(1,V{2.6f,-1.37f,z-2.86f},sun*(.56f+8.81f*ignite),2.13f);
            s.point(2,V{.29f,1.84f,z-10.3f},ice*(3.83f-3.31f*swell),3.27f);
            s.echo=.039f*accent;s.impact=.024f*quick;return;
        }
        if(shot==k_exhaust||shot==k_spin){
            palette(shot==k_exhaust?4:7);
            float q=(b-168)/5.f;
            pivot(O,8.78f-5.37f*q,.69f-1.13f*q,.18f+.09f*q,45,94-127*q,.005f);
            T tr=rot(.31f,.45f*move,-.54f*move);
            shardField({},q,t*1.78f,7.12f,478,1);
            cast.show(heart,tr*S(1.08f),W,.91f+quick*.52f);
            cast.show(halo,tr*S(1.43f+q*.78f),ice,1.64f);
            cast.show(halo,tr*RY(piF*.5f)*S(1.48f+q*.62f),sun,1.3f);
            beamLight(O);vapor(O,7,1.3f);s.echo=.25f*glide;punct(.61f);return;
        }
        if(shot<=k_strikeC){
            int j=shot-k_strikeA;palette(j==0?4:j==1?7:0);s.skyMode=1;s.exposed=.71f;
            s.cam(V{.29f-.13f*j,0,3.37f-.32f*j-.18f*u},O,36,-31+26*j,.018);
            cast.show(heart,rot(.48f*j+.03f,.7f*j+.37f*u,.58f*j)*S(.89f),W,.91f);
            corona(RZ(j+u),91,1.13f,.19f,.69f,j?ice:red);
            s.glitch=.36f*hit+.13f*quick;punct(.39f);return;
        }
        palette(7);s.skyMode=1;s.halo=.081f;s.env=.36f;
        s.cam(V{.26f,1.61f-1.18f*e,2.71f+.46f*p},V{0,.12,0},35,14-12*u,.007);
        cast.show(heart,P(0,1.43f-4.2f*glide,0)*rot(2*e,t,1.17f)*S(.54f-.29f*p),W,.97f);
        for(int j=0;j<133;j++){
            V v=V{rnd(9+j)*3-1.5f,frac(rnd(j+311)+u*1.13f)*4-2,rnd(j+63)*3-2};
            cast.show(spark,P(v)*S(.0026f,.16f+.34f*rnd(j),.0026f),ice,.21f*(1-u));
        }
        s.fade=1-.71f*glide;s.fringe=.0021;s.glitch=.24f*(1-p);
    }
};
