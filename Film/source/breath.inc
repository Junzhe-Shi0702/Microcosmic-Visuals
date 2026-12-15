    // 从落水开始 640 帧单镜头。所有变化按乐句位置计算，不接重拍冲击和八分切分。
    void waterSong(){
        const float a=(b-176.f)/3.f;
        float surface=0;
        float landing=sm(.0f,.684f,a);
        float whisper=sm(1.38f,3.87f,a);
        float leaf=sm(4.38f,6.94f,a);
        float lift=sm(4.71f,9.51f,a);
        float open=sm(5.21f,9.91f,a);
        float sparkle=sm(6.43f,7.61f,a);
        float yaw=-.46f+.49f*sm(-.77f,5.31f,a)+.51f*sm(4.71f,11.71f,a);
        float radius=5.19f-2.29f*sm(-.63f,5.41f,a)-.33f*sm(4.63f,8.46f,a)+.89f*sm(7.13f,11.07f,a);
        float height=1.04f-.62f*sm(-.27f,4.39f,a)+2.19f*lift;
        float target=.21f+.28f*sm(.61f,3.341f,a)+.11f*leaf-.371f*open;
        float rad=.014f+2.21f*sqrtf(std::max(.0f,a));
        reservoir(rad,surface);s.exposed=.64f+.11f*whisper+.09f*open;
        s.sun=unit(V{.48f,.24f,-1.f});s.halo=.14f+.19f*open;s.env=.44f+.23f*open;
        s.key=rgb(0x84baff);s.bloom=.177f;s.streak=.026f;s.depth=.024f;s.vignette=.47f;
        s.cam(V{radius*sinf(yaw),height,radius*cosf(yaw)},V{0,target,0},36.3f-4.4f*whisper+3.8f*open,-3+8*lift,.0141f);
        s.focus=len(s.eye-Y*(target+.244f*open));
        s.fade=.53f+.47f*sm(0,.27f,a);
        s.point(0,V{-.49,.72,.54},ice*(.38f+.56f*whisper+.41f*open),.63f);
        s.point(1,V{.84,.91,-.51},violet*(.71f+.49f*open),.76f);
        s.point(2,Y*.19f,mix(ice,sun,leaf)*(.32f+2.4f*expf(-2.6f*a)+leaf*.94f),.57f);
        // 保留整座城市的倒影。只有最初落水时出现水冠，此后涟漪自行衰减。
        circles(rad,0,ice,.58f*expf(-.74f*a));
        if(a<2.31f)drops({},a*.93f,.63f,43);
        if(a<.73f)for(int j=0;j<28;j++){
            float phi=j*tau/28;
            float crown=sm(-.13f,.21f,a)*(1-sm(.17f,.63f,a))*(.12f+.19f*rnd(j));
            if(crown>.004f)cast.show(genome,RY(phi)*P(0,.037f,.17f+.74f*landing)*RX(.31f)*S(.036f,crown,.043f),ice,.45f);
        }
        float ringAge=std::max(0.f,a-4.13f);
        if(ringAge>0)circles(1.47f*sqrtf(ringAge),0,violet,.28f*expf(-.91f*ringAge));
        // 一对透镜在低语的尾音分开，沿着同一条弧线绕回初生的花心。
        float grow=sm(-.17f,1.32f,a),divide=sm(3.58f,5.36f,a);
        float join=sm(5.48f,7.07f,a);
        float rr=.079f+.192f*grow-.096f*divide-.156f*join;
        float h=.043f+.56f*grow+.067f*sinf(a*.941f)+.15f*leaf;
        for(int j=0;j<2;j++){
            if(j==1&&a<3.5f)continue;
            float phi=.47f*(a-3.93f)+j*piF;
            V pos=spin(phi)*(.44f*divide*(1-join))+Y*h;
            float sz=rr*(j==0?1:sm(3.54f,4.71f,a));
            if(sz>.002f)cast.show(bubble,P(pos)*RY(.196f*t+j)*S(sz,sz*(1+.21f*(1-grow)),sz),j?violet:V{.37,.83,1},.87f);
            if(a>4&&a<7.3f){
                float m=sm(4,5,a)*sm(7.3f,6.13f,a);
                for(int k=0;k<12;k++){
                    float th=tau*k/12+phi*.54f;
                    cast.show(dust,P(pos+polar(th)*(.16f+.17f*rnd(j*17+k)))*S(.0086f),j?pearl:ice,.71f*m);
                }
            }
        }
        if(leaf>.001f){
            T q=P(0,-.13f+.231f*leaf,0)*RY(-.29f+.31f*lift)*S(.85f*leaf,.83f*leaf,.85f*leaf);
            restingPads(sm(4.71f,7.81f,a));
            sleepingLily(q,open,false,.61f+.54f*open);
            if(sparkle>0){
                for(int j=0;j<36;j++){
                    float off=6.66f+j*.068f;
                    float flight=sm(off,off+2.6f,a);
                    float k=sm(off,off+.28f,a)*(1-sm(off+1.41f,off+2.8f,a));
                    if(k<.001f)continue;
                    V point=spin(j*2.39996f+.46f*flight)*(.087f+.221f*rnd(j)+.36f*flight)+Y*(.54f+.85f*flight);
                    cast.show(dust,q*P(point)*S(.011f+.011f*rnd(j+73)),j%6?pearl:mint,1.81f*k);
                }
                s.point(2,V{.031f,.71f,.041f},sun*(1.61f+.91f*open),.276f);
            }
        }
        // 原旋律的四个拾音。只抬起四颗露珠，摄影机沿原轨迹行进。
        for(int j=0;j<4;j++){
            float f=sm(9.981f+j/6.f,10.241f+j/6.f,a);
            if(f<=.001f)continue;
            V pos=spin(j*piF*.5f+.41f*t)*(.32f-.216f*f)+Y*(.57f+f*(.26f+.068f*j));
            cast.show(genome,P(pos)*S(.041f+.013f*f),j%2?ice:pearl,1.7f*f);
        }
    }
    void botanical(){
        if(shot==k_bloom){
            palette(5);
            float a=(b-208)/16.f;
            float easeRise=sm(-.09f,.74f,a);
            float arc=.47f-.99f*sm(-.19f,1.17f,a);
            float r=3.33f+4.41f*sm(-.07f,1.22f,a);
            V eye=V{r*sinf(arc),2.63f-1.42f*easeRise+.431f*sm(.7f,1.1f,a),r*cosf(arc)};
            s.cam(eye,V{.0f,.244f+.966f*easeRise,0},36.7f+6.1f*p,5-11*p,.0117f);
            s.focus=len(eye-Y*(.49f+.63f*easeRise));
            s.depth=.024;s.shafts=.41;s.halo=.48f+.23f*easeRise;s.exposed=.73f+.11f*easeRise;
            s.sun=unit(V{.31f,.241f,-1});s.env=.85f;
            pool(0,.72f+3.91f*p,W,.47f);
            T q=P(0,.102f,0)*RY(.019f+.33f*u)*S(.85f);
            sleepingLily(q,1,true,.94f);
            restingPads(1.f);
            float up=sm(-.03f,.76f,a);
            V seed=V{.063f*sinf(a*4.1f),.837f+.81f*up,0};
            cast.show(heart,P(seed)*rot(.092f,.46f*t,-.137f+.26f*a)*S(.114f+.34f*up),W,.68f);
            s.point(0,seed,ice*1.21f,.57f);
            s.point(1,Y*.56f,sun*1.27f,.61f);
            for(int j=0;j<13;j++){
                float ang=.74f*j+1.32f;
                V pos=spin(ang)*(2.41f+2.11f*rnd(j+338));
                if(pos.z>1.24f)continue;
                float sprout=sm(j*.032f,j*.032f+.43f,u);
                T base=P(pos);
                cast.show(rock[j%3],base*P(0,-.13f,0)*S(1.36f,1.41f,1.36f));
                meadow(base,19,1.21f,sprout,0,587+j);
                if(sprout>.01f)cast.show(fern[0],base*RY(j)*S(1.21f*sprout));
            }
            skyline(P(0,-4.99,-5),39,13,29,1.36f,.6f,1);
            T back=P(0,2.76f,-8.36f);
            cast.show(bezel,back*RZ(-.041f*t)*S(3.84f),W,.51f);
            vapor(Y*2,8,.93f,pearl,560);
            circles(.48f+3.24f*easeRise,0,pearl,.31f*(1-easeRise));
            s.impact=.067f*hit;return;
        }
        if(shot==k_branch){
            palette(5);pivot(Y*(1.07f+2.46f*p),6.49f+6.73f*p,-.62f+.84f*u,-.072f+.264f*p,47,-6+14*u,.0064f);
            T q=P(0,-.73f,0);
            float grow=.21f+.79f*sm(-.21f,1.06f,u);
            tree({},grow,0,1.07f);
            cast.show(rock[0],q*S(5.6f,6.53f,5.6f));meadow(P(0,-.04f,0),152,4.17f,sm(-.34f,.85f,u));
            cast.show(bezel,P(0,2.99f,-2.5f)*RZ(-.09f*t)*S(4.46f),W,.91f);
            cast.show(gear[0],P(0,2.92f,-3)*RZ(.31f*p)*S(5.36f));
            pool(-1.21f,3.1f+u*2);
            skyline(P(0,-5,-5),37,17,32,1.75f,.9f,1);
            s.point(0,Y*3,sun*4.41f,2.17f);vapor(Y*3,12,1.3f);
            // 让晶体从树冠里生出来，下一机位接同一颗晶体。
            if(u>.769f){
                float h=sm(.771f,.991f,u);
                float light=sm(.782f,.808f,u)*expf(-9.f*std::max(0.f,u-.808f));
                V pos={.057f*sinf(18*u),4.41f+1.18f*h,2.06f+.62f*h};
                cast.show(heart,P(pos)*RY(.88f*t)*S(.009f+h*.602f),W,.89f+light);
                s.point(1,pos+Z*.23f,ice*(2.11f*h+6.71f*light),.74f);
                cast.show(comet,P(pos+Z*.17f)*S(.114f*light+.037f),W,light*2.81f);
                cast.show(halo,P(pos)*S(.089f+.73f*sm(.788f,1,u)),pearl,light*1.28f);
            }
            for(int j=0;j<6;j++){
                float a=j*tau/6+t*.47f;
                V q=spin(a)*(1.48f+1.36f*p)+Y*(.31f+5.91f*p);
                cast.show(genome,P(q)*S(.047f),ice,.73f);
            }
            return;
        }
        if(shot==k_rise){
            palette(5);
            float climb=sm(-.08f,.86f,u);
            s.cam(V{1.91f-1.74f*p,3.63f+5.01f*climb,7.94f-8.39f*glide},V{0,5.37f+2.95f*climb,-3.19},52,-9+17*u,.0058f);
            tree({},1,0,.94f);skyline(P(0,-1,0),43,14,28,1.82f,.68f,1);
            cast.show(rose,P(0,8.29,-6.24)*RZ(.13f*t)*S(5.86f),W,1.13f);
            V pos={.56f*sinf(4*u),5.53f+3.04f*climb,2.68f-7.23f*sm(.34f,1.03f,u)};
            cast.show(heart,P(pos)*RY(.88f*t)*S(.611f),W,.89f);beamLight(pos);
            vapor(Y*6,13,1.18f);s.echo=.24f*glide;return;
        }
        bloomNight();
    }
