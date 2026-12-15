#pragma once
#include "horology.hpp"
// 柱身、拱券、玫瑰窗和钟楼使用统一比例。廊柱轴距 6 米，中殿宽 10 米。
inline void band(Geo& g,T tr,float y,float lo,float high,float h,Paint c,int sides=12){
    g.ring(tr*P(0,y,0)*RX(-piF*.5f),lo,high,h,c,sides,std::min(h*.24f,.042f));
}
inline void spire(Geo& g,T base,float radius,float height,int count,Paint finish,int level=1){
    auto t=base*RX(-piF*.5f);
    g.lathe(t,{{radius,0},{.72f*radius,height*.19f},{.22f*radius,height*.644f},{.004f,height}},finish,count);
    for(int j=0;j<count;j++){
        T k=t*RZ(j*tau/count);float r=radius*.038;
        V a=k.pt(radius*X),b=k.pt(.72f*radius*X+.19f*height*Z),c=k.pt(.22f*radius*X+.644f*height*Z);
        if(level>0){
            g.rod(a,b,r,pale,4,.84);g.rod(b,c,r*.84f,gold,4,.46);g.rod(c,k.pt(height*Z),r*.45f,brass,4,.08);
        }
        if(level>1&&j%2==0){
            for(int i=0;i<5;i++){
                float y=height*(.165f+.092f*i);
                V pos=mix(b,c,sat((y/height-.19f)/.454f));
                g.rod(pos,pos+.112f*radius*k.x+Y*.049f*height,.056f*radius,brass,5,.09);
            }
        }
    }
    g.disc(t*P(0,0,.015f*height),radius*1.038f,.028f*height,gold,count);
    g.disc(t*P(0,0,.19f*height),radius*.756f,.017f*height,brass,count);
    if(level){
        g.bead(base.pt(Y*height*.932f),.066f*radius,pale,8,5);
        g.rod(base.pt(Y*.969f*height),base.pt(Y*1.102f*height),.017f*radius,gold,5,.13);
    }
}
inline Geo makePillar(){
    Geo g;
    g.box(P(0,.25,0)*RY(piF/4),V{1.62,.51,1.62},basalt,.086);
    g.box(P(0,.49,0),V{1.54,.22,1.54},slate,.043);
    g.lathe(RX(-piF*.5f),{{.79,.48},{.83,.56},{.83,.7},{.77,.74},{.76,.86},{.58,1.09},{.57,1.24},{.487,1.39},{.471,6.9},{.561,7.33},{.59,7.39},{.59,7.55},{.748,7.97},{.88,8.1},{.963,8.16},{.963,8.28},{.8,8.3}},basalt,16);
    for(float y:{.69f,1.05f,1.287f,3.73f,6.94f,7.276f,7.49f,8.13f,8.31f}){
        float r=y<.8f?.876f:y<1.08f?.696f:y<7.1f?.616f:y<7.59f?.69f:.973f;
        band(g,{},y,r*.77f,r,.078f,gold,16);
    }
    for(int i=0;i<12;i++){
        T u=RY(tau*i/12);
        g.lathe(u*P(0,0,.494)*RX(-piF*.5f),{{.071,1.15},{.109,1.32},{.074,1.59},{.059,6.87},{.091,7.18},{.114,7.4}},i%3?slate:brass,6);
        if(!(i%3)){
            g.box(u*P(0,4.71,.569),V{.044,4.671,.04},gold,.009f);
            g.box(u*P(0,4.52,.59),V{.018,3.283,.011},lit(sun,.58f));
            lozenge(g,u*P(0,2.178,.586),.15,.506,.069,gold);
            lozenge(g,u*P(0,2.178,.648),.084,.341,.051,ebon);
            jewel(g,u*P(0,2.17,.69),.063,.088,gem(ice,1.32),6);
        }
        g.curve([&](float q){return u.pt(V{0,7.486f+.569f*q,.53f+.366f*sq(q)});},.078,gold,8,5,.65);
        g.bead(u.pt(V{0,7.841,.764}),.082,brass,8,5);
    }
    return g;
}
inline void gothic(Geo& g,T from,float width,float tall,float thick,Paint body,int steps=14,bool trim=true){
    // 两段指向拱顶的圆弧，边缘各有一道金线。
    for(float side:{-1.f,1.f}){
        auto at=[&](float u){return from.pt(V{side*width*(1.f-.4f*u*u-.60f*u*u*u),tall*(1.31f*u-.31f*u*u),0});};
        g.curve(at,thick,body,steps,8);
        if(trim){
            g.curve([&](float u){return at(u)+from.z*thick*.86f;},.235f*thick,pale,steps,5);
            g.curve([&](float u){return at(u)-from.z*thick*.84f;},.191f*thick,brass,steps,5);
        }
    }
}
inline Geo makeVault(){
    Geo g;
    gothic(g,{},5,5.84,.313f,basalt,22);
    gothic(g,{},4.56,5.41,.13f,slate,22);
    gothic(g,{},4.30,5.24,.042f,gold,22,false);
    for(float side:{-1.f,1.f}){
        for(int k=0;k<12;k++){
            float u=(k+.45f)/12.f;
            float x=side*5*(1.f-.4f*u*u-.6f*u*u*u);
            float y=5.84f*(1.31f*u-.31f*u*u);
            float a=atan2f(side*5*(.8f*u+1.8f*u*u),5.84f*(1.31f-.62f*u));
            T pos=P(x,y,0)*RZ(a);
            g.box(pos,V{.743,.105,.691},k%3?brass:gold,.027);
            if(k%3==0)g.bead(pos.pt(Z*.363f),.064,gem(ice,.72),8,6);
        }
        g.curve([&](float q){return V{side*5.f*(1.f-sq(q)),5.84f*sinf(piF*.42f*q),-3*q};},.137f,brass,17,6,.71);
        g.curve([&](float q){return V{side*5.f*(1.f-sq(q)),5.84f*sinf(piF*.42f*q),3*q};},.137f,brass,17,6,.71);
        for(float h:{1.02f,1.19f,1.84f})g.rod(V{side*4.99f,h,-3},V{side*4.99f,h,3},.083f,slate,6);
        for(float z:{-1.5f,1.5f}){
            T v=P(side*5.f,1.11f,z)*RY(piF*.5f);
            gothic(g,v,1.49,3.29,.146,slate,12,true);
            for(float offs:{-.746f,.746f})gothic(g,v*P(offs,0,0),.741,1.85,.061,brass,8,false);
            g.torus(v*P(0,2.09,0),.43,.063,gold,32,6);
        }
    }
    g.rod(V{0,5.84,-3},V{0,5.84,3},.117,brass,7);
    g.disc(P(0,5.81,0)*RX(piF/2),.402,.38,gold,12,.047);
    g.ball(P(0,5.39,0)*S(.186,.478,.186),gem(sun,.87),10,6);
    return g;
}
inline Geo makeWindow(){
    Geo g;
    // 曲面花瓣周围的铅条彼此相接。
    for(float r:{.205f,.341f,.692f,.752f,.906f,.971f})g.torus({},r,r>.8f?.016f:.009f,brass,128,6);
    g.ring({},.965,1,.062,milk,108,.009);
    g.ring({},.703,.742,.023,ebon,120,.004);
    g.ring(P(0,0,-.044),.752,.968,.014,Paint(rgb(0x125bc7),.25,.33,.52f,Window),120);
    for(int i=0;i<16;i++){
        T t=RZ(i*tau/16);
        Paint c=Paint((i%2?rgb(0x2b94d1):rgb(0x572ba8)),.236,.37,1.18f,Window);
        auto point=[&](float u,float w){
            return t.pt(V{(.189f*w-.0945f)*sinf(piF*u)*(.67f+.43f*u),.226f+.47f*u,-.02f+.012f*w});
        };
        g.patch(point,14,5,c);
        for(float k:{0.f,1.f})g.curve([&](float u){return point(u,k)+Z*.018f;},.0066f,gold,18,5);
        g.rod(t.pt(Y*.199f),t.pt(Y*.692f),.004f,brass,5);
        g.torus(t*P(0,.576,.007),.052,.006,pale,25,5);
        g.disc(t*P(0,.576,.002),.049,.011,gem(i%2?ice:violet,.93f),15);
        for(float k:{-.085f,.085f}){
            T p=t*RZ(k);
            g.torus(p*P(0,.832,0),.076,.009,gold,24,6);
            lozenge(g,p*P(0,.832,.009),.036,.069,.009,gem(i%2?sun:ice,1.73));
            g.rod(p.pt(Y*.897f),p.pt(Y*.974f),.0065f,brass,5);
        }
        g.bead(t.pt(.722f*Y+.017f*Z),.013f,lit(pearl,1.5f),7,4);
        g.torus(t*P(0,.27,.006),.056,.006f,pale,16,5);
    }
    for(int i=0;i<8;i++){
        T p=RZ(i*tau/8);
        g.torus(p*P(0,.131,0),.075f,.009f,pale,29,6);
        g.disc(p*P(0,.131,-.02),.074,.013,gem(ice,.95f),28);
    }
    jewel(g,{},.091,.037,gem(sun,1.1),10);
    return g;
}
inline Geo makeLancet(){
    Geo g;
    for(float k:{-1.f,1.f}){
        T t=P(k*.866f,0,0);
        gothic(g,t*P(0,5,0),.846f,2.37f,.091,basalt,16);
        for(int j=-1;j<2;j++){
            T p=t*P(.523f*j,0,0);
            float height=(j==0?6.514f:5.596f);
            g.box(p*P(0,height*.5f,-.093),V{.49f,height,.057f},Paint(j==0?rgb(0x22449f):rgb(0x187ea5),.26f,.17f,1.18,Window));
            g.box(p*P(.245f,height*.5f,-.049),V{.041f,height,.055f},gold);
            for(float h:{.41f,1.16f,2.17f,3.26f,4.31f,5.29f}){
                lozenge(g,p*P(0,h,-.035),.188,.362,.036,Paint(j?rgb(0x48348f):rgb(0x3ab8cb),.18,.29,.89,Crystal));
                g.box(p*P(0,h+.45f,-.04f),V{.49,.033,.051},brass);
            }
        }
        for(float e:{-.846f,.846f})g.box(t*P(e,2.5,0),V{.134f,5,.16},basalt);
        g.torus(t*P(0,6.13,.033),.37,.067,gold,32,6);
        jewel(g,t*P(0,6.13,.086),.252,.065,gem(sun,.85f));
    }
    return g;
}
inline Geo makeFloor(int i){
    Geo g;
    g.box(P(0,-.136f,0),V{.994,.252,.994},basalt,.028);
    Paint top=i==0?milk:Paint(rgb(0x181e28),.235f,.54f,0,Stone);
    g.box(P(0,-.019,0),V{.974,.078,.974},top,.024);
    if(i==2){
        for(float a:{-1.f,1.f})g.box(P(.379*a,.024,0),V{.019,.012,.956},brass);
        g.box(P(0,.024,0),V{.016,.012,.95},lit(ice,1.78f));
        lozenge(g,P(0,.03,0)*RX(piF/2),.209,.282,.011,brass);
        lozenge(g,P(0,.04,0)*RX(piF/2),.131,.203,.012,lit(sun,.74f));
    }else for(int j=0;j<4;j++){
        T t=RY(j*piF/2);
        g.box(t*P(0,.021,.443),V{.894,.007,.008},i==0?brass:gold);
        g.box(t*P(.382,.021,.384)*RY(piF/4),V{.083,.009,.083},brass);
    }
    return g;
}
inline Geo makeTower(int variant){
    Geo g;Random r{94u+unsigned(variant)};
    Paint p=variant==1?milk:basalt,d=variant==1?slate:iron;
    int n=variant==2?6:8;
    g.lathe(RX(-piF/2),{{1.34,-4.81},{1.26,-.54},{1.189,.0},{.98,.37},{.98,4.03},{1.24,4.32},{1.28,4.55},{.98,4.68},{.953,7.43},{1.07,7.64},{1.12,7.83},{.77,8.02}},p,n);
    for(float h:{.15f,3.932f,4.39f,4.64f,7.5f,7.79f}){
        float width=h>6?1.1f:1.24f;
        band(g,{},h,width-.27f,width,.093,brass,n);
    }
    for(int j=0;j<n;j++){
        T t=RY(j*tau/n);
        g.box(t*P(0,1.462,1),V{.196,5.43,.274},d,.036);
        g.box(t*P(0,6.221,.972),V{.144,3.41,.182},p,.023);
        T a=t*RY(piF/n)*P(0,0,cosf(piF/n));
        for(int k=0;k<3;k++){
            float x=.185f*(k-1);
            g.box(a*P(x,5.96,.005),V{.12,k==1?2.18f:1.85f,.086},ebon);
            g.box(a*P(x,5.96,.055),V{.06,k==1?2.08f:1.72f,.012},lit(variant?sun:ice,r.f(.16f,1.1f)));
            g.box(a*P(x,2.841,.04),V{.072,1.658,.074},ebon);
            if(!(j%2))g.box(a*P(x,2.841,.081),V{.037,1.48,.012},lit(sun,.79));
        }
        gothic(g,a*P(0,6.65,.025),.258,.577,.042,brass,6,false);
        if(j%2==0){
            T pt=t*P(0,7.71,1.05f);
            spire(g,pt,.241,1.53,5,d,0);
            g.rod(t.pt(V{0,4.52,1.63}),t.pt(V{0,6.98,1.43}),.126,p,6);
            spire(g,t*P(0,6.79,1.46),.184,1.35,5,d,0);
            g.rod(t.pt(V{0,3.27,1.04}),t.pt(V{0,4.63,1.71}),.131,brass,5);
            g.rod(t.pt(V{0,4.45,1.03}),t.pt(V{0,4.54,1.76}),.121,d,5);
        }
    }
    spire(g,P(0,7.86,0),1.003f,variant==0?5.61f:variant==1?3.84f:7.33f,n,variant==1?brass:iron,1);
    return g;
}
inline Geo makeDistant(){
    Geo g;
    g.disc(P(0,2.25,0)*RX(-piF*.5f),1.13,10.5,basalt,7);
    for(int j=0;j<7;j++)g.box(RY(j*tau/7)*P(0,5.41,1.023),V{.14,2.97,.087},lit(sun,.51));
    spire(g,P(0,7.4,0),1.1,4.61,7,iron,0);
    return g;
}
inline Geo makeFinial(){
    Geo g;
    g.lathe(RX(-piF/2),{{.247,0},{.24,.18},{.162,.23},{.079,.44},{.168,.72},{.147,.92},{.193,1.03},{.231,1.11}},slate,10);
    g.disc(P(0,1.146,0)*RX(piF/2),.231,.097,gold,10);
    g.bead(Y*1.39f,.157,gold,12,7);g.bead(Y*1.59f,.063,lit(sun,.76),8,5);
    return g;
}
inline Geo makeWatchCity(){
    Geo g;
    for(int i=-2;i<=2;i++){
        float h=1.0f+.087f*(2-abs(i));
        g.box(P(i*1.967,0,0),V{1.879f,2.f*h,1.11f},basalt,.063f);
        for(float s:{-1.f,1.f})g.box(P(i*1.967+.856f*s,0,0),V{.072f,2.23f*h,1.192f},brass);
        g.box(P(i*1.967,0,.56f),V{1.21f,.071f,.035f},lit(ice,.47));
    }
    return g;
}
struct Basilica{
    int pillar,vault,rose,lancet,tower[4],stone[3],finial,bridge;
    void buildBasilica(Cast& c){
        pillar=c.make("cluster pier",makePillar());vault=c.make("ribbed vault",makeVault());rose=c.make("rose window",makeWindow());
        lancet=c.make("glass",makeLancet());
        for(int j=0;j<3;j++){
            tower[j]=c.make("belfry "+std::to_string(j),makeTower(j));stone[j]=c.make("marble "+std::to_string(j),makeFloor(j));
        }
        finial=c.make("parapet",makeFinial());bridge=c.make("bridge",makeWatchCity());
        tower[3]=c.make("skyline",makeDistant());
    }
};
