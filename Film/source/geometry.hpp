#pragma once
#include <simd/simd.h>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include <map>
#include <string>
#include <fstream>
#include <numeric>
#include <functional>
#include <cstdio>
#include <cassert>
#include <stdexcept>
#include <filesystem>
#include <chrono>

using std::vector;
using std::string;
using V=simd_float3;
using Q=simd_float4;
struct V2{
    float x=0,y=0;
    V2 operator-(V2 b) const{return {x-b.x,y-b.y};}
    V2& operator+=(V2 b){x+=b.x;y+=b.y;return *this;}
    V2& operator/=(float a){x/=a;y/=a;return *this;}
};
using M=simd_float4x4;
constexpr float piF=3.14159265359f, tau=2*piF, deg=piF/180;
constexpr V X={1,0,0},Y={0,1,0},Z={0,0,1},O={0,0,0},W={1,1,1};
inline float sat(float a){return std::clamp(a,0.f,1.f);}
inline float sq(float a){return a*a;}
inline float frac(float a){return a-floorf(a);}
inline float ramp(float a,float b,float x){return sat((x-a)/(b-a));}
inline float sm(float x){x=sat(x);return x*x*(3-2*x);}
inline float sm(float a,float b,float x){return sm((x-a)/(b-a));}
inline float ease(float x){return 1-sq(1-sat(x));}
inline float inout(float t){t=sat(t);return t*t*t*(10+t*(6*t-15));}
template<class T>inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline float dot(V a,V b){return simd_dot(a,b);}
inline V cross(V a,V b){return simd_cross(a,b);}
inline float len(V a){return simd_length(a);}
inline V unit(V a){return simd_length_squared(a)<1.e-16f?Y:simd_normalize(a);}
inline Q to4(V a,float w=0){return {a.x,a.y,a.z,w};}
inline V rgb(unsigned int c){
    V s=V{float(c>>16&255),float(c>>8&255),float(c&255)}/255.f;
    return s*s;
}
inline V polar(float t){return V{cosf(t),sinf(t),0};}
inline V spin(float t){return V{cosf(t),0,sinf(t)};}
inline V spherePoint(float t,float z){return polar(t)*sqrtf(std::max(0.f,1-z*z))+Z*z;}
inline unsigned noiseInt(unsigned a){
    a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;a^=a>>16;return a;
}
inline float rnd(int n){return float(noiseInt(n)>>8)*5.960464477539063e-8f;}
struct Random{
    unsigned a;
    float f(){return rnd(int(++a));}
    float f(float lo,float hi){return mix(lo,hi,f());}
    int i(int n){return int(f()*n);}
    float s(){return 2*f()-1;}
    V dir(){float u=f();return spherePoint(tau*u,s());}
    V cube(){return {s(),s(),s()};}
};
struct T{
    V x=X,y=Y,z=Z,p=O;
    inline V v(V a)const{return a.x*x+a.y*y+a.z*z;}
    inline V pt(V a)const{return v(a)+p;}
    inline T operator*(const T& b)const{return {v(b.x),v(b.y),v(b.z),pt(b.p)};}
    T normal()const{
        T n{cross(y,z),cross(z,x),cross(x,y)};
        float d=dot(n.x,x);
        float k=1/(fabsf(d)>1e-12f?d:copysignf(1e-12f,d));
        return {n.x*k,n.y*k,n.z*k};
    }
};
inline T P(V a){return {X,Y,Z,a};}
inline T P(float x,float y,float z){return P(V{x,y,z});}
inline T S(V a){return {X*a.x,Y*a.y,Z*a.z};}
inline T S(float a){return S(W*a);}
inline T S(float x,float y,float z){return S(V{x,y,z});}
inline T RX(float t){float c=cosf(t),s=sinf(t);return {X,Y*c+Z*s,Z*c-Y*s};}
inline T RY(float t){float c=cosf(t),s=sinf(t);return {X*c-Z*s,Y,Z*c+X*s};}
inline T RZ(float t){float c=cosf(t),s=sinf(t);return {X*c+Y*s,Y*c-X*s,Z};}
inline T rot(float x,float y,float z){return RZ(z)*RY(y)*RX(x);}
inline T face(V dir,V up=Y){
    V z=unit(dir);
    if(fabsf(dot(z,up))>.999f)up=X;
    V x=unit(cross(up,z));
    return {x,cross(z,x),z};
}
inline T between(V a,V b,float radius=1){return P((a+b)*.5f)*face(b-a)*S(radius,radius,len(b-a));}
inline M rows(Q a,Q b,Q c,Q d){return simd_transpose(M{{a,b,c,d}});}
enum Surface {Plain,Alloy,Stone,Crystal,Shell,Wing,Petal,Leaf,Water,Night,Opal,Porcelain,Fabric,Rock,Scale,Core,Eye,Window,Glow,Planet,Rings,Incandescent,PrismFilm,KeyIvory};
struct Paint{
    V c;float rough,metal,lit;int type;
    Paint(V c=W,float r=.4f,float m=.1f,float l=0,int t=Plain):c(c),rough(r),metal(m),lit(l),type(t){}
    Paint shade(float v)const{auto p=*this;p.c*=v;return p;}
    Paint tint(V v)const{auto p=*this;p.c*=v;return p;}
    Paint light(float v)const{auto p=*this;p.lit=v;return p;}
};
const V ice=rgb(0x50eaff), sun=rgb(0xffb04e), mint=rgb(0x4effc5), pearl=rgb(0xfff2cd), violet=rgb(0xb685ff), red=rgb(0xff3a2c), pink=rgb(0xff5790);
const Paint gold{rgb(0xd49748),.255f,.89f,0,Alloy}, brass{rgb(0x936439),.345f,.84f,0,Alloy}, pale{rgb(0xffda87),.22f,.8f,0,Alloy}, ebon{rgb(0x282536),.28f,.63f,0,Alloy}, iron{rgb(0x485369),.32f,.76f,0,Alloy}, steel{rgb(0xb8c2dc),.2f,.91f,0,Alloy}, milk{rgb(0xe3d6b7),.44f,.12f,0,Stone}, basalt{rgb(0x383745),.54f,.25f,0,Stone}, slate{rgb(0x575364),.45f,.25f,0,Stone}, glass{ice,.125f,.64f,.6f,Crystal};
inline Paint lit(V c,float e=2.3f){return {c,.25f,.18f,e,Glow};}
inline Paint gem(V c,float e=.45f){return {c,.126f,.61f,e,Crystal};}
struct Vertex{Q p,n,c,m;};
struct Geo{
    vector<Vertex> v;
    vector<uint32_t> idx;
    uint32_t vert(V p,V n,Paint c,float u=0,float w=0,float custom=0){
        uint32_t k=v.size();v.push_back({to4(p,u),to4(n,w),to4(c.c,c.type),Q{c.rough,c.metal,c.lit,custom}});return k;
    }
    void tri(uint32_t a,uint32_t b,uint32_t c){idx.insert(idx.end(),{a,b,c});}
    void quad(uint32_t a,uint32_t b,uint32_t c,uint32_t d){idx.insert(idx.end(),{a,b,c,a,c,d});}
    void plane(V a,V b,V c,V d,V normal,Paint mat){
        auto i=vert(a,normal,mat,0,0);vert(b,normal,mat,1,0);vert(c,normal,mat,1,1);vert(d,normal,mat,0,1);
        quad(i,i+1,i+2,i+3);
    }
    void facet(V a,V b,V c,Paint m,V hint=O,float tone=0){
        V n=unit(cross(b-a,c-a)); if(dot(n,hint)<0)n=-n;
        auto k=vert(a,n,m,0,0,tone);vert(b,n,m,1,0,tone);vert(c,n,m,.5f,1,tone);tri(k,k+1,k+2);
    }
    void add(const Geo& g,T xf={},V tint=W,float emit=1){
        uint32_t base=v.size();T nm=xf.normal();
        if(v.capacity()<v.size()+g.v.size())v.reserve((v.size()+g.v.size())*1.4f);
        for(auto a:g.v){a.p.xyz=xf.pt(a.p.xyz);a.n.xyz=unit(nm.v(a.n.xyz));a.c.xyz*=tint;a.m.z*=emit;v.push_back(a);}
        for(auto k:g.idx)idx.push_back(base+k);
    }
    // 六面、十二道倒角与八个角面。尺寸为完整的边长。
    void box(T t,V dims,Paint m,float bevel=0){
        V h=dims*.5f;float b=std::min(simd_reduce_min(h)*.8f,bevel);
        V a=h-W*b;T nm=t.normal();V dir[3]={X,Y,Z};
        auto side=[&](V p,V du,V dv,V n){
            plane(t.pt(p-du-dv),t.pt(p+du-dv),t.pt(p+du+dv),t.pt(p-du+dv),unit(nm.v(n)),m);
        };
        for(int j=0;j<3;j++){
            V u=dir[j],v1=dir[(j+1)%3],w=dir[(j+2)%3];
            for(float q:{-1.f,1.f}){
                side(u*h*q,v1*a,w*a,u*q);
                if(b>0)for(float k:{-1.f,1.f}){
                    V n=u*q+v1*k;
                    side(n*(a+W*(b*.5f)),(u*q-v1*k)*(b*.5f),w*a,n);
                }
            }
        }
        if(b>0)for(int i=0;i<8;i++){
            V f=V{(i&1)?-1.f:1.f,(i&2)?-1.f:1.f,(i&4)?-1.f:1.f};V o=f*a;
            facet(t.pt(o+X*f*b),t.pt(o+Y*f*b),t.pt(o+Z*f*b),m,nm.v(f));
        }
    }
    void block(V p,V size,Paint m,float b=0){box(P(p),size,m,b);}
    void line(V a,V b,float w,float h,Paint m){box(between(a,b),V{w,h,1},m);}
    // 旋转轴是局部 Z。剖面依次给出半径和高度。
    void lathe(T xf,const vector<V2>& keys,Paint mat,int n=48,float start=0,float arc=tau,bool smooth=false){
        int h=keys.size();auto nm=xf.normal();
        for(int j=0;j<h-1;j++){
            uint32_t base=v.size();
            for(int i=0;i<=n;i++){
                float u=float(i)/n;V a=polar(start+arc*u);
                for(int l=0;l<=1;l++){
                    int k=j+l;V2 pt=keys[k],d=keys[j+1]-keys[j];
                    if(smooth)d=keys[std::min(k+1,h-1)]-keys[std::max(k-1,0)];
                    V nor=unit(a*d.y-Z*d.x);
                    vert(xf.pt(a*pt.x+Z*pt.y),unit(nm.v(nor)),mat,u,float(k)/(h-1));
                }
                if(i){auto k=base+2*i;quad(k-2,k,k+1,k-1);}
            }
        }
    }
    void ring(T t,float r0,float r,float h,Paint c,int count=48,float b=0,float start=0,float arc=tau){
        float z=.5f*h;b=std::min(b,std::min(.8f*z,(r-r0)*.4f));
        vector<V2> k={{r0+b,-z},{r-b,-z}};
        if(b>0)k.push_back({r,-z+b});
        k.push_back({r,z-b});
        if(b>0)k.push_back({r-b,z});
        k.push_back({r0+b,z});
        if(r0>.0001f){if(b>0)k.push_back({r0,z-b});k.push_back({r0,-z+b});if(b>0)k.push_back(k[0]);}
        lathe(t,k,c,count,start,arc);
        if(arc<tau-.0001f)for(int j=0;j<2;j++){
            V u=polar(start+j*arc);V vn=unit(t.normal().v(cross(Z,u)*(j?1.f:-1.f)));
            plane(t.pt(u*r0-Z*z),t.pt(u*r-Z*z),t.pt(u*r+Z*z),t.pt(u*r0+Z*z),vn,c);
        }
    }
    void disc(T t,float r,float h,Paint c,int n=40,float b=0){ring(t,0,r,h,c,n,b);}
    void rod(V a,V b,float r,Paint c,int n=8,float endRatio=1){
        if(len(a-b)<1.e-6f)return;
        T t=between(a,b);
        lathe(t,{{r,-.5f},{r*endRatio,.5f}},c,n);
    }
    void ball(T t,Paint c,int m=16,int n=10){
        T nm=t.normal();uint32_t base=v.size();
        for(int j=0;j<=n;j++){
            float w=float(j)/n,lat=(w-.5f)*piF;
            for(int i=0;i<=m;i++){
                float u=float(i)/m;V a=polar(u*tau)*cosf(lat)+Z*sinf(lat);
                auto k=vert(t.pt(a),unit(nm.v(a)),c,u,w);
                if(i&&j)quad(k-m-2,k-m-1,k,k-1);
            }
        }
    }
    void bead(V pos,float r,Paint c,int m=10,int n=6){ball(P(pos)*S(r),c,m,n);}
    void wire(const vector<V>& points,float r,Paint c,int sides=6,float endRatio=1){
        if(points.size()<2)return;
        V prev=face(points[1]-points[0]).x;
        for(int j=0,n=int(points.size());j<n;j++){
            V d=unit(points[std::min(n-1,j+1)]-points[std::max(j-1,0)]);
            V e=unit(cross(d,prev));prev=cross(e,d);float u=float(j)/(n-1);
            for(int i=0;i<=sides;i++){
                float a=float(i)/sides*tau;V b=cosf(a)*prev+sinf(a)*e;
                auto k=vert(points[j]+b*r*mix(1.f,endRatio,u),b,c,u,float(i)/sides);
                if(i&&j)quad(k-sides-2,k-sides-1,k,k-1);
            }
        }
    }
    template<class F>void curve(F path,float r,Paint c,int n=32,int sides=6,float tip=1){
        vector<V> pts; for(int i=0;i<=n;i++)pts.push_back(path(float(i)/n));wire(pts,r,c,sides,tip);
    }
    void torus(T t,float radius,float tube,Paint m,int n=64,int ns=8,float a=0,float arc=tau){
        curve([&](float u){return t.pt(polar(a+u*arc)*radius);},tube,m,n,ns);
    }
    template<class F>void patch(F fn,int m,int n,Paint paint,float id=0){
        for(int j=0;j<=n;j++)for(int i=0;i<=m;i++){
            float u=float(i)/m,w=float(j)/n;
            V a=fn(u,w);
            V dx=fn(sat(u+.001f),w)-fn(sat(u-.001f),w),dy=fn(u,sat(w+.001f))-fn(u,sat(w-.001f));
            uint32_t k=vert(a,unit(cross(dx,dy)),paint,u,w,id);
            if(i&&j)quad(k-m-2,k-m-1,k,k-1);
        }
    }
    void extrude(const vector<V2>& points,T t,float depth,Paint paint){
        V2 center={0,0};for(auto p:points)center+=p;center/=float(points.size());
        V z=Z*depth*.5f;
        for(int i=0,n=points.size();i<n;i++){
            V a={points[i].x,points[i].y,0},b={points[(i+1)%n].x,points[(i+1)%n].y,0},c={center.x,center.y,0};
            for(float sign:{-1.f,1.f})facet(t.pt(c+z*sign),t.pt(a+z*sign),t.pt(b+z*sign),paint,t.z*sign);
            V nn=unit(cross(t.v(a-b),t.z));
            plane(t.pt(a-z),t.pt(b-z),t.pt(b+z),t.pt(a+z),nn,paint);
        }
    }
};
struct Item {Q x,y,z,p,tint,extra;};
struct Object {string name;Geo geo;vector<Item> inst;float radius=0;};
struct Cast {
    vector<Object> all;
    std::map<string,int> names;
    int make(string name,Geo g){
        if(names.count(name))throw std::runtime_error("duplicate "+name);
        int id=int(all.size());names[name]=id;
        float radius=0;for(auto a:g.v)radius=std::max(radius,len(a.p.xyz));
        all.push_back({name,std::move(g),{},radius});return id;
    }
    void reset(){for(auto& item:all)item.inst.clear();}
    void show(int id,T f={},V color=W,float emit=1,float hue=0,float seed=0,float value=0,float flag=0){
        all.at(id).inst.push_back({to4(f.x),to4(f.y),to4(f.z),to4(f.p,1),to4(color,emit),{hue,seed,value,flag}});
    }
    void show(const string& name,T f={},V color=W,float emit=1,float hue=0,float seed=0,float value=0,float flag=0){
        show(names.at(name),f,color,emit,hue,seed,value,flag);
    }
    void stats(){
        size_t v=0,k=0;for(auto& a:all){v+=a.geo.v.size();k+=a.geo.idx.size()/3;}
        fprintf(stderr,"几何体 %lu  顶点 %zu  三角面 %zu  %.1f MiB\n",all.size(),v,k,(v*sizeof(Vertex)+12.*k)/1048576);
    }
};
