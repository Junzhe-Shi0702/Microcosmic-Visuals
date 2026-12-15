#pragma once
#include "studio.hpp"
#include "basilica.hpp"
#include "garden.hpp"
struct World:Studio,Basilica,Garden {
    World(){buildBasilica(cast);buildGarden(cast);}
    void arcade(T tr,int bays,float grown=0,float windows=0,float power=1,bool roof=true,float built=-1){
        Random r{303};
        for(int j=0;j<bays;j++){
            float z=-j*6.f;
            float rise=built<0?1.f:.697f+.303f*(.11f*built+.89f*sm(.119f*j-.385f,.119f*j-.081f,built));
            for(float side:{-1.f,1.f}){
                T t=tr*P(5*side,0,z)*S(1,rise,1);
                cast.show(pillar,t,W,power);
                if(windows>0&&j<bays-1){
                    T p=tr*P(side*5.3f,.32f,z-3)*RY(piF/2)*S(1.54f,1.02f*rise,1.1f);
                    cast.show(lancet,p,W,power*windows);
                }
                if(grown>.012f){
                    for(int k=0;k<4;k++){
                        float y=r.f(2.6f,8.26f);
                        T u=t*RY(r.s()*piF)*P(0,y,.61f);
                        cast.show(ivy[k%2],u*S(r.f(.61f,1.43f)*grown));
                    }
                    for(int k=0;k<5;k++){
                        T u=t*RY(r.s()*piF)*P(0,.016f,1.14f);
                        cast.show(fern[0],u*S(r.f(.71f,1.83f)*grown));
                    }
                }
                if(j<bays-1){
                    cast.show(bar,t*P(0,.94f,-3)*S(.14f,.102f,5.24f));
                    for(int k=0;k<5;k++)cast.show(finial,t*P(0,-.198f,-1-k)*S(.78f),W,power);
                }
            }
            if(roof)cast.show(vault,tr*P(0,8.26f*rise,z),W,power);
        }
    }
    void floorway(T tr,int rows,float wave,float flutter,float shatter=0,bool checker=true,int id=42){
        Random gen{unsigned(id)};
        for(int i=0;i<rows;i++)for(int j=-4;j<=4;j++){
            float ahead=wave-i-.37f*abs(j);
            float raise=(1-sm(.0f,3.8f,ahead))*(sm(-1.5f,.41f,ahead));
            float lift=flutter*raise;
            float turn=(i+j)%2?-1:1;
            float noise=gen.f(),tilt=gen.s(),lag=gen.f();
            float breakUp=sm(.47f*noise,1.f,shatter);
            V p={float(j),lift*(.22f+.17f*abs(j)),-float(i)};
            p+=breakUp*V{j*.74f*noise,(tilt*6.6f-.83f)*(.31f+lag),tilt*4.75f};
            T a=tr*P(p)*RX(tilt*breakUp*4.1f-turn*lift*.37f)*RZ(breakUp*lag*6.5f);
            int pick=(abs(j)==3?2:(checker?((j+i+9)&1):1));
            cast.show(stone[pick],a,V{1,.986f,.95f}*(1-.17f*noise),.38f+2.84f*raise);
            if(raise>.016f&&abs(j)<3){
                cast.show(spark,a*P(0,.033f,-.465f)*S(.864f,.014f,.011f),ice,raise*1.66f);
            }
        }
    }
    void apse(T tr,float rotate,float power=1,bool timepiece=false){
        cast.show(rose,tr*RZ(rotate*.08f)*S(4.7f),W,power);
        if(timepiece)clock(tr*P(0,0,.63f)*RZ(rotate*.25f)*S(3.54f),rotate,power,-rotate*.79f);
        else {
            cast.show(bezel,tr*P(0,0,.42f)*RZ(rotate*.26f)*S(4.91f),W,power);
            cast.show(gear[1],tr*P(0,0,-.86f)*RZ(rotate*-.17f)*S(5.47f),W,power);
        }
    }
    void skyline(T tr,int count,float inner,float outer,float hi,float energy,int color=0,unsigned seed=691,bool thick=false,float built=-1){
        Random gen{seed};float spread=tau/count;
        for(int j=0;j<count;j++){
            float ang=spread*(j+gen.s()*.27f)+.13f;
            float rad=gen.f(inner,outer);
            float k=gen.f(.47f,1.71f)*hi;
            float h=gen.f(-8.5f,1.52f)*hi;
            T p=tr*P(spin(ang)*rad+Y*h)*RY(gen.f()*piF);
            int variant=(j%3==1?color:(j%2?2:0));
            bool near=j%5==0||thick||rad<inner+.137f*(outer-inner);
            if(built>=0){
                float start=.047f+.54f*rnd(713+j);
                float progress=.29f*built+.71f*sm(start,start+.397f,built);
                p=p*P(0,-(1-progress)*k*4.46f,0);
            }
            cast.show(tower[near?variant:3],p*S(k),W,energy);
            if(near&&j%4==0)cast.show(gear[j%3],p*P(0,6.5f*k,0)*RX(.4f*piF)*RZ(t*.34f+ang)*S(k*1.8f),W,energy);
        }
    }
    void petals(T tr,float open,int kind=0,float energy=1){
        cast.show(bar,tr*P(0,-.44f,0)*S(.061f,.917f,.061f),V{.32f,.82f,.31f});
        for(int i=0;i<6;i++)cast.show(petal[0],tr*RY(i*tau/6)*P(0,-.049,0)*RX(.46f)*S(.85f,.96f,.59f),V{.085,.44,.085},.06f);
        for(int j=0;j<27;j++){
            int n=j<12?12:j<21?9:6;
            int row=j<12?0:j<21?1:2;
            float u=(j-(row==0?0:row==1?12:21))/float(n);
            float p=sm(row*.132f+.09f*rnd(j+62),.73f+.119f*row,open);
            float a=tau*u+row*.27f;
            float tilt=mix(1.432f,.065f+row*.281f+.098f*sinf(a*4+t*.43f),p);
            float f=(1.31f-row*.217f)*(.972f+.061f*rnd(j+517));
            T k=tr*RY(a)*P(0,row*.06f,.093f)*RX(-tilt)*RZ(.135f*sinf(j+t*.63f))*S(f);
            cast.show(petal[kind],k,W,energy*(.91f+p*.41f));
        }
        cast.show(stamen,tr*S(.4f+.6f*open),W,energy);
    }
    void tree(T tr,float age,int kind,float energy=1,unsigned seed=314){
        float grow=std::max(.002f,sm(0,.56f,age));
        cast.show(root,tr*S(.88f+grow*.12f,grow,1),W,energy);
        Random r{seed};
        for(int j=0;j<38;j++){
            float a=j*2.399963f;
            float y=r.f(2.19f,4.51f);
            float tilt=r.f(.22f,1.38f)*(1-.26f*(y-2.19f));
            float len=r.f(.74f,1.42f),u=sm(.12f+.0104f*j,.58f+.0109f*j,age);
            T k=tr*P(.44f*sinf(y*1.1f),y*grow,0)*RY(a)*RX(tilt+.046f*sinf(a+t*.57f))*S(len*std::max(.003f,u));
            if(u>.01f)cast.show(branch[kind],k,W,energy*u);
        }
    }
    void pool(float y,float ripple,V tint=W,float power=1){
        s.other.x=y;s.other.y=1;
        cast.show(water,P(0,y,0),tint,power,0,0,ripple);
    }
    void meadow(T tr,int count,float rad,float grow,int kind=0,unsigned seed=673){
        Random gen{seed};
        for(int j=0;j<count;j++){
            float v=gen.f();float a=j*2.399963f+.24f*gen.s();float h=gen.s()*.049f;
            float u=sm(v*.59f,v*.59f+.39f,grow);
            float k=gen.f(.26f,.95f)*u;float r=rad*sqrtf(v);
            T p=tr*P(spin(a)*r+Y*h)*RY(a+gen.s()*1.14f)*RX(.13f*gen.s()+.06f*sinf(a+1.65f*t));
            if(k>.002f){
                cast.show(brush[kind],p*S(k*.81f));
                if(j%4==0)cast.show(fern[kind],p*S(k));
                if(j%3!=0){
                    cast.show(bar,p*P(0,.23f*k,0)*S(.012f*k,.5f*k,.012f*k),V{.19,.65,.12});
                    cast.show(flowerlet[j%5?kind:1-kind],p*P(0,.47f*k,0)*RX(-.31f)*S(k*.34f),W,.89f);
                }
            }
        }
    }
    void island(T tr,int k,float scale,float maturity,int kind,float energy=1){
        T t=tr*S(scale);
        cast.show(rock[k%3],t*S(1,1.13f,1));
        if(maturity>.085f)tree(t*P(0,.12f,0)*S(.166f),maturity,kind,energy,81+k);
        for(int j=0;j<8;j++){
            T q=t*RY(j*2.4f)*P(0,.088f,.62f);
            cast.show(brush[kind],q*S(.31f*maturity+.012f));
            cast.show(ivy[j%2],q*P(0,0,.218f)*S(.21f,.28f*maturity+.014f,.21f));
        }
    }
    void cables(T tr,int count,float length,float pull,float power=1){
        float spacing=length/count;
        for(int j=0;j<count;j++){
            float u=float(j)/count;
            float sag=sinf(u*piF)*pull;
            T k=tr*P(0,-length*u,sag)*RX(-atanf(piF*pull*cosf(u*piF)/length))*RY(piF*.5f*j+.39f);
            cast.show(link,k*S(spacing*1.13f),W,power);
        }
    }
    void shower(T tr,int count,float radius,float extent,float advance,float velocity,float energy,V tint=ice,unsigned seed=741){
        Random gen{seed};for(int i=0;i<count;i++){
            float a=gen.f()*tau;
            float d=radius*gen.f(.31f,1.11f);float v=gen.f(.4f,1.57f);
            float z=extent*frac(gen.f()+advance/extent*v);
            float l=velocity*gen.f(.3f,2.1f);
            T q=tr*P(polar(a)*d-Z*z)*RZ(a);
            cast.show(spark,q*S(.007f*v,.008f,l),i%5?tint:pearl,energy*v*sm(.06f,1.6f,z)*sm(extent,extent-4,z));
        }
    }
};
