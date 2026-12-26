// One walking body for every floor that can tilt: ships and aircraft.
// It lives in the vessel's own frame but always stands along gravity, so a
// wall becomes a floor when the vessel lies on its side. The body is a stack
// of spheres pushed out of whatever surfaces are near.
namespace Upright {
struct Slab {V p,h;int tag;bool angled;V x,y,z;}; // the last three are its own axes, where it lies at an angle
struct Shape {V up;float radius,tall,crawl,step,reach,heavy;}; // heavy: how much more than their own weight they feel // reach: the ledge a jump can be pulled up onto
struct Body {V foot,v,ground;float tall,coyote,want,hang;bool grounded;V jam;float ease;};
static V most(V v,float size){float s=len(v);return s>size?v*(size/s):v;}
constexpr float walkSlope=.61f; // about 52 degrees, so a floor or its wall always holds
// Contact of a sphere with a box. n points out of the box.
static bool against(V c,float r,V p,V h,V& n,float& depth){
 V d=c-p,q={clamp(d.x,-h.x,h.x),clamp(d.y,-h.y,h.y),clamp(d.z,-h.z,h.z)},e=d-q;
 float s=dot(e,e);if(s>=r*r)return false;
 if(s>1.e-10f){s=__builtin_sqrtf(s);n=e/s;depth=r-s;return true;}
 V t={h.x-ab(d.x),h.y-ab(d.y),h.z-ab(d.z)};
 if(t.y<=t.x&&t.y<=t.z){n={0,d.y<0?-1.f:1.f,0};depth=r+t.y;}
 else if(t.x<=t.z){n={d.x<0?-1.f:1.f,0,0};depth=r+t.x;}
 else {n={0,0,d.z<0?-1.f:1.f};depth=r+t.z;}
 return true;
}
struct Slabs {
 Slab* v;int n;
 template<class F>void each(V c,float r,F f){V a;float d;for(int i=0;i<n;i++){
  auto& s=v[i];
  if(!s.angled){if(against(c,r,s.p,s.h,a,d))f(a,d);continue;}
  V o=c-s.p;if(against({dot(o,s.x),dot(o,s.y),dot(o,s.z)},r,{0,0,0},s.h,a,d))f(s.x*a.x+s.y*a.y+s.z*a.z,d);
 }}
};
template<class W>static bool deepest(W& w,const Shape& s,V foot,float tall,float skin,V& n,float& depth){
 float r=s.radius,span=mx(0,tall-2*r);int m=1+int(span/(.95f*r)+.999f);bool hit=false;depth=skin;
 for(int k=0;k<=m;k++)w.each(foot+s.up*(r+span*k/m),r,[&](V a,float d){if(d>depth){depth=d;n=a;hit=true;}});
 return hit;
}
template<class W>static bool fits(W& w,const Shape& s,V foot,float tall){V n;float d;return !deepest(w,s,foot,tall,.012f,n,d);}
// Push the body clear. On foot, steep surfaces only push sideways, so nobody
// is squeezed up a wall or down through a floor.
template<class W>static bool clear(W& w,const Shape& s,Body& b,bool feet,bool* landed=nullptr,bool* touched=nullptr){
 V n;float depth;
 for(int i=0;i<14;i++){
  if(!deepest(w,s,b.foot,b.tall,.0005f,n,depth))return true;
  float up=dot(n,s.up);V side=n-s.up*up,push=n*depth;float q=dot(side,side);
  if(feet&&i<7&&up<walkSlope&&q>.05f)push=side*mn(depth/q,.25f);
  b.foot+=push;if(touched)*touched=true;
  if(up>=walkSlope){b.ground=n;if(landed)*landed=true;}
  if(!feet){float in=dot(b.v,n);if(in<0)b.v-=n*in;}
 }
 return !deepest(w,s,b.foot,b.tall,.012f,n,depth);
}
// Held between two surfaces that are each too steep to stand on.
template<class W>static bool wedged(W& w,const Shape& s,V foot){
 V side[12];int n=0;
 for(int k=0;k<2;k++)w.each(foot+s.up*(s.radius*(1+k*.9f)),s.radius+.014f,[&](V a,float){float u=dot(a,s.up);V q=a-s.up*u;if(n<12&&u>.06f)side[n++]=norm(q);});
 for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(dot(side[i],side[j])<-.5f)return true;
 return false;
}
// Follow the ground down: steps, slopes and the lip of a tread.
template<class W>static bool settle(W& w,const Shape& s,Body& b,float down){
 V foot=b.foot,n;float depth,slid=0,low=mn(b.tall,s.radius*2.9f);
 for(float d=0;d<down;d+=.02f){
  foot-=s.up*mn(.02f,down-d);
  for(int i=0;i<4;i++){
   if(!deepest(w,s,foot,low,.0004f,n,depth))break;
   float up=dot(n,s.up);
   if(up>=walkSlope){V p=foot+s.up*(depth/up);if(!fits(w,s,p,b.tall))return false;b.foot=p;b.ground=n;return true;}
   V side=n-s.up*up;float q=dot(side,side);if(q<.02f)return false;
   if(up>.06f&&wedged(w,s,foot+n*depth)){b.foot=foot+n*depth;b.ground=s.up;return true;}
   float go=depth/q;slid+=go*__builtin_sqrtf(q);if(slid>.13f)return false;foot+=side*go;
  }
 }
 return false;
}
template<class W>static bool climb(W& w,const Shape& s,Body& b,V from,V dir,float tall){
 for(float lift=.05f;lift<=s.step+.03f;lift+=.045f){
  if(!fits(w,s,from+s.up*lift,tall))return false;
  for(float ahead=.1f;ahead<.25f;ahead+=.07f){
   Body t=b;t.tall=tall;t.foot=from+s.up*lift+dir*ahead;
   if(!fits(w,s,t.foot,tall))break;
   if(!settle(w,s,t,lift+.02f)||dot(t.foot-from,s.up)<.006f)continue;
   b=t;return true;
  }
 }
 return false;
}
// In the air and up against something: pull up onto the top of it.
template<class W>static bool haul(W& w,const Shape& s,Body& b,V dir){
 for(float lift=.3f;lift<=s.reach;lift+=.09f){
  Body t=b;t.foot=b.foot+s.up*lift;if(!fits(w,s,t.foot,mn(b.tall,1.04f)))return false;
  for(float ahead=.3f;ahead<.56f;ahead+=.12f)for(int low=0;low<2;low++){
   t=b;t.tall=low?mn(b.tall,1.04f):b.tall;t.foot=b.foot+s.up*lift+dir*ahead;
   if(!fits(w,s,t.foot,t.tall)||!settle(w,s,t,.12f))continue;
   const float rise=dot(t.foot-b.foot,s.up);if(rise<.25f)continue;
   t.ease=b.ease-rise;t.v={};t.grounded=true;b=t;return true;
  }
 }
 return false;
}
// Something moved into the body, or it was put down in too small a space.
template<class W>static void free(W& w,const Shape& s,Body& b){
 if(fits(w,s,b.foot,b.tall)||clear(w,s,b,false))return;
 V from=b.foot;
 for(float t=b.tall-.12f;t>s.crawl;t-=.12f){b.tall=t;b.foot=from;if(clear(w,s,b,false))return;}
 b.tall=s.crawl;b.foot=from;if(clear(w,s,b,false))return;
 V a=norm(ab(s.up.x)<.8f?cross(s.up,V{1,0,0}):cross(s.up,V{0,1,0})),c=cross(s.up,a);
 for(int k=1;k<=60;k++){float t=k*2.4f,r=.05f+.02f*k;V p=from+(a*cosf(t)+c*sinf(t))*r+s.up*(.15f*(k%4));if(fits(w,s,p,s.crawl)){b.foot=p;return;}}
 b.foot=from;
}
// wish: the walking velocity wanted, level with the world. shock: a jolt of the vessel.
template<class W>static void move(W& w,const Shape& s,Body& b,V wish,float dt,bool jump,V shock={}){
 if(b.tall<=0||b.tall>1.5f*mx(s.tall,1.2f))b.tall=s.tall;
 if(b.tall>s.tall)b.tall=mx(s.tall,b.tall-7*dt);
 if(dot(b.ground,s.up)<.2f)b.ground=s.up;
 free(w,s,b);
 if(b.tall<s.tall){float t=mn(s.tall,b.tall+5.f*dt);if(fits(w,s,b.foot,t))b.tall=t;}
 float speed=len(wish);
 // Bent double beside somewhere you could stand: shuffle over to it.
 if(b.grounded&&b.tall<.7f*s.tall&&speed<.05f){
  V a=norm(ab(s.up.x)<.8f?cross(s.up,V{1,0,0}):cross(s.up,V{0,1,0})),c=cross(s.up,a);bool found=false;
  for(int r=1;r<=5&&!found;r++)for(int k=0;k<8&&!found;k++)for(int u=0;u<3&&!found;u++){V d=a*cosf(k*.785398f)+c*sinf(k*.785398f);
   if(fits(w,s,b.foot+d*(.2f*r)+s.up*(.02f+.22f*u),s.tall)){wish=d*1.6f;speed=1.6f;found=true;}}
 }
 V dir=speed>.0001f?wish/speed:V{};
 b.want=jump?.13f:mx(0,b.want-dt);b.coyote=b.grounded?.1f:mx(0,b.coyote-dt);
 if(dot(shock,shock)>81.f){if(b.grounded)b.v=wish;b.grounded=false;b.v+=shock*dt;}
 if(b.want>0&&b.coyote>0){V flat=b.grounded?wish:b.v-s.up*dot(b.v,s.up);b.v=flat+s.up*jumpSpeed06;b.grounded=false;b.want=b.coyote=b.hang=0;}
 V before=b.foot;bool touched=false,stood=b.grounded;
 int n=1+int(dt*(mx(speed,len(b.v))+2.5f)/.07f);float h=dt/n;
 for(int k=0;k<n;k++){
  if(b.grounded){
   V from=b.foot;
   if(speed>.0001f){
    V d=norm(dir-s.up*(dot(dir,b.ground)/mx(.3f,dot(b.ground,s.up))));
    d=d*(speed*h*(1-.35f*mx(0,dot(d,s.up))));
    float need=dot(d,dir);b.foot+=d;bool ok=clear(w,s,b,true);
    if(!ok||dot(b.foot-from,dir)<need*.5f){
     Body plain=b;float tall=b.tall;
     if(climb(w,s,b,from,dir,tall))continue;
     if(s.crawl<tall-.05f&&climb(w,s,b,from,dir,s.crawl))continue;
     if(s.crawl<tall-.05f&&fits(w,s,from+dir*mx(need,.06f)+s.up*.02f,s.crawl)){b.tall=s.crawl;b.foot=from+dir*need+s.up*.02f;}
     else {b=plain;if(!ok)b.foot=from;}
    }
   }
   if(!settle(w,s,b,s.step+.03f)&&(speed>.01f||len(b.foot-b.jam)>.02f)){b.grounded=false;b.v=wish;}
  }else{
   V flat=b.v-s.up*dot(b.v,s.up);
   if(speed>.0001f)b.v+=most(dir*mx(speed,dot(flat,dir))-flat,30*h);
   bool falling=dot(b.v,s.up)<=.02f,landed=false;
   {const float g=gravity06*(1+s.heavy);b.foot+=(b.v-s.up*(.5f*g*h))*h;b.v-=s.up*(g*h);}
   bool knocked=false;if(!clear(w,s,b,false,&landed,&knocked))free(w,s,b);touched|=knocked;
   if(knocked&&!landed&&s.reach>0&&speed>.5f&&dot(b.v,s.up)<5.2f&&haul(w,s,b,dir)){b.v={};break;}
   if(landed&&falling){b.grounded=true;b.v={};}
  }
 }
 // The view follows a step over a few frames.
 {float rise=dot(b.foot-before,s.up);b.ease=(b.ease-(stood&&b.grounded?rise:0))*expf(-(b.ease<-.5f?9.f:16.f)*dt);b.ease=ab(b.ease)<.001f?0:clamp(b.ease,-1.4f,.5f);}
 // Jammed: nothing gives way under the feet, so it counts as ground.
 if(!b.grounded&&touched&&len(b.foot-before)<.006f)b.hang+=dt;else b.hang=0;
 if(!b.grounded&&touched&&dot(b.v,s.up)<=.02f&&(b.hang>.05f||wedged(w,s,b.foot))){b.grounded=true;b.ground=s.up;b.v={};b.hang=0;b.jam=b.foot;}
}
}
