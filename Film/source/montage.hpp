#pragma once
#include "edits.hpp"
#include "geometry.hpp"
using namespace edit;
// 以入镜代号指定过渡，所有时间均为 60 fps 成片帧。0 帧对齐实际剪点。
enum Matte {Hands=1,TileWave,Lens,Waves,Rosace,Prisms,Slant,Ink,Manual,Galaxy};
struct Join {Key in;int before,after;Matte matte;float x,y,angle;unsigned tint;float softness;};
inline constexpr Join joins[]={
    {k_launch,17,13,Lens,.50f,.50f,.11f,0x99eafb,1.06f},
    {k_bend,8,10,TileWave,.56f,.49f,.8f,0xafdfff,1},
    {k_glider,8,9,Lens,.511f,.48f,1.3f,0x67e9ff,1},
    {k_molten,7,8,Prisms,.51f,.48f,.07f,0xffb460,1},
    {k_spiral,7,8,Slant,.48f,.48f,-.69f,0xea7395,1},
    {k_bloom,29,35,Waves,.50f,.494f,.11f,0xbefff3,1.71f},
    {k_blue,14,15,Rosace,.51f,.47f,.13f,0x99eaff,1.31f},
    {k_shadow,7,8,Prisms,.495f,.48f,.37f,0xff9e6d,1},
    {k_pry,7,7,Hands,.511f,.51f,.61f,0xffba78,1.11f},
    {k_sail,7,11,Slant,.59f,.47f,.17f,0x7cdfff,1},
    {k_transit,11,11,Slant,.51f,.48f,1.26f,0xffce82,1},
    {k_corolla,8,10,Rosace,.5f,.53f,1.67f,0xffcb93,1.17f},
    {k_drum3,6,7,Lens,.51f,.49f,-.1f,0xffd342,1.14f},
    {k_horizon,12,16,Ink,.37f,.51f,-.41f,0xffcd73,1.3f},
    {k_melody,10,11,Hands,.50f,.408f,1.43f,0xffd494,1.11f},
    {k_arabesque,10,11,Manual,.54f,.61f,-.19f,0xffdf9c,1},
    {k_finale,11,12,Rosace,.497f,.48f,-.26f,0xffde8a,.98f},
    {k_endrise,8,10,Galaxy,.504f,.497f,-.36f,0xffc170,1.2f},
    {k_chase,11,0,Prisms,.516f,.52f,.18f,0x89dafa,1}
};
struct Match {
    int frame=-1;
    Join link{};
    float progress=0;
    bool enabled()const{return frame>=0;}
};
inline Match transition(int frame){
    for(const auto& j:joins){
        int center=cues[j.in].start;
        if(frame>=center-j.before&&frame<=center+j.after){
            float x=frame-center;
            float p=j.after==0?1.f+x/j.before:.5f+.5f*x/(x<0?j.before:j.after);
            return {center,j,.51f*p+.49f*sm(p)};
        }
    }
    return {};
}
struct JoinUniform{Q control,anchor,hue;};
