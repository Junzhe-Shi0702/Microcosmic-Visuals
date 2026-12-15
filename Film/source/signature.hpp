#pragma once
#include "geometry.hpp"
// 轮廓按奇偶填充切成梯形带，保留字腔。原来的曲线对应实体斜边与立面。
struct Glyph {
    V home;
    int part,paint,id;
};
struct Signature {
    vector<Glyph> marks;
    struct Segment {
        V a,b;
        float x(float y)const{return mix(a.x,b.x,sat((y-a.y)/(b.y-a.y)));}
        bool cuts(float y)const{return (a.y<=y&&y<b.y)||(b.y<=y&&y<a.y);}
    };
    Geo carve(V center,int role,int color,const vector<vector<V>>& loops){
        Geo mesh;
        vector<Segment> edges;
        vector<float> levels;
        float depth=role<2?.136f:role==3?.055f:.027f;
        float bevel=role<2?.0115f:role==3?.0026f:.0019f;
        Paint enamel{W,.21f,.63f,1,29};
        Paint trim{rgb(0xf9c377),.21f,.83f,.08f,Alloy};
        Paint wall{rgb(0x263457),.34f,.73f,.015f,Alloy};
        for(const auto& path:loops){
            int n=path.size();
            for(int j=0;j<n;j++){
                auto a=path[j],b=path[(j+1)%n];
                if(a.y!=b.y)edges.push_back({a,b});
                levels.push_back(a.y);
            }
        }
        std::sort(levels.begin(),levels.end());levels.erase(std::unique(levels.begin(),levels.end()),levels.end());
        auto point=[&](V p,V n,Paint paint,float part){
            return mesh.vert(p,n,paint,p.x+center.x,p.y+center.y,part);
        };
        vector<std::pair<double,Segment>> crossings;
        for(int i=1;i<int(levels.size());i++){
            float lo=levels[i-1],hi=levels[i],mid=lo+.5f*(hi-lo);
            if(hi-lo<.0000003f)continue;
            crossings.clear();
            for(auto edge:edges)if(edge.cuts(mid))crossings.push_back({edge.x(mid),edge});
            std::sort(crossings.begin(),crossings.end(),[](auto& a,auto& b){return a.first<b.first;});
            if(crossings.size()%2)throw std::runtime_error("字标轮廓不闭合");
            for(size_t j=1;j<crossings.size();j+=2){
                auto l=crossings[j-1].second,r=crossings[j].second;
                V a={l.x(lo),lo,0},b={r.x(lo),lo,0},c={r.x(hi),hi,0},d={l.x(hi),hi,0};
                uint32_t k=point(a,Z,enamel,color);point(b,Z,enamel,color);point(c,Z,enamel,color);point(d,Z,enamel,color);
                mesh.quad(k,k+1,k+2,k+3);
                mesh.plane(d-Z*depth,c-Z*depth,b-Z*depth,a-Z*depth,-Z,wall);
            }
        }
        for(const auto& path:loops){
            int n=path.size();
            vector<V> exterior(n),offset(n);
            auto inside=[&](V p){bool flag=false;for(auto seg:edges)if(seg.cuts(p.y)&&seg.x(p.y)>p.x)flag=!flag;return flag;};
            // 在最长边试探内外，因而内孔、外圈、衬线都可按同一套方法倒角。
            float length=0,sign=1;
            for(int i=0;i<n;i++){
                auto a=path[i],b=path[(i+1)%n];
                V normal=unit(cross(b-a,Z));
                exterior[i]=normal;
                if(len(b-a)>length){
                    length=len(b-a);
                    sign=inside((a+b)*.5f+normal*.000003f)?-1:1;
                }
            }
            for(auto& out:exterior)out*=sign;
            for(int i=0;i<n;i++){
                V p=exterior[(i+n-1)%n],q=exterior[i];
                V mid=unit(p+q);
                offset[i]=mid*(bevel/std::max(.37f,dot(mid,q)));
            }
            for(int i=0;i<n;i++){
                int j=(i+1)%n;
                V a=path[i],b=path[j];
                V aa=a+offset[i]-Z*bevel,bb=b+offset[j]-Z*bevel;
                V c=a+offset[i]-Z*depth,d=b+offset[j]-Z*depth;
                V nn=exterior[i];if(len(b-a)<.000001f)continue;
                mesh.plane(a,b,bb,aa,unit(nn+Z),role==3?pale:trim);
                mesh.plane(aa,bb,d,c,nn,wall);
                if(role<=1){
                    mesh.plane(aa-Z*.032f,bb-Z*.032f,bb-Z*.041f,aa-Z*.041f,nn,trim);
                }
            }
        }
        return mesh;
    }
    void engrave(Cast& cast){
        std::ifstream infile("Film/score/signature.vec");
        int count=0;infile>>count;
        if(!infile||count<20||count>120)throw std::runtime_error("请运行 wordmark.py 准备字标");
        for(int i=0;i<count;i++){
            string name;int role,color,n;float x,y;
            infile>>name>>role>>color>>x>>y>>n;
            if(!infile||n<1||n>16)throw std::runtime_error("请检查字形轮廓");
            vector<vector<V>> loops(n);
            for(int j=0;j<n;j++){
                int m;infile>>m;if(!infile||m<3||m>4096)throw std::runtime_error("曲线被截断");
                for(int k=0;k<m;k++){
                    float u,v;infile>>u>>v;
                    if(!infile)throw std::runtime_error("字形缺少位置");
                    loops[j].push_back(V{u,v,0});
                }
            }
            V center={x,y,0};
            marks.push_back({center,role,color,cast.make("type "+std::to_string(i)+" "+name,carve(center,role,color,loops))});
        }
    }
    // 逐字从钟面立起，保留各自的轴和支点。orbit 较字面略靠后，抬起时穿过两行间隙。
    void script(Cast& cast,T base,float opening=1,float leaving=0,float sheen=.5f,float intensity=1,float breath=0,bool credit=true){
        for(int i=0;i<int(marks.size());i++){
            auto& mark=marks[i];int part=mark.part;
            if(part==3&&!credit)continue;
            V home=mark.home;
            float across=sat(.5f+home.x*.0781f);
            float lag=.30f*across+.13f*(part==1)+.26f*(part==3)+.03f*sinf(i*17);
            float f=sm(lag,lag+.407f,opening),fall=sm(.32f*(1-across),.633f+.32f*(1-across),leaving);
            float left=1-f,right=fall,show=f*(1-fall);
            if(show<.0007f)continue;
            float travel=left+right;
            float sign=part==0?1:-1;
            V drift={.9f*right-.26f*left,sign*(.74f*left+1.2f*right),.047f*sinf(i*1.25f)*breath-2.6f*left+2.94f*right};
            if(part==2){drift.z-=.291f;drift.y+=.156f*breath;drift.x+=.139f*breath;}
            if(part==3)drift.z+=.091f;
            float yaw=(left*1.43f-.92f*right)*(part==0?-.86f:1.f);
            T tr=base*P(home+drift)*RZ(sign*travel*.26f)*RY(yaw)*RX(sign*travel*.65f);
            if(part==2)tr=tr*RZ(.125f*travel);
            tr=tr*S(std::max(.025f,show),std::max(.011f,show),std::max(.1f,show));
            cast.show(mark.id,tr,W,show*intensity,sheen,float(part),breath);
        }
    }
};
