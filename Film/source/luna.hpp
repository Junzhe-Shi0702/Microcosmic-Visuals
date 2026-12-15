#pragma once
#include "horology.hpp"
// 月蛾正面朝向 +Z，头部朝 +Y。前翅与长尾后翅各有单独的翼根。
inline V cubic(V a,V b,V c,V d,float t){return (1-t)*(1-t)*(1-t)*a+3*(1-t)*(1-t)*t*b+3*(1-t)*t*t*c+t*t*t*d;}
inline V wingPoint(int part,float u,float w){
    V root=part?V{.055,-.127,.0}:V{.067,.16,0};
    V top,base;
    if(part==0){
        top=cubic(root,V{.455,1.13,.16},V{1.405,1.028,.11},V{1.887,1.388,.0},u);
        base=cubic(root-Y*.245f,V{.39,-.474,.0},V{1.477,-.356,.1},V{1.482,-.194,.0},u);
    }else{
        top=cubic(root+Y*.185f,V{.645,.121,.0},V{1.628,.195,.03},V{1.446,-.519,0},u);
        base=cubic(root-Y*.05f,V{.12,-.82,.0},V{.257,-1.175,.09},V{.496,-1.033,0},u);
    }
    float lip=powf(u,3.35f);
    float scallop=sq(sinf(w*piF*(part?7:9)));
    V q=mix(base,top,w);
    if(!part){
        q+=V{.115f*sq(sinf(w*piF))-.067f*scallop,-.13f*sinf(piF*w)+.028f*scallop,0}*lip;
    }else{
        q+=V{.32f*sinf(w*piF)-.071f*scallop,-.331f*sinf(w*piF)+.061f*scallop,0}*lip;
    }
    q.z+=.105f*sinf(u*piF)+.073f*sinf(w*piF)*u+.011f*cosf(w*tau*(part?7:9))*u+(part?-.122f:.03f);
    return q;
}
inline Geo makeWing(int part,int lod){
    Geo g;auto f=[=](float u,float w){return wingPoint(part,u,w);};
    Paint face=Paint(part?rgb(0x6250fe):rgb(0x1bbadb),.24,.54,1.08f,Wing);
    int cells=part?7:9;
    g.patch(f,lod?5:24,lod?cells*2:cells*8,face,float(part));
    if(!lod){
        for(int i=0;i<=cells;i++){
            float w=float(i)/cells;
            g.curve([&](float u){return f(u,w+.031f*sinf(u*piF)*sinf(w*tau))+Z*.012f;},(i==0||i==cells)?.024f:.011f,i==0||i==cells?gold:pale,21,6,.41f);
            if(i>0){
                float c=w-.5f/cells;
                auto at=[&](float u){return f(u,c)+Z*.015f;};
                g.curve([&](float u){return at(.48f+.38f*u);},.0037f,lit(ice,1.8),9,4,.5);
                g.bead(at(.888f),.018f,gold,8,5);
                g.bead(at(.89f)+Z*.01f,.0115f,lit(pearl,2.9f),7,5);
                for(int s:{-1,1})g.curve([&](float u){
                    return f(.48f+.49f*u,c+.03f*s*sinf(piF*u)*u)+Z*.016f;
                },.0044f,gold,17,4,.2);
            }
        }
        g.curve([&](float w){return f(1,w);},.0135f,pale,cells*10,7);
        g.curve([&](float w){return f(.853f-.033f*sq(sinf(w*piF*cells)),w)+Z*.018f;},.008f,gold,cells*9,5);
        g.curve([&](float w){return f(.967f,w)+Z*.013f;},.005f,lit(sun,.78),cells*8,5);
        T socket=P(f(.652,.49f)+Z*.043f)*S(part?.79f:1.f);
        g.ring(socket,.168,.194,.014,ebon,48);
        for(float r:{.126f,.169f,.192f})g.torus(socket*P(0,0,.012f),r,.0065f,pale,52,5);
        g.ball(socket*S(.154,.154,.042),Paint(rgb(0x162344),.21,.71,.3,Opal),28,12);
        for(int i=0;i<8;i++){
            T k=socket*RZ(i*piF/4);
            lozenge(g,k*P(0,.114,.038),.014,.042,.012,pale);
            g.bead(k.pt(Y*.184f+Z*.023f),.009,lit(ice,1.8f),6,4);
        }
        jewel(g,socket*P(0,0,.042f),.078,.044,gem(part?pink:ice,2.32),10);
        for(int j=0;j<11;j++){
            float v=(j+.5f)/11;
            g.curve([&](float u){return f(.05f+.41f*u,v+.032f*sinf(u*6.8f))+Z*.028f;},.009f,j%3?brass:pale,12,5,.08);
        }
    }
    if(part)for(int j=0;j<(lod?1:2);j++){
        V start=f(.924f,j?.31f:.109f);
        auto trail=[=](float u,float w){
            V a=cubic(start,start+V{.08,-.481,.03},V{.88f+j*.34f,-1.65f+j*.16f,.15f},V{.41f+j*.45f,-2.f+j*.44f,.36f},u);
            return a+(w-.5f)*(.032f+.117f*sq(cosf(4.05f*u)))*(X+.34f*u*Z);
        };
        g.patch(trail,lod?8:29,lod?1:5,Paint(ice,.32,.53,.95f,Fabric));
        if(!lod){
            for(float w:{0.f,1.f})g.curve([&](float u){return trail(u,w);},.009,pale,24,5,.25);
            g.curve([&](float u){return trail(u,.5f)+Z*.013f;},.007,lit(mint,2.f),25,5,.15);
        }
    }
    return g;
}
inline Geo makeThorax(int lod){
    Geo g;
    if(lod){
        g.ball(S(.075,.53,.09),gold.light(.54f),7,5);
        return g;
    }
    g.ball(P(0,.116,.0)*S(.16f,.213f,.11f),ebon,28,16);
    for(int j=0;j<8;j++){
        float a=j/8.f;
        T t=P(0,-.107f-.077f*j,-sq(a)*.081f)*RX(piF*.5f+.27f*a);
        float r=.107f-.069f*a;
        g.lathe(t,{{r*.71f,-.055f},{r,-.02f},{r,.023f},{r*.72f,.062f}},j%2?brass:gold,18);
        g.torus(t*P(0,0,.009),r,.006,pale,18,5);
        g.bead(t.pt(Y*r),.024f-a*.013f,lit(ice,1.22f));
    }
    g.ball(P(0,.324,.006)*S(.124,.111,.093),brass,22,16);
    for(float s:{-1.f,1.f}){
        g.ball(P(.087f*s,.351,.061)*S(.055f,.073f,.051f),gem(ice,1.6),22,14);
        auto feather=[=](float u){return cubic(V{.036f*s,.372,.044},V{.27f*s,.898,.18},V{.495f*s,.82,.07},V{.56f*s,1.034,.1},u);};
        g.curve(feather,.013,pale,31,6,.15);
        for(int i=0;i<21;i++){
            float u=.096f+.881f*i/21;
            V p=feather(u);V q=feather(u+.07f)+V{-.085f*s,.087,0}*sinf(u*piF);
            g.rod(p,q,.0055,pale,5,.06);
            g.rod(p,feather(u+.027f)+V{.047f*s,.001,.02}*sinf(u*piF),.004,brass,4,.12);
        }
        g.bead(feather(1),.017,lit(sun,2));
        for(int j=0;j<3;j++){
            float y=.16f-.11f*j;
            g.curve([=](float u){return cubic(V{.04f*s,y,-.047},V{.191f*s,y+.09f,-.16},V{.263f*s,y-.163f,-.118},V{.19f*s,y-.286f,.017},u);},.014f,brass,15,5,.17f);
        }
    }
    g.ring(P(0,.116,.09),.099,.133,.047,gold,42,.008);
    g.torus(P(0,.116,.111),.112,.0055,lit(sun,1.2),40,5);
    jewel(g,P(0,.116,.11),.096,.061,gem(ice,2.5),12);
    return g;
}
struct Luna{
    int wing[2][2],body[2];
    void buildLuna(Cast& c){
        for(int l=0;l<2;l++){
            body[l]=c.make(l?"~far moth":"thorax",makeThorax(l));
            for(int j=0;j<2;j++)wing[l][j]=c.make(string(l?"~swift ":"filigree ")+(j?"hindwing":"forewing"),makeWing(j,l));
        }
    }
    void moth(Cast& c,T t,float phase,float spread=1,float warm=0,float power=1,int lod=0,float tide=0){
        c.show(body[lod],t,W,power);
        float lift=sinf(phase),lag=sinf(phase-.64f);
        for(float side:{-1.f,1.f})for(int j=0;j<2;j++){
            float alpha=mix(1.49f,.21f+(j?.48f*lag:.69f*lift)+.071f*sinf(phase*2.0f)*side,spread);
            T h=t*S(side,1,1)*RY(-alpha)*RZ((j?.029f:.052f)*lag+.043f*lift);
            V color=mix(W,V{1.51f,.72f,.39f},warm);
            c.show(wing[lod][j],h,color,power,warm*.49f+.035f*side,j,tide+(j?.12f:0.f));
        }
    }
};
