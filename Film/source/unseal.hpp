#pragma once
#include "metamorphosis.hpp"
struct Unseal:Metamorphosis{
    void wheelGlass(float age,V tint,int count=352){
        Random r{308};
        for(int j=0;j<count;j++){
            float theta=tau*j/count;float d=r.f(.44f,3.47f),v=r.f(.53f,1.52f);
            float k=sm(0,.86f,age*(1.23f-.53f*d/3.47f));
            float speed=(.23f+.52f*v);
            V offset=polar(theta+age*.47f*speed)*(d+age*5.87f*v)+Z*(.06f+6.83f*k*v*v);
            T p=P(offset)*rot(k*theta,v*8.91f*k,theta-piF/2+k*3.15f);
            float scale=(.061f+.31f*r.f())*(1-.44f*age);
            cast.show(shard[j%5],p*S(scale,scale*2.13f,scale),tint,.89f+heat*.52f);
        }
    }
    void cocoon(T pos,float spread,float amp,float angle,bool chain=true){
        T q=pos*RZ(angle*.32f);
        cast.show(iris,q*P(0,0,-1.81f)*RZ(-.091f*move)*S(3.22f),W,.71f*amp);
        cast.show(bezel,q*P(0,0,-1.13f)*RZ(.16f*move)*S(2.84f),W,.62f*amp);
        cast.show(hollow,q*P(0,0,-.72f)*RZ(-.21f*move)*S(3.03f),W,amp);
        cast.show(blackPearl,pos*RY(-.21f*b)*S(.78f+spread),ice,amp);
        cast.show(meridian,pos*RZ(.71f*move)*S(1.33f+spread),W,1.22f*amp);
        for(int j=0;j<8;j++){
            T f=pos*RZ(j*piF/4+angle)*P(1.31f+spread,0,.93f)*RZ(piF)*RY(.71f-spread);
            cast.show(leaflet,f*S(.81f+spread),W,amp);
        }
        for(int i=0;i<6;i++){
            float a=tau*i/6+angle*.32f;
            T k=pos*RZ(a);
            if(chain)cables(k*P(0,5.62f,.51f),20,4.34f,.63f*sinf(.34f*b+i));
            cast.show(seal,k*P(0,1.41f,.29f)*S(.57f),W,amp*.94f);
        }
    }
    void preDrop(){
        if(shot==k_shear){
            palette(8);s.cam(V{-.63f+.83f*p,.21f-.41f*p,3.37f+5.1f*e},O,52,3+37*p,.0067f);
            T a=P(0,0,-.27f-.44f*e);
            cast.show(rose,a*RZ(-.49f*p)*S(3.46f),W,1.28f-1.13f*e);
            cast.show(bezel,a*P(0,0,.37)*RZ(.43f*p)*S(3.97f),W,.78f+attack);
            cast.show(heart,P(0,0,1.01f)*rot(.43f,.43f*move,.36f)*S(.68f+.34f*e),W,1.26f);
            wheelGlass(e,W,482);reveal(Z,.41f);beamLight(O,1.74f);punct(1.23f,1.71f);s.glitch=.29f*hit;return;
        }
        if(shot==k_shadow){
            palette(4);
            pivot(O,5.21f-1.22f*e,-.78f+1.31f*p,.17f-.29f*u,46,37-69*u,.008);
            feathers(P(0,0,-.32)*RZ(.31f*move),42,b*.8f,1,1.14f+.73f*(1-e),1.24);
            feathers(P(0,0,-.61)*RZ(-.3f*move),63,-b*.8f,1,1.94f+.71f*(1-e),.74);
            cast.show(heart,rot(.51f,2.41f*t,-.11f)*S(.84f),W,.84f);
            cast.show(rose,P(0,0,-3.76f)*RZ(.41f*t)*S(5.54f),V{1,.28,.24},.47f);
            beamLight(O,1.36f);s.glitch=.21f*quick;punct(.66f);return;
        }
        if(shot==k_blink||shot==k_wingbeat){
            bool isBlink=shot==k_blink;
            palette(isBlink?7:4);
            V focus=isBlink?V{-.22f+.31f*p,.15f,.03f}:V{.56f-.39f*u,.13f,.13f};
            s.cam(focus+V{isBlink?-1.57f+.61f*u:1.63f-.59f*u,.56f,2.43f-.42f*e},focus,39,isBlink?-18+22*u:17-37*u,.007);
            if(isBlink){
                cast.show(planet,RY(-.55f*b)*S(.732f),ice,1.17f);
                cast.show(rings,RZ(.27f+.53f*p)*RX(1.41f)*S(.78f),W,1.21f);
            }else{
                cast.show(heart,rot(-.24f,.71f*move,.24f)*S(.81f),W,1.21f);
                for(int i=0;i<5;i++)cast.show(meridian,RY(i*.62f+u)*RX(.23f+.19f*i)*S(.82f+.17f*i),W,.91f);
            }
            cast.show(hollow,P(0,0,-1.1)*RZ(-.38f*move)*S(1.94f),W,1.03f);
            wheelGlass(.31f+.38f*u,W,113);reveal(O,.71f);
            beamLight(O,1,.53f);s.glitch=.13f*(1-u);punct(.42f);return;
        }
        if(shot==k_inverted||shot==k_split){
            bool split=shot==k_split;
            palette(4);float d=(move-280)*4.13f;float z=4.6f-d;
            s.cam(V{.59f*cosf(b),3.51f+.44f*sinf(b),z},V{0,4.1f,z-8.76f},63,176.f+24.f*sm(280,284,b)+154.f*sm(284,287,b),.0052f,6.38f);
            s.span=25;s.aimShadow=V{0,4,z-8};
            float amount=sm(282,287,b);
            arcade(P(0,0,5),9,.0,.21f,.46f);
            floorway(P(0,0,6),55,12-z,1.37f,amount*.83f);
            apse(P(0,6,-44),t,1.2f,true);
            for(int i=0;i<9;i++)for(float d:{-1.f,1.f}){
                T k=P(d*(4.27f+2.37f*amount),3.21f,1.37f-i*5.61f)*RY(piF*.5f)*RZ(d*.37f*move);
                cast.show(gear[i%3],k*S(2.89f),W,.91f+quick);
            }
            V core={.49f*cosf(b*.73f),3.21f+.36f*sinf(.91f*b),z-5.82f};
            cast.show(heart,P(core)*rot(.68f*t,-t,.78f)*S(1.03f),W,1.07f);
            shower(P(0,3,z),319,6.51f,28,d,.671f+heat*.72f,1.23f,sun);
            s.point(0,core,ice*5.73f,2.43f);
            s.glitch=split?.17f*sub:.136f*quick;punct(.78f,1.21f);return;
        }
        if(shot==k_turbine){
            palette(4);pivot(O,9.74f-4.37f*glide,.31f-.68f*u,.07f,53,-18+52*p,.0061f);
            T a=RZ(.24f*move);
            feathers(a,54,b*.47f,1,2.39f,1.08f);
            cast.show(iris,P(0,0,-1)*RZ(-.36f*move)*S(2.8f));
            cast.show(gear[1],P(0,0,-1.43f)*RZ(.23f*move)*S(2.64f));
            cast.show(bezel,P(0,0,.16f)*RZ(.41f*move)*S(2.02f),W,1+accent);
            cube(rot(.23f,.29f*b,.51f)*S(.74f),1.36f,.073f+.167f*p);
            beamLight(O);shower(P(0,0,6),129,5,16,twist*8,.94f,.8f,sun);
            s.glitch=.19f*quick;punct(.78f);return;
        }
        if(shot==k_pry){
            palette(0);s.skyMode=2;s.halo=.29;
            pivot(O,4.53f+1.81f*e,-.24f-.81f*p,.21f,46,24-39*u,.0063f);
            cube(rot(.49f,-.34f-.31f*u,.14f),1.36f,.24f+.46f*e,.0f,.84f);
            debris({},173,2.5f,5.86f,t*.91f,.24,1.27f);
            reveal(O,.51f);beamLight(O);s.glitch=.27f*quick;punct(.87f);return;
        }
        if(shot==k_coil){
            palette(2);s.skyMode=1;s.halo=.171;
            s.cam(V{-1.63f+1.98f*u,-.07,3.61f-.97f*p},V{0,.21,.23},39,11-37*u,.011);
            clock(RY(.58f)*S(1.74f),.62f*move,1.23f,-.37f*move);
            cast.show(seal,P(0,0,.65f)*RY(.49f)*S(.74f),W,1.04f);
            for(int j=0;j<3;j++)cables(RZ(j*tau/3+u)*P(0,4,.61),21,3.91f-.77f*e,.21f*(1-e));
            beamLight(O,1.13f);s.glitch=.17f*quick;punct(.81f);return;
        }
        if(shot<=k_flickerC){
            int j=shot-k_flickerA;
            palette(j==0?4:j==1?7:8);
            s.cam(V{-.41f+.67f*u,1.11f,4.51f-1.24f*u},O,46,-36+j*29+11*u,.007f);
            cast.show(iris,P(0,0,-1)*RZ(.31f*move)*S(3.3f));
            if(j==0)clock(RZ(-1.18f*u)*S(1.53f),1.14f*u,1.16f,-2.6f*u);
            if(j==1)sleepingLily(P(0,-.29f,0)*RX(.61f)*RY(1.31f*u)*S(1.06f),1-.41f*p,false,1.12f);
            if(j==2){
                // 彩窗里一瞬的生物纹样，随后马上折回机芯。
                cast.show(rose,P(0,0,-.36f)*S(2.73f),W,.42f);
                moth(cast,RZ(-.13f+.19f*u)*S(.641f),-.42f,.994f,.13f,.51f,0,.12f);
            }
            beamLight(O,1,.71f);s.mono=.36f;s.glitch=.31f*(1-p);punct(.44f);return;
        }
        if(shot<=k_stutter3){
            int j=shot-k_stutter1;
            palette(7);s.env=.26;s.halo=.08;
            V aim={.68f-.35f*j-.28f*u,.31f-.16f*j,.71f};
            s.cam(aim+V{1.17f-.81f*j-.28f*u,.31f,2.61f+.29f*j+.34f*p},aim,41,-23.f+19.f*j,.0063f);
            cocoon({},.437f-.119f*j,.57f-.127f*j,1.08f+.09f*u,true);
            beamLight(O,.92f,.24f);
            s.mono=(j==1?.82f:.27f);s.glitch=.73f-.46f*p;s.echo=.16f;s.fringe=.0038f;return;
        }
        // “We / are / back”三次机械动作。表盘外的钟塔先合拢，最后由中心接管。
        float f=(b-302)*20.f,q=sat(f/40);
        float we=sm(-1,9,f),are=sm(6,17,f),back=sm(18.7f,28,f),exit=sm(29,41,f);
        float sparkTime=sm(18,21.2f,f)*(1-sm(21.3f,30,f));
        palette(7);s.skyMode=2;s.halo=.047f;s.env=.29f;s.depth=.011f;
        s.sun=unit(V{.68,.29,-1});s.key=rgb(0xffd591);s.keyPower=1.31f;
        s.exposed=.61f+.09f*we+.04f*back;s.bloom=.118f;s.streak=.027f;
        s.sky*=.31f;s.horizon*=.31f;s.vignette=.77f;
        s.cam(V{-.32f+.49f*q,.223f-.24f*q,4.86f+.73f*sm(0,17,f)-.98f*exit},O,43,7.2f-10.2f*sm(q),.0037f);
        T base=RY(.19f-.31f*sm(q))*RX(-.06f+.12f*q);
        float a=.17f*we+.19f*are+.32f*back+.25f*exit;
        T nest=base*P(0,0,-1.18f);
        cast.show(iris,nest*P(0,0,-1.16f)*RZ(-.32f-.67f*q)*S(5.71f),V{.81f,.79f,1.f},.34f);
        cast.show(hollow,nest*P(0,0,-.46f)*RZ(.19f+.37f*a)*S(2.97f),W,.58f);
        for(float side:{-1.f,1.f}){
            T b0=nest*P(side*(4.61f-1.17f*we),.23f*side,.07f);
            cast.show(gear[0],b0*RY(-.41f*side)*RZ(side*(.36f-.73f*a))*S(1.71f),W,.43f);
            cast.show(gear[1],b0*P(-.48f*side,-1.82f*side,.36f)*RZ(side*(.26f+1.24f*a))*S(.96f),W,.67f);
            T orbit=base*P(0,0,-.55)*RZ(side*(.84f+.29f*a))*RY(side*(.237f+.561f*are-.38f*back))*S(2.11f+.31f*exit);
            cast.show(meridian,orbit*RZ(.17f*side*q),W,.64f+.19f*back);
            cast.show(halo,orbit*S(1.032f),side>0?ice:sun,.29f+.61f*back);
        }
        cast.show(dial,base*P(0,0,-.33f)*RZ(.21f*(1-we))*S(1.76f),W,.48f+.49f*we);
        float r=1.091f-.177f*we-.106f*are+.17f*exit;
        cast.show(blackPearl,base*S(r),ice,.51f+.34f*back);
        cast.show(halo,base*S(r+.031f),ice,1.01f+.31f*are);
        cast.show(halo,base*S(r+.063f),sun,.74f+.79f*back);
        for(float side:{-1.f,1.f}){
            float half=.786f-.143f*we-.174f*are-.469f*back+.142f*exit;
            T arm=base*P(0,0,r+.071f+side*.027f)*RZ(side*piF*half);
            cast.show(hands[side<0?0:1],arm*S(1.63f),W,1.06f+.41f*back);
            cast.show(rod,between(arm.pt(Y*.07f),arm.pt(Y*(side<0?1.21f:.93f)),.007f),side<0?ice:sun,1.62f);
        }
        for(int i=0;i<60;++i){
            float phase=i/60.f;
            float dist=std::min(phase,1-phase);
            float glow=sm(0.f,.104f,.53f*sm(-1,23,f)-dist+.051f);
            float flash=expf(-sq((dist-.5f*sm(0,24,f))/.058f));
            T rim=base*RZ(phase*tau)*P(0,1.56f,-.107f);
            cast.show(spark,rim*S(.0081f,i%5?.051f:.122f,.011f),i%5?ice:sun,.19f+.67f*glow+1.47f*flash);
            if(i%5==0){
                T key=base*RZ(phase*tau)*P(0,1.78f+.61f*(1-are)+.79f*exit,.034f)*RZ(.5f*piF+.24f*(1-back));
                cast.show(leaflet,key*S(.57f),W,.48f+.77f*glow);
                cast.show(orb,key*S(.037f+.014f*flash),sun,.41f+glow);
            }
        }
        T center=base*P(0,0,r+.153f);
        cast.show(seal,center*S(.44f),W,.87f+.51f*back);
        float tip=.024f+.113f*sparkTime+.172f*exit;
        cast.show(vane,center*P(0,0,.104f)*RZ(-.71f*q)*S(2*tip),pearl,.83f+1.01f*exit);
        cast.show(quasar,center*P(0,0,.113f)*S(tip),ice,1.37f);
        if(f>=19)cast.show(halo,center*S(.104f+2.94f*sm(19,40,f)),pearl,2.97f*(1-sm(19,37,f)));
        s.point(0,V{-.87f,.76f,1.96f},ice*(1.37f+1.74f*are),.91f);
        s.point(1,V{.89f,.33f,-1.86f},sun*(1.21f+2.71f*we),1.53f);
        s.point(2,V{.83f,-.64f,1.79f},pearl*(1.23f+2.11f*sparkTime),1.04f);
        mote(O,V{4.13f,2.11f,1.71f},443,.0027f,.77f,pearl,.17f);
        s.fringe=.00031f;
    }
};
