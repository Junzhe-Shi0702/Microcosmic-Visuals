// 主奏分句与镜头。每四拍写一组空间控制点。快速音、鼓和瞬态没有机位控制权。
// 三次均匀 B 样条使速度和加速度在相邻段都连续，保留有方向的大范围侧倾与俯冲。
bool followLead=true;
struct FilmArc{float height,side,roll;};
FilmArc arcAt(float b) const {
    static constexpr FilmArc garden[]={
        {0,0,0},{.21f,-.34f,.21f},{.41f,.46f,.49f},{-.37f,.72f,-.29f},
        {-.86f,-.54f,-.71f},{-.36f,-.77f,.13f},{.88f,.47f,.96f},{.41f,.56f,.31f},{0,0,0}
    };
    static constexpr FilmArc drop[]={
        // 星系出现，旋律两次下行，长廊转入水面。
        {.61f,.21f,.73f},{-.83f,.78f,-.36f},{.49f,-.63f,.56f},{-.29f,-.81f,-.57f},
        {-1.01f,.17f,-1.03f},{.84f,.92f,.46f},{-.43f,.49f,.78f},{-.61f,-.76f,-.76f},
        // 鲸向左飞，环形建筑向两侧退开。下行音收束到日轮的连击。
        {.76f,-.71f,.83f},{-.97f,.61f,-.44f},{.27f,.72f,.61f},{.73f,-.71f,.42f},
        {-.93f,-.47f,-.93f},{-.23f,.81f,-.26f},{.36f,.34f,.64f},{1.12f,-.67f,.94f},
        // 同一条主奏再现，机位从远景越过树冠，在最后一个长音抬起。
        {.31f,.41f,.56f},{-.94f,.86f,-.33f},{.49f,-.42f,.51f},{-.29f,-.84f,-.61f},
        {-.97f,.32f,-.76f},{.48f,.72f,.56f},{1.18f,-.44f,.92f},{.38f,-.78f,.48f},
        // 钢琴、花廊和星云。
        {-.39f,.33f,-.66f},{-.59f,.81f,-.24f},{.46f,-.31f,.47f},{.17f,-.72f,.39f},
        {.64f,.27f,.51f},{1.12f,.77f,.87f},{-.19f,-.48f,-.27f},{.18f,-.56f,-.39f},{0,0,0}
    };
    if(!followLead || b<240 || (b>=272&&b<304) || b>=432)return {};
    bool late=b>=304;float start=late?304:240,stop=late?432:272;
    float step=(b-start)*.25f;
    int i=int(step);float f=step-i;
    const auto* path=late?drop:garden;
    auto key=[&](int j){auto a=path[std::clamp(j,0,late?32:8)];return V{a.height,a.side,a.roll};};
    V v=(key(i-1)*((1-f)*(1-f)*(1-f))+key(i)*(4+f*f*(3*f-6))+
         key(i+1)*(1+3*f*(1+f-f*f))+key(i+2)*(f*f*f))*(1.f/6.f);
    v*=sm(start,start+1.76f,b)*(1-sm(stop-2.91f,stop,b));
    return {v.x,v.y,v.z};
}
void dollySong(){
    auto arc=arcAt(b);
    if(!followLead||(arc.height==0&&arc.side==0&&arc.roll==0))return;
    auto aim=s.look,eye=s.eye;
    auto axis=face(eye-aim)*RZ(s.bank);
    float range=s.focus>0?s.focus:len(eye-aim);
    float height=range*2*tanf(s.fov*.5f*deg);
    float amount=b<304?.43f:1.f;
    if(shot==k_nova||shot==k_arc||shot==k_melody||shot==k_finale||shot==k_birth)amount*=.51f;
    if(shot==k_heaven||shot==k_winglets||shot==k_horizon||shot==k_gate2||shot==k_garden)amount*=1.21f;
    float pan=.112f*arc.height;
    float truck=.078f*arc.side;
    float push=.039f*arc.height;
    V delta=(axis.x*truck+axis.y*pan+axis.z*push)*height*amount;
    s.eye+=delta;
    s.look+=(axis.x*truck+axis.y*pan)*(height*amount*.54f);
    s.bank+=amount*deg*(7.9f*arc.roll);
    if(s.focus>0)s.focus+=dot(delta,axis.z);
}
