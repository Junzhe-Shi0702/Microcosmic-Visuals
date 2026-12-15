#pragma once
#include "orrery.hpp"
#include "montage.hpp"
#include "phrasing.hpp"
#include "constellation.hpp"
#include "signature.hpp"
using namespace edit;
struct Director:Orrery,Atlas,Constellation,Signature{
    Director(){buildAtlas(cast);buildWhale(cast);engrave(cast);}
    Key shot;
    int sideFrame=-1;
    bool showStar=true;
    Melody melody;
    Phrase phr;
    float boom=0,snap=0,hats=0,fxScale=0;
    int frame;
    float u,p,e,vel,hit,heat,move,sub,timeIn,timeOut,duration,slot,glide,twist,accent;
    void prepare(float time,float center,Music a){
        start(time,center,a);hasTraveller=false;starWorld=O;starBefore=O;
        frame=lroundf(center*60);auto c=edit::at(sideFrame>=0?sideFrame:frame);shot=c.id;
        timeIn=(time*60-c.start)/60;timeOut=(c.stop-time*60)/60;duration=(c.stop-c.start)/60.f;
        u=timeIn/duration;if(sideFrame>=0)u=sat(u);p=.27f*u+.73f*sm(u);e=.23f*u+.77f*ease(u);
        glide=u*.39f+.61f*sq(u);slot=(c.start-159)*.05f;
        // 匀速向前。关节、反射和粒子各自听节拍，空间的平移时间保持连续。
        move=b;twist=u;
        sub=expf(-frac(at*2)*4.3f)*sat(quick+attack);
        if(sideFrame>=0)twist=sat(twist);
        hit=frame<c.start?0:expf(-std::max(0.f,timeIn)*12.f);
        heat=.51f*kick+.31f*attack+.18f*quick;
        accent=sat(.47f*beat+.26f*kick+.21f*attack+.23f*sub);
        if(at<0||at>=464)accent=attack;
        vel=t*.67f+audio.flow*.86f;
        analyzePhrases();advanceMachine();
    }
    #include "photography.inc"
    #include "cosmos.inc"
    T turn(float sx,float sy,float sz=0){return rot(sx,sy,sz);}
    void track(V a,V b0,V target,float view,float bank=0,float f=.005f,float focus=-1){
        s.cam(mix(a,b0,p),target,view,bank,f,focus);
    }
    void pivot(V aim,float r,float yaw,float pitch,float view,float roll=0,float blur=.004f){
        V from=aim+RY(yaw).v(V{0,r*sinf(pitch),r*cosf(pitch)});
        s.cam(from,aim,view,roll,blur,r);
    }
    void beamLight(V p,float scale=1,float power=1){
        s.point(0,p+V{.93,1.34,1.44}*scale,ice*(2.31f+1.6f*accent)*power,scale*1.31f);
        s.point(1,p+V{-1.71,-.31,.87}*scale,sun*(3.6f+.87f*heat)*power,scale*1.11f);
    }
    void punct(float size=1,float blur=1){
        s.impact+=.036f*hit*size;
        s.echo+=blur*.23f*hit;
        s.fringe+=.00066f*size*hit;
    }
    void vapor(V center,float extent=10,float power=1,V color=pearl,int count=1160){
        mote(center,V{1,.76f,1}*extent,count,extent*.00131f,power,color,.32f);
    }
    // 从镜头到焦点留一条可见的通路，靠近中轴的碎片向两侧偏飞。
    void reveal(V target,float width,float k=1){
        V delta=s.eye-target;float dist=len(delta);V v=unit(delta);
        for(int id:{panel[0],panel[1],panel[2],panel[3],seal,cage,shard[0],shard[1],shard[2],shard[3],shard[4],tile,coreBox}){
            auto& obj=cast.all[id];
            for(auto& a:obj.inst){
                V q=a.p.xyz-target;
                float d=dot(q,v);if(d<-.12f||d>dist+.48f)continue;
                V side=q-d*v;float rr=len(side);
                float scale=std::max({len(a.x.xyz),len(a.y.xyz),len(a.z.xyz)});
                float r=width*sat(1-d/dist)+obj.radius*scale*.85f;
                if(rr>=r||id==cage)continue;
                float gain=sm(-.12f,.31f,d)*sm(dist+.48f,dist,d)*k;
                V push=rr>.0001f?side/rr:face(v).x;
                a.p.xyz+=push*((r-rr)*gain);
            }
        }
    }
    void seconds(V p,float r,float shift,float strength,int n=60){
        for(int i=0;i<n;i++){
            float d=frac((shift-i)/n)*n;
            float amount=expf(-d*.49f)*strength;
            T k=P(p)*RZ(-i*tau/n)*P(0,r,0);
            cast.show(spark,k*S(.0054f*r,r*(.037f+.16f*amount),.0081f*r),i%5?ice:sun,.086f+2.13f*amount);
        }
    }
    void wheels(T tr,int n,float angle,bool brassOnly=false){
        Random r{591};
        for(int i=0;i<n;i++){
            float a=i*2.39996f;
            float v=r.f(2.1f,5.83f),d=r.f(.54f,1.649f),z=r.f(-2.1f,-.6f);
            T k=tr*P(polar(a)*v+Z*z)*rot(r.s()*.21f,r.s()*.17f,(i%2?-1:1)*angle/d+a)*S(d);
            cast.show(gear[brassOnly?0:(i+1)%3],k,W,.63f+quick*.78f);
            cast.show(bar,k*P(0,0,-1.14f)*S(.13f,.13f,2.53f));
        }
    }
    void ropes(T tr,float speed,int n=7){
        for(int j=0;j<n;j++){
            float x=(j%2?1:-1)*(2.32f+rnd(101+j)*3.92f);
            T a=tr*P(x,7,-j*2.12f)*RZ(.34f*sinf(j+speed*.53f)+x*.031f);
            cables(a,33,15.8f,.86f*cosf(speed*.53f+j));
        }
    }
    void timeField(float turn,float power,int n=10){
        Random r{672};
        for(int i=0;i<n;i++){
            float a=i*2.39996f,d=r.f(5.21,13.22);
            T p=P(polar(a)*d-Z*r.f(3.12f,13.61f))*rot(r.s()*.82f,r.s()*.95f,i+.21f*turn);
            clock(p*S(r.f(1.32,3.87)),turn*(i%2?1:-1),power,turn*1.42f,false);
        }
    }
    void spiralStair(T tr,float slide,float warp,int n=70,int count=2){
        for(int i=0;i<n;i++){
            float phi=i*.131f+slide;
            float z=(i-n*.5f)*.68f;
            for(int j=0;j<count;j++){
                float a=phi+tau*j/count;
                T basis=tr*P(0,0,z)*RZ(a);
                T q=basis*P(4.63f+.56f*sinf(.17f*i+slide),0,0)*RX(.72f+warp*.51f*sinf(a));
                cast.show(stone[(i+j)&1],q*S(2.79f,1.0f,.95f));
                cast.show(bar,q*P(1.34f,.36f,0)*S(.046f,.81f,.046f));
                cast.show(spark,q*P(-1.27f,.056f,0)*S(.048f,.026f,.89f),i%4?ice:sun,.5f+1.82f*attack);
            }
        }
    }
};
