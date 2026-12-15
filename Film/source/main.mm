#include "renderer.hpp"
#include "movie.hpp"
#include "poster.hpp"
#include <sstream>
#include <memory>
namespace fs=std::filesystem;
static void permitted(const string& filename){
    fs::path p=fs::absolute(fs::path(filename)).lexically_normal();
    auto root=fs::current_path();
    if(p.parent_path()!=root/"Film"/"review"&&p.parent_path()!=root/"Film"/"build"&&p.parent_path()!=root/"Deliver")
        throw std::runtime_error("请输出到本工程的 review、build 或 Deliver 子目录");
    if(fs::exists(p))throw std::runtime_error("已有文件，请更换输出名 "+filename);
}
static int run(int argc,const char** argv){
    int w=960,q=1,spp=1,first=0,last=9582,fps=60,kbps=42000;
    bool flat=false,software=false,poster=false;float shutter=.52;
    string out="Film/review/look",suffix=".jpg",dual="";int hdKbps=47600;
    vector<int> stills;
    for(int i=1;i<argc;i++){
        string key=argv[i];if(i+1>=argc)throw std::runtime_error("参数缺值 "+key);
        string a=argv[++i];int n=atoi(a.c_str());
        if(key=="-w")w=n;else if(key=="-q")q=n;else if(key=="-n")spp=n;
        else if(key=="-from")first=n;else if(key=="-to")last=n;else if(key=="-fps")fps=n;
        else if(key=="-dual")dual=a;else if(key=="-hd-kbps")hdKbps=n;
        else if(key=="-out")out=a;else if(key=="-kbps")kbps=n;else if(key=="-shutter")shutter=atof(a.c_str());
        else if(key=="-poster")poster=n;else if(key=="-flat")flat=bool(n);else if(key=="-soft")software=n;else if(key=="-ext")suffix=a;
        else if(key=="-at"||key=="-frames"){
            std::stringstream ss(a);string part;
            while(getline(ss,part,','))stills.push_back(lround(atof(part.c_str())*(key=="-at"?60:1)));
        }else throw std::runtime_error("未知参数 "+key);
    }
    if(w<192||w>7680||w%32||fps<1||60%fps||spp<1||spp>32||q<0||q>3||first<0||last<=first||last>9582)
        throw std::runtime_error("无效的输出范围");
    if(stills.empty()){if(fs::path(out).extension()!=".mp4")throw std::runtime_error("影片需为 mp4");permitted(out);}
    else for(int x:stills){
        if(x<0||x>=9582||(suffix!=".jpg"&&suffix!=".png"))throw std::runtime_error("请检查帧号与图像格式");
        permitted(out+"-"+std::to_string(x)+suffix);
    }
    if(dual!=""){
        permitted(dual);
        if(fs::path(dual).extension()!=".mp4"||w<=1920||!stills.empty()||dual==out)throw std::runtime_error("第二输出只供高于 1080p 的影片使用");
    }
    if(poster&&stills.empty())throw std::runtime_error("封面需要指定构图编号");
    int h=w*9/16;Sound sound; KeyArt film;if(poster)film.setup();Renderer render(w,h,q);film.cast.stats();render.load(film.cast);
    auto fn=[&](float time,float center,V2 jitter){
        int pose=lroundf(60*center);
        if(poster)center=time=6301/60.f;
        Music sig=sound.at(center); Stage st=poster?film.arrange(center,sig,pose):film.shoot(time,center,sig);
        return std::make_pair(&film.cast,st.pack(w,h,time,jitter,sig));
    };
    auto photograph=[&](int frame,float arc){
        auto m=transition(frame);
        if(flat||!m.enabled()||m.progress<=.0001f||m.progress>=.9999f){
            film.sideFrame=-1;render.render(fn,spp,frame,arc);return;
        }
        render.preparePlates();
        film.sideFrame=m.frame-1;render.render(fn,spp,frame,arc,render.exitPlate);
        film.sideFrame=m.frame;render.render(fn,spp,frame,arc,render.enterPlate);
        film.sideFrame=-1;render.join(m,frame);
    };
    auto start=std::chrono::steady_clock::now();
    auto elapsed=[&](){return std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();};
    if(!stills.empty()){
        for(int frame:stills)@autoreleasepool{
            photograph(frame,shutter);
            render.image(out+"-"+std::to_string(frame)+suffix);
        }
        fprintf(stderr,"%zu 幅  %.3f 秒\n",stills.size(),elapsed());
    }else{
        permitted(out+".progress.tsv");
        std::ofstream status(out+".progress.tsv");status<<"frame\tseconds\n";
        Movie movie(out,w,h,fps,kbps,software);
        std::unique_ptr<Movie> hd;
        if(dual!="")hd=std::make_unique<Movie>(dual,1920,1080,fps,hdKbps,software,w,h);
        int step=60/fps;
        for(int fr=first,i=0;fr<last;fr+=step,i++)@autoreleasepool{
            photograph(fr,shutter*step);movie.add(render.readback.contents,render.stride,i);
            if(hd)hd->add(render.readback.contents,render.stride,i);
            if(i%60==0||fr+step>=last)status<<fr<<"\t"<<elapsed()<<std::endl;
            if((i%240)==0||fr+step>=last)fprintf(stderr,"帧 %d 到 %d  %.2fs  %.2f fps\n",first,fr,elapsed(),(i+1)/elapsed());
        }
    }
    return 0;
}
int main(int argc,const char** argv){
    @autoreleasepool{
        try{return run(argc,argv);}catch(const std::exception& e){fprintf(stderr,"错误 %s\n",e.what());return 1;}
    }
}
