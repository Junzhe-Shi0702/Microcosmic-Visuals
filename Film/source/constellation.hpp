#pragma once
#include "atlas.hpp"
// 天鲸沿 X 轴从吻端延伸至尾柄。腹褶、胸鳍、尾叶均由体表连续取点。
struct Constellation {
    int skyWhale;
    static Q backbone(float u){
        const Q p[]={
            {-5.12f,.11f,.037f,.026f},{-5.01f,.115f,.289f,.41f},
            {-4.72f,.103f,.57f,.762f},{-4.11f,.073f,.814f,1.02f},
            {-3.3f,.069f,1.03f,1.24f},{-2.39f,.074f,1.22f,1.31f},
            {-1.48f,.113f,1.344f,1.327f},{-.56f,.17f,1.34f,1.26f},
            {.41f,.219f,1.22f,1.11f},{1.29f,.264f,1.01f,.917f},
            {2.13f,.272f,.801f,.66f},{2.81f,.214f,.603f,.414f},
            {3.36f,.162f,.428f,.281f},{3.88f,.14f,.338f,.204f},
            {4.39f,.169f,.252f,.171f},{4.71f,.214f,.142f,.337f},
            {4.92f,.23f,.024f,.13f}};
        float h=sat(u)*(std::size(p)-1);
        int i=std::min(int(std::size(p)-2),int(h));float f=h-i;
        Q a=p[std::max(0,i-1)],b=p[i],c=p[i+1],d=p[std::min(int(std::size(p)-1),i+2)];
        return .5f*(2*b+f*((c-a)+f*(2*a-5*b+4*c-d+f*(-a+3*b-3*c+d))));
    }
    static float lip(float u){return 1.43f+.514f*sm(.08f,.34f,u)+.181f*sm(.4f,.73f,u)-.49f*sm(.68f,.91f,u);}
    static V skin(float u,float a,float side,float out=0){
        auto f=backbone(u);
        float belly=.072f*sq(sinf(a))*sm(.12f,.27f,u)*(1-sm(.31f,.41f,u));
        float bump=.035f*powf(fabsf(cosf(a*14)),7)*sm(1.5f,2.5f,a)*(1-sm(.31f,.59f,u))*sm(0,.07f,u);
        float mouth=.058f*(1-sm(.317f,.369f,u))*expf(-sq((a-lip(u))/.053f))*sm(.01f,.095f,u);
        return V{f.x,f.y+(f.z+out+bump-mouth)*cosf(a),side*(f.w+out-mouth+belly)*sinf(a)};
    }
    static V flipper(float u,float w,float side){
        V front=cubic(V{-1.95f,-.49f,1.026f},V{-1.84f,-.91f,1.99f},V{-.66f,-1.94f,3.74f},V{1.016f,-1.82f,4.51f},u);
        V back=cubic(V{-.226f,-.721f,1.04f},V{-.31f,-1.26f,2.07f},V{1.04f,-1.971f,3.76f},V{1.016f,-1.82f,4.51f},u);
        V s=mix(front,back,w);
        s.x-=.077f*sq(sinf(u*9*piF))*sq(1-w)*sm(1,.41f,u);
        s.y+=.16f*sinf(piF*w)*sqrtf(1-u)+.086f*sinf(u*3.36f*piF)*(1-.6f*w);
        s.z*=side;return s;
    }
    static V fluke(float u,float w,float side){
        V front=cubic(V{4.02f,.12f,0},V{4.21f,.27f,.77f},V{4.216f,.79f,1.93f},V{5.43f,.91f,2.79f},u);
        V back=cubic(V{4.71f,.29f,0},V{5.72f,.29f,.69f},V{4.99f,.47f,1.86f},V{5.43f,.91f,2.79f},u);
        V p=mix(front,back,w);p.x+=.044f*sq(sinf(u*13.1f*piF))*w;
        p.y+=.11f*sinf(w*piF)*(1-u);p.z*=side;return p;
    }
    void buildWhale(Cast& cast){
        Geo g;
        Paint back(rgb(0x245693),.275f,.31f,.82f,25);
        Paint throat(rgb(0xb1eeec),.413f,.18f,.43f,26);
        Paint line=lit(rgb(0x92f6ff),1.97f);
        Paint gleam=lit(rgb(0xffdea3),1.76f);
        Random rand{8188};
        for(float side:{-1.f,1.f}){
            auto dark=[=](float u,float v){return skin(u,v*lip(u),side);};
            auto ivory=[=](float u,float v){return skin(u,mix(lip(u),piF,v),side);};
            g.patch(dark,172,61,back);g.patch(ivory,134,61,throat);
            auto seam=[=](float u){
                float a=.013f+.34f*u;return skin(a,lip(a),side,.009f);
            };
            g.curve(seam,.026f,ebon,65,7,.41f);
            g.curve([&](float u){return seam(u)+Y*.033f;},.009f,gold,64,6,.31f);
            for(int i=1;i<20;i++){
                float q=i*.05f;
                g.curve([&](float v){
                    float u=.037f+.523f*v;
                    float a=mix(lip(u)+.087f,piF,q+(.8f-q)*sm(.18f,.61f,u)*.32f);
                    return skin(u,a,side,.004f);
                },i%4?.009f:.013f,i%4?Paint(rgb(0x586e8c),.41f,.36f):pale,53,5,.07f);
            }
            // 眼眶、鼻脊与头部瘤结。
            V e=skin(.321f,1.745f,side,.027f);
            T eye=P(e)*S(1,1,side)*RY(-.14f)*RZ(-.16f);
            g.ball(eye*S(.166f,.114f,.047f),ebon,23,12);
            g.torus(eye*S(1.21f,.82f,1),.119f,.013f,brass,36,6);
            g.ball(eye*P(-.027f,.012f,.041f)*S(.079f,.066f,.036f),gem(sun,.74f),19,11);
            g.ball(eye*P(-.026f,.011f,.081f)*S(.051f,.047f,.023f),ebon,14,8);
            g.bead(eye.pt(V{-.054f,.027f,.109f}),.014f,lit(W,3.1f));
            for(int j=0;j<4;j++)for(int i=0;i<7+j;i++){
                float u=.051f+.239f*((i+.43f*j)/(7+j));
                float a=(.13f+.35f*j)+.059f*sinf(.56f*i);
                V p=skin(u,a,side,.019f);
                g.ball(P(p)*S(.064f,.046f,.049f),back,8,6);
                g.bead(skin(u,a,side,.065f),.018f,j==3?gleam:line,7,4);
            }
            // 背部的星图从一个金点延伸到下一个金点。
            for(int j=0;j<4;j++){
                vector<V> stars;
                for(int k=0;k<13;k++){
                    float u=.29f+.48f*(k+j*.19f)/12;
                    float theta=.27f+j*.319f+rand.s()*.189f+.28f*sinf(15*u+.4f*j);
                    V pos=skin(u,theta,side,.014f);stars.push_back(pos);
                    float r=(.018f+.021f*rand.f())*(1-.567f*k/13);
                    g.bead(pos,r,k%3?line:gleam,8,5);
                    if(k>0&&k%5!=0)g.rod(stars[k-1],pos,.0045f,lit(sun,.91f),4);
                }
            }
            for(int i=0;i<460;i++){
                float u=rand.f(.121,.86);
                float a=rand.f(.14,1.81);
                V pt=skin(u,a,side,.011f);
                float s=.006f+powf(rand.f(),5)*.014f;
                g.bead(pt,s,i%6?line:gleam,6,4);
            }
            for(int j=0;j<3;j++){
                auto sweep=[&](float v){float u=.18f+v*.697f;return skin(u,.97f+.44f*sinf(v*7.7f)+j*.077f,side,.013f);};
                g.curve(sweep,j?.0061f:.013f,j==1?gleam:pale,75,5,.41f);
            }
            for(int which=0;which<2;which++){
                auto lobe=[&](float u,float w){return which?fluke(u,w,side):flipper(u,w,side);};
                g.patch(lobe,76,18,back);
                g.patch([&](float u,float w){return lobe(u,w)-Y*(.186f*(1-u)*sinf(w*piF));},76,16,throat);
                for(float w:{.017f,.083f,.91f,.97f})g.curve([&](float u){return lobe(u,w);},.021f,w<.03f||w>.94f?gold:line,67,5,.073f);
                for(int j=0;j<17;j++){
                    float u=j*.043f+.12f;
                    V pos=lobe(u,.18f+.04f*sinf(11*u));
                    g.bead(pos,.019f,j%3?line:gold,8,4);
                }
            }
            auto dorsal=[&](float u,float v){
                V f=cubic(V{1.24f,1.192f,0},V{2.04f,1.16f,0},V{2.34f,1.501f,0},V{2.68f,1.532f,0},u);
                V q=cubic(V{2.803f,.716f,0},V{2.442f,1.003f,0},V{2.367f,1.19f,0},V{2.68f,1.532f,0},u);
                return mix(f,q,v)+Z*(side*.154f*(1.f-u)*sinf(v*piF));
            };
            g.patch(dorsal,25,11,back);g.curve([&](float u){return dorsal(u,.061f);},.017f,pale,24,5,.33);
        }
        skyWhale=cast.make("celestial whale",std::move(g));
    }
    void leviathan(Cast& cast,T tr,float phase,float light=1,float wave=1){
        cast.show(skyWhale,tr,W,light,phase,0,wave,9);
    }
};
