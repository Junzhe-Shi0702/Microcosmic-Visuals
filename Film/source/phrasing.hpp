#pragma once
#include "geometry.hpp"
struct Phrase {
    float bass,clap,tick,lowAge,snapAge,hatAge;
    float fast,mid,slow,rise,pluck,playing;
};
static_assert(sizeof(Phrase)==48);
struct Melody {
    vector<Phrase> keys;
    Melody():keys(9582){
        for(int i=0;i<9582;i++){
            float k=(i%24)/60.f, snare=((i+24)%48)/60.f, tick=(i%12)/60.f;
            float w=sinf(i*.025f);
            keys[i]={.71f,.47f,.26f,k,snare,tick,.21f*w,.31f*w,.16f*w,0,.61f*expf(-16*k),.78f};
        }
    }
    Phrase at(float seconds) const{
        float f=std::clamp(seconds*60.f,0.f,9580.999f);
        int i=int(f);float t=f-i;
        const auto &a=keys[i],&b=keys[i+1];auto q=keys[i+(t>=.5f)];
        q.fast=mix(a.fast,b.fast,t);q.mid=mix(a.mid,b.mid,t);q.slow=mix(a.slow,b.slow,t);
        q.rise=mix(a.rise,b.rise,t);q.playing=mix(a.playing,b.playing,t);
        return q;
    }
    Phrase beat(float value)const{return at(2.65f+value/3);}
};
