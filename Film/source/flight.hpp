#pragma once
#include "unseal.hpp"
struct Flight:Unseal{
    void belt(T tr,float turn,float radius,int n,float size,V tint,unsigned seed=991){
        Random r{seed};
        for(int i=0;i<n;i++){
            float phi=tau*(i+r.f())/n,v=r.s(),h=r.s(),speed=r.f(.76f,1.08f);
            float k=size*(.076f+powf(r.f(),4));
            T a=tr*RZ(phi+turn*speed)*P(radius*(1+.15f*v),0,radius*.071f*h)*rot(.86f+phi,turn*v,h*4);
            if(i%17==0)cast.show(tile,a*S(k),tint);
            else cast.show(shard[i%5],a*S(k*.53f,1.67f*k,k*.77f),tint,.72f+.42f*quick);
        }
    }
    void airLane(float z,float progress,int mood,float energy,bool waterOn=true){
        palette(mood);s.skyMode=mood==6?0:3;s.depth=mood==6?.015f:.011f;
        s.span=31;s.aimShadow=V{0,4,z-8};s.halo=mood==2?.43f:.41f;s.env=.82f;
        s.sun=unit(V{-.472f,.271f,-.934f});
        s.fog=mood==6?rgb(0x9285a7)*.67f:rgb(0x40336a)*.51f;
        if(waterOn)pool(-.68f,3.1f+3.61f*progress,W,.33f);
        Random r{774};
        for(int i=0;i<18;i++)for(float side:{-1.f,1.f}){
            float x=side*(5.78f+r.f(0,2.3f)),d=7.17f-i*5.88f;
            if(shot==k_sail&&side>0&&i==9)x+=2.33f;
            float h=r.f(.78f,1.41f);
            float y=r.f(-6,-1.27f);
            T k=P(x,y,d)*RY(.48f*r.s());
            // 每座塔保留地基和原塔尖，未解锁的楼层沉入水线下，升起后停在新高度。
            const Action& step=building[2*i+(side>0)];
            float rise=step.count?step.ratio:1.f;
            float drive=step.drive;
            float lost=(1-rise)*(4.48f+.17f*(i%3));
            T lift=k*P(0,-lost*h,0);
            cast.show(tower[i%3],lift*S(h),W,energy*(.71f+.29f*rise+.71f*drive));
            // 外层套筒不动。金色楼层线随着塔身升高逐道露出水面。
            if(step.count){
                T foundation=P(x,-.67f,d);
                cast.show(gear[1],foundation*RX(-piF*.5f)*RZ(-side*(.072f*move+.17f*step.turn))*S(h*1.65f),W,.91f);
                for(int floor=0;floor<=2;floor++){
                    float level=4.54f+1.535f*floor;
                    T seam=lift*P(0,h*level,0)*RX(piF*.5f);
                    cast.show(meridian,seam*RZ(side*(step.turn*.122f+.24f*floor))*S(1.31f*h),W,.83f+drive*.61f);
                    cast.show(halo,seam*S(1.337f*h),i%3?ice:sun,.56f+.93f*drive);
                }
            }
            if(i%2==0){
                cast.show(gear[1],lift*P(0,6.99f*h,0)*RX(piF*.42f)*RZ(side*(.04f*move+.21f*step.turn))*S(2.03f*h),W,.88f);
                cast.show(halo,lift*P(0,6.38f*h,0)*RX(piF*.51f)*S(2.13f*h),i%4?ice:sun,energy);
            }
            T p=P(side*r.f(12.1f,21.38f),r.f(-6.13f,-2.14f),d+r.s()*4.1f);
            cast.show(tower[(i%5)?3:2],p*S(r.f(1.14f,2.42f)),W,energy);
        }
        for(int j=0;j<5;j++){
            T k=P(0,4.73f,-9-18*j)*RZ(.19f*j+.23f*sinf(t));
            cast.show(hollow,k*S(6.53f),W,.61f+heat);
            cast.show(halo,k*S(5.16f),j%2?ice:sun,.63f+.41f*accent);
        }
        shower(P(0,3,z),183,7.71f,39,9.31f-z,.5f+.44f*accent,.68f,pearl);
        vapor(V{0,3,z-4},16,1.14f,pearl,881);
    }
    void birth(){
        palette(7);s.skyMode=2;s.sun=unit(V{-.34f,.39f,-.97f});s.halo=.28f;s.depth=.011f;
        float age=b-304, lift=sm(-.01f,.41f,u);
        float distance=4.33f+5.19f*e;
        s.cam(V{-.29f+2.69f*p,.41f+1.1f*sinf(piF*p),distance},V{.0,.16f*arcAt(b).height,.0},48+3.3f*p,-8+31*p,.0034f);
        T tr=P(-.19f*p,.23f*phr.mid,.31f*p)*RZ(-.13f+.27f*p)*RY(-.21f*p);
        float expansion=sm(-.043f,.298f,u);
        spiralSpace(tr*RX(-.21f-.38f*p),1.17f+3.09f*expansion+.69f*p,-1.72f+.41f*age+.31f*phr.mid,.092f,.911f,2593,.883f);
        for(int j=0;j<3;j++){
            float orbit=j*2.094f+.31f*age;
            T tr0=tr*RZ(orbit+.076f*movement.turn*(j%2?-1:1))*RY(.057f*movement.drive+.167f+.51f*expf(-u*5.1f)+.17f*sinf(.76f*age+j))*RX(.73f-.27f*lift);
            float radius=1.04f+j*.39f+expansion*(1.83f+.46f*j)+1.71f*e;
            cast.show(meridian,tr0*RZ(-.21f*move+(j%2?-.084f:.143f)*movement.turn)*S(radius),W,1.07f+boom+movement.kick*.38f);
            cast.show(halo,tr0*S(radius+.11f),j%2?ice:sun,.631f+.21f*quick);
        }
        T ring=P(0,0,-1.13f)*RZ(.081f*age);
        cast.show(bezel,ring*RZ(1.31f*e-.107f*movement.turn)*S(1.51f+4.66f*e),W,.96f+quick*.57f);
        cast.show(hollow,ring*RZ(-.14f*age+.087f*movement.turn)*S(2.51f+4.88f*e),W,1.13f);
        starlight(ring*S(1.16f+2.76f*e),age*1.63f,.32f+.68f*lift,.81f,48);
        corona(ring,325,1.21f+4.37f*e,.203f,1.27f+.48f*heat,ice);
        wheelGlass(.24f+1.06f*e,W,373);reveal(O,1.57f);
        cast.show(halo,tr*S(.54f+8.31f*e),ice,1.71f*(1-e));
        cast.show(halo,tr*S(.51f+6.41f*e),sun,1.41f*(1-e));
        for(int j=0;j<4;j++){
            auto arc=[&](float value){
                float q=value-304;
                float phi=1.3f*q+j*piF*.5f;
                float h=.41f+q*.48f;
                return tr.pt(polar(phi)*h+Z*(.79f+.16f*sinf(phi)+.128f*q));
            };
            trail(arc,b,std::min(2.68f,std::max(.03f,age)),.0124f,j%2?ice:pearl,1.74f,82,1);
            cast.show(vane,P(arc(b))*S(.133f),j%2?ice:pearl,1.57f);
        }
        s.point(0,V{-.3f,1.7f,1.74f},ice*2.31f,1.73f);s.point(1,V{1.1f,-.87f,.91f},sun*2.63f,1.37f);
        vapor(O,11,1.23f,pearl,1484);s.exposed=.74f;s.bloom=.181f;
        punct(1.27f,1.63f);s.impact+=.143f*hit;
    }
    void skyRun(){
        if(shot==k_birth){birth();return;}
        if(shot==k_wings){
            palette(7);s.sun=unit(V{-.41f,.4f,-1});s.halo=.21f;s.depth=.008;
            V aim={-.91f+2.01f*p,.27f-.48f*u,.19f};
            s.cam(aim+V{-.46f,-.51f,3.86f-1.38f*u},aim,49,12+21*p,.0091f);
            spiralSpace(P(-1.31f,-.92f+.22f*p,-1.86f)*RX(-.67f),5.61f,1.28f+.41f*(b-310),.17f,.87f,1167,.922f);
            s.bloom=.111f;s.streak=.028f;
            cast.show(meridian,P(0,0,-1.3f)*RX(-.61f)*RZ(-.37f*move+.159f*movement.turn)*S(3.24f),W,.94f+.37f*movement.drive);
            auto v=[](float x){
                float h=(x-310)/3;
                return V{-1.61f+3.26f*h,.16f+.23f*sinf(h*4.1f),.092f-.23f*h};
            };
            inwardTrail(v,b,.79f,2.14f,.12f,1.13f,4);
            cometField(P(0,0,-1.46f),193,3.24f,3.91f,.73f*b,ice,1.21f);
            s.exposed=.79;punct(.58f);return;
        }
        if(shot==k_sail){
            float bank=sm(318,324,b);
            auto path=[](float x){
                float v=x-313;
                return V{1.07f*sinf(v*.63f),3.283f+.854f*sinf(.67f*v)-.68f*sinf(.32f*v),1.37f-4.39f*v};
            };
            V q=path(b);airLane(q.z+6.17f,(b-313)/13,7,1.2f);
            s.key=rgb(0xffe2c1);
            float angle=-.56f+1.29f*p;
            V eye=q+V{5.83f*sinf(angle)-q.x*.36f,1.89f-1.36f*p+.26f*sinf(u*piF),5.83f*cosf(angle)};
            s.cam(eye,q+V{-.43f*sinf(.67f*b),.031f,-1.26f},52.6f+6*p,-23+41*sm(-.1f,.61f,u)-41*sm(.51f,1.09f,u),.0037f,5.81f);
            inwardTrail(path,b,1.087f,2.23f,.25f+.6f*bank,1.08f,4);
            // 先听见旋律的上扬，摄影机再追着越过水面。
            auto rail=arcAt(b);
            float h=1.58f*rail.height;
            s.eye.y+=h;s.look.y+=.33f*h;
            float sweep=-1.09f+1.86f*sm(u);
            s.eye.x+=sweep-1.39f*rail.side;s.look.x+=.19f*sweep-.45f*rail.side;
            s.bank+=.051f*rail.roll+deg*4.5f*sinf(piF*u);
            s.focus+=.21f*h;
            planets(P(-14,20,-101)*S(18.13f),.47f+u*.16f,mix(ice,sun,bank),.71f,-.27f);
            punct(.67f,.88f);s.echo+=.063f*heat;return;
        }
        if(shot==k_rotate){
            palette(2);s.skyMode=3;s.halo=.41f;s.eclipse=.153f;s.depth=.008;
            s.cam(V{-.51f+.86f*u,.89f+.67f*e,7.44f-3.62f*u},V{0,1.14f,-6},53,-18+153*p,.0047f,9.71f);
            T q=P(0,3.84,-15.83f)*S(5.26f);
            planets(q,t*.42f,sun,.96f,.273f);
            pool(-.16f,3+7*e,W,.39f);
            skyline(P(0,-6,0),47,15.11f,32,1.91f,1.04f,1,691,false,movement.ratio);
            auto path=[](float b){float v=b-326;return V{1.1f-.73f*v,1.28f+.31f*sinf(1.1f*v),1.8f-1.64f*v};};
            inwardTrail(path,b,.77f,1.97f,.86f,1.34f,3);
            vapor(Y,11);s.echo=.16f*e;punct(.64f);return;
        }
        if(shot==k_transit){
            palette(7);s.skyMode=2;s.halo=.32f;s.depth=.004f;
            s.cam(V{-.74f+.91f*u,1.11f-2.14f*u,9.81f-23.4f*twist},V{1.21f,-.11f,-6.36f-23.4f*twist},61,135+89*p,.0053f,8.6f);
            T q=P(-9.36f,2.6f,-15.3f)*RZ(.19f);
            cast.show(planet,q*RY(-.14f*t)*S(6.84f),V{.28,.45,.87},.93f);
            belt(q*RX(1.37f),.14f*t,13.41f,1221,.63f,W);
            belt(q*RX(1.26f),-.11f*t,11.06f,1561,.34f,V{.62,.8,1},1339);
            cast.show(halo,q*RX(1.41f+.043f*movement.drive)*S(12.31f),sun,.6f);
            for(int j=0;j<11;j++)cast.show(halo,q*RX(1.36f+.018f*sinf(j*.81f+.21f*movement.turn)+.019f*movement.drive)*S(12.51f+j*.19f),j%3?sun:ice,.52f);
            shower(P(s.eye),481,9.32f,38,24*twist,.76f,.81f,pearl);
            s.point(0,V{0,1,s.eye.z-5.6f},sun*5.67f,2.11f);
            s.echo=.14f+.16f*heat;punct(.68f);return;
        }
        if(shot==k_heaven){
            palette(7);s.skyMode=3;s.depth=.006f;s.halo=.41;
            s.sun=unit(V{-.45,.27,-1});s.key=rgb(0xffeabb);s.env=1.06f;
            s.cam(V{-1.23f+3.21f*p,3.42f+2.47f*e,6.68f+6.48f*e},V{0,6.41f,-5.1f},54, -12+19*p,.003f,14.31f);
            planets(P(5,9.4,-26)*S(8.61f),.1f*t,ice,.85f,.37f);
            pool(-.46,3.4+2*p,W,.33);skyline(P(0,-6,-4),96,20.83,36.2,1.66f,1.13f,0,917,false,movement.ratio);
            V drift={4.71f-9.43f*p,5.43f+2.36f*p+.68f*phr.mid,-8.71f+3.49f*e};
            T whale=P(drift)*RZ(.09f-.283f*p)*RY(.37f-.34f*p)*RX(.53f+.24f*p)*S(1.21f+.39f*e);
            leviathan(cast,whale,1.21f+3.14f*u,1.21f);
            s.point(0,drift+V{-1.46f,4.1f,2.57f},ice*5.14f,3.13f);
            s.point(1,drift+V{4.84f,-.71f,1.83f},sun*3.71f,2.38f);
            auto path=[](float q){float k=q-336;return V{4.36f-2.03f*k-1.71f*(1-sm(0,2.68f,k)),2.36f+.33f*k,2.06f-.37f*k};};
            inwardTrail(path,b,.54f,2.91f,.71f,1.11f,2);
            vapor(Y*5,16,1.22);punct(1.23f,.96f);return;
        }
        if(shot==k_satellites){
            palette(2);s.skyMode=2;s.depth=.0081f;s.halo=.28;
            pivot(O,10.83f-3.91f*e,-.58f+.78f*u,.16f-.24f*p,52,21-34*p,.007);
            planets(RZ(.64f*u+.082f*movement.turn)*S(2.291f),t*.31f,V{.51,.27,1},.97f,-.41f);
            belt(RX(1.31f),.54f*t,5.42f,675,.33f,W);
            cast.show(bezel,P(0,0,-2.71f)*S(4.06f)*RZ(-.09f*move+.146f*movement.turn),W,1.2f);
            s.point(0,V{2,1,1.3},violet*2.1f,3.91f);vapor(O);punct(.65f);return;
        }
        if(shot==k_winglets){
            palette(7);s.skyMode=3;s.env=.87f;s.depth=.008f;
            s.cam(V{2.21f-1.37f*p,1.83f+.74f*p,7.49f},V{.41f,4.17f,-1.46f},61,19-31*p,.0044f,9.47f);
            V q={2.83f-12.67f*e,5.87f+1.21f*u+.51f*phr.mid,-3.09f+1.37f*sinf(piF*u)};
            T whale=P(q)*RZ(-.31f-.19f*p)*RY(.31f+.46f*p)*RX(.19f+.66f*e)*S(1.43f);
            leviathan(cast,whale,5.97f+3.11f*u,1.23f);
            s.point(0,q+V{2.71f,-.41f,3.72f},ice*4.3f,2.86f);
            s.point(1,q+V{-3.71f,3.16f,1.89f},sun*4.71f,2.73f);
            auto path=[](float r){float v=r-344;return V{3.47f-1.67f*v,2.46f+.49f*sinf(.89f*v),1.42f-.197f*v};};
            inwardTrail(path,b,.53f,3.16f,.34f,1.21f,2);
            skyline(P(0,-8,-9),42,18.6f,39,1.21f,.83f,0,691,false,movement.ratio);pool(-.33f,.81f+u);
            planets(P(8.18f,9.37f,-31.41f)*S(10.41f),.23f*t,V{.39f,.81f,.91f},.83f,-.47f);
            vapor(Y*4,11,1.07f);punct(.86f);return;
        }
        if(shot==k_launch2){
            palette(7);s.skyMode=2;s.halo=.37f;s.depth=.018f;s.span=33;
            float z=5.21f-23.61f*twist;s.aimShadow=V{0,1,z-6};
            V q={.71f*sinf(.81f*b),1.26f+1.19f*arcAt(b).height,z};
            s.cam(q+V{-.53f,.68f,0},V{.31f,1.07f+.43f*arcAt(b).height,z-9.21f},63,38-67*p,.0034f,7.41f);
            for(int j=0;j<54;j++){
                float d=7.31f-j*1.07f,pre=z-d;
                float a=tau*(j%9)/9+.144f*move;
                float wave=expf(-sq((pre-4-16*phr.lowAge)/2.51f));
                for(float side:{-1.f,1.f}){
                    T ring=P(0,1.16f,d)*RZ(.123f*j+.037f*b)*P(side*(5.76f+.64f*sinf(a)),0,0);
                    T body=ring*RZ(side*piF*.5f)*RY(-.32f);
                    cast.show(tower[(j%2)?0:3],body*S(.57f,.193f,.54f),W,.57f+2.21f*wave);
                    cast.show(leaflet,ring*RZ(side==1?piF:0)*RX(a+.11f*movement.turn)*S(1.31f),W,1.14f+hats+wave);
                    cast.show(rod,ring*RY(piF*.5f)*S(.014f,.014f,6.83f),j%2?ice:sun,.73f+1.77f*wave);
                }
                if(j%9==0)cast.show(meridian,P(0,1,d-2)*RZ(.31f*move+.1047f*movement.turn)*S(4.33f),W,1.17f+.413f*movement.kick);
            }
            spiralSpace(P(0,1,-48),11.41f,.14f*b,.23f,.87f,691);
            auto path=[&](float a){float delta=b-a;return V{1.46f*sinf(.86f*a),1.47f+.61f*cosf(.84f*a),z-6.41f+delta*4.722f};};
            inwardTrail(path,b,.91f,2.04f,.29f,1.07f,3);
            shower(P(q),381,7.31f,28,11-z,.61f,.92f,pearl);punct(.72f);return;
        }
        if(shot==k_glide){
            palette(2);s.skyMode=2;s.depth=.0101f;s.halo=.19f;s.eclipse=0;
            float z=15.11f-10.34f*twist;
            s.cam(V{-3.47f+4.73f*u,1.64f+1.19f*arcAt(b).height,z},V{.4f,-.14f,-2.17f},51,28-76*p,.0037f,z-1.21f);
            T q=RZ(.73f-.66f*u)*RY(-.42f+.71f*p);
            eclipseLens(q*S(1.91f),.37f*move,.79f-.66f*p,1.23f);
            armillary(q*S(3.23f),.67f*b+.152f*movement.turn,.67f+.128f*movement.drive,1.09f,ice);
            belt(q*RX(.83f),.07f*b,6.31f,813,.19f,W);
            cometField(P(0,0,-5),391,9.64f,19.41f,11-z,pearl,.87f);
            auto path=[](float a){float v=(a-357)/4;
                return V{-1.98f+3.79f*v-.93f*v*v,.37f+.84f*sinf(3.81f*v),10.26f-8.17f*v};};
            inwardTrail(path,b,.58f,3.21f,.63f,1.06f,2);punct(.71f);return;
        }
        if(shot==k_corolla){
            palette(2);s.depth=.011f;
            s.cam(V{1.77f-2.65f*u,4.19f+4.18f*p,8.41f-1.67f*e},V{0,1.37f+1.74f*p,0},55,-16+33*p,.0058f);
            T q=RY(.41f*t)*RX(piF/2);
            cast.show(iris,q*S(3.61f));
            cast.show(bezel,q*P(0,0,.47)*S(4.1f),W,1.18f);
            for(int j=0;j<32;j++){
                T k=RY(j*tau/32+.21f*move)*P(0,0,1.61f)*RX(-1.48f+1.06f*p+.28f*movement.ratio+.11f*movement.kick)*RY(-piF/2);
                cast.show(wingShard,k*S(3.62f),W,.78f+accent);
            }
            float lift=sm(.015f,.731f,u),open=sm(.26f,.814f,u);
            V pos={.19f*cosf(b)*lift,1.48f+2.65f*lift+.33f*phr.mid,-.13f+.39f*lift};
            T germ=P(pos)*RZ(-.29f+.73f*u)*RY(.16f);
            cast.show(blackPearl,germ*S(.43f+.36f*open),sun,1.81f);
            armillary(germ*S(.37f+.69f*open),.83f*b,open,1.51f,sun);
            starlight(germ*S(.36f+.63f*open),b*.71f,open,1.31f,21,pearl);
            centerHit(pos);beamLight(pos,1.42f);
            debris({},373,3.64f,11,t*.83f,.312f,1.23f);
            reveal(pos,1.42f);vapor(O,11,1.3f);punct(.71f);return;
        }
        if(shot==k_flight){
            palette(7);s.skyMode=3;s.eclipse=0;s.depth=.012;
            s.sun=unit(V{.063,.08,-1});s.halo=.27;s.key=rgb(0xffc39e);
            s.cam(V{.39f-.71f*p,-.81f+1.37f*e,4.43f-2.14f*glide},O,48,-37+63*u,.0013f);
            T m=RZ(-.22f)*RX(-.19f+.33f*p);
            eclipseLens(m*RZ(.094f*movement.turn),.54f*b,.14f,1.31f);
            spiralSpace(P(0,0,-5),5.61f,-.43f*b,.11f,.73f,621);
            belt(m*RX(1.39f),-.46f*u,2.31f,673,.117f,W);
            corona(P(0,0,-1),214,2.46f,.27f,.83f,sun);
            cast.show(quasar,P(0,0,1.031f)*S(.016f+.21f*powf(u,9)),ice,1.36f);
            s.echo=.087f*glide;vapor(O,4,.73f);punct(.65f);return;
        }
        int n=shot-k_drum1;palette(n<2?7:2);
        pivot(O,5.31f-.51f*n-1.19f*u,.67f-.26f*n,.31f-.17f*n,41,46-26*n-21*u,.007f);
        cast.show(star,RY(t*.76f)*S(.69f+.13f*n),n<2?ice:sun,.79f+.39f*e);
        cast.show(hollow,RY(.131f*n)*RZ(.39f*move+.23f*movement.turn)*S(1.42f),W,1.04f);
        cast.show(halo,RX(.21f*n)*S(1.58f),pearl,1.09f);
        corona(RZ(.11f*move),194,1.34f,.31f,.92f,n<2?ice:sun);
        s.echo=.23f*e;s.glitch=.14f*(1-e);punct(.51f,.37f);
    }
};
