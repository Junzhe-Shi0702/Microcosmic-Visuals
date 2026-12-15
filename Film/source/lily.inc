    int corolla[4],pollen,moonPad;
    void buildLily(){
        for(int i=0;i<4;i++)corolla[i]=cast.make("nymphaea "+std::to_string(i+1),makeLilyPetal(i));
        pollen=cast.make("nectar",makePollen());
        moonPad=cast.make("water lily pad",makeLilyPad());
    }
    void sleepingLily(T tr,float bloom,bool day,float energy){
        float age=sat(bloom);
        // 外轮先行，两侧交错，薄边朝同一方向覆压。内轮更短且始终仰起。
        constexpr int count[]={13,10,8,6};
        constexpr float size[]={1.17f,1.021f,.843f,.61f};
        constexpr float slope[]={-.016f,.235f,.464f,.731f};
        cast.show(bar,tr*P(0,-.372f,0)*S(.077f,.776f,.077f),V{.19f,.61f,.31f});
        for(int j=0;j<7;j++){
            float k=tau*j/7.f;
            cast.show(corolla[0],tr*RY(k)*P(0,-.047f,.04f)*RX(-.271f+.41f*age)*S(.55f,.32f,.43f),
                     V{.028f,.23f,.117f},.34f,0,0,0,4);
        }
        for(int row=0;row<4;row++)for(int j=0;j<count[row];j++){
            int id=j+row*23;
            float a=tau*j/count[row]+.61f*row+.027f*sinf(id*7.1f);
            float lag=.046f*row+.063f*rnd(id+29);
            float open=sm(lag,.84f+.049f*row,age);
            float length=size[row]*(.945f+.087f*rnd(id+134));
            float tilt=mix(1.471f-.043f*(3-row),slope[row]+.084f*(rnd(371+id)-.41f),open);
            tilt+=.014f*sinf(.87f*t+a*2.31f)*open;
            float outset=mix(.241f-.032f*row,.153f-.027f*row,open);
            float roll=.091f+.049f*rnd(734+id);
            float width=mix(.477f,1.012f,open);
            float hue=.843f+.147f*rnd(871+id);
            T pet=tr*RY(a)*P(0,.034f+.067f*row,outset)*RX(-tilt)*RZ(roll)*S(width*length,length,length);
            V color=day?V{1.12f,1.11f,.966f}:V{1.f,.861f+.091f*row,1.071f};
            cast.show(corolla[row],pet,color*hue,energy*(.83f+.34f*open),day?1.f:0.f,float(id),open,1);
            if(row<3&&(id%3==1||id==0)&&open>.7f){
                float frac=sm(.71f,.99f,open);
                float us=.45f+.39f*rnd(id+731);
                float w=.19f+.64f*rnd(43+id);
                float rad=.007f+.0171f*rnd(36+id);
                if(frac>.01f){
                    V center=lilySurface(us,w,row)+Y*rad*.56f;
                    cast.show(bubble,pet*P(center)*S(rad*frac,rad*frac*.73f,rad*frac),V{.66f,.89f,.98f},.67f);
                }
            }
        }
        float heart=sm(.031f,.97f,age);
        cast.show(pollen,tr*P(0,.031f+.087f*heart,0)*S(.76f+.24f*heart,.76f+.44f*heart,.76f+.24f*heart),W,.91f+energy*.34f);
    }
    void restingPads(float emerge){
        if(emerge<.01f)return;
        for(int i=0;i<3;i++){
            float a=i==0?-.34f:(i==1?2.93f:4.17f);
            float r=i==0?1.18f:i==1?1.31f:1.39f;
            float k=emerge*(i==0?.549f:i==1?.481f:.378f);
            T pad=P(spin(a)*(r*emerge)+Y*(.0027f-.168f*(1-emerge)))*RY(-a+piF+.16f*i)*S(k);
            cast.show(moonPad,pad,W,.39f);
            if(emerge>.8f)for(int j=0;j<4;j++){
                float d=.019f+.033f*rnd(i*31+j);
                V loc=spin(1.7f+.62f*j)*(.43f+.23f*rnd(j+41))+Y*(.024f+.57f*d);
                cast.show(bubble,pad*P(loc)*S(d,d*.76f,d),V{.56f,.83f,.79f},.47f);
            }
        }
    }
