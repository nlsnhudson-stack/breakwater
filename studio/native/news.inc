// The news. A few minutes into a crash a van with a mast on its roof draws up behind
// the tape, a reporter and somebody with a camera get out, and a helicopter comes
// over to film from the air. The helicopter is a thing like any other: a round can
// hit its tail, its engine or whoever flies it, a rocket breaks it up, and what
// comes down lies where it fell, is solid, and brings the emergency services out
// again. The van and its crew are one more line in `sent` and one more part each in
// emergency.inc. Like the rest of a call, none of it is saved or replayed.
namespace News {
namespace C=Crowd;namespace F=Figures;namespace E=Emergency;using Phys::Basis;
enum Phase:B {Absent,Flying,Homeward,TailGone,EngineGone,PilotGone,Broken,Settling,Down};
// x ahead, y up, z to the right; the rotor turns over x=0. In metres.
struct Block {V c,h;};
static constexpr Block body[]={{{.30f,.10f,0},{1.90f,.98f,.92f}},{{-.75f,1.02f,0},{1.05f,.34f,.42f}},{{.35f,-1.24f,1.12f},{1.75f,.07f,.07f}},{{.35f,-1.24f,-1.12f},{1.75f,.07f,.07f}}},
 boom[]={{{-4.10f,.88f,0},{2.45f,.24f,.22f}},{{-6.45f,1.12f,0},{.34f,.95f,.07f}},{{-5.15f,.98f,0},{.22f,.10f,1.16f}}};
constexpr float tailAt=-1.7f;
struct Bit {V p,was,v,w;Basis b;B what;bool on,still;U since;}; // what: 0 the tail, 1 a blade, 2 the small rotor
struct Craft {bool still;
 V p,was,v,w;Basis b,old;V head;Phase phase;bool tail,rotor,pilot,filmer,soft;int call;U since,scene;V centre,site;float round,ring,high,over,turn,turned,fan,fire,side;
 int hitsTail,hitsEngine,search,touching,hung;float best;V aim_,spot;U seed;Bit bit[6];
};
static Craft craft[3];static bool own_; // its own shape is left out while it feels its way
static U sentFor[2];static U lostAt;static int came,shotDown,crashed,landed_;
static bool nearly=false; // for the checks: it comes at once
static void reset(){memset((void*)craft,0,sizeof craft);sentFor[0]=sentFor[1]=0;came=shotDown=crashed=landed_=0;lostAt=0;}
static bool aloft(const Craft& c){return c.phase>=Flying&&c.phase<Settling;}
static bool any(){for(auto& c:craft)if(c.phase)return true;return false;}
static V at(const Craft& c,V local){return c.p+c.b.turn(local);}
static void square(Basis& b){b.x=norm(b.x);b.y=norm(b.y-b.x*dot(b.x,b.y));b.z=cross(b.x,b.y);}
static void rotate(Basis& b,V w,float dt){b.x+=cross(w,b.x)*dt;b.y+=cross(w,b.y)*dt;square(b);}
// ---- What it is to everything else ---------------------------------------------
template<class Fn> static void blocks(const Craft& c,Fn&& fn){
 for(auto& k:body)fn(c.p,c.b,k);if(c.tail)for(auto& k:boom)fn(c.p,c.b,k);
 else for(auto& q:c.bit)if(q.on&&q.what==0&&q.still)for(auto& k:boom)fn(q.p,q.b,k);
}
static bool over(V p,V h){
 if(own_)return false;bool found=false;for(auto& c:craft)if(c.phase==Down){const V d=p-c.p;if(dot(d,d)>400)continue;
  blocks(c,[&](V o,const Basis& b,const Block& k){if(found)return;const V q=b.back(p-o)-k.c;const V e={ab(b.x.x)*h.x+ab(b.x.y)*h.y+ab(b.x.z)*h.z,ab(b.y.x)*h.x+ab(b.y.y)*h.y+ab(b.y.z)*h.z,ab(b.z.x)*h.x+ab(b.z.y)*h.y+ab(b.z.z)*h.z};
   if(ab(q.x)<k.h.x+e.x&&ab(q.y)<k.h.y+e.y&&ab(q.z)<k.h.z+e.z){const V u=b.extent(k.h),m=o+b.turn(k.c)-p;found=ab(m.x)<u.x+h.x&&ab(m.y)<u.y+h.y&&ab(m.z)<u.z+h.z;}});}
 return found;
}
static bool ray(V o,V d,float& reach,V& n){
 bool met=false;for(auto& c:craft)if(c.phase){const V m=c.p-o;const float t=clamp(dot(m,d),0,reach);const V u=m-d*t;if(dot(u,u)>400)continue;
  blocks(c,[&](V w,const Basis& b,const Block& k){V q;if(rayBox(b.back(o-w),b.back(d),k.c,k.h,reach,q)){n=b.turn(q);met=true;}});}
 return met;
}
static float floor(V p,float down,float sole){
 float top=-1000;if(own_)return top;for(auto& c:craft)if(c.phase==Down){const V d=p-c.p;if(dot(d,d)>400)continue;
  for(int i=0;i<(sole>0?5:1);i++){const V o=p+(i?V{(i==1)-(i==2)+0.f,0,(i==3)-(i==4)+0.f}*(sole*.7f):V{});float t=down;V n;blocks(c,[&](V w,const Basis& b,const Block& k){V q;if(rayBox(b.back(o-w),b.back({0,-1,0}),k.c,k.h,t,q))n=q;});if(t<down)top=mx(top,p.y-t);}}
 return top;
}
static int spots(V* p,float* r,int most){int n=0;for(auto& c:craft)if(c.phase==Down&&simTick-c.since>60){if(n<most){p[n]=c.p;r[n++]=3.4f;}for(auto& q:c.bit)if(q.on&&q.what==0&&n<most){p[n]=q.p-q.b.x*4.1f;r[n++]=3.2f;}}return n;}
static bool burning(V p,float r,V& q){for(auto& c:craft)if(c.phase==Down&&c.fire>.05f&&len(c.p-p)<r){q=at(c,{-.6f,.7f,0});return true;}return false;}
static void douse(V p){for(auto& c:craft)if(c.phase==Down&&len(c.p-p)<4.5f)c.fire=mx(0,c.fire-.0022f);}
// ---- Damage ----------------------------------------------------------------------
static void shed(Craft& c,int what,V v,V w){
 if(what==0){if(!c.tail)return;c.tail=false;}for(auto& q:c.bit)if(!q.on){q={c.p,c.p,v,w,c.b,B(what),true,false,U(simTick)};if(what==1){q.p=q.was=at(c,{0,1.92f,0});}if(what==2)q.p=q.was=at(c,{-6.36f,1.05f,.34f});return;}
}
static V loose(U s,float k){return V{C::rnd(s)-.5f,C::rnd(s+1)-.5f,C::rnd(s+2)-.5f}*(2*k);}
static void change(Craft& c,Phase to){if(c.phase==to)return;c.phase=to;c.since=simTick;logline("NEWS helicopter: %s",to==TailGone?"tail rotor gone":to==EngineGone?"engine out":to==PilotGone?"nobody flying it":to==Broken?"broken up":to==Homeward?"going home":to==Down?"down":"coming down");}
static void breakUp(Craft& c,V p){
 if(c.phase>=Broken)return;Arsenal::fireball(p,norm(c.v+V{0,-3,0}),3.4f);c.pilot=c.filmer=false;c.fire=1;
 shed(c,0,c.v+c.b.x*-5.f+V{0,3,0},loose(c.seed+simTick,3.2f));if(c.rotor)for(int i=0;i<3;i++){const float a=i*2.0944f+c.turn;shed(c,1,c.v+(c.b.x*cosf(a)+c.b.z*sinf(a))*13.f+V{0,5,0},c.b.y*(9.f+i)+loose(c.seed+i*9u,3));}
 c.rotor=false;c.w=loose(c.seed+simTick*3u,2.4f);c.v=c.v*.7f+V{0,1.5f,0};{++shotDown;lostAt=simTick;}change(c,Broken);
}
static void harm(Craft& c,V p,float r){ // a small blow at this place on it
 if(c.phase==Down||c.phase==Settling)return;const V q=c.b.back(p-c.p);const int k=r>.3f?3:1;
 if(q.x<-4.7f){c.hitsTail+=k;if(c.hitsTail>=3&&c.phase<TailGone){shed(c,2,c.v+c.b.z*4.f+V{0,2,0},c.b.z*20.f);{++shotDown;lostAt=simTick;}c.fan=0;change(c,TailGone);}}
 else if(q.x<tailAt){c.hitsTail+=k;if(c.hitsTail>=9&&c.phase<TailGone){shed(c,0,c.v-c.b.x*2.f,loose(c.seed,1.4f));{++shotDown;lostAt=simTick;}change(c,TailGone);}}
 else if(q.y>.62f&&q.x<1.f){c.hitsEngine+=k;c.fire=mx(c.fire,.12f*c.hitsEngine);if(c.hitsEngine>=4&&c.phase<TailGone){c.fire=mx(c.fire,.5f);{++shotDown;lostAt=simTick;}c.search=0;c.best=1e9f;change(c,EngineGone);}}
}
constexpr V seat{.42f,-.70f,.46f},door{-.36f,-.70f,.66f}; // the floor under the one who flies and the one who films
// Glass and thin sheet stop nothing: a round that goes in may find somebody.
static bool shot(V p,V d){
 for(auto& c:craft)if(c.phase){V n;float t=.6f;if(c.phase==Down)continue;if(!([&]{bool m=false;blocks(c,[&](V w,const Basis& b,const Block& k){V q;m|=rayBox(b.back(p-d*.3f-w),b.back(d),k.c,k.h,t,q);});return m;}()))continue;(void)n;
  const V o=c.b.back(p-c.p),l=c.b.back(d);auto meets=[&](V foot){const V a=foot+V{0,.55f,0},b=foot+V{.02f,1.28f,0};for(float u=0;u<3.2f;u+=.05f){const V q=o+l*u;const float y=clamp((q.y-a.y)/(b.y-a.y),0,1);const V m=q-(a+(b-a)*y);if(dot(m,m)<(y>.8f?.125f*.125f:.19f*.19f))return true;}return false;};
  if(c.pilot&&meets(seat)){c.pilot=false;Stain::spray(p,d,3,10,c.seed+simTick);if(c.phase<TailGone){{++shotDown;lostAt=simTick;}change(c,PilotGone);}}
  else if(c.filmer&&meets({door.x,door.y,door.z*c.side})){c.filmer=false;Stain::spray(p,d,3,10,c.seed+simTick);}
  else{float in=3;V m;harm(c,rayBox(o,l,body[1].c,body[1].h,in,m)?at(c,body[1].c):p,0);}puff({p,.14f,0xffc861,PuffVisualOnly|4u|PuffSpark,d*-4.f});Audio::cue(Audio::Bend,p,.35f);return true;}
 return false;
}
// Anything that goes off beside it, or a hammer.
static int hit(V p,float r){
 int n=0;for(auto& c:craft)if(c.phase&&c.phase!=Settling){float gap=1e9f;blocks(c,[&](V o,const Basis& b,const Block& k){const V q=Phys::mag(b.back(p-o)-k.c)-k.h;const V u={mx(q.x,0),mx(q.y,0),mx(q.z,0)};gap=mn(gap,len(u));});if(gap>r+.25f)continue;++n;
  if(c.phase==Down){if(r>1.5f)c.fire=mx(c.fire,.8f);continue;}if(r>1.2f)breakUp(c,p);else harm(c,p,r);}
 return n;
}
// ---- On the ground ---------------------------------------------------------------
static void crew(Craft& c,float hard){
 for(int i=0;i<2;i++){const bool alive=(i?c.filmer:c.pilot)&&hard<7.5f;V p={};bool ok=false;for(int j=0;j<14&&!ok;j++){const float a=j*2.4f+i*2,r=1.9f+.22f*j;p=c.p+V{cosf(a)*r,.6f,sinf(a)*r};p.y=C::under(p,3.5f);ok=p.y>-900&&C::body(p)&&!over(p+V{0,1,0},{.3f,.9f,.3f});}if(!ok)continue;
  const V out=C::level(p-c.p);C::Soul* s=C::born(p,out,Phys::mix(c.seed+i*71u)|1u,F::Civilian);if(!s)return;s->threat=c.p;s->incident=-1;
  if(alive){s->state=C::Flee;s->since=simTick;s->fear=.7f;s->speed=3.2f;s->alert=simTick;s->until=simTick+60*7;continue;}
  C::throwDown(*s,out*mn(6,hard*.4f)+V{0,1.5f,0},14);s->hurt=1;s->dead=1;s->bleed=4;s->until=simTick+60*400;s->look.wound[0][0]=.13f;s->look.wound[0][1]=1.28f;s->look.wound[0][2]=.03f;s->look.wound[0][3]=.09f;}
}
static void meet(Craft& c,V p,V n){ // it has come up against something
 const float hard=len(c.v);logline("NEWS helicopter met something at %.1f m/s, %.1f down, upright %.2f, %.1fm from where it meant to land",hard,-c.v.y,c.b.y.y,len(V{c.site.x-c.p.x,0,c.site.z-c.p.z}));const bool gentle=c.phase==EngineGone&&hard<5.2f&&c.b.y.y>.86f&&c.pilot;
 if(gentle){c.soft=true;++landed_;c.v={};c.w={};crew(c,0);c.turned=mn(c.turned,12);}
 else{++crashed;const float r=clamp(1.1f+hard*.085f,1.4f,3.2f);const V way=norm(c.v+V{0,-.5f,0});
  c.fire=mx(c.fire,.85f);if(c.rotor){for(int i=0;i<3;i++){const float a=i*2.0944f+c.turn;shed(c,1,(c.b.x*cosf(a)+c.b.z*sinf(a))*(8.f+3*i)+V{0,6,0},V{0,12,0}+loose(c.seed+i*5u,4));}c.rotor=false;}
  if(c.tail&&hard>9&&C::rnd(c.seed+77)<.6f)shed(c,0,c.v*.3f+V{0,2.5f,0}-c.b.x*1.5f,loose(c.seed+5u,1.2f));
  Arsenal::explode(p,way,r,-1);crew(c,hard);c.v=n*2.2f+V{c.v.x*.18f,-.5f,c.v.z*.18f};c.w=loose(c.seed+9u,.8f);}
 c.touching=0;c.site=n;change(c,Settling);
}
// The nearest thing under any corner of it, and which way is off it.
static bool touches(const Craft& c,V& where,V& n){
 static constexpr V feel[]={{2.1f,0,0},{1.9f,-1.3f,1.12f},{1.9f,-1.3f,-1.12f},{-1.2f,-1.3f,1.12f},{-1.2f,-1.3f,-1.12f},{.4f,0,1.05f},{.4f,0,-1.05f},{-.6f,1.3f,0},{-4.f,.8f,0},{-6.5f,1,0}};
 bool met=false;V sum={};int many=0;for(auto& l:feel){if(!c.tail&&l.x<-2)continue;const V p=at(c,l);if(overlap(p,{.09f,.09f,.09f})){if(!met)where=p;met=true;sum+=c.p-p;++many;}}
 if(met){n=norm(V{sum.x,0,sum.z}+V{.01f,0,0});where=many?c.p-sum/float(many):where;}return met;
}
static void lay(Craft& c){ // the last of it: onto its skids or its side, whichever is nearer, and flat on the ground
 V& up=ab(c.b.y.y)>=ab(c.b.z.y)&&c.b.y.y>-.2f?c.b.y:c.b.z;const bool side=&up==&c.b.z;const float s=up.y<0?-1.f:1.f;const float g=mx(level(c.p+V{0,.8f,0},7),-1000);
 const V tip=c.soft?V{}:V{.30f*(C::rnd(c.seed+21)-.5f),0,.30f*(C::rnd(c.seed+22)-.5f)};const V want=norm(V{tip.x,side?s:1.f,tip.z});const V axis=cross(up,want);rotate(c.b,axis*(side||c.b.y.y>0?4.5f:4.5f),1/60.f);
 const float stand=side?(c.soft?1.f:.86f):c.soft?1.31f:.94f;if(g>-900){const float y=g+stand;if(c.p.y>y+.02f){c.v.y-=11.f/60;c.p.y=mx(y,c.p.y+c.v.y/60);}else{c.v.y=0;c.p.y+=(y-c.p.y)*.18f;}}
 else{ // hung on the edge of something: over it goes
  // A corner of the broad hull can catch a parapet while the centre
  // hangs over open air. Roll off towards the nearest clear side.
  if(c.hung>=60){
   if(c.hung%20==0){
    bool found=false;c.site={};
    for(int j=1;j<=16&&!found;j++)for(int i=0;i<12;i++){
     const V dir={cosf(i*.5235988f),0,sinf(i*.5235988f)};
     V q=c.p+dir*(.25f*j);
     if(overlap(q-V{0,.2f,0},{.7f,.55f,.7f}))continue;
     c.site=dir;found=true;break;
    }
   }
   const V q=c.p+c.site*(1.5f/60);
   // An already embedded centre must be allowed to back out of contact.
   if(overlap(c.p,{.18f,.18f,.18f})||!overlap(q,{.18f,.18f,.18f}))c.p=q;
   if(c.hung%300==60)logline("NEWS edge %d at %.2f %.2f %.2f exit %.2f %.2f",c.hung,c.p.x,c.p.y,c.p.z,c.site.x,c.site.z);
   c.v.x=c.v.z=0;c.v.y=mx(-14,c.v.y-9.81f/60);
   const V below=c.p+V{0,c.v.y/60,0};
   if(!overlap(below,{.18f,.18f,.18f}))c.p=below;else c.v.y=0;
   ++c.hung;c.since=simTick;rotate(c.b,c.b.x*((c.seed&1)?.5f:-.5f),1/60.f);return;
  }
  if(simTick-c.since>300&&simTick%60==0)c.since=simTick-200;c.v.y=mx(-14,c.v.y-9.81f/60);const V under=c.p+V{0,c.v.y/60,0};if(!overlap(under,{.7f,.5f,.7f}))c.p=under;else{c.v.y=0;++c.hung;c.v+=c.site*(9.f/60);}rotate(c.b,c.b.x*((c.seed&1)?.5f:-.5f),1/60.f);
  const V to=c.p+V{c.v.x,0,c.v.z}/60;if(!overlap(to,{.6f,.4f,.6f}))c.p=to;else c.site=norm(V{-c.site.z,0,c.site.x});return;}
 c.v.x*=.90f;c.v.z*=.90f;const V to=c.p+V{c.v.x,0,c.v.z}/60;if(!overlap(to+V{0,.4f,0},{1.f,.3f,1.f}))c.p=to;
 if(simTick-c.since>100&&len(axis)<.03f&&ab(c.v.y)<.05f||simTick-c.since>420){c.v=c.w={};change(c,Down);}
}
// ---- In the air ------------------------------------------------------------------
static float roofs(V p,float high){const float y=floorY({p.x,high,p.z},high+60);return y;}
static bool begin(int k){
 auto& call=E::calls[k];Craft* c=nullptr;for(auto& q:craft)if(!q.phase){c=&q;break;}if(!c)for(auto& q:craft)if(q.phase==Down&&C::away(q.p)>140&&(!c||q.since<c->since))c=&q;if(!c)return false;
 memset((void*)c,0,sizeof *c);c->call=k;c->scene=call.born;c->centre=call.centre;c->seed=Phys::mix(call.born*31u+7u);c->side=C::rnd(c->seed)<.5f?1.f:-1.f;
 // As low and as near as the roofs round about allow.
 const float g=call.centre.y;float best=1e9f;static const float rings[]={46,58,72,90};for(float r:rings){float top=g;for(int i=0;i<32;i++)for(int k=-1;k<2;k++){const float a=i*.19635f,q=r+k*8.f;top=mx(top,roofs(call.centre+V{cosf(a)*q,0,sinf(a)*q},g+260));}const float h=mx(g+34,top+17);const float w=h-g+r*.45f;if(w<best){best=w;c->ring=r;c->high=h;}}
 // In over the lowest roofs there are.
 float a=0,over_=0;best=1e9f;for(int j=0;j<16;j++){const float b=(C::rnd(c->seed+3)+j/16.f)*6.2832f;const V o{cosf(b),0,sinf(b)};float top=g;for(float r=c->ring;r<=372;r+=9)for(int k=-1;k<2;k++)top=mx(top,roofs(call.centre+o*r+V{-o.z*8.f*k,0,o.x*8.f*k},g+260));const float w=mx(top,c->high)+j*1.5f;if(w<best)best=w,a=b,over_=top;}
 // With a tower in the way all round would be far too high: it stands in the air on the clearest side.
 if(c->high-g>75){best=1e9f;c->still=true;for(int j=0;j<24;j++){const float b=j*.2618f;const V o{cosf(b),0,sinf(b)},x{-o.z,0,o.x};float way=g;for(float r=100;r<=372;r+=9)for(int k=-1;k<2;k++)way=mx(way,roofs(call.centre+o*r+x*(8.f*k),g+260));
   for(float r=40;r<96;r+=8){float top=g;for(int i=-2;i<3;i++)for(int k=-2;k<3;k++)top=mx(top,roofs(call.centre+o*(r+8.f*i)+x*(8.f*k),g+260));for(float q=r;q<100;q+=9)way=mx(way,roofs(call.centre+o*q,g+260));
    const float h=mx(g+34,top+17),w=h-g+r*.45f+mx(0,way-h)*.25f;if(w<best){best=w;a=b;over_=way;c->ring=r;c->high=h;}}}}
 c->p=c->was=call.centre+V{cosf(a)*360,0,sinf(a)*360};c->p.y=c->was.y=mx(c->high+25,over_+22);const V in=C::level(call.centre-c->p);c->head=in;c->v=in*30.f;c->b={in,{0,1,0},cross(in,{0,1,0})};c->old=c->b;c->tail=c->rotor=c->pilot=c->filmer=true;c->fan=1;c->turned=41;c->phase=Flying;c->since=simTick;c->spot=call.centre;++came;
 logline("NEWS helicopter on its way: ring %.0f, %.0f above the street",c->ring,c->high-g);return true;
}
static void steer(Craft& c,V want,float push){ // wanted speed, and how hard it may lean to get there
 V a=(want-c.v)*.9f;const float l=len(V{a.x,0,a.z});if(l>push){a.x*=push/l;a.z*=push/l;}a.y=clamp(a.y,-4,4);c.v+=a/60;
 const V up=norm(V{a.x*.9f,9.81f,a.z*.9f});V y=norm(c.b.y+(up-c.b.y)*.05f);V x=norm(c.head-y*dot(c.head,y));c.b={x,y,cross(x,y)};
}
static void fly(Craft& c){
 V o=c.p-c.centre;o.y=0;const float d=mx(1,len(o));o=o/d;const V along=V{-o.z,0,o.x}*c.side;const bool home=c.phase==Homeward;
 if(simTick%8==0){ // the roofs under the way it will go in the next few seconds, round the bend if it is on its circle
  V u{c.v.x,0,c.v.z},p=c.p;c.over=-1e9f;const float w=!home&&d<c.ring+22?c.side*len(u)/mx(20,d)*.5f:0,co=cosf(w),si=sinf(w);
  for(int j=0;j<9;j++){const V r=len(u)>.5f?norm(V{-u.z,0,u.x})*7.f:V{7,0,0};for(int k=-1;k<2;k++)c.over=mx(c.over,roofs(p+r*float(k),c.p.y+160)+13);u=V{u.x*co-u.z*si,0,u.x*si+u.z*co};p+=u*.5f;}}
 V want;if(home){want=o*31.f;want.y=c.p.y<c.high+45?4.5f:0;if(d>520||(d>300&&!C::seen(c.p))){c.phase=Absent;logline("NEWS helicopter gone home");return;}}
 else{const float out=d-c.ring,s=13+clamp((out-20)*.12f,0,15),in=out>34?s:clamp(out*.42f,-7,s*.97f);want=c.still?along*(1.4f*sinf(simTick*.006f)):along*__builtin_sqrtf(mx(0,s*s-in*in));want-=o*in;}
 const float y=mx(home?c.p.y:c.high+1.6f*sinf(simTick*.004f),c.over);if(!home||c.p.y<c.over)want.y=clamp((y-c.p.y)*.5f,-3.5f,7);
 if(c.over>c.p.y+4){const float s=clamp(1-(c.over-c.p.y-4)/22.f,.06f,1);want.x*=s;want.z*=s;} steer(c,want,home?4.f:5.f);
 // Held a little towards what they film, the open door on that side.
 const V face=home?o:d>c.ring*1.9f?C::level(c.v):norm(along*.94f-o*.34f);c.head=C::level(c.head+(face-c.head)*.022f);
}
static void lookForGround(Craft& c){ // a few places a tick, the nearest that is flat, open and big enough
 for(int k=0;k<4&&c.search<150;k++,++c.search){const float r=1+c.search*.42f,a=c.search*2.4f;const V q=c.p+V{c.v.x,0,c.v.z}*1.7f+V{cosf(a)*r,0,sinf(a)*r};const float y=roofs(q,c.p.y+1);if(y<-900||c.p.y-y<4)continue;const float cost=r+(C::flat2(q-c.centre)<20*20?70.f:0.f)+(y>c.centre.y+6?25.f:0.f);if(cost>=c.best)continue;
  bool flat_=true;for(int j=0;j<6&&flat_;j++){const V e=q+V{cosf(j*1.047f)*3.f,0,sinf(j*1.047f)*3.f};flat_=ab(roofs(e,c.p.y+1)-y)<.45f;}if(!flat_||overlap({q.x,y+2.4f,q.z},{5.2f,1.7f,5.2f})||C::Paths::vehicle({q.x,y,q.z},2.6f)>=0)continue;c.best=cost;c.site={q.x,y,q.z};}
}
static void falling(Craft& c){
 const float age=(simTick-c.since)/60.f;
 if(c.phase==TailGone){ // nothing holds the nose: round and round, and down
  c.w.y+=(clamp(age*2.2f,0,5.6f)*-1.f-c.w.y)*.06f;c.v+=V{-c.v.x*.35f+sinf(age*1.7f+c.seed%7)*2.2f,clamp((-5.f-age*1.1f)-c.v.y,-6,6)*.7f,-c.v.z*.35f+cosf(age*1.3f)*2.2f}/60;const float lean=clamp(age*.10f,0,.42f);const V up=norm(V{cosf(age*2.1f)*lean,1,sinf(age*2.1f)*lean});c.b.y=norm(c.b.y+(up-c.b.y)*.04f);square(c.b);c.head=C::level(c.b.x);rotate(c.b,{0,c.w.y,0},1/60.f);
 }else if(c.phase==EngineGone){
  lookForGround(c);const float g=roofs(c.p,c.p.y),h=c.p.y-g-1.3f;const bool have=c.best<1e8f;V to=have?c.site-c.p:C::level(c.v)*30.f;to.y=0;const float d=len(to);const float s=mn(17,d*.75f);V want=d>.4f?to/d*s:V{};if(h<7&&d>9)want=want*.25f; // too low to get there: down where it is
  // Down as fast as it must to get there, then the last of the rotor's speed to break the fall.
  want.y=h<15?mx(-6.f,-1.3f-h*.34f):-clamp(have&&d>4?h/mx(1,d/11.f+1.2f):7,4.5f,9.f);if(!c.pilot){change(c,PilotGone);return;}steer(c,want,6.5f);c.v.y+=clamp((want.y-c.v.y)*2.4f,-6,8)/60;if(d>6)c.head=C::level(c.head+(to/d-c.head)*.02f);c.turned=mx(24,41-age*1.2f-(h<8?6:0));
 }else if(c.phase==PilotGone){ // nose over, on to its side, and into the ground
  const V side=c.b.z*(c.seed&1?1.f:-1.f);c.w+=(side*0.f+c.b.x*((c.seed&1?1.f:-1.f)*1.1f)-c.b.z*.75f-c.w)*.012f;rotate(c.b,c.w,1/60.f);c.v+=(c.b.y*(c.b.y.y>0?6.4f:1.5f)+V{0,-9.81f,0}-c.v*.05f)/60;c.head=C::level(c.b.x);
 }else{c.v+=(V{0,-9.81f,0}-c.v*.04f)/60;rotate(c.b,c.w,1/60.f);}
 if(c.p.y<c.centre.y-120){c.phase=Absent;return;}
}
static void bits(Craft& c){
 for(auto& q:c.bit)if(q.on){q.was=q.p;if(q.still)continue;q.v.y-=(q.what==1?6.5f:9.81f)/60;q.v=q.v*.996f;q.p+=q.v/60;rotate(q.b,q.w,1/60.f);
  // Where it is thickest, for the tail that is half way along.
  const V m=q.what?q.p:q.p+q.b.turn({-4.1f,.88f,0});if(!overlap(m,{.18f,.18f,.18f})){if(simTick-q.since>60*20)q.still=true;continue;}
  q.p-=q.v/60;if(len(q.v)>3&&q.v.y<-1){q.v=V{q.v.x*.45f,-q.v.y*.22f,q.v.z*.45f};q.w=q.w*.35f;if(!q.what)Audio::cue(Audio::CarCrash,m,.7f);continue;}
  // Flat on the ground, where it stopped.
  const float g=level(m+V{0,.6f,0},4);if(g>-900){const V x=C::level(q.b.x);if(q.what==0){q.b={x,V{-x.z,0,x.x}*(q.b.y.z>0?1.f:-1.f),{}};q.b.z=cross(q.b.x,q.b.y);const V r=q.b.turn({-4.1f,.88f,0});q.p={m.x-r.x,g+.75f-r.y,m.z-r.z};}else{q.b={x,{0,1,0},cross(x,V{0,1,0})};q.p.y=g+.10f;}}q.still=true;q.v=q.w={};}
}
static void smoke(Craft& c){
 if(c.fire<=.04f||C::away(c.p)>700)return;const V s=at(c,{-.7f,1.0f,0});const bool down=c.phase==Down||c.phase==Settling;const float f=mn(1,c.fire);
 if(simTick%(down?5:3)==0&&f>.3f)puff({s,.30f+.55f*f,0xff841a,PuffVisualOnly|524288u|4u,down?V{0,2.2f,0}:c.v*.45f+V{0,1,0}});
 if(simTick%(down?9:4)==1)puff({s+V{0,.3f,0},.30f+.45f*f,0x2d2926,PuffVisualOnly|524288u|257u,down?V{.3f,1.7f,.2f}:c.v*.25f+V{0,.8f,0}});
 if(down)c.fire=mx(0,c.fire-1/(60.f*(c.soft?40:150)));
}
static void step(){
 for(int k=0;k<E::T::callsMost;k++){auto& q=E::calls[k];if(!q.on||q.kind||q.closing||!q.came||sentFor[k&1]==q.born)continue;if(simTick-q.born<U(nearly?60*6:60*105)||(lostAt&&simTick-lostAt<60*420))continue; // nobody sends another straight after losing one
  bool up=false;for(auto& c:craft)up|=aloft(c);if(!up&&begin(k))sentFor[k&1]=q.born;}
 if(!any())return;own_=true;
 for(auto& c:craft)if(c.phase){
  c.was=c.p;c.old=c.b;bits(c);
  if(c.phase==Flying){auto& q=E::calls[c.call];if(!q.on||q.closing||q.born!=c.scene)change(c,Homeward);}
  if(c.phase==Flying||c.phase==Homeward)fly(c);else if(c.phase==Settling)lay(c);else if(c.phase!=Down)falling(c);
  if(c.phase==Down&&simTick%60==0&&C::away(c.p)>420){c.fire=0;c.turned=0;for(auto& q:c.bit)if(q.what)q.on=false;}
  if(!c.phase)continue;if(c.phase>=Settling){if(c.phase==Down)c.turned=mx(0,c.turned-.10f);else c.turned=mx(0,c.turned-.05f);}
  c.turn+=c.turned/60;if(c.turn>6283.f)c.turn-=6283.185f;
  if(aloft(c)){c.p+=c.v/60;V p,n;if((c.phase>=TailGone||simTick%3==0)&&touches(c,p,n)){if(c.phase<TailGone){++shotDown;lostAt=simTick;}meet(c,p,n);}
   else if(simTick%2==0&&Flight::wreckOverlap(c.p,{1.7f,.9f,1.7f})){const V b=c.p;breakUp(c,b);own_=false;Flight::airportHit(b,2.4f);own_=true;}}
  smoke(c);}
 own_=false;
}
// ---- What there is to see ----------------------------------------------------------
static const U coat[F::room]={0,0,0x17407a,0,0x0b1117,0x1a1d22,0xf2f3f1,0,0,0x2a2e34};
static void piece(F::Piece k,V p,const Basis& b,U wear,const U* colours=coat,float scale=6){
 F::addObject(k,p-b.y*(scale>1?3.6f:0.f),b.x,b.y,colours);if(auto* q=F::latest()){q->look.wear=wear;q->look.tall=scale;}
}
static void inside(const Craft& c,V p,const Basis& b,bool pilot,float t){
 const float s=c.side;const V foot=p+b.turn(pilot?seat:V{door.x,door.y,door.z*s});const bool alive=pilot?c.pilot:c.filmer;static F::Look looks[2];static U of[2];const U seed=Phys::mix(c.seed+(pilot?0u:71u))|1u;const int i=!pilot;
 if(of[i]!=seed){of[i]=seed;looks[i]=F::dress(Phys::mix(seed*7u+3u),F::Civilian);looks[i].kit&=~(F::bit(F::Bag)|F::bit(F::Rucksack));}F::Look l=looks[i];auto k=F::sit(t,seed,.42f);
 if(!alive){k.lean=.62f;k.nod=.5f;k.lids=1;k.arm[0]=k.arm[1]=.35f;}
 else if(pilot){F::reach(k,1,{.30f,1.08f,.05f},.35f,.3f,1.1f);F::reach(k,0,{.12f,.98f,-.24f},.4f,.3f,1.0f);k.yaw=-.45f*s+.25f*sinf(t*.6f);}
 else{l.kit|=F::bit(F::Camera);F::reach(k,1,{.18f,1.53f,.17f},.7f,.4f,.9f);F::reach(k,0,{.30f,1.52f,.16f},.7f,-.3f,.9f);k.nod=.30f;k.lean=.16f;}
 F::add(foot,pilot?b.x:b.z*s,b.y,l,k,.8f);
}
static void draw(){
 const float mix=clamp(Phys::blend,0,1),t=Actors::clockTime;static const U ink[F::room]={0,0,0,0,0,0,0x17407a};
 for(auto& c:craft)if(c.phase){
  const V p=c.was+(c.p-c.was)*mix;Basis b={c.old.x+(c.b.x-c.old.x)*mix,c.old.y+(c.b.y-c.old.y)*mix,{}};square(b);const V d=p-camera.eye;const float l=dot(d,d);
  for(auto& q:c.bit)if(q.on){const V o=q.was+(q.p-q.was)*mix,e=o-camera.eye;const float w=dot(e,e);if(w<900*900&&inView(e,9,w))piece(q.what==0?F::HeliBoom:q.what==1?F::HeliBlade:F::HeliFan,o,q.b,q.what?U(F::Metal):U(F::Metal|F::Crushed));}
  if(l>1500*1500||!inView(d,9,l))continue;
  const bool bent=c.phase>=Broken&&!c.soft;const U skin=F::Metal|(bent?U(F::Crushed):0u);piece(F::HeliBody,p,b,skin);F::latest()->look.seed=c.seed;if(c.tail){piece(F::HeliBoom,p,b,skin);F::latest()->look.seed=c.seed;}
  if(!bent)piece(F::HeliGlass,p,b,F::Metal|F::Blur);
  if(c.rotor){const float a=c.turn;const bool quick=c.turned>16;const int n=quick?9:3;for(int i=0;i<n;i++){const float w=a+i*6.28319f/n;const V x=b.x*cosf(w)+b.z*sinf(w);const V up=b.y;piece(F::HeliBlade,p+b.y*1.92f,{x,up,cross(x,up)},quick?U(F::Metal|F::Blur):U(F::Metal));}}
  if(c.tail&&(c.fan>0||c.phase==Down)){const float w=c.turn*5.3f;const bool quick=c.turned>16;for(int i=0;i<(quick?3:1);i++){const float u=w+i*.5236f;const V x=b.x*cosf(u)+b.y*sinf(u);piece(F::HeliFan,p+b.turn({-6.36f,1.05f,.34f}),{x,cross(b.z,x),b.z},quick?U(F::Metal|F::Blur):U(F::Metal));}}
  if(l<220*220&&c.phase<Settling&&c.phase!=Broken){inside(c,p,b,true,t);inside(c,p,b,false,t);}
  if(c.phase<Settling&&c.phase!=Broken){
   // Red to the left, green to the right, and a white flash above.
   Render::GPU::spark(p+b.turn({-5.18f,.96f,-1.2f}),{1,.06f,.04f},.55f);Render::GPU::spark(p+b.turn({-5.18f,.96f,1.2f}),{.05f,1,.25f},.55f);if(t*1.1f-int(t*1.1f)<.09f)Render::GPU::spark(p+b.turn({-6.6f,2.05f,0}),{1,1,1},1.4f);
   if(Render::daylight<.55f&&c.pilot&&c.phase==Flying&&len(V{d.x,0,d.z})<900)Render::GPU::searchlight(p+b.turn({2.3f,-1.1f,0}),c.spot);}
 }
 // The van: its name along both sides, and the mast that comes up once it stands.
 for(auto& u:E::T::units)if(u.stage&&u.design==Cars06::Van){auto* a=E::carOf(u);if(!a||a->hidden)continue;const V d=a->p-camera.eye;const float l=dot(d,d);if(l>400*400||!inView(d,6,l))continue;auto& s=Coach::Street::MerseyCars::tunes[u.design].shape;const V f=a->dir*float(a->sign),r=E::rightOf(C::level(f)),up=norm(cross(r,f));
  for(int k=-1;k<2;k+=2)piece(F::NewsWord,a->p+up*(s.roof*.60f)-f*(s.l*.36f)+r*(k*(s.w+.004f)),{f*float(k),up,r*float(k)},0,ink,1.f);
  const float rise=u.stage==E::T::Standing?F::ramp(0,1,(simTick-u.since)/200.f-.4f):0;const V at_=a->p+up*(s.roof-.03f-1.95f*(1-rise))-f*(s.l*.55f);if(rise>0)piece(F::Mast,at_,{f,up,r},0,coat,1.f);}
}
// Where its light falls: on whoever is being carried or lies there, or slowly about the place.
static void look(){
 for(auto& c:craft)if(c.phase==Flying&&simTick%3==0){V to=c.centre+V{sinf(simTick*.0031f)*11,0,cosf(simTick*.0023f)*11};const C::Soul* best=nullptr;for(int i=0;i<C::count;i++){auto& s=C::souls[i];if((s.carried||s.task||(s.state==C::Down&&s.hurt))&&C::flat2(s.p-c.centre)<45*45&&(!best||((s.key+simTick/900)*2654435761u>>8)<((best->key+simTick/900)*2654435761u>>8)))best=&s;}if(best)to=best->p;c.spot+=(to-c.spot)*.035f;const float y=floorY(c.spot+V{0,14,0},30);if(y>-900)c.spot.y+=(y-c.spot.y)*.2f;}
}
}
