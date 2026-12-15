    void analyzePhrases(){
        phr=melody.at(t);
        fxScale=sm(-2.f,1.3f,at)*(.26f+.74f*sm(37,48,at))*(1-sm(459,461,at));
        if(at>=174.5f&&at<=208.f)fxScale=0;
        if(at>=208&&at<240)fxScale=.17f+.34f*sm(224,240,b);
        if(at>300&&at<304)fxScale=0;
        if(at>=304&&at<432)fxScale*=.89f;
        boom=fxScale*phr.bass*expf(-phr.lowAge*13.7f);
        snap=fxScale*phr.clap*expf(-phr.snapAge*14.6f);
        hats=fxScale*phr.tick*expf(-phr.hatAge*23.4f);
    }
    V focusDrum{};
    bool useFocus=false;
    void centerHit(V pos){focusDrum=pos;useFocus=true;}
    #include "glide.inc"
    #include "rebound.inc"
    #include "orchestra.inc"
    // 只在同一个景别内部布光，前后场景各自保留原色。
    void sceneLight(){
        if(shot<k_launch||shot==k_coda){s.other.w=1;return;}
        // 降低直射与自发光。远景暗部和材质的黑位不跟着压低。
        float strength=1.f;
        switch(shot){
        case k_launch:case k_tracking:case k_run:
            s.halo*=.66f;s.keyPower*=.87f;s.shafts*=.82f;strength=.93f;break;
        case k_jewel:case k_emerald:case k_cut3:
            s.keyPower*=.81f;strength=.752f;break;
        case k_bloom:case k_branch:case k_rise:case k_garden:case k_procession:
            s.halo*=.77f;s.shafts*=.87f;strength=.91f;break;
        case k_cascade:case k_arc:
            s.keyPower*=.69f;s.halo*=.581f;strength=.78f;break;
        case k_endrise:
            s.bloom*=.57f;strength=.79f;break;
        case k_drum3:case k_drum4:case k_nova:case k_cut1:case k_release:
            s.bloom*=.713f;strength=.88f;break;
        case k_sparks:case k_cut2:case k_melody:
            s.halo*=.68f;strength=.887f;break;
        default:break;
        }
        s.exposed*=strength;s.bloom*=.82f;s.streak*=.81f;
        if(shot==k_bloom){
            float early=1-sm(207,215,b);
            s.env*=1-.43f*early;s.exposed*=1-.316f*early;
            s.halo*=1-.31f*early;s.keyPower*=1-.57f*early;
        }
    }
    void metalSpray(V center,T axis,float height){
        // 侧击向透视空间发射碎屑。带速度的弧形片随重力回落。
        float a=phr.snapAge;if(a>.335f||phr.clap*fxScale<.14f)return;
        unsigned base=unsigned(frame-lroundf(60*a)+9333);
        Random r{base};float power=phr.clap*fxScale*(1-sm(.049f,.323f,a));
        float phi=r.s()*.69f;
        for(int j=0;j<54;j++){
            float side=(j%2?-1.f:1.f),h=r.f(.37f,1.34f);
            float speed=r.f(.73f,2.43f),spread=side*phi+r.s()*.54f;
            float radius=.063f+h*.13f+a*speed;
            float fall=(a*a)*1.67f;
            float tag=r.f(-.33f,.32f);
            V pos=V{side*radius,(radius-.14f)*spread-fall+.076f*r.s(),tag*(.24f+1.79f*a)};
            V delta=V{side*speed,spread*speed-3.34f*a,tag*1.79f};
            float size=r.f(.00081f,.0021f);
            T tr=P(center+axis.v(pos)*height)*axis*face(delta)*S(height);
            float intensity=power*r.f(.8f,3.21f);
            cast.show(spark,tr*S(size,size,(.032f-.071f*a)*h),j%4?pearl:ice,intensity);
            if(j%4==1)cast.show(shard[j%5],tr*RY(a*17+h)*S(.006f+.005f*h),W,intensity);
        }
    }
    void finishPhotography(){
        dollySong();sceneLight();
        bool skip=shot>=k_stutter1&&shot<=k_stutter3;
        bool staccato=shot==k_rewind;
        s.glitch=skip?s.glitch*.61f:staccato?s.glitch*.53f:0.f;
        s.echo*=.56f;
        if(sideFrame>=0){
            // 同一时钟下同时拍摄出镜与入镜。画框外的摄影机继续沿光轴滑行。
            float drift=std::min(0.f,timeIn)-std::min(0.f,timeOut);
            V distance=s.eye-s.look;
            s.eye-=distance*(drift*.104f);
            if(s.focus>0)s.focus*=1-drift*.104f;
        }
        rebound();
        // 光带从身旁经过时，沿镜头轴在近处收细。让纵深穿行保留下来，避免尾部遮满画框。
        auto forward=unit(s.look-s.eye);
        for(int id:{rod,dust}){
            auto& objects=cast.all[id].inst;
            objects.erase(std::remove_if(objects.begin(),objects.end(),[&](auto& item){
                if(item.extra.w!=7)return false;
                float z=dot(item.p.xyz-s.eye,forward);
                float fade=sm(.31f,2.16f,z);
                if(fade<.004f)return true;
                item.x*=fade;item.y*=fade;
                if(id==dust)item.z*=fade;
                item.tint.w*=sqrtf(fade);return false;
            }),objects.end());
        }
        s.drums={boom,snap,hats,fxScale*phr.bass};
        s.ages.xyz=V{phr.lowAge,phr.snapAge,phr.hatAge};
        auto axis=face(s.eye-s.look)*RZ(s.bank);
        float range=s.focus>0?s.focus:len(s.look-s.eye);
        float height=2*range*tanf(s.fov*.5f*deg);
        V center=useFocus?focusDrum:s.eye-axis.z*range;
        useFocus=false;
        if(hasTraveller){
            center=starWorld;
            s.other.z=std::max(.1f,dot(unit(s.look-s.eye),starWorld-s.eye));
        }
        V pos=center-s.eye;
        float h=std::max(.11f,-dot(axis.z,pos))*2*tanf(.5f*s.fov*deg);
        float cx=dot(axis.x,pos)/(h*1.7777778f),cy=-dot(axis.y,pos)/h;
        float maxX=s.other.z>0?.472f:.31f,maxY=s.other.z>0?.455f:.34f;
        s.glow={.5f+std::clamp(cx,-maxX,maxX),.5f+std::clamp(cy,-maxY,maxY),phr.pluck*phr.playing,phr.mid*phr.playing};
        if(fxScale<.002f||shot<k_launch||shot==k_coda){s.drums={};return;}
        metalSpray(center,axis,height);
        // 低音踢动整个场景的反射。高音只在局部的金线和辉光上应答。
        // 瞬态频谱只激发光和实物。上方另有手工编排的短回弹。
        s.keyPower*=1+.087f*boom+.051f*snap;
        s.bloom+=.026f*hats+.029f*snap;
        s.streak+=.039f*snap+.013f*hats;
        s.impact+=.004f*boom+.003f*snap;
        s.fringe+=.000091f*snap;
        s.echo=std::min(.41f,s.echo);
        if(boom>.023f){
            for(int j=0;j<3;j++)s.radiance[j]*=1+boom*.31f;
        }
    }
