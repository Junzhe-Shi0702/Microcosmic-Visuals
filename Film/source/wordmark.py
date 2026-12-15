"""为 Microcosmic Evolution 画的曲名字标。主字 12 种字母逐一用曲线造型。
坐标以大写高度 100 标定，右下为正。轮廓交给本片的三维排字器生成挤出、边墙和镀层。
"""
import math
from math import cos, sin, pi
glyph={}
def add(ch,width,*paths):
    glyph[ch]=width,paths
# 统一的收锋。两条长竖的外缘切向同一组消失点。
add('M',135,
'M -14 0 L 33 0 L 71 70 L 102 0 L 149 -4 C 133 1 128 4 128 16 L 128 81 C 128 94 132 97 144 101 L 87 100 C 101 97 103 93 103 80 L 103 18 L 65 104 L 59 97 L 16 18 L 16 79 C 16 94 24 97 37 100 L -12 102 C 4 95 8 91 8 79 L 8 19 C 8 8 3 4 -14 0')
add('I',40,'M -5 0 L 45 0 Q 31 4 31 14 L 31 86 Q 31 96 45 100 L -5 100 Q 9 96 9 86 L 9 14 Q 9 4 -5 0')
add('C',91,
'M 91 -4 L 90 33 C 84 12 72 3 57 3 C 34 3 25 24 25 51 C 25 78 37 96 60 96 C 73 96 85 88 96 68 C 91 91 75 103 52 103 C 21 103 0 83 0 52 C 0 23 24 -3 55 -3 C 78 -3 84 7 91 -4')
add('R',98,
'M -4 0 L 53 0 C 79 0 92 10 92 25 C 92 42 78 50 60 52 C 78 56 82 85 116 108 C 95 105 79 100 66 84 L 47 59 Q 42 55 31 55 L 31 85 Q 31 97 46 100 L -5 100 Q 8 96 8 85 L 8 15 Q 8 4 -4 0',
'M 31 5 L 31 50 L 42 50 C 61 50 68 43 68 27 C 68 11 60 5 44 5 Z')
add('O',108,
'M 53 -3 C 87 -3 108 19 108 50 C 108 81 86 103 54 103 C 23 103 0 81 0 50 C 0 20 23 -3 53 -3',
'M 52 2 C 32 2 24 20 24 47 C 24 76 35 98 56 98 C 76 98 84 80 84 53 C 84 24 73 2 52 2')
add('S',78,
'M 71 -3 L 71 30 Q 62 3 41 3 C 29 3 21 9 21 18 C 21 30 31 33 50 42 C 71 51 78 58 78 72 C 78 91 61 103 38 103 C 19 103 10 92 4 106 L 1 66 Q 13 97 37 97 C 50 97 59 91 59 81 C 59 69 50 66 29 56 C 10 47 2 40 2 26 C 2 8 20 -3 40 -3 C 58 -3 67 7 71 -3')
add('E',86,
'M -8 0 L 83 0 L 86 28 Q 78 6 49 6 L 31 6 L 31 45 L 47 45 C 62 45 68 39 72 27 L 71 68 Q 67 51 48 51 L 31 51 L 31 94 L 50 94 C 72 94 84 82 95 64 L 85 100 L -13 100 Q 7 97 7 83 L 7 15 Q 7 4 -8 0')
add('V',104,
'M -8 0 L 46 0 Q 31 3 36 16 L 61 75 L 85 16 Q 91 3 74 0 L 111 -1 Q 101 3 95 16 L 52 109 L 48 108 L 6 15 Q 1 3 -8 0')
add('L',85,
'M -4 0 L 48 0 Q 31 3 31 14 L 31 94 L 44 94 C 71 94 80 80 90 61 L 83 100 L -7 100 Q 8 96 8 86 L 8 15 Q 8 4 -4 0')
add('U',102,
'M -5 0 L 46 0 Q 31 4 31 15 L 31 61 C 31 85 40 95 57 95 C 77 95 87 80 87 59 L 87 19 C 87 6 84 3 70 0 L 110 0 Q 95 4 95 19 L 95 60 C 95 86 82 103 52 103 C 22 103 7 89 7 61 L 7 15 Q 7 4 -5 0')
add('T',98,
'M -3 -5 L 6 0 L 92 0 L 102 -5 L 100 32 Q 94 6 63 6 L 61 6 L 61 85 C 61 93 65 97 79 100 L 18 100 Q 37 97 37 85 L 37 6 C 17 6 5 10 -4 33 Z')
add('N',110,
'M -11 0 L 24 0 L 94 70 L 94 19 Q 94 4 76 0 L 121 -1 Q 102 3 102 20 L 102 111 L 15 23 L 15 81 Q 15 97 34 100 L -9 100 Q 8 96 8 81 L 8 16 Z')
# 首尾大写的弧线是钟针掠过时留下的形状。
add('M0',152,
'M -76 -12 C -26 -6 -1 -9 35 -9 L 78 68 L 116 -7 L 183 -20 C 154 -10 143 0 143 16 L 143 82 C 143 92 149 98 169 99 L 88 103 C 108 98 114 91 114 83 L 114 14 L 71 108 L 65 101 L 13 12 L 13 78 C 13 98 6 126 -55 149 C -8 121 4 101 4 78 L 4 13 Q 4 -1 -76 -12')
add('E0',101,
'M -75 14 Q -36 -7 28 -7 L 81 -7 L 80 20 C 74 0 67 -1 42 -1 L 42 40 L 56 40 Q 78 40 84 23 L 77 64 Q 74 45 56 46 L 42 46 L 42 95 C 76 85 131 93 180 118 Q 69 88 -52 138 Q -13 110 15 103 L 15 48 Q -2 49 -28 59 Q -6 44 15 42 L 15 2 Q -25 2 -75 14')
add('N0',110,
'M -12 0 L 24 0 L 94 68 L 94 19 Q 94 5 72 0 L 156 -4 Q 103 4 103 20 L 103 109 L 121 136 L 15 23 L 15 81 Q 15 97 34 100 L -9 100 Q 8 96 8 81 L 8 16 Z')
def cubic(a,b,c,d,t):
    u=1-t
    return u*u*u*a+3*t*u*u*b+3*t*t*u*c+t*t*t*d
def quad(a,b,c,t):
    return (1-t)**2*a+2*t*(1-t)*b+t*t*c
def bezier(a,b,c,d=None,n=18):
    return [
        tuple(quad(a[j],b[j],c[j],i/n) if d is None else cubic(a[j],b[j],c[j],d[j],i/n) for j in (0,1))
        for i in range(1,n+1)]
def trace(path):
    code=iter(path.split());p=[]
    def pt():return float(next(code)),float(next(code))
    for cmd in code:
        if cmd in ('M','L'):p.append(pt())
        elif cmd=='Q':p+=bezier(p[-1],pt(),pt(),n=13)
        elif cmd=='C':p+=bezier(p[-1],pt(),pt(),pt(),n=21)
        elif cmd!='Z':raise ValueError(cmd)
    if p[0]==p[-1]:p.pop()
    return p
groups=[]
def record(name,role,paths,color=0):
    groups.append((name,role,paths,color))
def letter(ch,role,x,y,size,slope=.217,stretch=1.):
    width,lines=glyph[ch]
    s=size/100
    paths=[[(x+s*(a*stretch+(100-b)*slope),y+s*(b-100)) for a,b in trace(l)] for l in lines]
    record(ch,role,paths)
    return width*s*stretch
def words():
    x=0
    x+=letter('M0',0,x,100,132,.197,.94)
    for i,c in enumerate('ICROCOSMIC'):
        x+=letter(c,0,x+[32,8,13,12,8,13,10,18,26,9][i],100,83)+[32,8,13,12,8,13,10,18,26,9][i]
    print('第一行',round(x))
    x=153
    x+=letter('E0',1,x,245,121,.196)
    for i,c in enumerate('VOLUTION'):
        gap=[2,-1,10,14,19,18,11,15][i]
        x+=letter('N0' if c=='N' else c,1,x+gap,231,103,.188)+gap
    print('第二行',round(x))
def credits():
    # 仅用线段拼出署名。字标和署名都不读取系统字体。
    paths={
     'P':['06004051524003'], 'O':['100105164655514010'], 'L':['000656'],
     'Y':['002350','2326'], 'S':['50100102134253544606'], 'H':['0006','5056','0353'],
     'A':['06104056','1444'], 'D':['00405155460600'],
     '&':['56453513020110304132130405163655']
    }
    for i,c in enumerate('POLYSHA & DAPH'):
        if c==' ':continue
        rings=[]
        for path in paths[c]:
            assert len(path)%2==0
            pts=[(459+i*35+4.5*int(path[j]),279+4.5*int(path[j+1])) for j in range(0,len(path),2)]
            for (x,y),(u,v) in zip(pts,pts[1:]):
                n=math.hypot(u-x,v-y)
                if not n:continue
                dx,dy=(v-y)*1.02/n,(x-u)*1.02/n
                rings.append([(x+dx,y+dy),(u+dx,v+dy),(u-dx,v-dy),(x-dx,y-dy)])
        assert 0<len(rings)<=16
        record("byline",3,rings,3)

def orbit():
    def diamond(x,y,w,h,angle=0,col=1):
        def p(u,v):return x+u*cos(angle)-v*sin(angle),y+u*sin(angle)+v*cos(angle)
        record('star',2,[[p(-w,0),p(-w*.17,-h*.155),p(0,-h),p(w*.17,-h*.155),p(w,0),p(w*.17,h*.155),p(0,h),p(-w*.17,h*.155)]],col)
    def arc(c,a,b,start,end,tilt,t,col=1):
        n=128
        def at(i,side):
            u=i/n
            d=(start+(end-start)*u)*pi/180
            thick=(.013+max(0,sin(pi*u))**.591*(.58+.42*u))*side*t
            x=(a+thick)*cos(d);y=(b+thick)*sin(d)
            return c[0]+x*cos(tilt)-y*sin(tilt), c[1]+x*sin(tilt)+y*cos(tilt)
        record('arc',2,[[at(i,-1) for i in range(n+1)]+[at(i,1) for i in range(n,-1,-1)]],col)
    # 两条碎开的行星环交错通过字间空隙。
    arc((587,125),623,134,148,245,-.186,3.2)
    arc((592,120),639,142,148,214,-.192,1.3)
    arc((572,113),617,143,-74,31,-.184,3.9,col=2)
    arc((574,113),638,153,-48,16,-.184,1.3)
    diamond(123,-71,21,35,.29)
    diamond(28,289,24,36,.172)
    diamond(63,299,6,9,.172)
    diamond(1149,-63,28,38,.12,2)
    diamond(1193,-61,9,12,.13)
    # 在 O 的字腔中嵌入小星标，作为相机的对位点。
    selected=[paths for name,role,paths,color in groups if role==1 and name=='O'][0]
    x=(max(a for a,b in selected[0])+min(a for a,b in selected[0]))/2
    y=179.5
    diamond(x,y,18,36,.18,2)
    arc((x,y),18,27,206,353,.28,1.39,col=1)
    arc((x,y),18,27,26,171,.28,1.39,col=1)
    print('星标中心',x,y)
    diamond(410,285,19,8,-.1)
    diamond(377,287,6,4,-.1)
def save():
    # 导出平面轮廓。每组独立保持局部中心，允许空间错位、反转和散开。
    with open('Film/score/signature.vec','w') as f:
        print(len(groups),file=f)
        for i,(name,role,paths,color) in enumerate(groups):
            points=[p for ring in paths for p in ring]
            x=(min(p[0] for p in points)+max(p[0] for p in points))/2
            y=(min(p[1] for p in points)+max(p[1] for p in points))/2
            print(name,role,color,round((x-558)/100,6),round((139-y)/100,6),len(paths),file=f)
            for ring in paths:
                print(len(ring),file=f)
                for a,b in ring:print(round((a-x)/100,6),round((y-b)/100,6),file=f)
if __name__=='__main__':
    words()
    credits()
    orbit()
    save()
