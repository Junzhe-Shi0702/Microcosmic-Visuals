// 睡莲特写。从花托向外生长的局部曲面。正 Z 是叶尖，正 Y 是内表面的法线方向。
// 用沿花瓣的光滑中线、横向内卷、叶脉和两侧薄边控制轮廓。
inline V lilySurface(float u,float v,int row){
    const float x=v*2.f-1.f;
    float hull=powf(std::max(0.f,sinf(piF*powf(u,1.121f))),.763f);
    float tip=sm(.68f,.999f,u);
    float curl=(.055f+.019f*row)*sq(x)*hull;
    float ridge=.0041f*cosf(18.f*x+1.21f*sinf(3.2f*u))*hull;
    float body=.198f*sq(u)*u-.063f*sinf(piF*u)+.021f*row*hull-.011f*row*tip;
    float width=(.214f+row*.029f)*hull+.062f*(1-u)+.0013f;
    float depth=u-(.023f+.017f*row)*sq(x)*hull;
    float twist=x*(.026f+.013f*row)*sinf(piF*u);
    return V{width*x+.019f*sinf(row*1.64f)*hull*sq(u),body+curl+ridge+twist,depth};
}
inline Geo makeLilyPetal(int row){
    Geo g;
    Paint flesh={W,.357f,.038f,.171f,31};
    auto at=[&](float u,float x){return lilySurface(u,x,row);};
    g.patch(at,46,34,flesh,float(row));
    // 轮廓亚毫米厚度和真实高光，叶脉在表面着色，避免金丝盖住花瓣。
    Paint lip{rgb(0xffbbc8),.316f,.076f,.136f,31};
    for(int edge=0;edge<2;++edge){
        auto border=[&](float u,float w){
            V q=at(u,float(edge));
            q.y-=.0047f*w*(.25f+.75f*(1-u));
            q.x+=(edge?1:-1)*.0014f*sinf(w*piF);
            return q;
        };
        g.patch(border,33,3,lip,float(4+row));
    }
    return g;
}
inline Geo makePollen(){
    Geo g;
    Paint silk{rgb(0xffc457),.393f,.17f,.191f};
    Paint honey{rgb(0xffad28),.471f,.13f,.48f};
    Paint satin{rgb(0xffdf8b),.337f,.21f,.388f};
    // 花托将每层花瓣的根包住，支撑花丝，不让视线穿到下方的萼片。
    g.lathe(RX(-piF*.5f),{{.049f,-.073f},{.14f,-.068f},{.233f,-.051f},{.281f,-.017f},{.262f,.037f},{.211f,.075f},{.149f,.156f},{.013f,.191f}},
            Paint(rgb(0xed9393),.511f,.043f,.16f),64,0,tau,true);
    g.ball(P(0,.184f,0)*S(.19f,.194f,.19f),honey,32,18);
    g.ball(P(0,.365f,0)*S(.117f,.065f,.117f),satin,32,16);
    for(int j=0;j<27;++j){
        float a=2.399963f*j,z=sqrtf((j+.5f)/27.f);
        V head=spin(a)*(.107f*z)+Y*(.364f+.066f*sqrtf(1.f-z*z*.83f));
        g.ball(P(head)*S(.012f,.015f,.012f),j%4?honey:lit(pearl,.64f),9,6);
    }
    for(int j=0;j<92;++j){
        int layer=j<36?0:j<67?1:2;
        float a=(j-(layer==2?67:layer==1?36:0))*tau/(layer==0?36.f:layer==1?31.f:25.f)+.335f*layer;
        float width=.306f-.056f*layer+.026f*rnd(72+j);
        float h=.341f+.056f*layer+.072f*rnd(311+j);
        auto axis=[&](float u){
            V dir=spin(a+.114f*sq(u));
            float distance=.101f+(width-.101f)*(.61f*u+.39f*u*u);
            return Y*(.132f+u*(h-.132f))+dir*distance;
        };
        g.curve(axis,.0061f,silk,10,6,.61f);
        V end=axis(1.f),tip=unit(end-axis(.91f));
        T seat=P(end)*face(tip);
        g.ball(seat*S(.011f,.0081f,.031f),j%5?honey:satin,9,6);
        g.bead(end+.026f*tip,.0058f,lit(pearl,1.12f),7,4);
    }
    return g;
}
inline Geo makeLilyPad(){
    Geo g;
    auto pos=[](float x,float w){
        float a=.194f+5.89f*w;
        float r=(.014f+.982f*x)*(1+.038f*sinf(a*4)+.024f*sinf(a*7.31f)+.006f*sinf(a*67));
        float edge=sm(.86f,.99f,x)*(.023f+.018f*sinf(5.41f*a));
        return V{r*cosf(a),.037f*x+.009f*sinf(a*23.f)*x+edge,r*sinf(a)};
    };
    g.patch(pos,18,148,Paint(rgb(0x15635b),.36f,.23f,.037f,Leaf));
    for(int j=0;j<18;j++){
        float w=(j+.4f)/18.f;
        g.curve([&](float x){return pos(x,w+.0121f*x)+.003f*Y;},.0076f,Paint(rgb(0x65a46a),.37f,.125f,.029f),15,4,.22f);
    }
    g.curve([&](float w){return pos(1,w);},.0053f,Paint(rgb(0x669965),.368f,.16f,.028f),168,4);
    return g;
}
