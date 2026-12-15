// 两台运动相机的逐帧合成。遮罩坐标的 1 个单位为画面高度。
struct JoinUniform {float4 control,anchor,hue;};
float2 wheel(float2 z,float a){float s=sin(a),c=cos(a);return float2(c*z.x+s*z.y,c*z.y-s*z.x);}
float cutline(float x,float width,float feather){return 1.-smoothstep(width,width+feather,abs(x));}
float cutPulse(float x,float scale){return exp2(-abs(x)*scale);}
kernel void cutComposite(texture2d<float> a[[texture(0)]],texture2d<float> b[[texture(1)]],texture2d<float> tex[[texture(2)]],
                         texture2d<float,access::write> target[[texture(3)]],constant JoinUniform& v[[buffer(0)]],uint2 xy[[thread_position_in_grid]]){
    uint2 dims=uint2(target.get_width(),target.get_height());
    if(any(xy>=dims))return;
    float2 uv=(float2(xy)+.5)/float2(dims);
    float p=v.control.x,soft=v.control.w;
    int kind=int(v.control.y+.5);
    float blade=v.anchor.z,ar=v.anchor.w,px=1./v.hue.w;
    float2 at=v.anchor.xy,shape=float2(ar,1.);
    float2 screen=(uv-at)*shape;
    float2 q=wheel(screen,blade);
    float r=length(q),a0=atan2(q.y,q.x);
    float field=p-.5,width=.004*soft,core=0.,power=.5,lead=0.,block=0.,gold=0.;
    float2 uva=uv,uvb=uv;
    float alive=smoothstep(0.,.141,p)*smoothstep(0.,.141,1.-p);
    float3 color=max(.0,v.hue.xyz);
    float2 unit=normalize(screen+.000001);
    if(kind==1){ // 两枚指针逆向扫开。金属镶线将钟面外沿和入镜连为一体。
        float angle=abs(a0);
        float sweep=PI*(p*1.09-.045);
        float gap=angle-sweep;
        float x=cos(gap)*r,y=sin(gap)*r;
        field=-gap*max(.013,r);
        width=.012+.018*r;
        float edges=1.-smoothstep(1.27,1.54,abs(gap));
        float breadth=.0054+.0051*r+.021*cutPulse(x-.341,21.)+.008*cutPulse(x-.52,15.);
        block=edges*cutline(y,breadth,px*1.81);
        gold=edges*(cutline(abs(y)-breadth,.0016,px)+cutline(y,.0017,px));
        float gear=length(float2(x-.341,y));
        gold+=edges*cutline(gear-.014,.0012,px);
        float mark=abs(fract(a0*30./PI)-.5);
        float hour=abs(fract(a0*6./PI)-.5);
        lead+=cutline(r-.395,.00071,px*1.5)+cutline(r-.414,.00086,px*1.37);
        lead+=cutline(mark,.069,px*6.)*cutline(r-.404,.0043,px);
        lead+=cutline(hour,.019,px)*cutline(r-.402,.015,px);
        lead*=.8*exp2(-abs(gap)*1.86);
        block=max(block,cutline(r,.037,px));
        gold+=cutline(r-.036,.002,px)+cutline(r-.025,.0012,px);
        core=cutPulse(r,68.)+.53*edges*cutPulse(y,38.);
        power=.32;
        uva+=wheel(screen,-.064*alive)/shape*alive*.022;
        uvb-=wheel(screen,.079*alive)/shape*alive*.019;
    }else if(kind==2){ // 棋盘由远近不同的斜格逐片翻入。
        float2 z=q*6.73;
        z.x+=.28*z.y;
        float2 cell=floor(z+.5);float2 f=fract(z+.5)-.5;
        float check=fract((cell.x+cell.y)*.5);
        float gate=clamp(.46+.054*cell.x-.043*cell.y+.12*check+.09*(hash(cell)-.5),.14,.86);
        float phase=smoothstep(-.16,.16,p-gate);
        float tilt=sin(phase*PI);
        field=phase-.5+.33*f.x;
        width=.061;
        float seam=min(.5-abs(f.x),.5-abs(f.y));
        block=tilt*(1.-smoothstep(.04,.163,seam));
        gold=tilt*cutline(seam-.044,.004,px*8.);
        lead=tilt*cutline(seam-.088,.003,px*6.);
        float2 swing=wheel(float2((f.x*.147+.033)*tilt,0.),-blade);
        uva+=swing/shape;uvb-=swing/shape;
        power=.25;
    }else if(kind==3){ // 从钟井、恒星的中心透过一个扩张的圆孔。
        float radius=-.07+1.19*pow(p,1.43);
        field=radius-r;
        float focal=cutPulse(field,37.);
        float wave=sin(field*161.);
        float2 offset=unit*(wave*.008*focal+.021*cutPulse(field,11.))/shape;
        uva+=offset;uvb-=offset+screen*.086*(1-p)/shape;
        width=.014*soft+.011*smoothstep(.4,.75,p);
        core=.77*cutPulse(field,91.);
        gold=.83*cutline(field-.014,.0014,px);
        lead=.69*cutline(field+.049,.0014,px)*step(.41,fract(12.*a0/PI-p));
        lead+=.41*cutline(field+.021,.0014,px);
        block=.38*cutline(field+.006,.004,px);
        power=.73;
    }else if(kind==4){ // 水面倾斜时同心圆的投影是一组椭圆。
        float2 s=screen*float2(1.,1.54);
        float d=length(s);
        float k=fbm(tex,s*.284+float2(0.,p*.012));
        float edge=-.14+1.54*p-.11*sq(s.y);
        field=edge-d+.068*(k-.5)+.011*sin(39.*d+2.*a0-5.*p);
        float warp=.023*sin(101.*field)*exp(-11.*abs(field));
        float2 bend=unit*warp/shape;
        uva+=bend;uvb-=bend*.73;
        width=.124;
        core=.21*cutPulse(field,43.)+.117*cutPulse(field-.068,54.);
        lead=.049*pow(abs(cos(51.*field)),22.)*cutPulse(field,6.);
        power=.18;

    }else if(kind==5){ // 玫瑰窗的十二片花瓣按各自的弧线展开。
        float n=12.,sector=(a0+.37*p)*n/TAU+.5;
        float cell=floor(sector),x=fract(sector)-.5;
        float rib=abs(x);
        float scallop=sqrt(max(.0001,1.-sq(rib*1.98)));
        float alt=fract(cell*.5);
        float radius=1.43*p-.162+alt*.053;
        float arch=r*(1.046-.257*scallop);
        field=radius-arch;
        float aperture=cutPulse(field,6.);
        float rail=(.5-rib)*TAU*r/n;
        float tip=sin(PI*min(1.,p*1.41));
        float grill=cutline(rail,.0023,px);
        float glass=cutline(field,.0031,px*2.);
        float next=cutline(field-.071,.002,px);
        float cut=cutline(abs(r-.41)-.017,.0014,px);
        width=.014*soft+.016*(1.-aperture);
        gold=.94*glass+.91*grill*aperture+.58*next+.41*cut*aperture;
        lead=.58*cutline(field-.056,.001,px)+.43*cutline(rail-.024,.001,px)*aperture;
        block=.71*cutline(field,.008,2.*px)+.75*cutline(rail,.006,px)*aperture;
        core=.43*cutPulse(field,52.);
        float2 bend=wheel(unit,x*.52)*aperture*(.035+.06*alt)/shape;
        uva+=bend;uvb-=bend*.49;
        power=.35;
    }else if(kind==6){ // 以不规则折射面从击中点向外碎开。
        float2 grid=q*5.71;
        float2 id=floor(grid),local=fract(grid),home=0.;
        float one=12.,two=12.;
        for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
            float2 d=float2(i,j);
            float2 xy=id+d;
            float2 center=d+.067+.866*float2(hash(xy),hash(xy+.28));
            float f=length(local-center);
            if(f<one){two=one;one=f;home=id+center;}
            else if(f<two)two=f;
        }
        float h=hash(home+.32);
        float pos=clamp(length(home)*.119+.233*(h-.5)+.081,.139,.864);
        field=p-pos+.079*(local.y-local.x);
        float edge=two-one;
        width=.034*soft;
        float z=cutPulse(field,8.7);
        float2 drift=wheel(unit,h*2.63-1.31)*z*((h-.4)*.23+.036)/shape;
        uva-=drift;uvb+=.64*drift;
        block=.33*z*cutline(edge,.056,px*7.);
        core=.41*z*cutPulse(edge,21.);
        lead=1.23*cutline(edge,.011,px*8.)*z;
        power=.43;
    }else if(kind==7){ // 倾斜的行星环由一束边光擦过。
        float band=q.x+.121*q.y*q.y;
        field=-1.21+2.42*p-band;
        float2 line=wheel(float2(1.,0.),-blade)/shape;
        float v=hash(floor(float2(q.y*36.,3.)));
        float lag=.111*v;
        width=.039*soft;
        uva+=line*(.074*cutPulse(field,7.));
        uvb-=line*(.053*cutPulse(field-.073,8.));
        gold=.59*cutline(field+.031,.0014,px);
        lead=.71*cutline(field+.067+lag,.0013,px)+.36*cutline(field-.063,.0026,px);
        core=.911*cutPulse(field,67.);
        power=.67;
    }else if(kind==8){ // 由树冠的颜色和纹理引导墨迹生长。保留树枝的细碎边缘。
        float h=fbm(tex,q*.193+.039);
        float n=fbm(tex,q*.14+h*.119);
        float branch=fbm(tex,q*.741+n*.17);
        float l=luma(a.sample(clampS,uv).rgb);
        field=-.67+1.31*p-.393*q.x+.076*q.y+.31*(h-.52)+.14*(n-.5)+.14*(l-.5)+.063*(branch-.5);
        width=.049*soft;
        core=.26*cutPulse(field,74.)*branch;
        lead=.29*cutline(field-.008,.003,px*4.)*(.17+n);
        power=.31;
        float2 drift=unit*cutPulse(field,11.)*.016;
        uva-=drift;uvb+=drift;
    }else if(kind==10){ // 旋臂从莲心打开，暗部延后露出下一片星系。
        float a=2.*a0-5.73*log(.13+r)+4.3*p;
        float wing=sin(a);
        float ribbon=pow(.5+.5*wing,2.6);
        float light=luma(b.sample(clampS,uv).rgb);
        float curl=(.074+.118*r)*ribbon;
        field=-.13+1.39*pow(p,1.52)-r+curl-.061+.117*(light-.37);
        width=.058*soft;
        float veil=cutPulse(field,16.);
        core=.38*veil*(.34+.67*ribbon);
        lead=.42*cutPulse(field-.042,77.)*ribbon;
        power=.29;
        uva=at+wheel(screen,.16*veil)/shape;
        uvb=at+wheel(screen,-.26*veil)/shape*(1.-.12*veil);

    }else{ // 琴键的交错纵列。
        float id=floor(q.x*11.);
        float x=fract(q.x*11.);
        float h=hash(float2(id,4.));
        float l=fract((id+21.)/7.);
        bool black=!(abs(l-2./7.)<.01||abs(l-6./7.)<.01);
        float note=black?(1.-smoothstep(.11,.13,abs(x-.5))):0.;
        float reach=.27*id/11.+.46*(h-.5)+.44*note;
        field=-1.58+3.38*p+q.y-reach;
        float edge=min(x,1.-x);
        float zone=cutPulse(field-.13,4.);
        width=.021;
        lead=zone*cutline(edge,.014,px*11.);
        gold=.71*cutline(field,.0023,px);
        core=.31*cutPulse(field,26.);
        block=.7*zone*note;
        float2 rise=wheel(float2(0.,1.),-blade)/shape;
        uva-=rise*.039*zone;uvb+=rise*.049*zone;
        power=.36;
    }
    // 使用真实的内、外景片源；边界只叠加局部辉光。
    float3 original=a.sample(clampS,uv).rgb;
    float3 incoming=b.sample(clampS,uv).rgb;
    float3 old=a.sample(clampS,mix(uv,uva,alive)).rgb;
    float3 next=b.sample(clampS,mix(uv,uvb,alive)).rgb;
    float actualWidth=(kind==4||kind==8||kind==10)?.78*width:.72*width;
    float w=smoothstep(-actualWidth,actualWidth,field);
    float3 c=sqrt(max(0.,mix(old*old,next*next,w)));
    // 保留两层画面各自的颜色。
    c=mix(c,float3(.017,.024,.047),saturate(block*alive));
    float3 ink=mix(sqrt(color),float3(.999,.96,.87),.35);
    float3 glint=ink*(core+power*.46*cutPulse(field,20.)+lead);
    c+=.61*alive*glint*(1.-.46*c);
    c=mix(c,ink,saturate(gold*alive));
    c=mix(original,c,smoothstep(.0,.079,p));
    c=mix(c,incoming,smoothstep(.921,1.,p));
    target.write(float4(saturate(c),1.),xy);
}
