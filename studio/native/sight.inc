// What a player cannot see is not drawn. After each frame the graphics card
// sums up its finished depth picture: for every square of 16 pixels, how far
// away the furthest thing in it is. A few frames later that is used to pass
// over any part of the town which stands wholly behind something nearer. It is
// the real picture, so windows, gaps and shell holes are open by themselves.
namespace Sight {
constexpr int square=16,most=512*300;
constexpr float nearest=.095f; // the camera's near plane; depth is nearest/distance
struct Grid {float* far;int w,h;V eye,dir,right,up;float tx,ty;bool ready;};
static Grid grids[2];
static bool enabled=true;
static int passed,tested,late;static U made;
static float pad,turned,close;static const Grid* now06;
// Before the pages of a frame are chosen.
static void begin(int channel){
 passed=tested=0;now06=nullptr;const Grid& g=grids[channel];
 if(!enabled||!mapMode||!g.ready)return;
 const float moved=len(camera.eye-g.eye);if(moved>1.6f)return;
 turned=len(camera.dir-g.dir);
 // A step to the side uncovers more behind a near corner than a far one.
 // Allow for a corner an arm's length away, or a car's width when driving.
 // Whatever is nearer than that may already be out of the way, so it hides
 // nothing while the camera moves.
 const float least=moved>.1f?2.4f:1.1f;pad=(moved+.012f)/least;close=moved>.004f?nearest/least:1.e9f;
 now06=&g;
}
static bool hidden(V lo,V hi){
 if(!now06)return false;
 const Grid& g=*now06;++tested;
 float x0=9,x1=-9,y0=9,y1=-9,z=1e9f;
 for(int i=0;i<8;i++){
  V d=V{i&1?hi.x:lo.x,i&2?hi.y:lo.y,i&4?hi.z:lo.z}-g.eye;float w=dot(d,g.dir);if(w<1.f)return false;
  float a=dot(d,g.right)/(w*g.tx),b=dot(d,g.up)/(w*g.ty);x0=mn(x0,a);x1=mx(x1,a);y0=mn(y0,b);y1=mx(y1,b);z=mn(z,w);
 }
 x0-=pad/g.tx;x1+=pad/g.tx;y0-=pad/g.ty;y1+=pad/g.ty;
 if(x0<-1||x1>1||y0<-1||y1>1){
  // Nothing is known beyond the edge of the last picture.
  if(turned>.004f)return false;
  x0=mx(x0,-1);x1=mn(x1,1);y0=mx(y0,-1);y1=mn(y1,1);if(x0>=x1||y0>=y1)return false;
 }
 const int a=int(clamp((x0*.5f+.5f)*g.w-1,0,g.w-1)),b=int(clamp((x1*.5f+.5f)*g.w+1,0,g.w-1)),c=int(clamp((y0*.5f+.5f)*g.h-1,0,g.h-1)),e=int(clamp((y1*.5f+.5f)*g.h+1,0,g.h-1));
 const float edge=nearest/(z-.4f);
 for(int y=c;y<=e;y++){const float* row=g.far+y*g.w;for(int x=a;x<=b;x++)if(row[x]<edge||row[x]>close)return false;}
 ++passed;return true;
}
static void reset(){grids[0].ready=grids[1].ready=false;}
}
