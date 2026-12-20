// A temporary live inspection view, using the pilot's actual damaged
// airframe. Render inside the existing HDR buffer, only for this seat.
// No new simulation, camera input, scene traversal or full-size attachments.
namespace Feed06 {
struct Rect { int x,y,w,h; };
static Rect area(int w,int h){
 int width=int(mn(.402f*w,.36f*h)),height=width*9/16;
 return {w-width-int(.026f*h),int(.064f*h),width,height};
}
static DamageView06* current(int who){
 if(!split||!hud||Menu::page)return nullptr;
 auto* a=aboard(who);
 if(!a||a->pilot!=who+1)return nullptr;
 auto& hit=feed06[a==&second];
 int dt=simTick-hit.tick;
 if(!hit.hits||dt<0||dt>240||a->impacts<hit.hits||a->age<hit.age||a->model!=hit.model)return nullptr;
 return &hit;
}
static int shown[2],lastTick[2];static V focus[2];
static const char* label(const DamageView06& hit){
 static const char* const names[]={"LEFT SIDE","RIGHT SIDE","FLOOR","ROOF","NOSE","REAR","TAIL","LEFT WING","RIGHT WING","LEFT ENGINE","RIGHT ENGINE","SEAT"};
 return names[U(hit.face)<12?hit.face:11];
}
static Camera inspection(State& a,const DamageView06& hit,Rect b){
 auto q=a.orient();
 int side=hit.face;
 V target=hit.p,angle;
 float range=clamp(hit.size*2.8f+1.65f,2.65f,6.f);
 if(side<6){
  V n=CabinKit06::normal(side);
  float sign=hit.p.x<0?-1.f:1.f;
  angle=n+(side<2?V{0,.31f,.34f}:side<4?V{.28f*sign,0,.34f}:V{.35f*sign,.24f,0});
  target=deformed(a,target);
 }else if(side==11){
  angle={target.x>0?-.8f:.8f,.52f,.35f};range=1.12f;
 }else{
  angle={(target.x<0?-1.f:1.f)*.42f,1.f,-.63f};range=7.9f;
  if(side==7||side==8)target=bentWing(a,side-5,target);
 }
 V f=-norm(q.rotate(angle)),right=norm(cross(f,q.y));
 V at=a.p+q.rotate(target);
 return {at-f*range,f,right,cross(right,f),side==11?.66f:.453f,float(b.w)/b.h};
}
static void renderFeed(Camera main,int who,int width,int height){
 using namespace Render::GPU;
 // Weather and light vary with the original view. Its matrices and
 // reverse-Z range are restored before the normal resolve.
 shown[who]=0;
 auto* a=aboard(who);
 for(int i=0;i<totalPlanes();i++){
  auto& body=at(i);
  if(body.exists&&body.tears)wind06(body,main.eye);
 }
 auto* hit=current(who);if(!hit||!a)return;
 Rect b=area(width,height);Camera c=inspection(*a,*hit,b);
 auto remember=lighting;
 lighting.eye=c.eye;lighting.forward=c.dir;lighting.right=c.right;lighting.up=c.up;
 lighting.tanY=c.tanHalfY;lighting.tanX=c.aspect*c.tanHalfY;lighting.near=.047f;
 lighting.pixX=1.f/b.w;lighting.pixY=1.f/b.h;
 upload(false);
 Enable(0x0c11);glScissor(b.x,height-b.y-b.h,b.w,b.h);
 Viewport(b.x,height-b.y-b.h,b.w,b.h);
 DepthMask(1);ClearDepth(0);Clear(0x0100);DepthFunc(GREATER);
 Bind use(*a);schedule(*a);cabinView=true;
 if(a==&second){
  matrices[22].x={.03137f,.7882f,.8549f};matrices[22].damage=-1;
  for(int s=0;s<nslices;s++)slices[s].pose[22]=matrices[22];
 }
 renderSingle(false);
 if(Render::crewHook)Render::crewHook(c,who,false);
 Disable(CULL);DepthFunc(GEQUAL);DepthMask(0);
 BindVertexArray(emptyVao);UseProgram(skyProgram);DrawArrays(TRIS,0,3);
 wind06(*a,c.eye);
 Disable(0x0c11);Viewport(0,0,width,height);
 lighting=remember;upload(false);
 shown[who]=a->impacts;lastTick[who]=simTick;focus[who]=c.eye;
}
}
