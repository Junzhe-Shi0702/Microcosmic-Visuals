// 选定鼓头约一帧半后达到最大位移，下一次反向的幅度控制在四分之一内。
// 直接按渲染的连续时间取样，不跟逐帧声量，也不触发持续噪声。
bool useRebound=true;
Q impactOffset(float pos)const{
    struct Strike {int frame;float weight;int snare;};
    static const auto beats=[](){
        vector<Strike> seq;
        for(int i=1152;i<9300;i+=24){
            if(i>=3600 && i<5000)continue;
            seq.push_back({i,.41f,int(i%48!=0)});
        }
        return seq;
    }();
    if(!useRebound||pos<1118||pos>=9334)return {};
    auto last=std::upper_bound(std::begin(beats),std::end(beats),pos+.68f,
                             [](float t,const Strike& k){return t<k.frame;});
    Q out{};
    while(last!=std::begin(beats)){
        const auto& k=*--last;
        float h=pos-k.frame;
        if(h>=12.6f)break;
        float a=k.snare?1.17f:1.f;
        auto pluck=[&](float x){
            return sm(-.68f,1.68f,x)-1.221f*sm(1.68f,6.47f,x)+.221f*sm(6.47f,12.31f,x);
        };
        float p=pluck(h*a)*k.weight;
        float v=pluck((h-.27f)*a*1.14f)*k.weight;
        float l=pluck((h-.31f)*a*.93f)*k.weight;
        float dir=(((k.frame-159)/40)%4<2)?1.f:-1.f;
        out.x+=p*(k.snare?.0069f:.0129f);
        out.y+=v*(k.snare?.00265f:.00071f)*dir;
        out.z-=v*(k.snare?.00161f:.00327f);
        out.w+=l*(k.snare?.122f:.058f)*dir;
    }
    return out;
}
void rebound(){
    Q shift=impactOffset(t*60);
    if(shift.x==0&&shift.y==0&&shift.z==0&&shift.w==0)return;
    auto axis=face(s.eye-s.look)*RZ(s.bank);
    float f=tanf(.5f*s.fov*deg);
    s.look+=(axis.x*shift.y+axis.y*shift.z)*(len(s.eye-s.look)*2*f);
    s.fov=2.f*atanf(f/(1.f+shift.x))/deg;
    s.bank+=deg*shift.w;
}
