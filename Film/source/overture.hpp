#pragma once
#include "direction.hpp"
#include "lockwork.inc"
struct Overture:Director{
    int openDial,latch,turntable,rack,crest,bail;
    Overture(){
        openDial=cast.make("open roman dial",makeFace(true));
        latch=cast.make("radial bolt",makeShutter());
        turntable=cast.make("carrier bearing",makeCradleRing());
        rack=cast.make("rack",makeRack());
        crest=cast.make("title socket",makeEscutcheon());
        bail=cast.make("titular clasp",makeBail());
    }
    void prelude(){
        // 0 至 18.65 秒只拍同一座机芯。三段分镜共用机械状态、世界坐标与相机时钟。
        palette(7);
        // 在第二小节提前解锁。锁舌与托架共用一条单调的机械时钟，字标独立计时。
        const float cue=t+2.04f*sm(2.12f,6.4f,t)*(1-sm(10.f,15.4f,t));
        auto span=[&](float a,float b){return sm(a,b,cue);};
        float song=span(1.93f,3.41f),retreat=span(1.47f,7.47f);
        float initial=sat(cue/7.98333f),pp=.27f*initial+.73f*sm(initial);
        float follow=span(7.94f,9.63f)*(1-span(11.49f,13.36f));
        float unlock=span(6.88f,8.31f);
        float dolly=span(6.17f,9.41f),side=span(6.86f,9.63f),faceOn=span(9.64f,13.66f);
        float push=span(7.88f,10.69f);
        float free=span(10.14f,11.76f);
        float unwind=span(11.34f,14.03f);
        float title=sm(11.41f,14.61f,t),depart=sm(16.51f,17.96f,t);
        float approach=span(16.83f,18.73f);
        float carry=sm(12.07f,16.98f,t);
        float spin=inout((t-8.24f)/4.975f);
        float climb=sm(9.43f,12.79f,t);
        float arc=sinf(piF*climb);
        float dollyBack=sm(9.11f,13.18f,t);
        float advance=sm(16.55f,18.76f,t);
        float fit=sm(12.51f,13.46f,t);
        float chase=sm(16.14f,18.53f,t);
        float couple=sm(13.13f,13.55f,t);
        float latchPulse=sm(13.22f,13.38f,t)*(1-sm(13.38f,13.89f,t));
        float rackReturn=span(10.28f,11.83f);
        float closeup=sm(16.14f,18.45f,t);
        float yaw=-.48f+.97f*span(.13f,6.41f)+.47f*side-1.103f*faceOn+.143f*closeup;
        float tilt=.38f-.67f*pp+.09f*sinf(.91f*t)*(1-dolly)+.518f*side-.141f*faceOn-.087f*closeup;
        float dist=1.02f+.39f*initial+5.04f*retreat-3.53f*dolly+2.41f*unwind-.31f*carry-3.78f*approach+.512f*follow+4.78f*dollyBack*(1-advance);
        float walk=.32f*initial+.51f*span(2.42f,4.8f)+.28f*span(5.41f,8.33f)+.29f*push;
        float clockSpin=-.057f+.087f*walk-.17f*push+.24f*unwind-.142f*closeup;
        T base=RZ(clockSpin)*S(1.87f);
        // 蓝宝石先是轴帽，归位以后成为钟匣正面的嵌件。两者共用一个实例。
        constexpr float k=.335f;
        float settle=span(7.53f,8.48f);
        float travel=push*1.269f;
        float boxZ=-.422f+travel+.421f*free;
        float roll=.144f*free-.18f*unwind+.036f*closeup;
        // 脱轨后只对同一只箱体做刚体变换。一次自转结束时，三个面朝向镜头。
        T turn=RZ(roll*(1-spin)-clockSpin*spin)*RX(-.23f*free+.756f*spin-.526f*closeup)*
               RY(-.46f*free-(tau+.29f)*spin+.75f*closeup);
        T box=base*P(0,0,boxZ)*turn*S(k);
        constexpr float crestHeight=1.95f;
        box.p+=V{-.413f*arc,crestHeight*climb,.336f*climb+1.082f*arc+.17f*(climb-fit)};
        V aim={-.13f+.17f*span(0,3.11f)-.04f*dolly,.073f-.09f*initial+.017f*dolly,.621f-.56f*retreat};
        aim.y+=-.056f*follow+.376f*climb+.42f*arc+(crestHeight-.376f)*chase;
        aim.z+=1.533f*push+.792f*free+.643f*approach+.337f*climb;
        float wide=33.f+9.41f*pp-3.91f*dolly+3.11f*unwind-4.1f*approach;
        V eye=aim+RY(yaw).v(V{0,dist*sinf(tilt),dist*cosf(tilt)});
        float bank=-29.f+42.3f*pp-22.66f*side+13.23f*faceOn-5.91f*carry+3.04f*approach;
        float focus=mix(dist-.09f*(1-retreat),len(eye-box.pt(V{0,0,.94f})),span(8.61f,10.73f));
        s.cam(eye,aim,wide,bank,.0057f+.008f*(1-retreat)+.0041f*side-.006f*unwind,focus);
        s.span=6.3f;s.aimShadow=Z*boxZ*.79f;s.depth=.008f;s.halo=.087f;s.sky*=.34f;s.horizon*=.36f;
        s.sun=unit(V{.13f-.43f*side,.37f,-.91f});s.key=rgb(0xffd9a0);
        s.env=.14f+.31f*song+.28f*push;s.keyPower=.8f+2.7f*retreat;
        float backdrop=sm(11.03f,13.58f,t)*(1-sm(17.36f,18.41f,t));
        s.other.x=backdrop;
        float power=1.f-.69f*backdrop;
        s.exposed=.54f+.23f*span(.53f,3.26f)-.11f*backdrop;
        s.fade=span(.13f,1.81f);
        s.bloom=.093f;s.streak=.031f;s.fringe=.00029f;
        cast.show(openDial,base,W,(.145f+.83f*song)*power);
        // 三根表针在各自的高度上缩入外缘，两两成组的十二扇锁舌再离开中轴。
        float baseAngle=-1.29f+.48f*walk;
        for(int j=0;j<3;j++){
            float q=span(5.64f+.21f*j,7.01f+.129f*j);
            float theta=j==0?-baseAngle-.78f:j==1?-baseAngle/12.f+1.21f:-.62f-.24f*walk-1.29f*retreat-2.1f*baseAngle;
            theta=mix(theta,(j-1)*tau/3.f+.22f+.27f*push,q);
            T hand=base*RZ(theta)*P(0,.716f*q,.149f+.0341f*j);
            cast.show(hands[j],hand*S(1-.19f*q,1-.778f*q,1),W,(.18f+.81f*song)*power);
        }
        for(int j=0;j<12;j++){
            float a=tau*j/12.f;
            float lag=.085f*(j%3);
            float shift=span(6.84f+lag,8.01f+lag);
            float turn=.091f*span(6.49f,7.27f)+.322f*unlock-.21f*push;
            T root=base*RZ(a+turn);
            T ledge=root*P(.396f*shift,0,.079f+.018f*shift);
            cast.show(latch,ledge,W,power*(.31f+.52f*song+.54f*sinf(piF*shift)));
        }
        cast.show(turntable,base*P(0,0,-.033f)*RZ(-.41f*walk-.81f*unlock),W,power*(.19f+.73f*song));
        cast.show(hollow,base*P(0,0,-.17f)*RZ(-.71f*walk+.81f*unlock)*S(.709f),W,power*.81f);
        float back=-.422f+travel-k*1.211f-1.331f*rackReturn;
        T carrier=base*P(0,0,back);
        cast.show(gear[2],carrier*P(0,0,-.04f)*S(.465f),W,.91f*power);
        for(int j=0;j<4;j++){
            T line=carrier*RZ(j*piF*.5f+.785398f);
            cast.show(rack,line*P(.371f,0,-.639f),W,power);
            cast.show(gear[1],base*RZ(j*piF*.5f+.785398f)*P(.381f,.159f,-.427f)*RY(piF*.5f)*RZ(9.7f*(travel-1.33f*rackReturn))*S(.117f),W,power);
        }
        cube(box,.64f+.47f*push+.17f*latchPulse,0,0,1,W,false);
        float appear=sm(10.67f,12.48f,t);
        if(appear>.002f){
            T bracket=P(0,crestHeight,1.17f+1.477f*fit)*S(appear);
            cast.show(crest,bracket,W,appear*(1.21f+.77f*latchPulse));
            cast.show(meridian,bracket*P(0,0,-.168f)*RZ(.141f*t+.471f*fit)*S(1.331f),W,.51f+.78f*latchPulse);
            for(int j=0;j<6;j++){
                float stagger=j%3*.027f;
                float close=sm(13.13f+stagger,13.49f+stagger,t);
                float lock=.103f*(1-close)+.061f*closeup;
                T claw=bracket*RZ(j*tau/6+.52f+.136f*(1-couple))*P(lock,0,.047f);
                cast.show(bail,claw,W,.87f+.69f*latchPulse);
            }
        }
        T stone=base*P(0,0,.257f*(1-settle))*RZ(.83f*walk*(1-settle))*S(.63f*(1-settle)+k*settle);
        stone.p=mix(stone.p,box.pt(V{0,0,1.037f}),settle);
        if(settle>=.99999f)stone=box*P(0,0,1.037f);
        cast.show(seal,stone,W,(.086f+.32f*span(1.83f,2.33f)+.42f*song+.197f*push+.44f*latchPulse));
        // 外部齿圈在箱体出轨后继续反向运转，构成片名的背景。
        cast.show(bezel,P(0,0,-.47f)*S(2.29f)*RZ(-.59f*walk-.31f*unwind),W,(.57f+.21f*song)*power);
        cast.show(gear[0],P(0,0,-1.41f)*S(3.07f)*RZ(.236f*t),W,(.21f+.6f*song)*power);
        cast.show(halo,P(0,0,-.49f)*S(2.579f),sun,.3f*song*power);
        wheels(P(0,0,-1.76f),10,-.19f*t,true);
        s.point(0,V{-.91f+1.93f*span(.73f,4.31f),.41f-.73f*pp,1.03f+2.46f*push},ice*((.54f+.41f*song+1.91f*push)*power),.61f);
        s.point(1,V{1.33f-2.91f*retreat,1.1f-.63f*initial,1.21f+1.87f*push},sun*((1.37f+2.53f*song+3.61f*push)*power),1.03f);
        s.point(2,V{1.47f,-.96f+1.31f*unlock,.93f+2.11f*push},pearl*((1.67f*song+1.17f*side)*power),.81f);
        float fill=sm(8.74f,11.65f,t);
        if(fill>.00001f){
            V c=box.p;
            s.point(0,mix(s.lamp[0],c+V{1.21f,.63f,1.51f},fill),mix(s.radiance[0],ice*(3.66f+1.83f*latchPulse),fill),mix(s.lr[0],.77f,fill));
            s.point(1,mix(s.lamp[1],c+V{-1.27f,1.38f,1.41f},fill),mix(s.radiance[1],sun*(8.16f+3.41f*latchPulse),fill),mix(s.lr[1],1.17f,fill));
            s.point(2,mix(s.lamp[2],c+V{.12f,-.852f,1.57f},fill),mix(s.radiance[2],pearl*(2.61f+2.13f*latchPulse),fill),mix(s.lr[2],.76f,fill));
        }
        mote(Z*.08f,V{4.83f,2.66f,1.03f},366,.0027f,.41f+.43f*song,ice,.031f);
        vapor(-Z,6,.42f,pearl,753);
        if(title>0&&depart<1){
            // 字身缓慢站起，光泽从左向右行进，等完整读完两行再收回。
            float write=.59f*sat((t-11.41f)/3.2f)+.41f*title;
            float hide=.69f*depart+.31f*sat((t-16.51f)/1.45f);
            T plate=P(.02f,-.781f,2.33f)*RZ(.053f+.012f*sin(1.17f*t))*RY(.031f-.083f*carry)*S(.763f+.017f*carry);
            script(cast,plate,write,hide,1.29f*sm(11.8f,16.71f,t)-.122f,1.46f,.41f*sinf(.93f*t));
            s.focus=mix(focus,dist-.131f,sm(11.51f,13.26f,t)*(1-sm(17.14f,17.93f,t)));
            s.aperture=.0051f;
        }
    }
};
