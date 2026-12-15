// 拍摄钟面时的十二个扇形锁舌。沿各自的短导轨向外退，保留中空的表盘。
inline Geo makeShutter(){
    Geo g;
    constexpr float span=3.14159265359f/6.f-.019f;
    g.ring({},.158f,.601f,.039f,ebon,23,.008f,-.5f*span,span);
    g.ring(P(0,0,.019f),.189f,.581f,.013f,Paint(rgb(0x1c2837),.27f,.77f,.008f,Alloy),20,.002f,-.461f*span,.922f*span);
    for(float r:{.162f,.187f,.314f,.327f,.531f,.581f})
        g.ring(P(0,0,.028f),r,r+.0063f,.012f,r==.327f?lit(sun,.58f):gold,18,.002f,-.487f*span,.974f*span);
    for(int i=-5;i<=5;i++){
        float q=(i+5)%5==0?.042f:.023f;
        g.box(RZ(.0401f*i)*P(.525f-.46f*q,0,.031f),V{q,.004f,.006f},i%5?brass:pale);
    }
    for(float k:{-1.f,1.f}){
        T h=RZ(k*.204f);
        g.rod(h.pt(X*.201f+Z*.031f),h.pt(X*.574f+Z*.031f),.005f,pale,6);
        g.curve([&](float u){return V{.231f+.303f*u,k*(.014f+.071f*sq(sinf(u*piF))),.037f};},.0049f,gold,14,5,.67f);
        g.bead(V{.407f,.063f*k,.043f},.0081f,gem(ice,1.73f),8,4);
    }
    g.ring(P(.429f,0,.038f),.029f,.049f,.019f,brass,28,.004f);
    g.disc(P(.429f,0,.039f),.026f,.014f,iron,16,.002f);
    g.box(P(.429f,0,.05f)*RZ(.79f),V{.043f,.007f,.007f},pale);
    g.bead(V{.262f,0,.038f},.0171f,gem(ice,.64f),10,6);
    return g;
}
inline Geo makeCradleRing(){
    Geo g;
    g.ring({},.513f,.609f,.118f,iron,128,.017f);
    g.ring(P(0,0,.059f),.534f,.57f,.012f,ebon,128,.002f);
    for(float r:{.52f,.587f})g.torus(P(0,0,.055f),r,.009f,gold,128,6);
    for(int i=0;i<48;++i){
        T n=RZ(i*tau/48.f);
        g.box(n*P(.591f,0,.066f),V{.048f,.029f,.026f},i%4?brass:pale,.004f);
        g.box(n*P(.552f,0,.067f),V{.022f,.009f,.008f},lit(i%4?sun:ice,1.21f));
    }
    return g;
}
inline Geo makeRack(){
    Geo g;
    g.box({},V{.057f,.087f,1.27f},ebon,.009f);
    g.rod(V{.033f,0,-.629f},V{.033f,0,.629f},.014f,pale,12);
    for(int k=-14;k<=14;k++)g.box(P(0,.041f,k*.042f),V{.067f,.029f,.018f},gold,.004f);
    for(float side:{-1.f,1.f})
        g.box(P(-.028f,.029f*side,0),V{.007f,.0091f,1.18f},lit(ice,1.12f));
    return g;
}

// 字标上沿的嵌座。薄金弧由爪座向两侧延伸，弧脚下沉到首行标题的上边线。
inline Geo makeEscutcheon(){
    Geo g;
    g.ring({},1.169f,1.266f,.085f,ebon,144,.015f);
    g.torus(P(0,0,.044f),1.175f,.014f,pale,144,7);
    g.torus(P(0,0,.044f),1.25f,.012f,gold,144,7);
    g.torus(P(0,0,.046f),1.217f,.0047f,lit(sun,.69f),144,5);
    for(int i=0;i<48;i++){
        T j=RZ(i*tau/48);
        g.box(j*P(1.215f,0,.051f),V{i%4?.031f:.079f,.015f,.013f},i%4?brass:pale);
    }
    for(float side:{-1.f,1.f}){
        auto line=[&](float u){
            return V{side*(.16f+1.26f*u+1.068f*sq(u)), -1.254f+.64f*u+.493f*sq(u)+.172f*sinf(piF*u),-.061f-.038f*u};
        };
        g.curve(line,.025f,pale.light(.34f),56,7,.076f);
        g.curve([&](float u){return line(u)+Y*(.149f*sinf(u*piF)*u-.041f);},.01f,lit(sun,1.2f),46,5,.061f);
        g.bead(line(.689f),.032f,gem(ice,2.21f));
        g.bead(line(.807f),.02f,lit(pearl,1.66f));
        g.bead(line(.921f),.012f,lit(pearl,.81f));
    }
    for(float a:{0.f,piF,-piF*.5f,piF*.5f}){
        T k=RZ(a);
        g.ring(k*P(1.278f,0,.026f),.043f,.066f,.042f,pale,22,.005f);
        g.bead(k.pt(V{1.278f,0,.043f}),.041f,gem(ice,1.31f));
    }
    return g;
}
inline Geo makeBail(){
    Geo g;
    g.ring({},1.159f,1.318f,.101f,brass,14,.017f,-.111f,.222f);
    g.ring(P(0,0,.048f),1.192f,1.299f,.028f,pale,14,.007f,-.093f,.186f);
    g.box(P(1.201f,0,.084f),V{.185f,.087f,.115f},iron,.014f);
    g.box(P(1.124f,0,.096f),V{.063f,.14f,.158f},gold,.018f);
    g.box(P(1.124f,0,.181f),V{.038f,.094f,.013f},lit(pearl,1.26f));
    return g;
}
