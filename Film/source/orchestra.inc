// 主奏只驱动场景已有的装配。塔楼逐级增高，齿轮停在下一齿，花瓣绕根部铰链翻开。
struct Chime { Q cue; int order,total,tower; };
bool playArchitecture=true;
#ifdef VERIFY_CHIMES
int mutedStart=-1;
#endif
static const vector<Chime>& chimes(){
    // 单一固定音高参数，24 帧一步。演示装配，无原曲乐谱。
    static const vector<Chime> events=[](){
        vector<Chime> test;
        for(auto c:edit::cues){
            if(c.id<k_birth||c.id>k_endrise)continue;
            int group=c.id==k_sail ? 2 : (c.id==k_melody||c.id==k_arabesque?6:4);
            int total=(c.stop-c.start+23)/24;
            for(int n=0;n<total;n++){
                int frame=c.start+n*24, tower=c.id==k_sail?(n*5+1)%36:-1;
                test.push_back({Q{float(frame),float(c.start),72.f,float(group)},n,total,tower});
            }
        }
        return test;
    }();
    return events;
}
struct Action {
    float turn=0,travel=0,touched=0,ratio=0,kick=0,drive=0;
    int count=0;
};
Action movement;
Action building[36];
void advanceMachine(){
    movement={};
    for(auto& a:building)a={};
    if(!playArchitecture||shot<k_birth||shot>k_endrise)return;
    int first=edit::cues[(int)shot].start;
    auto stroke=[](Action& a,float age,float pitch){
        a.count++;
        // 棘爪跨齿，末端有不到一成的回位，外圈保持单向推进。
        float take=sm(-.64f,4.62f,age);
        float load=sm(-.7f,2.77f,age)*(1-sm(2.91f,9.1f,age));
        float height=sm(-.93f,11.21f,age);
        a.turn+=take+.091f*load;
        a.ratio+=height;
        a.travel+=ease((age+.51f)/7.11f);
        a.kick=std::max(a.kick,load);
        a.drive+=load*(.56f+.39f*pitch);
        a.touched+=sm(-.58f,7.12f,age);
    };
    for(auto& q:chimes()){
        if(int(q.cue.y)!=first)continue;
        float age=t*60-q.cue.x;
#ifdef VERIFY_CHIMES
        if(int(q.cue.x)==mutedStart)age=-100;
#endif
        float h=sat((q.cue.z-65)/24.f);
        stroke(movement,age,h);
        if(q.tower>=0)stroke(building[q.tower],age,h);
    }
    movement.ratio/=std::max(movement.count,1);
    for(auto& a:building)a.ratio/=std::max(1,a.count);
}
// 原表面上的副轮和擒纵轮保持啮合。主指针一格一格止动，另一组轮系反转。
void playedClock(T base,float phase,float energy,float second){
    float k=movement.turn*tau/60.f;
    clock(base,phase+k*.58f,energy,second-1.03f*k);
    T front=base*P(0,0,.086f);
    for(int j=0;j<2;j++){
        T pivot=front*P(j?.332f:-.294f,j?-.156f:.203f,0);
        float scale=j?.181f:.152f;
        cast.show(gear[1+j],pivot*RZ((j?1.f:-.786f)*k*2.41f)*S(scale),W,.881f+.26f*movement.kick);
        cast.show(halo,pivot*P(0,0,.027f)*S(scale*.81f),j?ice:sun,.32f+.82f*movement.drive);
    }
    cast.show(meridian,base*P(0,0,.052f)*RZ(1.71f*k)*S(1.106f),W,energy*.83f);
}
float keyOpen(float angle,int phase){
    if(!playArchitecture||!showStar)return 0;
    float power=0;
    int first=edit::cues[(int)shot].start;
    float now=t*60;
    for(auto& q:chimes()){
#ifdef VERIFY_CHIMES
        if(int(q.cue.x)==mutedStart)continue;
#endif
        if(int(q.cue.y)!=first||q.cue.w<4||q.cue.w>5)continue;
        float age=now-q.cue.x;
        if(age<-1.1f||age>27.f)continue;
        float key=piF*(q.order+.14f*phase)/q.total;
        float v=fabsf(sinf(angle-key));
        float hit=sm(-1.1f,3.6f,age)*(1-sm(5,24,age));
        power=std::max(power,hit*expf(-v*v*27.f));
    }
    return power;
}
// 把每个音映到当前能被摄影机看见的八度。同一音名在相邻八度上保留黑白键位置。
void playKeys(T tr,float pos,float curl,float fire,int n){
    if(!playArchitecture||!showStar){keys(tr,pos,curl,fire,n);return;}
    vector<float> down(n*2,0.f);
    constexpr int keyIndex[12]={0,0,1,1,2,3,3,4,4,5,5,6};
    constexpr int isBlack[12]={0,1,0,1,0,0,1,0,1,0,1,0};
    auto cue=edit::cues[int(shot)];
    for(auto& q:chimes()){
#ifdef VERIFY_CHIMES
        if(int(q.cue.x)==mutedStart)continue;
#endif
        if(q.cue.w!=6||int(q.cue.y)!=cue.start)continue;
        float age=t*60-q.cue.x;
        if(age<-1||age>=19)continue;
        float progress=(q.cue.x-cue.start)/(cue.stop-cue.start);
        float drift=shot==k_arabesque?20+40*progress:42+7.2f*progress;
        int midi=int(q.cue.z),p=midi%12;
        float note=keyIndex[p]+(midi/12-6)*7;
        int j=int(note+7*roundf((drift-4)/7));
        j=std::clamp(j,1,n-2);
        int slot=j*2+isBlack[p];
        down[slot]=std::max(down[slot],sm(-1.1f,2.f,age)*(1-sm(4,17.2f,age)));
    }
    keys(tr,pos,curl,fire,n,&down);
}
