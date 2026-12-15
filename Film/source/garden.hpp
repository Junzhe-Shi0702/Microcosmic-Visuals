#pragma once
#include "horology.hpp"
inline Geo makeRock(int seed){
    Geo g;int m=13,n=10;Random r{555u+unsigned(seed)};
    vector<V> pts;
    for(int j=0;j<=n;j++)for(int i=0;i<m;i++){
        float v=float(j)/n;
        float k=powf(sinf(piF*sat(v)*.91f),.58f)*r.f(.84f,1.12f);
        if(j==0||j==n)k=0;
        float y=1.2f*v-.94f+(j==0||j==n?0:r.s()*.058f);
        if(j>=7)y=.057f+v*.06f+r.s()*.029f;
        float a=tau*(float(i)+.22f*(j%2)+r.s()*.19f)/m;
        pts.push_back(spin(a)*k+Y*y);
    }
    for(int j=0;j<n;j++)for(int i=0;i<m;i++){
        int a=j*m+i,b=j*m+(i+1)%m;
        V p=pts[a],q=pts[b],u=pts[a+m],v=pts[b+m];
        Paint mat=j>6?Paint(rgb(0x345034),.85,0,0,Rock):Paint(rgb(0x535566),.67,.126,0,Rock);
        g.facet(p,q,u,mat.shade(r.f(.54,1.24)),p);
        g.facet(q,v,u,mat.shade(r.f(.64,1.14)),u);
    }
    return g;
}
inline Geo makeGrass(int kind){
    Geo g;Random gen{unsigned(kind)+131};
    for(int j=0;j<50;j++){
        float v=gen.f(.36f,1.24f);
        T t=RY(gen.f(0,tau))*P(0,0,gen.f(.03,.72));
        float lean=gen.f(.23,.9),w=gen.f(.019,.061);
        Paint p=Paint(mix(rgb(0x245327),rgb(0xb8c139),gen.f()),.53,0,0,Leaf);
        if(kind)p=Paint(mix(rgb(0x136548),rgb(0x4adbb1),gen.f()),.41,.24,.13,Leaf);
        g.patch([&](float a,float b){return t.pt(V{(b*2-1)*w*(1-a),a*v*(1-.66f*a*lean),a*a*lean*.68f});},3,1,p);
        if(j%6==0){
            V q=t.pt(V{0,v,lean*.27f});
            g.rod(t.p,q,.006,p,4);g.bead(q,.028f,lit(kind?ice:sun,.87f),6,4);
        }
    }
    return g;
}
inline Geo makeFern(int kind){
    Geo g;Random r{919u+unsigned(kind)};
    auto stem=[&](float u){return Y*(1.17f*sinf(u*2.15f))+X*(.16f*u+.82f*sq(u));};
    Paint base=Paint(kind?rgb(0xdcb948):rgb(0x33723a),.56,.041f,0,Leaf);
    g.curve(stem,.018,base,23,5,.14);
    for(int j=0;j<12;j++)for(float side:{-1.f,1.f}){
        float u=.17f+.062f*j+(side<0?.021f:0);
        float l=(.09f+.43f*powf(sinf((u+.11f)*piF),.75f))*(1-.22f*u);
        V a=stem(u);V dir=unit(stem(u+.04f)-stem(u));
        V n=cross(dir,Z);
        auto p=[&](float s,float w){
            float c=w*2-1;
            return a+l*(Z*side*s+dir*s*.41f+Y*(.17f*sinf(piF*s)-.156f*s*s)+sinf(piF*s)*(.144f*c*dir+.046f*fabsf(c)*n));
        };
        g.patch(p,6,2,base.shade(r.f(.58f,1.42f)));
    }
    return g;
}
inline Geo makeIvy(int kind){
    Geo g;
    Paint stem{rgb(0x574226),.74,.07,0,Rock};Random r{unsigned(kind)+81};
    float a=r.f(0,tau);
    auto path=[a](float u){return V{.17f*sinf(u*8.1f+a)+.06f*cosf(14.7f*u),-4.8f*u,.17f*cosf(7.9f*u+a)+.014f*sinf(16*u)};};
    g.curve(path,.024,stem,44,5,.12);
    for(int j=0;j<47;j++){
        float z=(j+r.f())/47;
        T t=P(path(z))*RY(j*2.402f+a)*RX(r.f(-.48,.34))*RZ(r.s()*.48f)*S(r.f(.102f,.253f)*(1-.59f*z));
        V shade=mix(rgb(0x144535),rgb(0x77a634),r.f());
        g.patch([&](float u,float w){
            float q=w*2-1,shape=sinf(powf(u,.61f)*piF);
            return t.pt(V{q*shape*.58f,-.83f*u+.14f*shape*(1-q*q),.58f*u+.31f*shape});
        },5,3,Paint(shade,.52,.1,0,Leaf));
        if(j%8==0)g.bead(t.pt(V{.1,-.46,.54}),.026,lit(sun,1.35),6,4);
    }
    return g;
}
inline V petalPos(float u,float w,float variant){
    float x=2*w-1,shape=powf(std::max(0.f,sinf(powf(u,1.31f)*piF)),.69f);
    float edge=x*(.034f+shape*(.26f+.09f*variant));
    float lift=.25f*u-.37f*u*u+.27f*shape+.17f*shape*sq(x)+.033f*sinf(w*piF*5)*u*u;
    return V{edge,lift,u-.084f*sq(x)*u};
}
inline Geo makePetal(int variant){
    Geo g;
    Paint skin{variant?rgb(0xff729a):rgb(0xfff0ce),.32,.051,.109,Petal};
    auto at=[&](float u,float w){return petalPos(u,w,variant);};
    g.patch(at,24,14,skin);
    for(float q:{0.f,.22f,.50f,.78f,1.f})g.curve([&](float u){return at(u,q)+Y*.004f;},q==.5f?.004f:.002f,q==0||q==1?pale:gold.shade(.59f),16,4,.17);
    return g;
}
inline Geo makeFlower(int variant){
    Geo g;
    for(int i=0;i<10;i++){
        T t=RY(i*2.4f)*RX(-.28f-.12f*(i%3))*S(1-i*.037f);
        auto at=[&](float u,float w){return t.pt(petalPos(u,w,1));};
        g.patch(at,6,4,Paint(variant?rgb(0xf4547e):rgb(0xffefe0),.36,.1,.23f,Petal));
    }
    g.ball(P(0,.19,0)*S(.29,.18,.29),lit(sun,.77),10,5);return g;
}
inline Geo makeStamen(){
    Geo g;
    Random r{111};g.ball(P(0,.15,0)*S(.221,.164,.221),brass,20,12);
    for(int j=0;j<74;j++){
        float u=j/74.f,a=j*2.39996f,b=sqrtf(u)*.41f,h=.58f-.26f*u+r.f(-.04,.065);
        auto at=[&](float k){return Y*h*k+spin(a)*b*k*(.61f+.39f*k);};
        g.curve(at,.009,gold,6,5,.63);
        g.ball(P(at(1))*RY(-a)*RZ(.27f+.43f*u)*S(.018,.037,.022),lit(j%4?sun:pearl,1.3f),8,4);
    }
    return g;
}
inline Geo makeBranch(int variant){
    Geo g;Random gen{9271u+unsigned(variant)};
    Paint bark=Paint(rgb(0x62432c),.65,.27,0,Rock);
    auto twig=[&](auto&& self,V p,V d,float l,float r,int steps)->void{
        V side=gen.dir();
        V mid=p+l*(.39f*d+.128f*side);
        V end=p+l*(d+side*.25f);
        g.wire({p,mid,end},r,bark,steps>1?7:4,.61);
        if(steps>1)g.wire({p+Z*r,mid+Z*.82f*r,end+Z*.59f*r},r*.086,lit(sun,.74),4,.61);
        if(steps>0){
            int n=steps==1?2:3;
            for(int j=0;j<n;j++){
                V dir=unit(d*.77f+gen.dir()*.85f+Y*.19f);
                self(self,j==0?mid:end,dir,l*gen.f(.53f,.8f),r*(j==2?.56f:.68f),steps-1);
            }
        }else {
            for(int k=0;k<7;k++){
                V o=mix(mid,end,gen.f())+gen.dir()*.097f;
                T tr=P(o)*RY(gen.f()*tau)*RX(gen.s()*1.35f)*S(gen.f(.074f,.22f));
                V tone=mix(rgb(0x22906f),rgb(0xbec24c),gen.f());
                if(variant)tone=mix(rgb(0xca3927),rgb(0xffbe4b),gen.f());
                g.patch([&](float u,float w){
                    return tr.pt(V{(w-.5f)*.66f*sinf(u*piF),.16f*sinf(u*piF)+.035f*fabsf(w-.5f),u});
                },3,2,Paint(tone,.44,.26,.24,Leaf));
                if(k==0)g.bead(o,.029f,lit(variant?sun:mint,2.4f),5,3);
            }
        }
    };
    twig(twig,O,unit(V{.12f,1,0}),1.52f,.146f,4);
    return g;
}
inline Geo makeRoot(){
    Geo g;Random r{337};
    for(int j=0;j<13;j++){
        float a=j*2.4f,rad=r.f(.38f,.69f),w=r.f(.16f,.42f);
        auto curve=[=](float u){
            return spin(a+.94f*u+.25f*sinf(u*9+a))*(rad+.11f*cosf(6*u+a)+1.5f*powf(1-u,5.f)+sq(u)*.597f)+Y*u*4.71f+X*.44f*sinf(u*5.2f);
        };
        g.curve(curve,w,Paint(rgb(0x6c4226),.51,.28,0,Rock),28,7,.26);
        g.curve([&](float u){return curve(u)+w*(1-.76f*u)*spin(a+.96f*u);},.028f,lit(sun,1.18f),22,5,.38f);
    }
    return g;
}
inline Geo makePool(){
    Geo g;g.plane(V{-112,0,-112},V{112,0,-112},V{112,0,112},V{-112,0,112},Y,Paint(rgb(0x195e87),.17,.71,1.01,Water));
    return g;
}
struct Garden{
    int rock[3],brush[2],fern[2],ivy[2],petal[2],flowerlet[2],branch[2],root,stamen,water;
    void buildGarden(Cast& c){
        for(int j=0;j<3;j++)rock[j]=c.make("island "+std::to_string(j),makeRock(j));
        for(int j=0;j<2;j++){
            string n=std::to_string(j);
            brush[j]=c.make("grass "+n,makeGrass(j));fern[j]=c.make("fern "+n,makeFern(j));
            ivy[j]=c.make("ivy "+n,makeIvy(j));petal[j]=c.make("petal "+n,makePetal(j));
            flowerlet[j]=c.make("blossom "+n,makeFlower(j));branch[j]=c.make("bough "+n,makeBranch(j));
        }
        root=c.make("twisting trunk",makeRoot());stamen=c.make("pistil",makeStamen());water=c.make("~pond",makePool());
    }
};
