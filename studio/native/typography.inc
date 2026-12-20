// Private, process-local typefaces. Cache hinted coverage once, including the title.
namespace Type {
constexpr int N=2048;
enum Font {BODY,COND,HEAD,MONO};
struct Glyph {int x,y,w,h,ox,oy,step;};
Glyph map[4][128];
int height[]={54,78,192,46};
U sheet;
void (*uv)(float,float);
void init(){
 using namespace Render::GPU;
 struct Metrics {U w,h;int x,y;short dx,dy;};
 H lib=GetModuleHandleA("gdi32.dll");
 auto add=(int(*)(const char*,U,H))GetProcAddress(lib,"AddFontResourceExA");
 auto outline=(U(*)(H,U,U,Metrics*,U,void*,U*))GetProcAddress(lib,"GetGlyphOutlineA");
 uv=(decltype(uv))glproc("glTexCoord2f");
 if(!add||!outline||!uv)fail("glyph rasterizer");
 const char*path[]={"fonts/Barlow-SemiBold.ttf","fonts/BarlowCondensed-Bold.ttf","fonts/BarlowCondensed-ExtraBoldItalic.ttf","fonts/IBMPlexMono-Medium.ttf"};
 const char*family[]={"Barlow SemiBold","Barlow Condensed","Barlow Condensed ExtraBold","IBM Plex Mono Medium"};
 const int weight[]={600,700,800,500};
 B* atlas=make<B>(N*N);B* bits=make<B>(256*256);
 int x=3,y=3,row=0;
 for(int f=0;f<4;++f){
  if(!add(path[f],16,nullptr))logline("Font fallback %s",path[f]);
  H font=CreateFontA(-height[f],0,0,0,weight[f],f==HEAD,0,0,1,0,0,4,0,family[f]);
  H prev=SelectObject(dc,font);
  for(int i=32;i<127;++i){
   if(f==HEAD&&i!=32&&(i<65||i>90))continue;
   if(i==32){map[f][i].step=height[f]*(f==MONO?6:3)/10;continue;}
   Metrics m={};U mat[4]={65536,0,0,65536};
   U n=outline(dc,i,6,&m,65536,bits,mat);
   if(n>65536||m.w>255||m.h>255){
    logline("Glyph %d ASCII %d init bytes=%u size=%u,%u err=%u",f,i,n,m.w,m.h,GetLastError());
    fail("font glyph");
   }
   if(x+int(m.w)+4>=N){y+=row+5;row=0;x=3;}
   if(y+int(m.h)+3>=N)fail("type sheet");
   map[f][i]={x,y,int(m.w),int(m.h),m.x,m.y,m.dx};
   for(U r=0;r<m.h;r++)for(U c=0;c<m.w;c++){
    int v=bits[r*((m.w+3)&~3u)+c];atlas[(y+r)*N+x+c]=v>=64?255:v*4;
   }
   x+=m.w+5;if(int(m.h)>row)row=m.h;
  }
  SelectObject(dc,prev);DeleteObject(font);
 }
 ActiveTexture(0x84c0);GenTextures(1,&sheet);BindTexture(0xde1,sheet);
 TexParameteri(0xde1,0x2801,0x2601);TexParameteri(0xde1,0x2800,0x2601);
 TexImage2D(0xde1,0,0x1906,N,N,0,0x1906,0x1401,atlas);
 BindTexture(0xde1,0);dealloc(bits);dealloc(atlas);
 logline("TYPE atlas %dx%d",N,y+row);
}
float width(const char*s,float size,int font){
 int w=0;for(;*s;s++)w+=map[font][*s&127].step;
 return w*(size/height[font]);
}
void text(float x,float y,const char*s,float size,U c,int font=BODY,int align=0,float maxWidth=0){
 float w=width(s,size,font);
 if(maxWidth>0&&w>maxWidth){size*=maxWidth/w;w=maxWidth;}
 float scale=size/height[font];x-=w*align*.5f;
 glEnable(0xde1);glBindTexture(0xde1,sheet);color(c);glBegin(7);
 for(;*s;s++){
  Glyph g=map[font][*s&127];
  if(g.w&&g.h){
   float l=x+g.ox*scale,t=y-g.oy*scale,r=l+g.w*scale,b=t+g.h*scale;
   float u=g.x/float(N),v=g.y/float(N),u1=(g.x+g.w)/float(N),v1=(g.y+g.h)/float(N);
   uv(u,v);glVertex2f(l,t);uv(u1,v);glVertex2f(r,t);uv(u1,v1);glVertex2f(r,b);uv(u,v1);glVertex2f(l,b);
  }
  x+=scale*g.step;
 }
 glEnd();glDisable(0xde1);glBindTexture(0xde1,0);
}
}
