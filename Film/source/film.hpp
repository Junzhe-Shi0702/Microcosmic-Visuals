#pragma once
#include "harvest.hpp"
struct Film:Harvest{
    void returnHome(){
        if(shot==k_rush){
            palette(1);
            float d=22.34f*twist;
            s.cam(V{.49f*cosf(b),2.97f-1.41f*p,6.32f-d},V{0,3.6f,-3.52f-d},64,-21+49*p,.003f,6.41f);
            s.span=25;s.aimShadow=V{0,3,-12};s.depth=.027f;s.sun=unit(V{-.61f,.32f,-1});s.halo=.56;
            arcade(P(0,0,7),8,.51,.36f,1.22f);
            floorway(P(0,0,9),53,8+d,1.69f,.41f*p);
            apse(P(0,5.31f,-34),t,1.26,true);
            auto path=[&](float v){return V{.77f*sinf(v),2.61f+.39f*cosf(v),.61f-d+4.93f*(b-v)};};
            V seed=path(b);
            cube(P(seed)*rot(.31f*u,.523f*move,.42f)*S(.739f),1.26f,.083f+.13f*boom,.08f);
            for(int j=0;j<4;j++){
                auto v=[&](float a){return path(a)+polar(j*tau/4+a*.71f)*.79f;};
                trail(v,b,2.1f,.026f,j%2?sun:ice,2.06f);
            }
            centerHit(seed);beamLight(seed,.93f,.89f);
            shower(P(0,3,6.3f-d),346,5.21f,27,d,.79f,1.13f,sun);
            s.glitch=.093f*sub;punct(.87f,1.22f);return;
        }
        if(shot==k_swish){
            palette(4);s.sun=unit(V{.31,.24,-1});s.halo=.32;
            s.cam(V{-1.7f+2.76f*p,.97f,5.38f-1.36f*u},O,47,26-39*u,.0076f);
            T tr=RZ(.49f)*RY(-.41f);
            cast.show(heart,tr*RY(.93f*u)*S(1.23f),W,.89f);
            armillary(tr*S(1.21f),.81f*b,.24f+.97f*e,1.13f,sun);
            for(int j=0;j<104;j++){
                float x=j%13,y=j/13;
                float t=sm(x*.039f,x*.039f+.47f,u);
                T a=P((x-6)*.44f,(y-3.5f)*.43f,-.81f);
                V v={t*(2.17f+1.3f*rnd(j)),t*(y-3.51f)*.47f,t*2.31f*rnd(j+31)};
                cast.show(panel[j%4],P(v)*a*rot(t*3.14f,t*5.2f,0),W,.71f);
            }
            beamLight(O,1.2,.73);vapor(O,6);s.glitch=.22f*quick;punct(.72f);return;
        }
        if(shot==k_mill){
            palette(2);s.cam(V{.37f,-.23f,2.81f-.71f*p},O,44,23+46*p,.0134);
            cast.show(gear[0],RZ(-.91f*p)*S(1.36f));
            cast.show(gear[1],P(-.49f,.41f,.14f)*RZ(1.93f*p)*S(.911f));
            cast.show(seal,P(0,0,.31f)*S(1.1f),W,1.36f);
            corona(P(0,0,-.61f),159,.97f,.23f,1.13f,sun);
            beamLight(O,.83f);s.echo=.31f*e;return;
        }
        if(shot==k_release){
            palette(2);s.halo=.52f;s.depth=.014f;
            V sunPos={0,0,-4.1f};
            float k=sm(.012f,.451f,u);
            T cam=RY(.29f-.53f*u)*RX(-.23f+.51f*e);
            float d=7.86f+7.53f*e;
            s.sun=unit(-cam.z+cam.y*.018f-cam.x*.023f);s.eclipse=.121f;s.halo=.661f;
            s.cam(sunPos+cam.z*d,sunPos,57,-17+51*p,.0037f,d-2.73f);
            T q=P(0,0,-2);
            cast.show(hollow,q*RZ(.091f*move)*S(3.91f),W,1.24f);
            cast.show(star,P(sunPos)*S(1.71f+1.41f*p),sun,1.46f);
            for(int j=0;j<127;j++){
                float a=j*2.39996f+.69f*u,r=rnd(j+543),fast=rnd(j);
                float distance=d-(3.16f+1.45f*fast+e*(1.08f+6.621f*fast));
                float size=.147f+.219f*rnd(j+173);
                float radial=.728f+r*.427f+k*(.197f*distance+size*2.14f)+e*r*distance*.51f;
                V x=sunPos+cam.v(polar(a)*radial+Z*(d-distance));
                T part=P(x)*cam*RZ(a)*RX(.67f+.61f*u+j*.34f);
                if(j%9==0)cast.show(panel[j%4],part*S(size*1.63f),W,1.68f+boom);
                else if(j%5==0)cast.show(vane,part*S(size*.81f),pearl,1.43f);
                else if(j%2==1)cast.show(leaflet,part*S(size*2.37f),j%3?W:ice,1.73f);
                else cast.show(shard[j%5],part*S(.41f*size,.31f*size,1.13f*size),j%3?W:sun,1.1f);
                cast.show(spark,part*S(size*(1.34f+e),.014f,.012f),j%3?sun:ice,1.86f);
            }
            belt(q,.31f*t,3.21f+e*3.11f,674,.42f,W,415);vapor(O,12);
            s.echo=.22f*(1-p);punct(.91f,1.32f);return;
        }
        if(shot>=k_recallA&&shot<=k_recallD){
            int j=shot-k_recallA;palette(j==0?2:j==1?7:j==2?0:4);
            float trail=13*j;
            s.cam(V{.39f-.64f*u,j==1?3.21f:1.26f,4.6f-1.11f*u},O,42,22.f-trail-11*u,.0078f);
            if(j==0){
                clock(RY(.41f)*S(1.67f),.96f-u*1.31f,1.46f,-2*p);
                wheels({},9,move*.23f);
            }else if(j==1){
                pool(-.43f,u*3.37f);sleepingLily(P(0,.03f-.87f*p,0)*RY(t)*S(1.22f),1-.43f*p,false,1.16f);
                drops(P(0,-.41,0),.79f*p,.77f,134);
            }else if(j==2){
                for(int i=0;i<3;i++)keys(P(0,-1.31f+i*1.2f,0)*RX(.42f+u*1.37f)*RY(.31f*i),31+14*u,.58f,1.21f,56);
                cast.show(rose,P(0,0,-3)*S(4.21f),W,.92);
            }else{
                T tr=P(0,0,-.41f)*RZ(-.37f+.49f*p);
                cast.show(rose,tr*S(2.46f),W,.61f);
                moth(cast,tr*P(0,0,.31f)*S(.674f),-.42f,.995f,.76f,.61f,0,.26f);
                cast.show(meridian,tr*S(1.61f),W,1.17f);
            }
            beamLight(O,1,.68f);vapor(O,7,.83f);s.mono=.17f;s.glitch=.12f*hit;punct(.47f);return;
        }
        if(shot==k_chase){
            palette(7);s.skyMode=2;s.halo=.35f;s.depth=.009;
            float d=24.17f*twist;
            s.cam(V{-2.53f+2.19f*e,1.93f-1.62f*p,1.521f+2.13f*e-d},V{1.41f-1.22f*p,.28f-1.09f*e,-5.76f-d},62,-21+56*u,.0031f,4.61f+1.14f*p);
            for(int j=0;j<10;j++){
                T q=P(0,0,1.67f-5.21f*j)*RZ(.41f*j+.21f*move);
                cast.show(halo,q*S(4.11f),j%2?ice:sun,1.36f);
                cast.show(hollow,q*S(5.41f),W,.88f);
                for(int i=0;i<13;i++){
                    T tr=q*RZ(tau*i/13)*P(4.47,0,0)*RY(piF/2);
                    cast.show(flowerlet[(i+j)%2],tr*RX(piF/2)*S(.96f),W,1.12f);
                }
            }
            auto path=[&](float v){return V{.47f*sinf(v*.88f),.59f*cosf(v*.94f),-1.87f-d+(b-v)*6.1f};};
            V pos=path(b);
            cast.show(heart,P(pos)*rot(.91f,.93f*b,.731f)*S(.571f),W,1.13f);
            for(int j=0;j<4;j++){
                auto line=[&](float a){return path(a)+polar(j*piF*.5f+a*.72f)*(.37f+.38f*(b-a));};
                trail(line,b,1.69f,.0171f,j%2?ice:sun,1.96f);
            }
            centerHit(pos);beamLight(pos,.83f);
            shower(P(s.eye),338,5.6f,21,d,.86f,1.21f,ice);s.echo=.13f*accent;punct(.81f);return;
        }
        if(shot==k_sparks){
            palette(2);pivot(O,4.28f-1.37f*glide,.21f-.76f*u,.19f,42,26-58*p,.0091f);
            armillary(RZ(-.93f*e)*S(1.28f-.43f*e),.74f*b,1-p,1.13f,ice);
            cast.show(heart,rot(.63f,.31f*move,-.34f)*S(.73f+.19f*p),W,1.16f);
            wheelGlass(1-.66f*u,W,286);reveal(O,1.17f);
            s.glitch=.27f*sub;s.echo=.14f*glide;return;
        }
        if(shot>=k_cut1&&shot<=k_cut4){
            int j=shot-k_cut1;palette(j%2?7:2);
            s.cam(V{.13f,.27f,3.41f-.47f*u+.81f*(j==3)},O,41,-12+9*j+9*u,.007);
            cast.show(bezel,P(0,0,-1.04f)*RZ(-.48f*move)*S(1.96f),W,1.13f);
            if(j==0){
                cast.show(star,RY(.21f*t)*S(.91f),sun,1.17f);
                corona({},191,.96f,.14,1.31f,sun);
            }else if(j==1)spiralSpace(RZ(.26f*u)*RX(-.49f),1.83f,.31f*b,.27f,1.23f,471);
            else if(j==2)cast.show(heart,rot(.41f,1.78f*u,.51f),W,.98f);
            else {cube(rot(.31f,.37f,.28f),1.4f,.63f-.47f*e);reveal(O,.57f*(1-e));}
            beamLight(O,.9f,.79f);s.mono=.15f;s.glitch=.36f*(1-e);punct(.47f);return;
        }
        if(shot==k_stop){
            palette(0);pivot(O,4.49f+4.28f*e,.62f-.44f*p,.31f-.17f*p,43,21-16*p,.007);
            cube(rot(.4f-.31f*p,.39f-.17f*p,.19f),1.67f,.18f*(1-p));
            cast.show(bezel,P(0,0,-.88)*RZ(-.34f*e)*S(2.51f),W,.98f);
            belt(P(0,0,-.61f),.19f*move,3.31f,314,.43f,W);
            beamLight(O);vapor(O,9);s.glitch=.27f*sub;punct(.54f);return;
        }
        if(shot==k_rewind){
            palette(7);float q=1-sm(.01f,.98f,u);
            s.cam(V{.56f*q,.29f*q,7.14f+2.11f*u},O,43,9*q,.0045);
            cube(rot(.14f*q,.71f*q,.29f*q)*S(.23f+.77f*q),1.26f*q+.057f);
            cast.show(bezel,RZ(-3.17f*e)*S(1.32f+1.24f*q),W,q);
            seconds(O,2.12f,-31.76f*e,q);
            s.glitch=.47f*q*(.41f+.72f*quick);s.echo=.49f*sq(u);s.exposed=.41f+.33f*q;s.halo=.06f;s.fade=.36f+.64f*q;return;
        }
        // 最后的两个声部归拢到片名上方的星徽。
        palette(7);s.skyMode=1;s.env=.14f;s.halo=.03f;s.exposed=.71f;
        s.cam(V{.08f*(1-u),0,7.1f+.37f*u},O,45,0,.0054f);
        float a=sm(0,.81f,u);
        T jewel=P(0,1.613f-.895f*a,0)*RZ(.37f*(1-a))*S(.517f-.381f*a);
        T motif=jewel*RY(.72f*(1-a));
        armillary(motif,.49f+1.37f*e,.64f-.44f*a,.84f,sun);
        cast.show(blackPearl,motif*S(.57f),ice,.77f);
        cast.show(vane,motif*P(0,0,.61f)*S(.61f),pearl,1.31f);
        cast.show(halo,P(0,1.749f-.991f*a,-.58f)*S(.78f-.53f*a),sun,.39f*(1-a));
        cast.show(iris,P(0,-.03,-3)*S(5.6f)*RZ(-.19f*e),V{.23,.24,.34},.08f);
        mote(O,V{8,6,6},461,.009f,.44f,pearl,.26f);
        T tr=P(.0f,-.26f,.97f)*RY(.12f*(1-a))*RZ(.033f*(1-a))*S(.529f-.036f*a);
        script(cast,tr,sm(-.044f,.41f,u),0,.23f+.83f*u,1.061f,.17f*(1-a));
        s.focus=len(s.eye-tr.p);s.aperture=.0021f;
        s.fade=sm(-.17f,.13f,u)*(1-sm(.76f,.996f,u));
        s.point(0,V{-.81,1.53,1.22},sun*1.46f,.89f);s.fringe=.0;s.bloom=.14;
    }
    Stage shoot(float time,float center,Music a){
        prepare(time,center,a);
        if(shot<k_launch)prelude();
        else if(shot<k_fracture)pursuit();
        else if(shot<k_drop)fission();
        else if(shot<k_bloom)waterSong();
        else if(shot<k_shear)botanical();
        else if(shot<k_birth)preDrop();
        else if(shot<k_nova)skyRun();
        else if(shot<k_rush)orchard();
        else returnHome();
        finishPhotography();
        return s;
    }
};
