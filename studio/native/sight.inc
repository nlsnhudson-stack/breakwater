// What a player cannot see is not drawn. After each frame the graphics card
// sums up its finished depth picture: for every square of 16 pixels, how far
// away the furthest and the nearest thing in it are. A few frames later that is used to pass
// over any part of the town which stands wholly behind something nearer. It is
// the real picture, so windows, gaps and shell holes are open by themselves.
namespace Sight {
constexpr int square=16,most=512*300;
constexpr float nearest=.095f; // the camera's near plane; depth is nearest/distance
struct Grid {float* far;float* wide;int w,h;V eye,dir,right,up;float tx,ty;bool ready;U edits;};
static Grid grids[2];
constexpr int block=8; // squares to a side of a larger one, summed up the same way
static void widen(Grid& g){
 const int bw=(g.w+block-1)/block,bh=(g.h+block-1)/block;if(!g.wide)g.wide=make<float>(size_t(most));
 for(int y=0;y<bh;y++)for(int x=0;x<bw;x++){
  float far=9,near=0;const int x1=mn((x+1)*block,g.w),y1=mn((y+1)*block,g.h);
  for(int j=y*block;j<y1;j++){const float* row=g.far+j*g.w*2;for(int i=x*block;i<x1;i++){far=mn(far,row[2*i]);near=mx(near,row[2*i+1]);}}
  g.wide[2*(y*bw+x)]=far;g.wide[2*(y*bw+x)+1]=near;
 }
}
static bool enabled=true;
static int passed,tested,late;static U made;
// Over open ground, or from the air, hardly anything is hidden: look only now and then.
static int idle[2],eyeNow;static bool asking;
static float moved,turned;static const Grid* now06;
static bool enters[4]; // left, right, bottom, top
// Before the pages of a frame are chosen.
static void begin(int channel){
 eyeNow=channel&1;passed=tested=0;now06=nullptr;const Grid& g=grids[channel];
 if(!enabled||!mapMode||!g.ready)return;
 moved=len(camera.eye-g.eye);if(moved>7.f)return;
 turned=len(camera.dir-g.dir);now06=&g;
 // Which sides of the last picture near things slide in from. A wall that ran
 // off such a side may end just beyond it, so it is not trusted there.
 const V m=camera.eye-g.eye;const float r=dot(m,g.right),u=dot(m,g.up),f=dot(m,g.dir)-.01f;
 enters[0]=-r>g.tx*f;enters[1]=r>g.tx*f;enters[2]=-u>g.ty*f;enters[3]=u>g.ty*f;
}
// Whether everything in a part of the picture stands nearer than z: 1 if so, 0
// if not, -1 if something in it is nearer than allowed for (depth over `close`).
static int covered(const Grid& g,float x0,float x1,float y0,float y1,float z,float pad,float close){
 x0-=pad/g.tx;x1+=pad/g.tx;y0-=pad/g.ty;y1+=pad/g.ty;
 if(x0<-1||x1>1||y0<-1||y1>1){
  // Nothing is known beyond the edge of the last picture.
  if(turned>.004f||x0<-1&&enters[0]||x1>1&&enters[1]||y0<-1&&enters[2]||y1>1&&enters[3])return 0;
  x0=mx(x0,-1);x1=mn(x1,1);y0=mx(y0,-1);y1=mn(y1,1);if(x0>=x1||y0>=y1)return 0;
 }
 const int a=int(clamp((x0*.5f+.5f)*g.w-1,0,g.w-1)),b=int(clamp((x1*.5f+.5f)*g.w+1,0,g.w-1)),c=int(clamp((y0*.5f+.5f)*g.h-1,0,g.h-1)),e=int(clamp((y1*.5f+.5f)*g.h+1,0,g.h-1));
 const float edge=nearest/(z-.4f);bool near=false;
 // Two numbers a square: the furthest in it, then the nearest.
 // Large squares first. Only where one of them is in doubt are its own looked at.
 const int bw=(g.w+block-1)/block;
 for(int j=c/block;j<=e/block;j++)for(int i=a/block;i<=b/block;i++){
  const float* w=g.wide+2*(j*bw+i);const bool open=w[0]<edge,close06=w[1]>close;if(!open&&(!close06||near))continue;
  const int x2=mn(b,i*block+block-1),y2=mn(e,j*block+block-1),x3=mx(a,i*block),y3=mx(c,j*block);
  if(open&&x3==i*block&&y3==j*block&&x2==i*block+block-1&&y2==j*block+block-1)return 0;
  for(int y=y3;y<=y2;y++){const float* row=g.far+y*g.w*2;for(int x=x3;x<=x2;x++){if(row[2*x]<edge)return 0;near|=row[2*x+1]>close;}}
 }
 return near?-1:1;
}
static bool ready(){asking=false;if(!now06)return false;if(idle[eyeNow]>0){--idle[eyeNow];return false;}return asking=true;}
static void told(int asked,int found){if(!asking)return;tested=asked;passed=found;if(asked>200&&found*50<asked)idle[eyeNow]=7;}
// Called from several workers at once.
static bool hidden(V lo,V hi){
 if(!now06)return false;
 const Grid& g=*now06;
 float x0=9,x1=-9,y0=9,y1=-9,z=1e9f;
 for(int i=0;i<8;i++){
  V d=V{i&1?hi.x:lo.x,i&2?hi.y:lo.y,i&4?hi.z:lo.z}-g.eye;float w=dot(d,g.dir);if(w<1.f)return false;
  float a=dot(d,g.right)/(w*g.tx),b=dot(d,g.up)/(w*g.ty);x0=mn(x0,a);x1=mx(x1,a);y0=mn(y0,b);y1=mx(y1,b);z=mn(z,w);
 }
 if(moved<=.004f)return covered(g,x0,x1,y0,y1,z,.012f/1.1f,1.e9f)>0;
 // A step to the side uncovers more behind a near corner than a far one. So
 // ask first as if nothing there were nearer than 48 metres, which needs only a
 // narrow margin. Where something is, ask again with it nearer and the margin
 // wider, down to an arm's length. Whatever is nearer than that may already be
 // out of the way, so it hides nothing.
 for(float reach=48;reach>1;reach*=.5f){
  const float pad=(moved+.012f)/reach;if(pad>.6f)return false;
  const int found=covered(g,x0,x1,y0,y1,z,pad,nearest/reach);if(found>=0)return found>0;
 }
 return false;
}
static void reset(){grids[0].ready=grids[1].ready=false;}
}
