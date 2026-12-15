#pragma once
#include "flight.hpp"
struct Harvest:Flight{
    void waterfall(T q,float height,float width,float glow){
        for(int j=0;j<42;j++){
            float phase=rnd(397+j),v=rnd(238+j),age=frac(t*(.24f+v*.27f)+phase);
            float x=width*(j/42.f-.5f);
            float d=height*(.11f+phase*.17f);
            V p={x,-height*age,.41f*sqrtf(age)+.097f*phase};
            float k=(1-age)*sm(0,.173f,age);
            cast.show(spark,q*P(p)*S(.027f+.03f*v,d,.017f),j%4?ice:pearl,k*glow*(.37f+.59f*phase));
            cast.show(dust,q*P(p+Z*.127f)*S(.026f+.044f*phase),ice,k*glow);
        }
        for(int j=0;j<7;j++)cast.show(bar,q*P(width*(j/7.f-.44f),-.0314f,.017f)*RX(-.27f)*S(width/6,.101f,.381f),ice,.31f);
    }
    void sanctuary(V pos,float r,int j,float age,int style){
        T q=P(pos)*RY(.39f*j);
        island(q,j,r,0,style);
        T k=q*P(0,.076f*r,0)*S(1,.55f+.45f*age,1);
        if(j%3==0)tree(k*S(.28f*r),age,style,1.13f,708+j);
        else {
            cast.show(tower[(j%2)?1:2],k*S(.21f*r),W,1.18f);
            for(int a=0;a<5;a++)cast.show(tower[3],k*RY(tau*a/5)*P(0,0,.47f*r)*S(.107f*r),W,1.13f);
        }
        cast.show(halo,q*P(0,-.19f*r,0)*RX(1.57f)*S(1.08f*r),style?sun:ice,.67f);
        if(j%2==1)waterfall(k*P(0,0,.89f*r),r*4.11f,.37f*r,1.04f);
    }
    void archipelago(float z,int count=13){
        Random r{772};for(int j=0;j<count;j++){
            float x=(j%2?-1.f:1.f)*r.f(7.32f,14.1f);
            float y=r.f(-6.5f,1.28f);
            float size=r.f(2.2f,4.87f);
            float progress=.38f*movement.ratio+.62f*sm(.102f*(j-3),.102f*(j-3)+.44f,movement.ratio);
            sanctuary(V{x,y,z-6.93f*j},size,j,.49f+.51f*progress,j%2);
        }
        for(int i=0;i<59;i++){
            V pos={r.s()*53.f,-12.1f+13.11f*r.s(),z-r.f(17.1,85)};
            float d=r.f(.39,3.81);
            cast.show(rock[i%3],P(pos)*S(d,d*1.73f,d));
            cast.show(tower[3],P(pos)*S(.21f*d),W,.71f);
        }
    }
    void sunrise(){
        palette(2);s.skyMode=3;
        s.sun=unit(V{-.14f,.17f,-1});s.halo=.44f;s.env=.87f;s.depth=.009f;
        float r=3.87f+14.1f*e;
        s.cam(V{-.31f+2.43f*p,-.56f+2.16f*p,r},V{-.34f*p,.72f*p,0},46+8*p,-16+39*p,.0046f,r);
        T tr=RZ(.087f*(b-368))*RY(-.14f+.35f*p);
        cast.show(star,tr*RY(.38f*t)*S(1.62f),sun,1.37f);
        cast.show(bezel,tr*RZ(.49f*p)*S(2.24f),W,1.31f+accent);
        cast.show(hollow,tr*RZ(-.31f*p)*S(2.77f),W,.9f);
        for(int j=0;j<36;j++){
            float a=tau*j/36,scale=.77f+.28f*float(j%3);
            T q=tr*RZ(a)*P(0,2.31f,-.56f);
            float note=keyOpen(a,0);
            float open=sm((j%3)*.073f,.57f+.11f*(j%3),u)+.237f*note;
            T flower=q*RX(1.314f-1.47f*open)*RZ(-.23f+open*.13f)*RX(-piF/2);
            cast.show(petal[j%3==1],flower*S(1.82f,1.64f,3.36f*scale),mix(V{.85f,.586f,.26f},W,.76f*note),.73f+1.58f*note,0,0,0,1);
            cast.show(wingShard,q*RX(-1.35f+1.2f*open)*RZ(piF/2)*S((4.46f+.79f*note)*scale),W,.486f+.58f*quick+.83f*note);
        }
        corona(tr*P(0,0,-.89f),531,3.1f+2.67f*e,.51f,1.11f,sun);
        belt(tr*RX(.29f),.17f*move,7.21f,816,.46f,W,178);
        T q=P(0,0,-5)*S(7.8f);
        cast.show(rose,q*RZ(-.11f*t),W,.67f);
        cast.show(halo,tr*S(2.31f+16.81f*e),pearl,2.13f*(1-e));
        for(int i=0;i<140;i++){
            float a=tau*i/140+.27f*p;
            float d=1.53f+e*(3.41f+8.73f*rnd(i+57));
            V v=polar(a)*d+Z*(.4f+6.37f*rnd(i+798)*e);
            T x=tr*P(v)*RZ(a-piF/2)*RX(.17f+i+twist*.61f);
            float g=.091f+.157f*rnd(i);
            if(i%5==0)cast.show(vane,x*S(g),i%2?ice:pearl,1.11f+boom);
            else if(i%3==0)cast.show(shard[i%5],x*S(g*.73f,g*1.77f,g*.43f),W,.86f);
            else cast.show(petal[i%2],x*S(g*1.73f),i%2?pearl:W,.66f);
            cast.show(spark,x*RX(piF*.5f)*S(.011f,.011f,g*5.3f),i%2?sun:pearl,1.1f);
        }
        s.point(2,O,sun*8.34f,3.81f);s.exposed=.79;punct(1.19f,2.11f);
    }
    void orchard(){
        if(shot==k_nova){sunrise();return;}
        if(shot==k_river){
            palette(2);s.skyMode=3;s.halo=.39;s.depth=.016f;
            s.cam(V{-5.34f+9.26f*p,5.16f-.91f*u,8.37f-1.71f*u},V{-2.66f+5.38f*u,4.28f,-1},48,14-29*p,.013,6.77);
            tree(P(0,0,-1.61f),.411f+.566f*movement.ratio,1,1.31f);
            auto path=[](float q){float v=q-374;return V{-4.22f+1.91f*v,4.16f+.48f*sinf(1.49f*v),3.21f-.39f*v};};
            inwardTrail(path,b,1.36f,2.68f,.17f,1.14f,4);
            auto echo=[&](float v){return path(v)+V{.43f,.61f-.21f*cosf(v),-.91f};};
            inwardTrail(echo,b-.21f,.54f,2.43f,.92f,.83f,2);
            cometField(P(0,4.1f,-.91f)*RY(1.29f),94,5.9f,13.37f,.57f*b,sun,.62f,.009f);
            skyline(P(0,-4,-6),42,17,36,1.71f,.93f,1);
            vapor(Y*4,11,1.32f,pearl,1865);punct(.67f);return;
        }
        if(shot==k_horizon||shot==k_gate2){
            bool gate=shot==k_gate2;
            palette(gate?2:6);s.depth=gate?.011f:.018f;s.span=36;
            s.skyMode=gate?3:0;s.halo=gate?.51f:.64f;
            s.sun=unit(V{gate?.43f:-.44f,.215f,-.92f});
            if(!gate){
                s.halo=.39f;s.env=.71f;s.depth=.013f;s.keyPower=4.2f;s.shafts=.24f;
                s.horizon=rgb(0xb497b7)*.68f;s.sky=rgb(0x223771);
                s.fog=rgb(0x695687)*.36f;s.key=rgb(0xffd5a1);s.exposed=.81f;
            }
            float length=gate?26.21f:31.38f;
            float z=6.11f-length*u;
            V eye={1.63f*sinf(4.63f*u),5.71f-3.61f*e,z};
            V aim={-1.2f*cosf(5.7f*u),1.41f+.87f*u,z-10.31f};
            s.cam(eye,aim,57,-17+29*u+6*glide,.0029f,8.62f);
            s.aimShadow=aim;
            archipelago(2.33f);
            planets(P(15.43f,14.17f,-87)*S(18.52f),.13f*t,gate?sun:V{.37,.48,.85},.66f,-.38f,false);
            if(gate){
                for(int j=0;j<4;j++){
                    T tr=P(0,2,-3.21f-8.71f*j)*RY((j%2?-.23f:.17f)*sinf(2.3f*u))*RZ((.19f*move+.167f*movement.turn)*(j%2?-1:1));
                    cast.show(bezel,tr*S(5.83f),W,1.31f);
                    cast.show(hollow,tr*P(0,0,-.93f)*RZ(-.37f*move)*S(6.34f),W,1.01f);
                    feathers(tr*P(0,0,-.47f),36,.46f*move,1,5.53f,.69f);
                }
            }
            auto path=[&](float x){
                float v=(x-slot)/(duration*3);
                return V{1.26f*sinf(v*6.2f),3.01f+.63f*cosf(5.87f*v)-.73f*v,6.11f-length*v-6.31f};
            };
            inwardTrail(path,b,1.06f,2.13f,gate?.81f:.13f,1.23f,3);
            if(!gate){
                T bridge=P(0,-3.84f,-27)*RX(-.063f)*RY(-.71f);
                cast.show(meridian,bridge*S(14.16f),W,1.19f);
                cast.show(halo,bridge*S(14.67f),sun,1.76f);
                for(int i=0;i<21;i++){
                    T u=bridge*RZ(i*piF/20)*P(14.07f,0,0)*RZ(-piF*.5f);
                    cast.show(tower[i%3],u*S(.23f+.13f*rnd(i+87)),W,.92f);
                }
            }else{
                auto echo=[&](float x){return path(x)+V{1.7f*sinf(x*1.29f),.49f+.71f*cosf(x*1.29f),-1.41f};};
                inwardTrail(echo,b,.57f,2.42f,.14f,1.03f,2);
            }
            shower(P(eye),181,8.41f,27,length*u,.42f,.64f,pearl);
            punct(.83f);return;
        }
        if(shot==k_canopy){
            palette(1);s.depth=.023;s.halo=.56f;
            pivot(Y*(1.61f+3.72f*e),7.6f+3.31f*p,-.93f+1.34f*u,.261f-.61f*e,56,8-19*p,.006);
            tree({},1,0,.8f);
            tree(P(0,1.17f,0)*RY(1.157f)*S(1.14f),.38f+.28f*e+.34f*movement.ratio,1,1.46f,747);
            cast.show(rock[2],P(0,-.69f,0)*S(5.3f,6.3f,5.3f));
            cast.show(bezel,P(0,3.87f,-4.1f)*S(5.52f)*RZ(t*.24f+.137f*movement.turn),W,1.47f);
            for(int j=0;j<11;j++){
                float a=j*.57f+t*.57f;
                auto path=[&](float x){return spin(a+(x-b)*.91f)*(3.53f+.78f*sinf(x*.72f+j))+Y*(1.54f+5.24f*p+.86f*sinf(j+.72f*x));};
                V pos=path(b);
                cast.show(comet,P(pos)*S(.06),j%2?sun:ice,1.67f);
                trail(path,b,2.71f,.014f,j%2?sun:ice,1.29f,62);
            }
            skyline(P(0,-5,0),51,17,33,1.71f,.63f,1);vapor(Y*4,10,1.51f);punct(.78f);return;
        }
        if(shot==k_ascension){
            palette(2);s.skyMode=2;s.depth=.012;
            float y=-3.61f+22.14f*u;
            s.cam(V{.74f*sinf(t),y,1.87f},V{0,y+11.91f,-3.24f},64,24+66*p,.0033f,8.11f);
            s.span=27;s.aimShadow=V{0,y+9,-3};
            for(int j=0;j<15;j++){
                T k=RY(tau*j/15)*P(0,-8+4.71f*rnd(j),-10.61f);
                cast.show(tower[j%3],k*S(1.7f+rnd(j+13)),W,1.14f);
            }
            for(int i=0;i<8;i++){
                T q=P(0,4.31f*i,0)*RX(piF/2)*RZ(i+.18f*move+(i%3==0?-.115f:.17f)*movement.turn);
                cast.show(halo,q*S(6.91f),i%2?sun:ice,.91f);
                if(i%2)cast.show(hollow,q*S(8.24f),W,.74f);
            }
            T v=P(0,43,-6)*RX(piF/2);
            cast.show(star,v*S(5.44f),sun,1.21f);corona(v,320,6.1f,.42f,1.01f,sun);
            for(int i=0;i<7;i++){
                auto path=[&](float x){
                    float a=i*tau/7+.77f*(x-slot);
                    float r=4.04f-2.96f*sm(393,397,x);
                    return V{r*sinf(a),y+7.34f+4.77f*(x-b),r*cosf(a)-2.1f};
                };
                inwardTrail(path,b,.38f+.17f*(i%2),2.73f,(i%2)?.97f:.21f,.96f,2,false);
            }
            centerHit(V{0,y+7.1f,-2.4f});
            shower(P(0,y,0)*RX(piF/2),283,7.21f,31,23*u,.79f,.84f,pearl);
            punct(.94f);return;
        }
        if(shot==k_arc){
            palette(2);s.skyMode=2;s.key=rgb(0xffc373);
            s.eclipse=.193f+.064f*e;s.halo=.97f;s.depth=.011f;
            s.cam(V{.41f-.81f*p,-1.21f-.21f*p,12.67f-3.84f*e},V{0,1.67f,0},51,21-24*p,.0026f);
            s.sun=unit(V{.0f,2.83f,0}-s.eye);
            T q=P(0,2.71f,0)*RZ(.18f*u+.038f*movement.turn);
            cast.show(meridian,q*S(2.34f),W,1.14f);
            cast.show(halo,q*S(2.53f),sun,1.83f);
            belt(q,.15f*move,3.69f,422,.19f,W,721);
            for(int k=0;k<69;k++){
                float phi=k*tau/69;
                T m=q*RZ(phi)*P(0,2.35f,0);
                float size=.039f+.089f*sq(rnd(k+427))+.093f*(k%8==0);
                float step=.24f*movement.ratio+.76f*sm(.01f*(k%35),.42f+.01f*(k%35),movement.ratio);
                cast.show(tower[k%3],m*S(size,size*(.437f+.61f*step),size),W,.76f+.77f*hats);
            }
            pool(-2.01f,3.17f*e,pearl,.33f);vapor(O,11);punct(.61f);return;
        }
        lastMelody();
    }
    void lastMelody(){
        if(shot==k_melody){
            palette(1);s.depth=.021;s.halo=.61f;
            s.cam(V{-.63f+3.31f*e,2.31f+2.94f*p,4.84f+6.84f*e},V{.41,1.94,-.41},53,14-27*p,.0069f);
            T basis=P(0,-.56f,-.73f)*RY(.06f*t);
            cast.show(tower[1],basis*S(.746f),W,.91f);
            playedClock(P(0,3.21f,.04f)*RY(.09f)*S(1.61f),.21f*move,1.21f,-.35f*move);
            playKeys(P(0,1.71f,-.73f)*RY(-.21f*p)*P(0,0,3.43f)*RX(.14f),17+47*twist+4.73f*phr.fast,.537f,1.91f+.77f*phr.pluck,88);
            cast.show(bezel,P(0,2.61,-2.6)*RZ(.081f*move)*S(4.51),W,.91);
            skyline(P(0,-5,0),83,13,32,1.57f,1,1);
            pool(-.31,2.21+3*e);
            for(int j=0;j<7;j++){
                auto p=[&](float x){float a=.76f*(x-slot)+j*tau/7;
                    return V{3.64f*sinf(a),2.61f+.861f*cosf(1.14f*a)+.78f*melody.beat(x).mid,3.64f*cosf(a)-.61f};};
                trail(p,b,.43f+.068f*j,.012f,j%2?sun:pearl,1.31f,37);
            }
            vapor(Y*3,12,1.41f);s.point(0,V{.31,3.81,2},sun*3.23f,2.14f);punct(1.11f);return;
        }
        if(shot==k_arabesque){
            palette(3);s.halo=.42;s.depth=.018;
            s.sky=rgb(0x102c57);s.horizon=rgb(0x997250);
            s.fog=rgb(0x473b57)*.63f;s.key=rgb(0xffcd8c);s.sun=unit(V{.461f,.19f,-1});
            float x=-3.77f+7.71f*u;
            s.cam(V{x-.87f,1.09f+.43f*e,3.73f-.47f*u},V{x+.71f,.43f,0},43,-14+24*p,.0074f);
            playKeys(P(0,-.16f,0)*RX(.41f),20+40*u+3.31f*phr.fast,.086,2.31f+1.8f*phr.pluck,78);
            auto path=[](float v){float h=(v-406)/5;return V{-3.41f+7.63f*h,.76f+.23f*sinf(h*6.6f),.46f-.27f*h};};
            inwardTrail(path,b,.547f,2.9f,.82f,1.27f,3);
            T stage=P(0,-.16f,0)*RX(.41f);
            float scroll=20+40*u;
            for(int i=0;i<30;i++){
                Phrase note=melody.beat(b-.25f*i);
                if(note.pluck<.29f)continue;
                float a=b-.25f*i;
                float x0=(scroll-39-i*2+3.31f*note.fast)*.189f;
                float h0=.14f+.83f*note.pluck+.53f*note.fast;
                T tr=stage*P(x0,h0*.5f,-.39f);
                cast.show(spark,tr*S(.021f,h0,.014f),i%3?pearl:ice,1.34f*note.pluck);
                cast.show(vane,tr*P(0,.56f*h0,0)*S(.041f),W,1.81f);
            }
            playedClock(P(0,3.1,-7)*RY(.6f)*S(4.41f),.11f*move,1.48f,.61f*move);
            cast.show(ribbon,P(0,-.71,-3)*RY(.24f)*RX(-.37f)*S(1.53f),W,.48);
            vapor(Y,9,.86);punct(.72f);return;
        }
        if(shot==k_cascade){
            palette(5);
            float z=4.91f-10.71f*u;
            s.cam(V{.67f*sinf(4.71f*u),1.31f+.51f*p,z},V{-.13,.472f,z-4.9f},57,9-21*u,.007f,4.83f);
            pool(-.31f,2.7+u*3);
            for(int j=0;j<15;j++){
                float a=sm(.022f*j-.11f,.026f*j+.17f,u*.26f+.354f*movement.ratio)+.051f*movement.kick;
                float side=j%2?1:-1;
                float d=1.88f+.66f*rnd(j);
                T q=P(side*d,.13f,-j*1.11f)*RZ(side*.18f)*RY(.91f*j);
                float scale=.63f+.41f*rnd(j+51);
                // 花瓣展开后，根部仍随着后续音符抬升，每个重心留在花托上。
                float growth=.844f+.071f*movement.ratio+.026f*movement.kick;
                sleepingLily(q*S(growth*scale),.09f+.91f*a,j%3!=0,.91f);
                cast.show(rock[j%3],q*P(0,-.49f,0)*S(1.63f,1.47f,1.63f),W,.74f);
                meadow(q*P(0,-.27f,0),13,1.13f,.91f,0,211+j);
            }
            auto path=[](float v){float u=(v-411)/5;return V{.37f*cosf(v*1.61f),.81f+.31f*u,1.61f-10.71f*u};};
            inwardTrail(path,b,.64f,2.1f,.91f,1.12f,4);
            for(int i=0;i<8;i++){
                float age=frac(.42f*b+i*.133f);
                T v=P((i%2?1:-1)*(.69f+.23f*sinf(i)),.68f+2.31f*age,z-2.7f-.86f*i);
                cast.show(petal[1],v*rot(age*4,i,.47f*b)*S(.171f+.23f*age),W,.74f);
            }
            skyline(P(0,-5,-12),29,17,27,1.53f,.73f,1);vapor(V{0,1,z-4},9,1.29);punct(.69f);return;
        }
        if(shot==k_garden||shot==k_procession){
            float summer=sm(418.7f,424.1f,b);
            float silence=sm(419.936f,420.174f,b)*(1-sm(420.391f,420.629f,b));
            silence+=.53f*sm(421.0f,421.16f,b)*(1-sm(421.394f,421.62f,b));
            palette(5);s.key=rgb(0xffecce);
            s.sun=unit(V{-.457f,.42f,-.944f});s.depth=.019f;s.shafts=.49f;s.halo=.68f;s.exposed*=1-.197f*silence;
            float z=5.71f-3.61f*(b-416);
            V eye={.73f*sinf(.74f*b),2.08f+.67f*sinf(.49f*b)+.53f*sm(420,426,b),z};
            s.cam(eye,V{0,3.83f,z-9},59-6*summer,-11+27*sm(416,422,b)-32*sm(422,426,b),.004f,7.13f);
            s.span=31;s.aimShadow=V{0,5,z-9};
            float built=shot==k_garden?movement.ratio*.56f:.56f+.44f*movement.ratio;
            arcade(P(0,0,6.21f),10,1.01f,.337f*summer,1.13f,true,built);
            floorway(P(0,0,7),61,11-z,.33f);
            apse(P(0,5.81f,-48),.47f*t,1.47f,true);
            for(int j=0;j<9;j++){
                float y=2.67f-6.1f*j;
                float grow=sm(1,13,y-z+14);
                for(int sign:{-1,1}){
                    T q=P(sign*3.64f,0,y);
                    meadow(q,19,1.57f,.94f,0,576+j);
                    if(sign==(j%2?-1:1))cast.show(branch[j>=5?1:0],q*RZ(.16f*sign)*S(1.37f+grow*.26f),W,1.16f);
                    cast.show(flowerlet[(j+1)%2],q*P(0,.53f,.34f)*S(.73f),W,1.3f);
                }
            }
            auto path=[](float v){return V{.76f*sinf(v*.81f),3.04f+.41f*cosf(v*.71f),-.73f-3.61f*(v-416)};};
            for(int j=0;j<4;j++){
                auto shoot=[&](float x){
                    float a=j*tau/4+.91f*x;
                    float r=(1.54f+.62f*sinf(x*.77f))*(1-sm(422,426,x));
                    return j==0?path(x):path(x)+V{r*cosf(a),r*sinf(a),-.51f*j};
                };
                inwardTrail(shoot,b,(j?.52f:.89f)*(1-.243f*silence),2.36f-1.77f*silence,j%2?.36f:.96f,1.13f-.46f*silence,2,j==0);
            }
            for(int j=0;j<124;j++){
                float a=tau*rnd(j),h=frac(rnd(j+132)-.067f*b);
                V q={2.433f*cosf(a),.61f+h*6.81f,6.1f-54.1f*rnd(j+938)};
                T x=P(q)*rot(.37f*b+j,a,h*4);
                cast.show(petal[j%2],x*S(.117f+.24f*rnd(j+75)),W,.91f);
            }
            vapor(V{0,4,z-5},11,1.13f);punct(.81f);return;
        }
        if(shot==k_finale){
            palette(7);s.env=.72f;s.halo=.28;s.eclipse=0;s.depth=.012f;
            s.key=rgb(0xffe7c7);s.accent=rgb(0x5cddff);s.keyPower=3.41f;
            s.sun=unit(V{-.44f,.57f,-.86f});s.sky=rgb(0x080d28);s.horizon=rgb(0x20446e);
            s.point(1,V{-2.71,1.24,2.16},ice*3.64f,1.43f);
            s.cam(V{-.71f+1.1f*u,.51f,4.34f+4.18f*e},O,47,18-22*p,.005f);
            T k=P(0,0,-2.71f);
            cast.show(rose,k*RZ(.29f*u)*S(5.79f),V{.39f,.64f,.72f},.41f);
            cast.show(bezel,k*P(0,0,.61f)*RZ(-.13f*move)*S(4.71f),W,1.24f);
            // 水中的花变成钟楼的玫瑰窗。三轮指针形花瓣错开折叠。
            T q=RZ(-.32f+.59f*u)*RY(.31f-.54f*p);
            float life=sm(-.18f,.91f,u);
            for(int layer=0;layer<3;layer++){
                int n=8+layer*4;
                float sweep=sm(-.14f+.104f*layer,.54f+.151f*layer,u);
                float size=1.04f+.55f*layer;
                for(int j=0;j<n;j++){
                    float a=tau*(j+.48f*layer)/n+.129f*(layer==1?1:-1)*(b-426);
                    T mount=q*RZ(a)*P(0,.617f+.51f*layer,-.28f-.587f*layer);
                    float note=keyOpen(a,layer);
                    float opening=.18f-.91f*sweep+.04f*phr.mid+.077f*cosf(4*a+b)-layer*.071f-.331f*note;
                    T hinge=mount*RX(opening)*RY(.21f+.29f*sinf(a*3+b));
                    cast.show(enamel,hinge*S(size*(layer==1?.81f:.92f),size,size),W,
                              (layer==2?.51f:.91f)+.19f*quick+1.67f*note,layer);
                    if(layer==1){
                        T pointer=q*RZ(a+piF/n)*P(0,1.23f,-.96f);
                        cast.show(leaflet,pointer*RZ(piF*.5f)*RX(.18f)*S(2.37f),V{.39f,.54f,.81f},.47f);
                    }
                    if(layer==2){
                        T pivot=mount*RZ(piF/n)*RX(-.43f-.29f*sweep)*P(0,.7f,-.21f);
                        cast.show(meridian,pivot*S(.173f),W,.63f);
                    }
                }
            }
            cast.show(heart,q*P(0,0,.49f*life)*RY(.731f*b)*S(.44f+.47f*life),W,1.16f);
            cast.show(bezel,q*P(0,0,-.21f)*RZ(.17f*b)*S(.86f+.51f*life),W,1.43f);
            armillary(q*S(.647f+.28f*life),b*.71f,.37f,1.36f,sun);
            corona(q,91,2.86f+1.69f*life,.222f,.81f,pearl);
            wheelGlass(.83f+.24f*p,W,153);reveal(O,1.91f);
            vapor(O,9,1.14f);s.point(0,V{.34f,.7f,2.31f},sun*2.21f,1.74f);
            s.point(2,V{3.43f,-2.1f,2.53f},pearl*3.41f,1.67f);
            s.streak=.03f;s.bloom=.135f;punct(.81f);return;
        }
        palette(2);s.sun=unit(V{0,.11,-1});s.halo=.17f;s.eclipse=.0f;
        s.cam(V{.71f-.68f*u,-.51f,6.81f-5.72f*glide},O,48,3+31*p,.0027f);
        T q=RZ(-.17f*u);
        spiralSpace(q*RX(.21f),4.3f,.61f*b,.92f,1.16f,1130,.42f+.39f*sm(.55f,1.f,u));
        cast.show(meridian,q*RZ(.17f*movement.turn)*S(3.31f),W,.83f+.21f*movement.drive);
        corona(P(0,0,.31f),248,3.61f,.31f,1.24f,sun);s.echo=.31f*glide;punct(.63f);
    }
};
