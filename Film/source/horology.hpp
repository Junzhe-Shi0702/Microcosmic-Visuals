#pragma once
#include "geometry.hpp"
// 机芯的所有装配面在局部 XY，表轴指向 +Z。
inline void screw(Geo& g,T t,float r,bool silver=false){
    g.disc(t,r,.54*r,silver?steel:pale,10,.09*r);
    g.box(t*P(0,0,r*.279f),V{1.53f,.18f,.052f}*r,ebon);
}
inline void lozenge(Geo& g,T t,float w,float h,float z,Paint c){
    g.extrude({{0,h},{-w,0},{0,-h},{w,0}},t,z,c);
}
inline void jewel(Geo& g,T t,float r,float depth,Paint c,int n=8){
    float a=tau/n;
    for(int j=0;j<n;j++){
        float seed=rnd(j+59);
        V p=t.pt(polar(a*j)*r),q=t.pt(polar(a*(j+1))*r);
        V hi=t.pt(polar(a*(j+.5f))*.54f*r+Z*depth*.68f),prev=t.pt(polar(a*(j-.5f))*.54f*r+Z*depth*.68f);
        V dir=unit(t.v(polar(a*j))+.57f*unit(t.z));
        g.facet(p,q,hi,c.shade(.75f+.39f*seed),dir,seed);
        g.facet(p,hi,prev,c.shade(1.12f-.36f*seed),dir,seed);
        g.facet(prev,hi,t.pt(Z*depth),c,t.z,seed);
        g.facet(p,q,t.pt(-Z*depth*.6f),c.shade(.65f),-t.z);
    }
}
inline Geo makeWheel(int teeth,int spokes,int style=0){
    Geo g;float r=1,spacing=tau/teeth;
    Paint rim=style==1?steel:gold,back=style==1?iron:brass,body=style==2?ebon:back;
    g.ring({},.811,1,.096,body,teeth*2,.012);
    for(float f:{-1.f,1.f}){
        g.ring(P(0,0,.052f*f),.836,.853,.011,rim,teeth*2);
        g.ring(P(0,0,.049f*f),.965,.973,.012,pale,teeth*2);
    }
    if(spokes>0){
    g.ring({},.127,.251,.131,body,48,.014);
    g.ring({},.082,.152,.197,rim,32,.014);
    g.ring({},.09,.11,.21,ebon,32,.004);
    }
    for(int j=0;j<teeth;j++){
        T t=RZ(j*spacing);
        float w=spacing*.49f,l=std::min(1.11f*spacing,.093f);
        g.extrude({{-.024f,-.62f*w},{l*.28f,-.565f*w},{l,-w*.38f},{l,w*.38f},{l*.28f,.565f*w},{-.024f,.62f*w}},t*P(.992,0,0),.082f,back);
        g.box(t*P(1+l*.66f,0,.042f),V{l*.5f,w*.71f,.004},rim);
        if(style!=1)g.box(t*P(.91,0,.049),V{j%5?.049f:.098f,.009,.008},j%5?rim:lit(sun,.43f));
        if(j%6==0)screw(g,t*P(.799f,0,.054f)*RZ(j*.44f),.019f,true);
    }
    for(int j=0;j<spokes;j++){
        T t=RZ(j*tau/spokes);
        g.extrude({{.191,-.101},{.33,-.033},{.676,-.033},{.836,-.123},{.865,.123},{.63,.033},{.34,.033},{.191,.101}},t,.072,body);
        g.box(t*P(.513,0,.038),V{.553,.022,.011},rim);
        if(style!=1)for(float s:{-1.f,1.f}){
            g.curve([=](float u){return t.pt(V{.26f+.52f*u,.021f*s+sinf(u*piF)*.078f*s*(.65f+u),.0});},.012f,rim,12,5);
        }
        screw(g,t*P(.19,0,.067f)*RZ(.47f),.023f,true);
    }
    return g;
}
inline Geo makeBezel(){
    Geo g;
    g.lathe({},{{.865,-.053},{.89,-.091},{.969,-.091},{1.0,-.068},{1.004,.032},{.98,.068},{.94,.068},{.924,.045},{.891,.046},{.863,.063},{.851,.03},{.865,-.053}},gold,192);
    g.ring(P(0,0,.065),.874,.978,.016,ebon,192,.003);
    g.torus(P(0,0,.076),.979,.0075,pale,190,6);
    g.torus(P(0,0,.076),.869,.006,pale,190,6);
    g.torus(P(0,0,-.078),.98,.007,brass,160,5);
    for(int i=0;i<120;i++){
        T u=RZ(-i*tau/120);
        g.box(u*P(0,.947,.074),V{.0038f,i%2?.022f:.036f,.005f},i%2?brass:pale);
        if(!(i%10)){
            lozenge(g,u*P(0,.915,.081),.022,.049,.011,gold);
            lozenge(g,u*P(0,.915,.089),.012,.032,.007,lit(ice,1.5));
        }else if(i%2==0)g.bead(u.pt(.89f*Y+.078f*Z),.006,gold,6,4);
        g.box(u*P(0,1.003,-.009),V{.014,.013,.076},i%10?brass:gold);
    }
    return g;
}
inline void roman(Geo& g,T t,int n,Paint mat){
    static const char* signs[]={"XII","I","II","III","IV","V","VI","VII","VIII","IX","X","XI"};
    string s=signs[n%12];
    float x=0,width=0;for(char c:s)width+=c=='I'?.38f:.78f;
    x=-width/2;
    for(char c:s){
        float r=c=='I'?.19f:.39f;
        x+=r;
        auto stroke=[&](float x0,float y0,float x1,float y1,float w){
            V u=V{x+x0,y0,0},v={x+x1,y1,0};
            float rot=-atan2f((v-u).x,(v-u).y);
            g.box(t*P((u+v)*.5f)*RZ(rot),V{w,len(v-u),.096},mat);
        };
        if(c=='I'){
            stroke(0,-.5,0,.5,.12);
            for(float f:{-1.f,1.f})stroke(-.145,.5*f,.145,.5*f,.05);
        }else{
            stroke(-.31,.5,c=='X'?.31:0,-.5,.11);
            stroke(.31,.5,c=='X'?-.31:0,-.5,.057);
            for(float f:{-1.f,1.f}){
                stroke(.31*f-.11,.5,.31*f+.11,.5,.051);
                if(c=='X')stroke(.31*f-.11,-.5,.31*f+.11,-.5,.051);
            }
        }
        x+=r;
    }
}
inline Geo makeFace(bool openCenter=false){
    Geo g=makeBezel();
    g.ring(P(0,0,.011),.644,.871,.069,ebon,192,.014);
    g.ring(P(0,0,.034),.662,.868,.035,Paint(rgb(0x142434),.34,.46,0,Stone),180);
    for(float r:{.645f,.666f,.676f,.824f,.852f})g.torus(P(0,0,.056),r,.0048,pale,152,5);
    for(int i=0;i<12;i++){
        T f=RZ(-i*tau/12);
        roman(g,f*P(0,.754,.064)*S(.104f),i,pale.light(.22f));
        T v=f*RZ(piF/12);
        lozenge(g,v*P(0,.748,.061),.011,.043,.01,brass);
        g.bead(v.pt(V{0,.748,.068}),.008,lit(sun,1.2f),7,4);
    }
    for(int i=0;i<60;i++){
        T f=RZ(-i*tau/60);
        g.box(f*P(0,.839,.061),V{i%5?.003f:.008f,.018,.006},pale);
        if(!openCenter&&!(i%5)){
            for(float d:{-1.f,1.f})g.curve([&](float u){
                return f.pt(V{.128f*d*sinf(piF*.5f*u)*(.35f+.65f*u),.33f+u*.31f,.002f});
            },.0095,gold,14,6);
            g.rod(f.pt(V{0,.324,0}),f.pt(V{0,.645,0}),.011,brass);
        }
    }
    if(openCenter)return g;
    g.torus({},.332,.022,brass,72);
    g.torus(P(0,0,.023),.335,.006,lit(sun,.65),72);
    for(int i=0;i<8;i++)g.box(RZ(tau*i/8)*P(0,.224,.0),V{.021,.242,.028},gold);
    g.disc({},.123,.12,brass,48,.011);
    g.disc(P(0,0,.062),.095,.063,ebon,32,.012);
    return g;
}
inline Geo makeHand(int variant){
    Geo g;Paint c=variant?gold:pale;
    float w=variant?.035f:.023f;float h=variant?.569f:.825f;
    g.ring({},.025,.079,.024,c,40,.004);
    g.box(P(0,(h-.187f)*.5f,0),V{w*.65f,h+.187f,.012},c);
    g.ring(P(0,-.2f,0),.043,.056,.018,c,28);
    g.bead(V{0,-.2f,0},.024,gem(ice,1.8f));
    lozenge(g,P(0,h-.064f,0),w*1.16f,.112f,.012,c);
    g.ring(P(0,h-.186f,0),.04,.052,.022,c,28);
    g.box(P(0,(h-.174f)*.5f,.011),V{w*.2f,h-.183f,.006},lit(variant?ice:sun,1.02f));
    return g;
}
inline Geo makeNeedle(){
    Geo g;g.box(P(0,.326,0),V{.008,.99,.009},lit(red,1.1));g.ring(P(0,-.152,0),.025,.038,.014,gold,28);
    g.disc({},.049,.029,gold,24,.0035);jewel(g,P(0,0,.024),.032,.025,gem(sun,2),10);return g;
}
inline Geo makePiece(int i){
    Geo g;
    Paint black{rgb(0x1d2738),.239f,.82f,0,Alloy};
    g.box({},V{.366,.366,.296},i==3?brass:iron,.019f);
    g.box(P(0,0,.122),V{.355,.355,.072},gold,.011f);
    g.box(P(0,0,.154),V{.335,.335,.045},black,.014f);
    if(i==0){
        g.ring(P(0,0,.178),.103,.145,.021,brass,24,.004);
        g.box(P(0,0,.179)*RZ(piF/4),V{.207,.207,.019},ebon,.008);
        g.box(P(0,0,.186)*RZ(piF/4),V{.188,.188,.018},gold,.008);
        g.box(P(0,0,.196)*RZ(piF/4),V{.157,.157,.018},iron,.007);
        jewel(g,P(0,0,.207),.072,.033,gem(ice,1.21f),6);
    }else if(i==1){
        g.box(P(0,0,.177),V{.31,.23,.019},ebon,.01);
        for(int j=-2;j<=2;j++){
            g.box(P(.056f*j,.0,.196),V{.012,.21,.021},j?pale:lit(ice,2));
        }
    }else if(i==2){
        g.box(P(0,0,.18),V{.302,.302,.022},gem(ice,1.35f),.01);
        for(int j=-1;j<=1;j++)g.box(P(j*.081f,0,.193),V{.011,.321,.008},brass);
    }else {
        for(int j=0;j<4;j++){
            T f=RZ(j*piF*.5f);
            g.box(f*P(0,.129,.181),V{.267,.01,.01},gold);
            g.box(f*P(.1,.080,.182)*RZ(piF*.25f),V{.075,.017,.01},gold);
        }
        g.ring(P(0,0,.184),.049,.076,.015,brass,12);
        g.ring(P(0,0,.19),.036,.042,.015,lit(ice,.77f),16);
    }
    for(float sign:{-1.f,1.f})g.disc(P(sign*.138f,sign*.138f,.179f),.011,.014,pale,7);
    return g;
}
inline Geo makeSeal(){
    Geo g;
    g.ring({},.196,.417,.069,ebon,64,.009);
    for(float r:{.206f,.257f,.347f,.407f})g.torus(P(0,0,.035),r,.011,gold,64);
    for(int i=0;i<32;i++){
        T t=RZ(i*tau/32);
        g.box(t*P(.38,0,.039),V{.046,.011,.011},i%4?gold:lit(sun,2));
        if(!(i%4)){
            lozenge(g,t*P(.301,0,.044)*RZ(piF*.5f),.027,.053,.01,pale);
            g.bead(t.pt(X*.301f+Z*.051f),.014,gem(ice,2.1));
        }
    }
    g.disc({},.222,.037,iron,48,.008);
    g.torus(P(0,0,.026),.178,.008,lit(ice,2.3f));
    jewel(g,P(0,0,.033),.161,.107,gem(ice,2.1f),12);
    return g;
}
inline Geo makeCage(){
    Geo g;
    for(int j=0;j<3;j++)for(float x:{-1.f,1.f})for(float y:{-1.f,1.f}){
        T r=j==0?T{}:j==1?RY(piF*.5f):RX(piF*.5f);
        T t=r*P(.957f*x,.957f*y,0);
        g.box(t,V{.065,.065,1.93},brass,.009f);
        g.box(t*P(.036f*x,.034f*y,0)*RZ(piF*.25f),V{.02,.021,1.73},lit(ice,1.64f));
        for(float k:{-.68f,0.f,.68f})g.box(t*P(0,0,k),V{.084,.084,.056},pale,.009);
    }
    for(int i=0;i<8;i++){
        V a={i&1?1.f:-1.f,i&2?1.f:-1.f,i&4?1.f:-1.f};
        g.box(P(a*.937f),V{.17,.17,.17},gold,.027f);
        g.bead(a*.987f,.057,lit(ice,1.8));
    }
    return g;
}
inline Geo makePrism(){
    Geo g;
    // 长菱形的种核，顶面与底面用两组错位切面。
    int n=9;float a=tau/n;
    for(int i=0;i<n;i++){
        T b=RY(i*a);
        auto pt=[&](float r,float y,float k){return b.pt(RY(a*k).v(X*r)+Y*y);};
        V A=pt(.59,.19,0),B=pt(.59,.19,1),C=pt(.48,-.18,.5),D=pt(.48,-.18,-.5);
        Paint front=Paint(ice,.18,.46,1.64,Core).shade(.6f+.54f*rnd(i+168));
        g.facet(A,B,C,front,A);g.facet(A,C,D,front.shade(.72),A);
        g.facet(A,B,Y*1.04f,front.shade(.83f),A);g.facet(C,D,-Y*1.17f,front.shade(.57),C);
        g.rod(A,B,.015,pale);g.rod(C,D,.015,brass);
        g.rod(A,Y*1.04f,.008,gold);g.rod(C,-Y*1.17f,.008,pale);
        g.bead(A,.033,lit(pearl,2.2),8,4);
    }
    return g;
}
inline Geo makeFlake(int kind){
    Geo g;Random r{1001u+unsigned(kind)*1133};
    Paint p=kind==0?gold:kind==1?iron:kind==2?milk:kind==3?gem(ice,.65f):gem(violet,.41f);
    V a={-.28,-.46,.01},b={.36,-.24,.008},c={r.s()*.14f,.68,.012},d={-.16,.28,.006};
    V v[]={a,b,c,d,a};
    for(int j=0;j<4;j++){
        g.facet(v[j],v[j+1],Z*.18f,p,Z);g.facet(v[j],v[j+1],-Z*.12f,p.shade(.59f),-Z);
    }
    g.rod(a,b,.009,pale,4);
    return g;
}
inline Geo makeRay(){
    Geo g;
    g.extrude({{0,-.45},{.017,.0},{0,.55},{-.017,0}},{},.014,lit(W,1.8));
    return g;
}
inline Geo makeLink(){
    Geo g;
    g.curve([](float u){
        float a=tau*u;return polar(a)*V{.37,.55,0};
    },.086,brass,24,6);
    return g;
}
struct Horology {
    int hollow,gear[3],bezel,dial,hands[3],panel[4],seal,cage,heart,shard[5],dust,beam,link,orb,bar,spark,tile,coreBox,halo,rod,bubble;
    void buildMechanics(Cast& c){
        hollow=c.make("open escapement",makeWheel(82,0,2));
        gear[0]=c.make("solar escapement",makeWheel(72,9));gear[1]=c.make("platinum rotor",makeWheel(42,6,1));gear[2]=c.make("night rotor",makeWheel(33,5,2));
        bezel=c.make("astrolabe",makeBezel());dial=c.make("hours",makeFace());
        hands[0]=c.make("minute",makeHand(0));hands[1]=c.make("hour",makeHand(1));hands[2]=c.make("second",makeNeedle());
        for(int i=0;i<4;i++)panel[i]=c.make("plaque "+std::to_string(i),makePiece(i));
        seal=c.make("sapphire seal",makeSeal());cage=c.make("reliquary",makeCage());heart=c.make("germ",makePrism());
        for(int i=0;i<5;i++)shard[i]=c.make("shard "+std::to_string(i),makeFlake(i));
        Geo p;p.ball({},lit(W,2.14f),5,3);dust=c.make("~pollen",std::move(p));
        Geo u;u.ball({},Paint(W,.14,.52,.91,Core),40,22);orb=c.make("light",std::move(u));
        Geo b;b.box({},W,gold,.051);bar=c.make("inlay",std::move(b));
        Geo h;h.box({},W,lit(W,2.33f));spark=c.make("~burnish",std::move(h));
        Geo k;k.box({},W,Paint(rgb(0x7b889d),.375,.72,0,Alloy),.03);tile=c.make("blocks",std::move(k));
        Geo l;l.box({},W,Paint(W,.27,.43,.82,Crystal),.042);coreBox=c.make("cell",std::move(l));
        beam=c.make("~filament",makeRay());link=c.make("chain",makeLink());
        Geo z;z.torus({},1,.005,lit(W,1.6f),120,5);halo=c.make("~circle",std::move(z));
        Geo n;n.rod(-Z*.5f,Z*.5f,1,lit(W,1.62),6);rod=c.make("~thread",std::move(n));
        Geo v;v.ball({},Paint(W,.09,.58,.31,Opal),24,16);bubble=c.make("lens",std::move(v));
    }
};
