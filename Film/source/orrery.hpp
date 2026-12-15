#pragma once
#include "world.hpp"
// 上半部的机芯和下半部的天体同属这一套零件。环带按实际三维深度绕行。
inline Geo makeBand(){
    Geo g;
    for(auto x:vector<V2>{{1.237f,1.384f},{1.416f,1.576f},{1.619f,1.911f},{1.932f,2.298f},{2.352f,2.384f}})
        g.ring({},x.x,x.y,.0007f,Paint(rgb(0xffd797),.57,.21,.54f,Rings),256);
    for(float x:{1.381f,1.452f,1.713f,1.887f,2.32f,2.448f})g.torus({},x,.0027,lit(pearl,.89f),230,4);
    return g;
}
inline Geo makeFacade(int k){
    Geo g;
    Random r{unsigned(k)+82};
    Paint dark=Paint(rgb(0x1e2737),.331,.65,0,Alloy);
    g.box({},W,dark,.021);
    for(int j=0;j<5;j++){
        T tr=j<4?RY(piF*.5f*j)*P(0,0,.507):RX(-piF*.5f)*P(0,0,.507);
        for(int i=0;i<4;i++){
            T q=tr*RZ(i*piF*.5f);
            g.box(q*P(0,.432,.0),V{.878,.078,.066},k==0?iron:brass);
            g.box(q*P(.25f,.432,.033),V{.213,.012,.006},lit(k?sun:ice,1.2));
        }
        for(int x=-1;x<=1;x++)for(int y=-2;y<=2;y++){
            T b=tr*P(.243f*x,.141f*y,0);
            g.box(b,V{.216,.118,r.f(.024,.12)},r.f()<.54f?iron:dark);
            if(r.f()<.376f)g.box(b*P(0,0,.067f),V{r.f(.037,.18),.016,.013},lit(k?sun:ice,r.f(.46,1.64)));
        }
    }
    return g;
}
inline Geo makeKey(int bit){
    Geo g;
    if(!bit){
        g.box(P(0,-.043,0),V{.178,.137,1.14},ebon,.014f);
        g.box(P(0,.012f,.051f),V{.174,.073,1.064},Paint(rgb(0xf3e6cf),.259,.14,.047,KeyIvory),.011);
        g.box(P(0,-.013f,.562f),V{.163,.081,.089},milk,.007f);
        g.box(P(0,.053f,.37f),V{.144,.006,.013},gold);
        lozenge(g,P(0,.054f,.419f)*RX(piF*.5f),.022,.046,.009,lit(ice,.65));
    }else{
        g.box(P(0,.068,-.179),V{.117,.152,.696},ebon,.017);
        g.box(P(0,.141,-.159),V{.086,.014,.549},iron,.004);
        g.box(P(0,.144,.082),V{.085,.012,.014},gold);
    }
    return g;
}
inline Geo makeIris(){
    Geo g;
    for(int j=0;j<12;j++){
        T tr=RZ(j*tau/12);
        auto f=[&](float u,float w){
            float a=.44f*u+.529f*w-.29f;
            return tr.pt(polar(a)*(.21f+.78f*u)+Z*(.031f*w+.037f*u));
        };
        g.patch(f,9,5,j%2?brass:iron);
        for(float w:{.085f,.17f,.93f})g.curve([&](float u){return f(u,w)+Z*.003f;},.0055,w>.5?pale:ebon,12,5);
        screw(g,tr*P(.72,.37,.065),.02,true);
    }
    return g;
}
inline Geo makeChalice(){
    Geo g;
    g.lathe(RX(-piF/2),{{.93,-.24},{1,-.21},{1,-.148},{.671,-.127},{.518,-.04},{.238,.24},{.185,.371},{.274,.427},{.287,.54},{.218,.61},{.58,.926},{.71,1.03},{.694,1.112},{.191,1.079}},brass,32);
    for(float h:{-.17f,.45f,.56f,1.06f})band(g,{},h,0,h<0?1.02f:h>1?.741f:.31f,.054,gold,32);
    for(int j=0;j<10;j++){
        T a=RY(tau*j/10);
        g.curve([&](float u){return a.pt(V{0,.54f+.78f*u,.21f+.62f*sinf(1.71f*u)});},.036f,pale,14,5,.16);
        g.bead(a.pt(V{0,1.311,.827}),.051,gem(ice,1.9));
    }
    return g;
}
inline Geo makeAurora(){
    Geo g;
    auto ribbon=[](float u,float w){
        float a=u*tau;
        return V{(u-.5f)*17.f,.368f*sinf(2*a)-.54f*cosf(.52f*a)+w*.163f,1.3f*cosf(a)+w*.48f};
    };
    g.patch(ribbon,212,4,Paint(rgb(0x61ffdd),.17,.47f,1.36f,PrismFilm));
    for(float k:{-.06f,1.f,1.32f,2.33f})g.curve([&](float u){return ribbon(u,k);},.009f,lit(k>1?sun:ice,1.7),144,5,.23);
    return g;
}
struct Orrery:World{
    int keyWhite,keyBlack,planet,star,rings,facade[2],iris,cradle,ribbon,genome,comet,wingShard;
    Orrery(){
        keyWhite=cast.make("ivory",makeKey(0));keyBlack=cast.make("ebony",makeKey(1));
        Geo p;p.ball({},Paint(W,.78,.04,.73,Planet),104,64);planet=cast.make("satellite",std::move(p));
        Geo h;h.ball({},Paint(W,.63,.11,1.67f,Incandescent),92,56);star=cast.make("sun",std::move(h));
        rings=cast.make("rings",makeBand());facade[0]=cast.make("machine",makeFacade(0));facade[1]=cast.make("gold wall",makeFacade(1));
        iris=cast.make("shutter",makeIris());cradle=cast.make("chalice",makeChalice());ribbon=cast.make("ribbon",makeAurora());
        Geo v;
        v.ball({},Paint(W,.156f,.534f,1.11f,PrismFilm),14,8);genome=cast.make("spore",std::move(v));
        Geo m;m.ball({},Paint(W,.17f,.38f,2.5f,Core),19,11);comet=cast.make("~meteor",std::move(m));
        Geo u;
        u.extrude({{0,-.071},{.5f,-.132f},{1.f,0},{.44f,.145f},{0,.076f}},T{},.054,iron);
        u.box(P(.393f,0,.031),V{.72,.051,.012},gold);
        lozenge(u,P(.69f,0,.047)*RZ(-piF/2),.051,.211,.017,lit(ice,1.6));
        wingShard=cast.make("scale",std::move(u));
    }
    void planets(T tr,float angle,V color,float energy,float inclination,bool satellites=true){
        cast.show(planet,tr*RY(angle),color,energy);
        T ring=tr*RZ(inclination)*RX(1.31f+.09f*sinf(angle));
        cast.show(rings,ring*RZ(angle),W,energy);
        Random r{734};
        for(int j=0;j<245;j++){
            float theta=r.f(0,tau),d=r.f(1.3f,2.44f),z=r.s()*.037f;
            T p=ring*RZ(theta+angle*(3.3f-d))*P(d,0,z);
            float size=.0013f+powf(r.f(),5)*.017f;
            cast.show(shard[j%4],p*RY(j+angle)*S(size),W,energy*.76);
        }
        if(satellites){
            T p=ring*RZ(angle*.6f+.37f)*P(2.63,0,.32);
            cast.show(planet,p*S(.18f),V{.41,.37,.35},.53f*energy);
            cast.show(halo,ring*S(2.64f),sun,.31f*energy);
            cast.show(planet,ring*RZ(angle*1.34f-1.09f)*P(1.28,0,-.04)*S(.091f),ice,.89f*energy);
        }
    }
    void keys(T tr,float pos,float curl,float fire,int n=64,const vector<float>* presses=nullptr){
        for(int j=0;j<n;j++){
            float x=j-n*.5f;
            float v=(j-pos),arc=curl*x*.103f;
            float light=presses?(*presses)[2*j]:0,dark=presses?(*presses)[2*j+1]:0;
            float rolling=presses?std::max(light,dark):sq(sat(1-fabsf(v)*.49f));
            float lag=sinf(j*.47f+t*6.8f);
            float w=rolling*.67f+audio.tone*sq(sat(1-fabsf(lag*1.55f)))*.11f;
            if(presses)w=.79f*light;
            V a=fabsf(curl)>.001f?V{sinf(arc)*1.83f/curl,x*.025f*curl,(cosf(arc)-1)*1.83f/curl}:X*(x*.189f);
            T u=tr*P(a)*RY(arc)*P(0,-.063f*w,0)*RX(w*.28f);
            cast.show(keyWhite,u,W,.31f+fire*(presses?light*1.4f:rolling*3.4f));
            if(j%7!=2&&j%7!=6){
                T black=presses?tr*P(a)*RY(arc)*P(.09f,-.063f*dark,0)*RX(dark*.26f):u*P(.09,0,0);
                cast.show(keyBlack,black,W,1+2.26f*dark);
                if(dark>.01f)cast.show(spark,black*P(0,.147f,.10f)*S(.076f,.014f,.061f),ice,2.13f*dark);
            }
            if(presses&&dark>light)u=u*P(.09f,.081f,-.18f);
            if(rolling>.01f){
                cast.show(spark,u*P(0,.031f,.611)*S(.131f,.041f,.009f),ice,fire*rolling*2.6f);
                cast.show(bar,u*P(0,.26f*rolling,-.63)*S(.041f,.67f*rolling,.024f));
            }
        }
    }
    template<class Fn>void trail(Fn path,float head,float lag,float r,V tint,float energy,int n=48,int rails=1){
        for(int j=0;j<rails;j++){
            float a=tau*j/rails;
            auto at=[&](float x){
                float h=head-lag*x;
                V p=path(h);
                if(rails==1)return p;
                V tangent=unit(path(h+.0013f)-path(h-.0013f));
                return p+face(tangent).v(polar(a+5.63f*x))*(r*(2.2f+x*5));
            };
            V p=at(0);
            for(int k=1;k<=n;k++){
                float u=float(k)/n;
                V q=at(u);
                float rad=(1-.92f*u)*r;
                if(len(q-p)>.00001f)cast.show(rod,between(p,q,rad),j==1?pearl:tint,energy*(1-u),0,0,0,7);
                p=q;
            }
        }
    }
    void helix(T tr,float t,float elongate,float power,float burst,int n=78,float hz=.246f,bool flying=false,bool unzip=false){
        auto pos=[&](int strand,float j){
            float u=j-n*.5f;
            float a=t+piF*strand+u*hz;
            V base=X*(1.36f*sinf(u*.056f+t*.48f))+Y*u*.224f+Z*cosf(u*.064f);
            if(flying)base*=V{.19,1,.21};
            float flare=1.67f*sq(sinf(u*.11f));
            if(unzip)flare+=.86f*expf(-sq((u-4.f)*.077f));
            return base+spin(a)*((flying?1.69f:1.24f)+burst*flare);
        };
        for(int j=0;j<n;j++){
            float a=j/float(n);
            if(a>elongate)break;
            float wave=expf(-sq((a-frac(t*.17f))/.081f));
            float k=power*(.72f+wave*2.08f);
            V p=pos(0,j),q=pos(1,j);
            V m=mix(p,q,.5f);
            // 过镜前解锁横档。光沿每个接头侧边凹槽流动。
            float distance=s.eye.z-tr.pt(m).z;
            float part=flying?1.f-sm(1.38f,7.47f,distance):unzip?sm(.012f,1.31f,burst):0.f;
            if(j%2==0)for(int strand=0;strand<2;strand++){
                V root=strand?q:p;
                V tip=mix(root,m,.986f-part*.69f);
                V col=(j%4==0)^strand?ice:violet;
                float d=len(root-tip);
                T post=tr*P(root)*face(tip-root);
                cast.show(bar,post*P(0,0,.53f*d)*S(.051f,.052f,.88f*d),W);
                cast.show(coreBox,post*P(0,0,.578f*d)*S(.088f,.092f,.564f*d),col,k*.56f);
                cast.show(rod,post*P(.043f,0,.578f*d)*S(.009f,.009f,.557f*d),W,k*.59f);
                cast.show(genome,post*P(0,0,d)*S(.052f,.052f,.031f),col,k*.76f);
                if(j%4==0)cast.show(bar,post*P(0,0,.32f*d)*S(.107f,.11f,.053f),W);
            }
            for(int strand=0;strand<2;strand++){
                V p=pos(strand,j),q=pos(strand,j+1);
                float scale=.124f+.036f*wave;
                V outward=unit(p-m),axis=unit(q-p);
                V z=unit(cross(axis,outward));
                V tone=strand?ice:mix(violet,pink,.38f);
                cast.show(genome,tr*P(p)*S(scale),tone,k*.69f);
                cast.show(rod,tr*between(p,q,.029f),tone,k);
                for(float d:{-1.f,1.f}){
                    V a0=p+z*(d*.098f);
                    V a1=pos(strand,j+2),v=unit(q-pos(1-strand,j+1));
                    V z1=unit(cross(a1-q,v));
                    V b0=q+z1*(d*.098f);
                    cast.show(bar,tr*between(a0,b0)*S(.014f,.019f,1.02f),W);
                }
                if(j%2==0){
                    T mount=tr*P(p)*face(outward);
                    cast.show(halo,mount*S(.152f),pearl,k*2);
                    cast.show(coreBox,mount*P(0,0,.167f)*S(.042f,.043f,.105f),sun,k);
                    cast.show(dust,mount*P(0,0,.237f)*S(.034f),pearl,k);
                    float phi=(j+strand)*1.68f;
                    V v0=p+outward*.242f;
                    V v1=p+outward*(.47f+.28f*rnd(j+127*strand))+z*.28f*sinf(phi)+axis*.09f*cosf(phi);
                    cast.show(rod,tr*between(v0,v1,.0052f),pearl,.53f*k);
                    cast.show(orb,tr*P(v1)*S(.031f+.039f*rnd(j+17*strand)),tone,.82f*k);
                }
                if((j+strand)%3==0)cast.show(shard[(j+strand)%5],tr*P(p+outward*.428f)*rot(a*14,t*.43f,j)*S(.21f),W,k*.56f);
            }
        }
    }
    void machine(T xf,float z,float flow,float energy,int mode=0,int seed=334){
        Random r{unsigned(seed)};
        for(int j=0;j<18;j++){
            float depth=z-4*j;
            float width=r.f(4.3f,7.1f);
            for(int side:{-1,1}){
                for(int i=0;i<4;i++){
                    float h=(i-1.5f)*3.25f;
                    float d=r.f(.77f,2.81f),v=(side==1?.35f:1.13f);
                    T p=xf*P(side*(width+1.12f+sin(j*.68f+flow*.052f)),h,depth);
                    float hit=expf(-sq((flow-4*j-v)*.33f));
                    cast.show(facade[mode],p*P(-side*hit*.74f,0,0)*S(d,2.99,3.67),W,energy*(.4f+hit*2.8f));
                    cast.show(spark,p*P(-side*(d*.56f+.14f),-1.37f,0)*S(.071,.057,3.91),mode?sun:ice,energy*(hit*3.31f+.64f));
                    if(i==1||i==2){
                        int index=r.i(3);float rad=r.f(1.21f,2.94f);
                        cast.show(gear[index],p*P(-side*(d*.63f+1.44f),.27,0)*RY(piF*.5f)*RZ(side*(j+flow*.061f))*S(rad),W,energy);
                    }
                }
                for(int k=0;k<3;k++){
                    T p=xf*P(side*(3.51f+.37f*k),-2.87f-.18f*k,depth);
                    cast.show(bar,p*S(.087,.087,4.01));
                }
            }
        }
    }
    void feathers(T xf,int count,float sweep,float progress,float radius,float strength,float spread=1){
        for(int i=0;i<count;i++){
            float u=float(i)/count,a=tau*u*spread;
            float k=sm(u-.021f,u+.056f,progress);
            if(k<=.01f)continue;
            float open=.48f+.36f*sinf(a*3+sweep);
            T p=xf*RZ(a+sweep*.12f)*P(radius,0,0)*RY(.085f+.31f*sinf(a*2+sweep))*RZ(open)*RX(.51f);
            cast.show(wingShard,p*S(k*radius*(1+.28f*cosf(a*7+sweep))),W,strength*(.62f+open*.81f));
        }
    }
    void corona(T tr,int n,float radius,float k,float intensity,V color,unsigned seed=119){
        Random r{seed};for(int i=0;i<n;i++){
            float v=r.f(),l=radius*(.18f+1.63f*v*v);
            float h=k*r.f(.15,1.66);
            float a=tau*i/n;
            T p=tr*RZ(a)*P(0,radius+l*.5f,r.s()*radius*.043f)*RX(.26f*r.s());
            cast.show(beam,p*S(h,l,h),i%7?color:pearl,intensity*(.16f+v));
        }
    }
};
