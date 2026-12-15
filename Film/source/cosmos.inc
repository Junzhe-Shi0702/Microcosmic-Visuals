    // 星云盘有独立的旋转、膨胀和亮度。近处星团沿盘面上方的立体螺线运行。
    void spiralSpace(T basis,float radius,float angle,float warm=0,float power=1,int count=920,float coreShade=0){
        T disk=basis*S(radius);
        cast.show(galaxy,disk,W,power,warm,coreShade,angle);
        Random rnd{1916};
        for(int j=0;j<count;j++){
            float v=rnd.f(.016f,.944f);
            float scatter=rnd.s();
            float p=angle+(j%2)*piF+4.12f*logf(.118f+v)+scatter*(.21f+.423f*v);
            float z=rnd.s()*(.022f+.077f*(1-v))+.023f;
            V pos=polar(p)*v+Z*z;
            float k=.00092f+.0037f*powf(rnd.f(),6);
            float mag=(.63f+.8f*sq(cosf(t*1.37f+v*37)))*power*(.83f+.86f*quick);
            V c=mix(j%4?ice:pearl,j%4?sun:pearl,warm);
            T tr=disk*P(pos);
            if(j%37==0)cast.show(vane,tr*RZ(-p+.16f*t)*S(k*3.4f),c,mag*1.31f);
            else cast.show(dust,tr*S(k),c,mag);
        }
        cast.show(quasar,disk*P(0,0,.028f)*S((.037f+.009f*boom)*(1-coreShade*.63f)),mix(ice,sun,warm),power*1.33f*sqrtf(1-coreShade));
    }
    void armillary(T tr,float step,float opening,float power,V hue=ice){
        for(int i=0;i<4;i++){
            float sign=i%2?-1.f:1.f;
            T m=tr*RZ(i*.79f+step*sign*.21f)*RY(.29f+.81f*opening+.26f*sinf(step*.59f+i))*RX(.39f+.41f*i+step*.19f*sign);
            float scale=.94f+i*.147f+.38f*opening;
            cast.show(meridian,m*S(scale)*RZ(sign*.114f*step),W,power);
            cast.show(halo,m*S(scale+.034f),i%2?hue:sun,power*.67f);
            for(int j=0;j<3;j++){
                T q=m*RZ(j*tau/3+step*sign*(.29f+.071f*i))*P(scale,0,0);
                cast.show(blackPearl,q*S(.116f-.018f*j),j%2?sun:hue,power);
                cast.show(meridian,q*RY(1.24f)*S(.161f-.026f*j),W,power*.73f);
            }
        }
    }
    void starlight(T tr,float twirl,float grow,float power,int number=14,V tone=ice){
        for(int i=0;i<number;i++){
            float a=tau*i/number;
            float length=1.419f+.33f*(i%2)+.29f*sinf(a*5.0f+twirl+phr.mid*.69f);
            T q=tr*RZ(a+twirl*.21f)*P(.26f+.39f*grow,0,0)*RY(-1.27f+grow*1.46f)*RX(.21f*twirl+.48f*i+.29f*grow);
            cast.show(leaflet,q*S(length),i%2?tone:W,power*(.72f+.67f*boom+.23f*hats));
            if(i%3==0)cast.show(vane,q*P(length+.13f,0,0)*S(.073f),W,power);
        }
    }
    void eclipseLens(T tr,float turn,float warm,float drive){
        V col=mix(ice,sun,warm);
        cast.show(blackPearl,tr*RY(turn*.16f),col,drive);
        T plane=tr*RZ(-.21f+.16f*sinf(turn*.57f))*RX(1.31f+.14f*sinf(turn*.31f));
        cast.show(accretion,plane*RZ(.72f*turn),col,drive,warm,0,turn);
        for(float k:{1.31f,1.53f,1.82f,2.39f})cast.show(halo,plane*S(k),k>1.7f?col:pearl,.47f*drive);
        cast.show(meridian,plane*S(2.72f)*RZ(.17f*turn),W,drive*.78f);
        cast.show(halo,tr*S(1.007f),col,drive*1.43f);
        cast.show(halo,tr*S(1.033f),pearl,drive*.59f);
    }
    // 沿本镜原有的三维飞行函数推进。头部和过去的每一点都使用世界坐标，
    // 光尾会自然从画框近端冲出。音符只分配给周围的机关。
    V starWorld{},starBefore{};
    bool hasTraveller=false;
    template<class F>void inwardTrail(F path,float where,float size,float tail,float goldness,float intensity=1,int voices=2,bool primary=true){
        if(!showStar)return;
        V color=mix(ice,sun,goldness);
        V q=path(where);
        bool hero=primary&&!hasTraveller;
        if(hero){
            hasTraveller=true;starWorld=q;starBefore=path(where-.05f);
            centerHit(q);
            T tr=P(q)*face(s.eye-q);
            float z=std::max(.1f,dot(unit(s.look-s.eye),q-s.eye));
            float angular=2*z*tanf(deg*.5f*s.fov);
            float r=std::clamp(.119f*size,.0123f*angular,.0234f*angular);
            cast.show(vane,tr*RZ(.31f*where)*S(r*2.37f),W,intensity*2.23f);
            cast.show(vane,tr*RZ(.31f*where+.7854f)*S(r*1.39f),color,intensity*1.73f);
            cast.show(quasar,tr*S(r),mix(color,W,.32f),intensity*2.81f);
            s.point(0,q+Y*.071f,color*(5.73f*intensity),1.38f*size);
            s.other.z=z;
            s.ages.w=(goldness<.43f?-1.f:1.f)*intensity*.91f;
        }
        float span=tail*(hero?1.31f:1.07f);
        if(!hero)intensity*=.67f;
        // 主光束连续，副束的螺旋只围绕过去的路径散开，球头始终落在同一行进轴上。
        for(int j=0;j<voices;j++){
            auto track=[&](float x){
                float v=(where-x)/span;
                float phi=j*tau/voices+3.1f*x;
                float radius=(j==0?0.f:(.067f+.27f*v+.039f*sinf(2*phi))*size*sm(0,.42f,v));
                V offset={cosf(phi),sinf(phi),.19f*sinf(1.33f*phi)};
                return path(x)+offset*radius;
            };
            V c=j==0?mix(color,pearl,.29f):j%2?mix(pearl,ice,goldness*.47f):color;
            V prev=q;
            for(int i=1;i<=113;i++){
                float v=i/113.f;
                V p=track(where-v*span);
                float width=size*(j==0?.019f:.0097f)*(1-.38f*v)*(1-.79f*sm(.58f,1,v));
                float light=(j==0?2.72f:1.91f)*intensity*(1-.37f*v)*(1-sm(.47f,1,v));
                if(len(prev-p)>.00001f)cast.show(rod,between(prev,p,width),c,light,0,0,0,7);
                prev=p;
            }
            for(int i=0;i<61;i++){
                float k=frac((i+where*14.2f)/61.f);
                V noise={sinf(i+31.2f),cosf(i*73.1f),cosf(i*.84f)};
                V p=track(where-k*span)+noise*(size*(.036f+.326f*k));
                float scalar=size*(.003f+.011f*rnd(i+j*793));
                cast.show(dust,P(p)*S(scalar),c,intensity*(1.18f-k),0,0,0,7);
            }
        }
    }
    void cometField(T tr,int n,float radius,float span,float flow,V col,float strength,float width=.013f){
        Random r{182};
        for(int j=0;j<n;j++){
            float a=r.f()*tau+.21f*flow;
            float u=frac(r.f()+flow*r.f(.04f,.12f));
            V t0=polar(a)*r.f(.61f,1.21f)*radius+Z*((u-.47f)*span);
            float h=r.f(.32f,1.02f)*width*radius;
            T q=tr*P(t0)*RZ(a)*RY(.36f);
            V c=j%3?col:pearl;
            float k=strength*(1-sm(.39f,.51f,fabsf(u-.5f)));
            cast.show(spark,q*S(h*.17f,h*.17f,h*17.f),c,k);
            cast.show(genome,q*P(0,0,h*8.7f)*S(h),c,k*.67f);
        }
    }
