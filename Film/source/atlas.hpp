#pragma once
#include "luna.hpp"
// 星仪的赤道圈、经圈和交错刻度会各自打开。三维导光棱的两端镶有黑曜石。
inline Geo makeMeridian(){
    Geo g;
    g.ring({},.949f,.996f,.042f,brass,192,.004f);
    for(float r:{.944f,.989f,1.006f})g.torus({},r,.0056f,pale,144,5);
    g.torus(P(0,0,.022f),.966f,.0027f,lit(sun,1.39f),180,5);
    for(int i=0;i<120;i++){
        bool major=i%5==0;
        T p=RZ(i*tau/120);
        g.box(p*P(.972,0,.023),V{major?.046f:.023f,.006,.004},major?ebon:gold);
        if(major){
            lozenge(g,p*P(.932f,0,0)*RZ(piF*.5f),.014f,.051f,.013f,gold);
            if(i%20==0){
                T cuff=p*P(.986f,0,.017);
                g.torus(cuff,.043f,.008f,pale,24,5);
                g.ball(cuff*S(.034,.034,.026),gem(ice,2.4),11,7);
            }
        }
    }
    return g;
}
inline Geo makePointer(){
    Geo g;
    auto p=[](float u,float v){return V{u,(v-.5f)*(.118f+.123f*sinf(piF*u))*powf(std::max(.0f,1-u),.52f),.043f*sinf(piF*u)*sinf(piF*v)};};
    g.patch(p,36,11,Paint(rgb(0x1b376d),.19,.63,.7f,PrismFilm));
    for(float w:{0.f,.273f,.5f,.727f,1.f}){
        g.curve([&](float u){return p(u,w);},w==.5f?.007f:.0037f,w==.5?lit(ice,2.3):gold,32,6,.22f);
    }
    for(int j:{-1,1}){
        g.curve([&](float u){return p(.14f+u*.84f,.5f+.445f*j*sinf(2.8f*u));},.0044f,pale,31,5,.37f);
    }
    for(int j=0;j<4;j++){
        float u=.12f+j*.18f;
        g.bead(p(u,.5f)+Z*.01f,.018f-.0024f*j,j%2?ebon:gem(sun,.72f),8,6);
    }
    return g;
}
inline Geo makeVane(){
    Geo g;
    for(int i=0;i<4;i++){
        T m=RZ(i*.5f*piF);
        lozenge(g,m*P(0,.29f,0),.117f,.67f,.093f,gold);
        lozenge(g,m*P(0,.28f,.057f),.083f,.66f,.053f,lit(pearl,1.72f));
        g.rod(m.pt(Y*.53f),m.pt(Y*1.49f),.017f,lit(W,2.3f),4,.04f);
    }
    g.ball(S(.236f),Paint(W,.21,.31,3.93f,Core),13,8);
    return g;
}
inline Geo makeLotusNeedle(){
    Geo g;
    auto f=[](float u,float v){
        float w=v-.5f;
        return V{.4f*w*powf(std::max(0.f,sinf(piF*u)),.68f),1.31f*u,.29f*u+.863f*u*u+.147f*w*w+.043f*sinf(u*3*piF)};
    };
    g.patch(f,27,13,Paint(rgb(0x94dbff),.194f,.29f,.76f,PrismFilm));
    for(float v:{0.f,.19f,.50f,.81f,1.f}){
        g.curve([&](float u){return f(u,v);},v==.5?.014f:.009f,v==.5?lit(sun,2.07):gold,25,5,.24);
    }
    for(int i=1;i<=5;i++)
        g.bead(f(i*.136f,.5f)+Z*.015f,.027f-.0021f*i,i%2?ebon:gem(ice,1.56f),8,5);
    return g;
}
// 珐琅钟莲。两侧起翘，轴线嵌入金脊，花尖和花根各有独立镶座。
inline Geo makeCloisonne(){
    Geo g;
    auto curve=[](float u,float v){
        float h=v*2-1;
        float cut=powf(std::max(0.f,sinf(piF*u)),.76f);
        float w=(.36f+.15f*u)*cut+.013f*(1-u);
        float arch=.41f*u+.61f*u*u+.047f*sinf(2*piF*u);
        float basin=.18f*h*h*cut+.061f*cut*expf(-32*h*h);
        return V{w*h,1.43f*u+.081f*sq(h)*cut,arch+basin};
    };
    g.patch(curve,48,25,Paint(W,.19f,.37f,.81f,30));
    for(float v:{0.f,.5f,1.f}){
        g.curve([&](float t){return curve(t,v);},v==.5f?.011f:.016f,v==.5f?pale:gold,48,6,.44f);
    }
    for(int j:{-1,1})for(float off:{.13f,.28f}){
        g.curve([&](float t){
            float u=.083f+t*.839f;
            return curve(u,.5f+j*(.065f+off*powf(std::max(0.f,sinf(piF*t)),1.13f)))+Z*.0091f;
        },.0049f,gold,36,5,.23f);
    }
    for(float u:{.22f,.79f}){
        T tr=P(curve(u,.5f)+Z*.011f)*RX(.33f+.46f*u);
        g.ball(tr*S(.041,.073,.036),brass,13,7);
        g.ball(tr*P(0,0,.018f)*S(.032,.061,.031),gem(ice,.93f),10,5);
    }
    g.ball(P(curve(1,.5f))*S(.024f),lit(sun,1.87f),8,5);
    return g;
}
struct Atlas {
    int enamel;
    int meridian,vane,leaflet,quasar,galaxy,accretion,blackPearl,lotusNeedle;
    void buildAtlas(Cast& c){
        meridian=c.make("celestial meridian",makeMeridian());
        vane=c.make("~four point glint",makeVane());
        leaflet=c.make("silver pointer",makePointer());
        lotusNeedle=c.make("lotus ray",makeLotusNeedle());enamel=c.make("enamel petal",makeCloisonne());
        Geo plane;
        plane.plane(V{-1,-1,0},V{1,-1,0},V{1,1,0},V{-1,1,0},Z,Paint(W,.71f,.01f,1,24));
        galaxy=c.make("~galactic dust",std::move(plane));
        Geo glass;glass.ball({},Paint(W,.12f,.42f,.75f,27),128,68);
        blackPearl=c.make("night pearl",std::move(glass));
        Geo disk;
        disk.ring({},.52f,2.77f,.00028f,Paint(W,.53f,.06f,.98f,28),220);
        accretion=c.make("~solar wind",std::move(disk));
        Geo fire;fire.ball({},Paint(W,.22f,.14f,1.36f,15),31,21);
        quasar=c.make("~pulsar",std::move(fire));
    }
};
