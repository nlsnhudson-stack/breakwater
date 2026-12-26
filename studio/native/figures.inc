// The people of a Studio map: sculpted heads, bodies and clothes, all hung on
// one skeleton of twenty four joints. people/bake.mjs makes them once, each at
// four distances, into people.bin. A frame only sends the joints and a wardrobe
// for each person in view. x points the way they face, y up, z to their right.
namespace Figures {
enum Slot:U {Skin,Hair,Top,Bottom,Shoe,Trim,White,Eye,Under,Prop,Sole,Hat,Screen,slots,room=16};
enum Bone:U {Pelvis,Waist,Chest,Neck,Head,ArmL,ArmR,ForeL,ForeR,HandL,HandR,FingersL,FingersR,ThighL,ThighR,ShinL,ShinR,FootL,FootR,ToeL,ToeR,Lids,ClavicleL,ClavicleR,bones};
// Weaves, markings and make-up, which the shader draws on.
enum Wear:U {Stripes=1,Check=2,Denim=4,Knit=8,Nylon=16,Wool=32,Tape=64,Badge=128,Stubble=256,Makeup=512,FireTape=1024,Whites=2048,Leather=4096,Patches=8192,Cargo=16384,Grey=32768};
#define PEOPLE_PIECES(X) X(HeadA) X(HeadB) X(HeadC) X(HeadD) X(HeadE) X(HeadF) X(Eyes) X(Buzz) X(Crop) X(Side) X(Quiff) X(Receding) X(Curls) X(Long) X(Wavy) X(Bob) X(Bun) X(PonyTail) X(Beard) X(Cap) X(Beanie) X(HardHat) X(Peaked) X(Helmet) X(FireHelmet) X(ChefHat) X(SunHat) X(HoodUp) \
 X(Tee) X(Jumper) X(Shirt) X(Hoodie) X(Blazer) X(Jacket) X(Puffer) X(Coat) X(Tunic) X(Dress) X(Bunker) X(HiVis) X(StabVest) X(Apron) X(LifeVest) X(Tie) X(Trousers) X(Jeans) X(Shorts) X(Skirt) X(BareLegs) X(BareArms) X(Hands) X(Trainers) X(Smart) X(Boots) X(Phone) X(Cup) X(Broom) X(Clip) X(Shopping) X(MedBag) X(Hose) X(Bag) X(Rucksack) X(Specs) \
 X(Cone) X(TapePost) X(Stretcher)
#define X(n) n,
enum Piece {PEOPLE_PIECES(X) pieces};
#undef X
#define X(n) #n,
static const char* const pieceNames[]={PEOPLE_PIECES(X)};
#undef X
constexpr int worn=64; // what a person can have on; the rest are things in the street
static_assert(pieces==worn+3);
constexpr int levels=4,most=640;
struct Vert {short p[4],n[2];B bone[3],slot,w[2],shade,tone;};static_assert(sizeof(Vert)==20);
struct Range {U first,count;};
static Vert* verts;static U* order;static U nv,ni;static Range parts[2][levels][pieces];static V rest[2][bones];
static bool build(){
 if(verts)return true;H f=openf("people.bin");U h[8];char name[16];if(!valid(f))return false;
 bool ok=get(f,h,32)&&h[0]==0x4b4c4f46u&&h[1]==2&&h[5]==U(levels)&&h[6]==U(pieces)&&h[7]==U(bones)&&h[3]<4000000&&h[4]<20000000;
 for(int i=0;ok&&i<pieces;i++){ok=get(f,name,16);for(int k=0;ok&&pieceNames[i][k];k++)ok=name[k]==pieceNames[i][k];}
 ok=ok&&get(f,rest,sizeof rest)&&get(f,parts,sizeof parts);if(ok){nv=h[3];ni=h[4];verts=make<Vert>(nv);order=make<U>(ni);ok=get(f,verts,nv*sizeof(Vert))&&get(f,order,ni*4);}
 closef(f);if(!ok){if(isTest)fail("people.bin does not match this game");verts=nullptr;return false;}
 logline("FIGURES vertices=%u triangles=%u",nv,ni/3);return true;
}
// ---- Poses -------------------------------------------------------------------
// Angles in radians. Legs and arms swing forward with plus; knees and elbows only
// bend the way they can. 0 is left, 1 right.
struct Stance {
 float sink=0,lean=0,twist=0,sway=0,yaw=0,nod=0,cock=0; // body, then head
 float thigh[2]={},knee[2]={},foot[2]={},arm[2]={},bend[2]={.16f,.16f},wide[2]={.10f,.10f},splay[2]={.02f,.02f},cross[2]={}; // cross: the forearm turns in over the chest
 float toe[2]={},out[2]={.12f,.12f},curl[2]={.15f,.15f},palm[2]={},wrist[2]={},shrug[2]={},hips=0,shift=0,lids=0; // palm: the hand turned down over; lids: shut
};
static Stance mix(const Stance& a,const Stance& b,float t){Stance r;const float *p=(const float*)&a,*q=(const float*)&b;float* o=(float*)&r;for(U i=0;i<sizeof(Stance)/4;i++)o[i]=p[i]+(q[i]-p[i])*t;return r;}
struct Look {U colour[room]={};U wear=0;float tall=1,girth=1,belly=0,woman=0,head=1;U seed=0,text=0;uint64_t kit=0;};
static uint64_t bit(Piece k){return uint64_t(1)<<int(k);}
struct Axes {V x,y,z;V turn(V p)const{return x*p.x+y*p.y+z*p.z;}};
static Axes about(const Axes& m,int axis,float a){
 if(a==0)return m;const float c=cosf(a),s=sinf(a);
 if(axis==2)return {m.x*c+m.y*s,m.y*c-m.x*s,m.z}; // pitch in the walking plane
 if(axis==0)return {m.x,m.y*c+m.z*s,m.z*c-m.y*s}; // sideways
 return {m.x*c-m.z*s,m.y,m.z*c+m.x*s};
}
struct Entry {float joint[bones*12];U colour[room];float shape[4];U word[4];};
static_assert(sizeof(Entry)==1152+64+32);
struct Seen {V foot,f,up;Look look;Stance stance;float open,sort;bool lies;V eyeAt;int thing;};
static Seen seen[most];static int count;
static Entry* sent;static int total;
static void add(V foot,V f,V up,const Look& l,const Stance& s,float open=1){
 if(count>=most)return;++total;seen[count++]={foot,f,up,l,s,open,0,false,{}};
}
// Something standing in the street, not a person at all.
static void addObject(Piece k,V foot,V f,V up,const U* colours){
 if(count>=most)return;++total;Look l;memcpy(l.colour,colours,sizeof l.colour);l.wear=Tape;Stance s;seen[count++]={foot,f,up,l,s,1,0,false,{},int(k)};
}
static Seen* latest(){return count?seen+count-1:nullptr;}
constexpr float spread=.42f; // the arms are modelled this far out
static float ramp(float a,float b,float x){x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static void solve(const Seen& q,Entry& e,V eye){
 const auto& s=q.stance;const auto& R=rest[q.look.woman>.5f];const float k=q.look.tall;V f=norm(q.f),up=norm(q.up),r=norm(cross(f,up));f=cross(up,r);
 const Axes root={f*k,up*k,r*k};V at[bones];Axes turn[bones],drawn[bones];
 const float wide=1+(q.look.girth-1)*.75f,deep=q.look.girth,limb=1+(q.look.girth-1)*.8f;
 auto joint=[&](U b,U parent,const Axes& m,float across=1){V d=R[b]-R[parent];d.z*=across;at[b]=at[parent]+turn[parent].turn(d);turn[b]=drawn[b]=m;};
 // The body leans from the hips up, a share in every part of the back.
 const float lean=-s.lean;turn[Pelvis]=about(about(about(root,2,lean*.35f),0,s.sway),1,s.hips);at[Pelvis]=q.foot-eye+root.y*(R[Pelvis].y-s.sink)+root.z*s.shift;drawn[Pelvis]=turn[Pelvis];
 joint(Waist,Pelvis,about(about(about(turn[Pelvis],1,s.twist*.4f-s.hips*.8f),0,-s.sway*.9f),2,lean*.30f));
 joint(Chest,Waist,about(about(about(turn[Waist],1,s.twist*.6f-s.hips*.9f),0,-s.sway*.5f),2,lean*.35f));
 const float look=s.yaw-s.twist*.75f+s.hips*.7f,level_=s.lean*.62f-s.nod;
 joint(Neck,Chest,about(about(about(turn[Chest],2,level_*.45f),1,look*.42f),0,s.cock*.4f+s.sway*.2f));
 joint(Head,Neck,about(about(about(turn[Neck],1,look*.58f),2,level_*.55f),0,s.cock*.6f+s.sway*.2f));
 if(q.look.head!=1){auto& h=turn[Head];const float g=q.look.head;h={h.x*g,h.y*g,h.z*g};drawn[Head]=h;auto& n=drawn[Neck];n={n.x*1.05f,n.y,n.z*1.05f};}
 joint(Lids,Head,about(turn[Head],2,-1.02f*s.lids));
 for(int i=0;i<2;i++){const float o=i?1.f:-1.f,lift=s.shrug[i]+.28f*mx(0,s.arm[i]-.9f)+.35f*mx(0,s.wide[i]-.8f);
  joint(ClavicleL+i,Chest,about(about(turn[Chest],0,-o*lift*.5f),1,-o*.18f*clamp(s.arm[i]-.5f,-.8f,1)),wide);
  // Straight down, forward, then out; and back to how it was modelled.
  auto as=[&](const Axes& m){return about(m,0,o*spread);};auto plain=[&](const Axes& m){return about(m,0,-o*spread);};auto thick=[&](const Axes& m){Axes c=plain(m);c.x=c.x*limb;c.z=c.z*limb;return as(c);};
  joint(ArmL+i,ClavicleL+i,as(about(about(turn[Chest],2,s.arm[i]),0,-o*s.wide[i])),wide);drawn[ArmL+i]=thick(turn[ArmL+i]);
  joint(ForeL+i,ArmL+i,as(about(about(plain(turn[ArmL+i]),1,o*s.cross[i]),2,s.bend[i])));drawn[ForeL+i]=thick(turn[ForeL+i]);
  const Axes h=about(plain(turn[ForeL+i]),1,o*s.palm[i]);joint(HandL+i,ForeL+i,as(about(h,0,o*s.wrist[i])));
  joint(FingersL+i,HandL+i,as(about(plain(turn[HandL+i]),0,o*s.curl[i])));
  joint(ThighL+i,Pelvis,about(about(about(root,2,s.thigh[i]),0,-o*s.splay[i]),1,-o*s.out[i]),wide);
  joint(ShinL+i,ThighL+i,about(turn[ThighL+i],2,-s.knee[i]));joint(FootL+i,ShinL+i,about(turn[ShinL+i],2,s.foot[i]));joint(ToeL+i,FootL+i,about(turn[FootL+i],2,s.toe[i]));
  for(int j=0;j<2;j++){auto& m=drawn[(j?ShinL:ThighL)+i];m.x=m.x*limb;m.z=m.z*limb;}
 }
 constexpr U trunk[]={Pelvis,Waist,Chest,ClavicleL,ClavicleR};for(U b:trunk){auto& m=drawn[b];m.x=m.x*deep;m.z=m.z*wide;}
 for(U b=0;b<bones;b++){auto& m=drawn[b];V o=at[b]-m.turn(R[b]);float* p=e.joint+b*12;for(int i=0;i<3;i++){p[i*4]=(&m.x.x)[i];p[i*4+1]=(&m.y.x)[i];p[i*4+2]=(&m.z.x)[i];p[i*4+3]=(&o.x)[i];}}
 memcpy(e.colour,q.look.colour,sizeof e.colour);e.shape[0]=q.look.girth;e.shape[1]=q.look.belly;e.shape[2]=q.look.woman;e.shape[3]=q.open;e.word[0]=q.look.wear;e.word[1]=q.look.seed;e.word[2]=q.look.text;e.word[3]=0;
}
// ---- Legs that reach the ground ------------------------------------------------
constexpr float hipHigh=.915f,thighLong=.425f,shinLong=.410f,ankleHigh=.080f,stretch=.8335f;
// Put an ankle where it has to be, `x` ahead of the hip and `y` over the ground.
static void leg(Stance& s,int i,float x,float y,float hip,float pitch,float toe=0){
 const float down=hip-y,d=clamp(__builtin_sqrtf(x*x+down*down),.12f,stretch+.005f),a=thighLong,b=shinLong,u=clamp((a*a+d*d-b*b)/(2*a*d),-1,1),v=clamp((a*a+b*b-d*d)/(2*a*b),-1,1);
 s.thigh[i]=atan2f(x,down)+atan2f(__builtin_sqrtf(1-u*u),u);s.knee[i]=3.14159265f-atan2f(__builtin_sqrtf(1-v*v),v);s.foot[i]=pitch-s.thigh[i]+s.knee[i];s.toe[i]=toe;
}
// The lowest part of either shoe is on the ground, whatever the legs are doing.
static void ground(Stance& s){
 float high=0;for(int i=0;i<2;i++){const float a=s.thigh[i],b=a-s.knee[i],p=b+s.foot[i],c=cosf(p),n=sinf(p);
  const float under=mx(.063f*n+.08f*c,mx(-.130f*n+.08f*c,-.130f*n+.08f*c-.075f*sinf(p+s.toe[i])));high=mx(high,(thighLong*cosf(a)+shinLong*cosf(b))*cosf(s.splay[i])+under);}
 s.sink=hipHigh-high;
}
// Put a wrist at a place given on the standing body, elbow hanging or out to the side.
static void reach(Stance& s,int i,V to,float out=.25f,float palm=0,float curl=.3f){
 const float o=i?1.f:-1.f;const V from={-.006f,1.42f,.172f};V d=to-from;const float a=.285f,b=.255f,l=clamp(len(d),.10f,a+b-.003f);V n=norm(d);
 V hint=norm(V{-.25f,-1,out*2.2f});hint=norm(hint-n*dot(hint,n));const float u=clamp((a*a+l*l-b*b)/(2*a*l),-1,1);const V up=n*u+hint*__builtin_sqrtf(1-u*u),fore=norm(from+n*l-(from+up*a));
 // All of this is for a right arm; the left is its reflection.
 const float w=atan2f(up.z,__builtin_sqrtf(mx(0,1-up.z*up.z))),r=atan2f(up.x,-up.y);s.arm[i]=r;s.wide[i]=w;(void)o;
 const Axes m=about(about(Axes{{1,0,0},{0,1,0},{0,0,1}},2,r),0,-w);const V q={dot(fore,m.x),dot(fore,m.y),dot(fore,m.z)};
 s.bend[i]=atan2f(__builtin_sqrtf(mx(0,1-q.y*q.y)),-q.y);s.cross[i]=atan2f(-q.z,q.x);s.palm[i]=palm;s.curl[i]=curl;
}
// ---- Walking and running ---------------------------------------------------------
// One turn of the phase is two steps, and covers just this much ground, so a
// foot that is down never slides.
static float running(float pace){return ramp(2.0f,2.7f,pace);}
static float cover(float pace){const float r=running(pace);return (.80f+.42f*pace)*(1-r)+(1.02f+.42f*pace)*r;}
static float perMetre(float pace){return 6.2831853f/cover(mx(.3f,pace));}
struct Step {float x,y,pitch,toe;};
static Step planted(float u,float at,float run){ // a foot on the ground, u from landing to leaving
 const float land=(.34f*(1-run)+.10f*run)*(1-ramp(0,.17f,u)),off=-(1.42f*(1-run)+1.08f*run)*ramp(.43f+.09f*run,1.09f-.03f*run,u),p=land+off,c=cosf(p),n=sinf(p);
 if(p>=0)return {at-.063f+.063f*c-.08f*n,.063f*n+.08f*c,p,0};
 return {at+.130f-.130f*c-.058f*n,.022f-.130f*n+.058f*c,p,mn(1.0f,-p)};
}
static Step stepAt(float t,float pace){
 t-=fl(t);const float run=running(pace),L=cover(pace),D=.585f*(1-run)+(.40f-.015f*mn(6,pace))*run,front=(.160f+.074f*mn(1.8f,pace))*(1-run)+(.20f+.045f*mn(6,pace))*run;
 if(t<D)return planted(t/D,front-L*t,run);
 // Through the air: away the way it left, down the way it lands.
 const Step a=planted(1,front-L*D,run),b=planted(0,front,run);const float w=(t-D)/(1-D),w2=w*w,w3=w2*w,go=-L*(1-D)*(.45f-.15f*run);
 Step s;s.x=a.x*(2*w3-3*w2+1)+go*(w3-2*w2+w)+b.x*(3*w2-2*w3)+go*(w3-w2);
 const float mid=sinf(3.14159265f*w),early=sinf(3.14159265f*__builtin_sqrtf(w));s.y=a.y+(b.y-a.y)*w2*(3-2*w)+(1-run)*(.025f*mid)+run*(.06f+.055f*mn(5,pace))*early*early;
 s.pitch=a.pitch*(1-ramp(0,.62f,w))+b.pitch*ramp(.45f,1,w)-run*.35f*mid;s.toe=a.toe*(1-ramp(0,.3f,w));return s;
}
// How much further on in the step after going `move` metres.
static float stride(float move,float pace,float tall=1){return move/tall*perMetre(pace/tall);}
static Stance walk(float phase,float pace,float style,U seed=1,bool woman=false){
 Stance s;pace=mx(.3f,pace);const float run=running(pace),turn=phase/6.2831853f,own=(seed>>5&7)/7.f,other=(seed>>9&7)/7.f;Step feet[2]={stepAt(turn,pace),stepAt(turn+.5f,pace)};
 // The hips ride as high as both legs allow, and no higher.
 float top=(.9130f-.0025f*own)*(1-run)+(.868f-.030f*cosf(2*phase-(.40f)*6.2831853f))*run;
 for(auto& q:feet){const float ax=mn(.8f,ab(q.x)),lim=q.y+__builtin_sqrtf(stretch*stretch-ax*ax),d=lim-top,k=.012f;if(d<k&&(run<.5f||q.y<.2f)){const float h=d>-k?(k-d)*(k-d)/(4*k):-d;top-=h;}}
 for(int i=0;i<2;i++)leg(s,i,feet[i].x,feet[i].y,top,feet[i].pitch,feet[i].toe);
 s.sink=hipHigh-top;const float right=cosf(phase+3.14159265f),bear=cosf(phase+3.14159265f-6.2831853f*.29f*(1-run*.5f)),full=mn(1,pace/1.3f);
 s.hips=(.10f+(woman?.03f:0))*right*full*(1+.6f*run);s.sway=-(woman?.060f:.040f)*bear*full*(1-.3f*run);s.shift=(woman?.020f:.016f)*bear*(1-.6f*run);
 for(int i=0;i<2;i++){const float o=i?1.f:-1.f,t=phase+i*3.14159265f,c=cosf(t+.12f),late=cosf(t-.35f);s.splay[i]=((woman?.044f:.058f)-.088f-.02f*run-o*s.shift)/.82f;s.out[i]=(.07f+.13f*other)*(1-run*.7f);
  const float A=((.22f+.13f*own)*style*full)*(1-run)+(.50f+.045f*mn(6,pace))*run;s.arm[i]=(.03f-.10f*run)-A*c;s.bend[i]=(.20f+.10f*other+.22f*full*mx(0,-late))*(1-run)+(1.62f-.28f*late)*run;s.wide[i]=.088f+.03f*other+.07f*run;s.cross[i]=.12f+.34f*run-.16f*c*run;s.palm[i]=.15f*(1-run);s.curl[i]=.35f+.65f*run;s.shrug[i]=.05f*run;}
 s.twist=-.05f*right*full*(1+1.2f*run);s.lean=.015f+.03f*full*own+.155f*run;s.nod=.02f+.015f*cosf(2*phase)+.05f*(own-.5f)-.04f*run;return s;
}
// Weight on one leg, the other knee soft; then, after a while, the other way about.
static Stance stand(float t,U seed){
 Stance s;const float u=t*(.13f+.05f*(seed%5)*.25f)+seed%97,hip=ramp(-.28f,.28f,sinf(u)),side=2*hip-1,b=sinf(t*1.55f+seed%17);const float base=.075f+.016f*(seed>>4&3);
 s.shift=.026f*side;s.sway=-.032f*side;const float top=.9115f;
 for(int i=0;i<2;i++){const float o=i?1.f:-1.f,free=i?1-hip:hip;leg(s,i,(i?.015f:-.01f)+free*(.045f+.02f*(seed>>7&3)),ankleHigh,top-.006f*free,0);s.splay[i]=(base+.03f*free-.088f-o*s.shift)/.82f;s.out[i]=.14f+.16f*free;
  s.arm[i]=.02f+.012f*sinf(t*.9f+seed+i*2)+.03f*free;s.bend[i]=.20f+.05f*free;s.wide[i]=.092f+.02f*free;s.cross[i]=.18f;s.palm[i]=.35f;s.curl[i]=.32f;s.shrug[i]=.010f*b;}
 s.sink=hipHigh-top;s.lean=.006f*b+.01f;const float g=t*.23f+seed%31,glance=sinf(g)+.45f*sinf(g*2.7f+1);s.yaw=.42f*ramp(.25f,.95f,ab(glance))*(glance<0?-1:1);s.twist=s.yaw*.18f;s.nod=.05f+.05f*sinf(t*.37f+seed%7);s.cock=.03f*side;return s;
}
static Stance sit(float t,U seed,float seat=.46f){
 Stance s;const float hip=seat+.100f,b=sinf(t*1.45f+seed%17);const U way=(seed>>3)%4;s.sink=hipHigh-hip;
 for(int i=0;i<2;i++){float x=.40f+.03f*((seed>>(5+i))&3);if(way==1)x+=i?.14f:.0f;if(way==2)x-=.06f;x=mn(x,__builtin_sqrtf(mx(.01f,stretch*stretch-(hip-ankleHigh)*(hip-ankleHigh))));leg(s,i,x,ankleHigh,hip,0);s.splay[i]=way==3?.02f:.05f+.05f*((seed>>(9+i))&1);s.out[i]=.10f;
  reach(s,i,{.235f+.05f*((seed>>(11+i))&1),1.055f,way==2&&i?.03f:.125f},.35f,1.25f,.35f);s.shrug[i]=.010f*b;}
 s.lean=(seed>>13&1?-.10f:.06f)+.006f*b;const float g=t*.21f+seed%29,glance=sinf(g)+.4f*sinf(g*2.3f+2);s.yaw=.5f*ramp(.3f,.95f,ab(glance))*(glance<0?-1:1);s.nod=.08f+.04f*sinf(t*.3f+seed%5);return s;
}
// What anyone does with their hands while they wait.
static void idle(Stance& s,U seed,float t,bool full){
 const float b=.006f*sinf(t*1.5f+seed%9);const U way=full?9:(seed>>6)%8;
 if(way==0||way==1){reach(s,1,{.165f,1.215f+b,-.070f},.75f,.6f,.45f);reach(s,0,{.205f,1.180f+b,-.060f},.75f,.6f,.45f);} // arms folded
 else if(way==2)for(int i=0;i<2;i++)reach(s,i,{.115f,1.035f+b,.165f},.55f,.5f,.6f); // in the jacket pockets
 else if(way==3){reach(s,1,{.030f,1.045f+b,.205f},1.1f,1.2f,.6f);} // hand on hip
 else if(way==4){for(int i=0;i<2;i++)reach(s,i,{.195f,.990f+b,.045f},.35f,.7f,.6f);} // clasped in front
 else if(way==5)for(int i=0;i<2;i++){reach(s,i,{-.130f,1.000f+b,.075f},.45f,-.6f,.6f);} // behind the back
}
// ---- What people wear ---------------------------------------------------------
enum Job:U {Civilian,Worker,Smartly,Police,Fire,Medic,Trader,Barista,Chef,Farmer,Docker,Postie,Shop,Nurse,Jogger,Child,Sailor,Steward,Officer,Engineer,Guest,Singer,Railway,Santa_,Lifeguard,Guard,jobs};
enum Words:U {NoWords,PoliceWords,FireWords,MedicWords,SecurityWords,RailWords};
static Look dress(U seed,U job){
 static const U skins[]={0xe6b698,0x7d4c33,0xd29d7c,0x54362a,0xb88058,0xd6aa8c,0xe9bfa6,0x99623f,0xdfa98a,0x68412c,0xecc6b0},hairs[]={0x241b17,0x161413,0x3a2819,0x463026,0x2f231d,0x86694a,0x5f3f2c,0x221c19,0xa08c66,0x8f8b84,0x100f0f,0x47331f};
 // Britain mostly wears navy, black, grey, green and tan, with something brighter here and there.
 static const U tops[]={0x26303f,0x1d2026,0x3c4148,0x46503f,0x5a4a3c,0x6f7276,0x1f2c44,0x2f3b36,0x7d6f5c,0x8c8e8c,0x34465a,0x5c2a30,0x9a8a72,0x25272b,0x4c5c66,0x6b3a34,0x2f5552,0xa9a59a,0xb5862f,0x7e3b3b},knits[]={0x2a3444,0x6d6a64,0xb9ae9a,0x5a2f33,0x3a4a3c,0x86796a,0x8a5a3a,0x31343a,0x4f6474,0xc8c0b0},shirts[]={0xe8eaea,0xc7d4e0,0xb7c2b2,0xd9cdb8,0x2f3844,0x8ea6bd,0xcfaea8,0x1c2127,0xdad6cc,0x56707c},
  bottoms[]={0x23262d,0x2c313c,0x4b4a48,0x5f574a,0x1c1e22,0x8a7e6a,0x39404a,0x3e3a34},denims[]={0x343c4a,0x47525f,0x23272f,0x66717c,0x26282c,0x3b4452},accents[]={0x6b4a33,0x7b2f38,0x23555a,0xb8a88c,0x2b4a6b,0x3a3a3c,0x4d5a3c,0x5d4464,0x23262d,0x9a7b3a},shoes[]={0x1a1a1c,0x33261d,0xd2d0ca,0x202328,0x4a3222,0x8c8a86},eyes[]={0x4a6f88,0x5a6a48,0x3a281c,0x4c3422,0x6d8794,0x2e2018};
 const U h=seed*2654435761u,q=h^(h>>13)*0x9e37u,z=Phys::mix(seed^0x51ed27u);auto of=[&](const U* a,int n,int k){return a[((q>>k)^(h>>(k/2+3)))%U(n)];};auto roll=[&](int k,U n){return (z>>k&255u)%n;};
 Look l;l.seed=seed;bool woman=(q>>4)&1;if(job==Fire||job==Docker||job==Worker)woman=roll(3,8)==0;l.woman=woman?1.f:0.f;l.tall=(woman?.935f:1.012f)+.085f*(((q>>9)&255)/255.f-.5f);const float full=((q>>17)&255)/255.f;l.girth=.955f+.20f*powf(full,2.4f);l.belly=mx(0,l.girth-1.02f)*.42f;
 auto& c=l.colour;c[Skin]=of(skins,11,5);const bool dark=c[Skin]==0x54362a||c[Skin]==0x68412c||c[Skin]==0x7d4c33;c[Hair]=dark?hairs[(q>>7)%2*10]:of(hairs,12,8);c[Top]=of(tops,20,11);c[Bottom]=of(bottoms,8,14);c[Shoe]=of(shoes,6,19);c[Trim]=of(accents,10,16);c[White]=0xe4e2dc;c[Eye]=dark?eyes[5]:eyes[(q>>21)%6];c[Under]=of(shirts,10,13);c[Prop]=0x17191d;c[Sole]=c[Shoe]==0xd2d0ca||roll(5,3)==0?0xd6d4ce:0x1c1c1e;c[Hat]=of(accents,10,18);c[Screen]=0x86b4dc;
 const int age=(q>>23)%9;if(age==0){c[Hair]=0xb9b7b2;l.wear|=Grey;}else if(age==1){c[Hair]=0x77736e;l.wear|=Grey;}
 uint64_t kit=bit(Hands)|bit(Eyes)|bit(Piece((woman?HeadD:HeadA)+(l.wear&Grey&&!woman?2:roll(9,3))));
 const Piece his[]={Crop,Side,Crop,Side,Curls,Quiff,Buzz,Crop},hers[]={Long,Bun,PonyTail,Wavy,Bob,Long,Wavy,PonyTail};Piece locks=woman?hers[(q>>26)&7]:his[(q>>26)&7];if(!woman&&(l.wear&Grey)&&roll(1,2))locks=Receding;if(!woman&&roll(12,14)==0)locks=pieces;if(dark)locks=woman?(roll(2,2)?Curls:Bun):(roll(2,3)?Buzz:Curls);
 if(!woman){if((q>>12)%5==0)kit|=bit(Beard);else if((q>>12)%3==0)l.wear|=Stubble;}else if(roll(14,3))l.wear|=Makeup;
 if((q>>15)%7==0||(age<2&&(q>>15)&1))kit|=bit(Specs);
 Piece top=Jumper,legs=roll(6,5)<3?Jeans:Trousers,feet=roll(7,5)<3?Trainers:roll(8,2)?Smart:Boots,hat=pieces;bool sleeves=true;
 auto outfit=[&]{ // everyday clothes
  switch(roll(4,16)){
   case 0:case 1:top=Jacket;l.wear|=Nylon;break;case 2:case 3:top=Puffer;l.wear|=Nylon;break;case 4:case 5:top=Coat;l.wear|=Wool;if(roll(10,2))feet=Smart;break;
   case 6:case 7:top=Hoodie;c[White]=roll(11,2)?0xd8d6d0:c[Top];break;case 8:case 9:top=Jumper;l.wear|=Knit;c[Top]=of(knits,10,11);if(roll(10,4)==0)l.wear|=Stripes;break;
   case 10:top=Shirt;c[Top]=of(shirts,10,13);if(roll(10,3)==0){l.wear|=Check;}break;case 11:top=Tee;sleeves=false;c[Top]=roll(10,2)?of(shirts,10,13):c[Top];break;
   case 12:top=Blazer;l.wear|=Wool;feet=Smart;legs=roll(10,2)?Trousers:Jeans;break;case 13:top=Jacket;l.wear|=Leather;c[Top]=roll(10,2)?0x18181a:0x3a2719;break;case 14:top=Jacket;l.wear|=Wool;break;default:top=Hoodie;l.wear|=Nylon;c[White]=0xd8d6d0;break;}
 };
 switch(job){
  case Civilian:case Guest:case Jogger:case Child:{
   outfit();
   if(woman&&job!=Child&&roll(13,6)==0){if(roll(10,2)&&(top==Jumper||top==Shirt||top==Jacket)){legs=Skirt;}else if(top==Tee||top==Shirt||top==Jumper){top=Dress;sleeves=false;l.wear&=~(Knit|Stripes|Check);c[Top]=of(accents,10,11);}if(legs==Skirt||top==Dress)feet=roll(8,2)?Smart:Trainers;}
   if(job==Guest){static const U holiday[]={0xe4e0d6,0x4c8fa8,0xb98237,0xb05560,0x5f8a68,0xd0b468,0x6a6498,0xb8704a,0x2f5f82,0xb6a584,0x8f4668,0x3f7a72};top=roll(4,3)==0?Shirt:Tee;sleeves=top==Shirt;l.wear&=~(Nylon|Wool|Knit|Leather);c[Top]=holiday[(q>>5)%12];if((q>>10)%3==0)legs=Shorts;if(woman&&roll(10,4)==0){top=Dress;sleeves=false;}if((q>>18)%5==0){hat=SunHat;c[Hat]=0xc9b68c;}}
   if(job==Civilian){const U on=(q>>18)%12;if(on==0){hat=Beanie;c[Hat]=(const U[]){0x23262b,0x3a4a5c,0x6b2f33,0x6f7274,0x8a7440,0x2f4a3c}[roll(17,6)];}else if(on==1){hat=Cap;}else if(on==2&&top==Hoodie)hat=HoodUp;if(woman?roll(15,5)<2:false)kit|=bit(Bag);else if(roll(15,6)==0)kit|=bit(Rucksack);else if(roll(16,9)==0)kit|=bit(Shopping);}
   if(job==Jogger){static const U neon[]={0xc23a30,0x2a7fa8,0xb8cc3a,0xd07426,0x24272d};top=(q>>2)&1?Jacket:Tee;sleeves=top==Jacket;c[Top]=neon[(q>>5)%5];c[Bottom]=0x15181d;legs=(q>>3)&1?Shorts:Jeans;l.wear=(l.wear&(Stubble|Makeup|Grey))|Nylon;feet=Trainers;c[Shoe]=0xd9d8d4;c[Sole]=0xe2e1dc;l.girth=.955f;l.belly=0;kit&=~bit(Bag);}
   if(job==Child){static const U bright[]={0xb8463a,0x3a7aa8,0xc89a3a,0x4f8a52,0x74528f,0xc06f8a,0x2a3a5a};c[Top]=bright[(q>>5)%7];l.tall=.62f+.16f*((q>>9)&7)/7;l.head=1.24f;l.girth=.97f;l.belly=0;l.wear&=~(Stubble|Makeup|Leather|Grey);if(top==Blazer||top==Coat||top==Dress)top=Hoodie;sleeves=top!=Tee;feet=Trainers;kit&=~(bit(Beard)|bit(Bag)|bit(HeadA)|bit(HeadB)|bit(HeadC));kit|=bit(woman?HeadE:HeadF);kit&=~(woman?bit(HeadD)|bit(HeadF):bit(HeadD)|bit(HeadE));if(age<2)c[Hair]=0x3a2819;if(locks==Receding||locks==pieces)locks=Crop;hat=(q>>18)%6==0?Beanie:pieces;}
  }break;
  case Smartly:top=roll(4,4)==0&&!woman?Coat:Blazer;l.wear|=Wool;if(!woman||(q&1))kit|=top==Blazer?bit(Tie):0;c[Top]=(const U[]){0x1d2331,0x26282d,0x2c3342,0x18191d,0x3a3a40}[(q>>5)%5];c[Bottom]=c[Top];c[Under]=(const U[]){0xe6e8e8,0xc7d5e2,0xe6e8e8,0xdccfd0}[(q>>3)&3];c[Shoe]=0x161415;c[Sole]=0x111112;legs=woman&&(q>>10)%2?Skirt:Trousers;feet=Smart;if((q>>13)%3==0)kit|=bit(Bag);break;
  case Worker:case Docker:top=job==Docker?Jacket:roll(4,2)?Hoodie:Jumper;c[Top]=job==Docker?0x232c3e:0x34393f;c[Bottom]=job==Docker?0x232a38:0x32363b;legs=Trousers;l.wear|=Tape|Cargo;kit|=bit(HiVis);c[Under]=job==Docker?0xe65a22:(q>>3)%3?0xc6e02e:0xe8662a;hat=HardHat;c[Hat]=(const U[]){0xe0ac24,0xe6e5e0,0xd05a24,0x2a5f9c}[(q>>7)&3];c[Shoe]=0x6b4c2c;feet=Boots;c[Sole]=0x1c1a18;break;
  case Police:top=Shirt;c[Top]=0x12161f;c[Bottom]=0x12151c;legs=Trousers;l.wear|=Patches|Cargo;kit|=bit((q>>3)&1?HiVis:StabVest);if((q>>3)&1){l.wear|=Tape;c[Under]=0xc6e02e;}else c[Under]=0x12151c;l.text=PoliceWords;feet=Boots;c[Shoe]=0x121213;c[Sole]=0x101010;c[Trim]=0xc4c8cc;hat=woman?Peaked:(q>>7)%3?Peaked:Helmet;c[Hat]=0x10151f;break;
  case Guard:top=Jacket;l.wear|=Nylon|Badge;c[Top]=0x141a28;c[Bottom]=0x161a22;legs=Trousers;l.text=SecurityWords;hat=Peaked;c[Hat]=0x161c2c;c[Trim]=0xb9bdc2;feet=Boots;c[Shoe]=0x121213;break;
  case Fire:top=Bunker;c[Top]=0x7a6238;c[Bottom]=0x75602f;legs=Trousers;l.wear|=FireTape;l.text=FireWords;hat=FireHelmet;c[Hat]=0xdcc12e;c[Trim]=0xa82228;c[Shoe]=0x141415;feet=Boots;break;
  case Medic:top=Shirt;c[Top]=0x174534;c[Bottom]=0x173a2e;legs=Trousers;l.wear|=Tape|Cargo;kit|=bit(HiVis)|bit(MedBag);c[Under]=0xc6e02e;l.text=MedicWords;c[Trim]=0x1b6b48;c[Shoe]=0x141415;feet=Boots;break;
  case Nurse:top=Tunic;c[Top]=(q&1)?0x35689a:0x3f8580;c[Bottom]=(q&1)?0x1c2736:c[Top];legs=Trousers;sleeves=false;l.wear|=Badge;feet=Trainers;break;
  case Trader:top=roll(4,2)?Jumper:Shirt;l.wear|=top==Shirt?Check:Knit;kit|=bit(Apron);c[Trim]=(const U[]){0x1f4335,0x232c3e,0x66282a,0x32271f}[(q>>3)&3];if((q>>7)%2){hat=Cap;c[Hat]=0x4a4238;}break;
  case Barista:top=Tee;sleeves=false;kit|=bit(Apron);c[Top]=0x1d1f23;c[Trim]=0x3a3026;if((q>>7)&1){hat=Cap;c[Hat]=0x1d1f23;}break;
  case Shop:top=Shirt;l.wear|=Badge;c[Top]=(const U[]){0x1f4478,0x9c2432,0x286a4c,0x31353d}[(q>>3)&3];c[Bottom]=0x1f2227;legs=Trousers;break;
  case Chef:top=Tunic;c[Top]=0xe6e4de;c[Bottom]=0x3a4048;legs=Trousers;l.wear|=Whites;sleeves=false;kit|=bit(Apron);c[Trim]=0xdedcd6;hat=ChefHat;break;
  case Farmer:top=roll(4,2)?Shirt:Jacket;c[Top]=(const U[]){0x5a5e3c,0x74402f,0x445c6e}[(q>>3)%3];l.wear|=top==Shirt?Check:Wool;c[Bottom]=0x453f31;legs=Jeans;c[Shoe]=0x27391f;feet=Boots;hat=Cap;c[Hat]=0x5a5340;break;
  case Postie:top=Jacket;c[Top]=0x9a1d25;c[Bottom]=0x1e2430;legs=(q&1)?Shorts:Trousers;l.wear|=Nylon|Badge;kit|=bit(Bag);c[Trim]=0x9a1d25;c[Shoe]=0x1c1f24;break;
  case Railway:top=Jacket;c[Top]=0x1f2a40;c[Bottom]=0x1f2636;legs=Trousers;l.wear|=Tape;kit|=bit(HiVis);c[Under]=0xe8662a;feet=Boots;l.text=RailWords;break;
  case Lifeguard:top=Tee;c[Top]=0xd0ac24;c[Bottom]=0xa91f26;legs=Shorts;sleeves=false;hat=Cap;c[Hat]=0xa91f26;break;
  case Sailor:top=Jumper;l.wear|=Knit;c[Top]=0x1e3048;c[Bottom]=0x1c2430;hat=Beanie;c[Hat]=0x1c2430;feet=Boots;break;
  case Steward:top=Shirt;c[Top]=0xe6e3da;c[Bottom]=0x1a1e24;legs=Trousers;l.wear|=Badge;kit|=bit(Tie);c[Trim]=0x1a1e24;feet=Smart;c[Shoe]=0x141415;break;
  case Officer:top=Blazer;c[Top]=0x141b2a;c[Bottom]=0x141b2a;legs=Trousers;kit|=bit(Tie);l.wear|=Badge|Wool;hat=Peaked;c[Hat]=0xe6e5e0;c[Trim]=0x101318;c[Under]=0xe8e8e4;feet=Smart;c[Shoe]=0x121213;break;
  case Engineer:top=Jacket;c[Top]=0x2c4866;c[Bottom]=0x2c4866;legs=Trousers;l.wear|=Cargo;hat=HardHat;c[Hat]=0xe0ac24;feet=Boots;break;
  case Singer:c[Top]=(q&1)?0x8c2038:0x1f1f27;c[Bottom]=c[Top];if(woman){top=Dress;sleeves=false;}else{top=Blazer;legs=Trousers;kit|=bit(Tie);}feet=Smart;break;
 }
 // Trousers go with denim or cloth; short sleeves need arms, and a dress needs legs.
 if(legs==Jeans&&job!=Farmer&&job!=Jogger){c[Bottom]=of(denims,6,14);l.wear|=Denim;}
 kit|=bit(top)|bit(feet);if(top==Dress)kit|=bit(BareLegs);else kit|=bit(legs);if(!sleeves)kit|=bit(BareArms);
 if(hat<pieces){kit|=bit(hat);if(locks==Curls||locks==Quiff||locks==Side)locks=woman?Bun:Crop;if(hat==HoodUp||hat==FireHelmet||hat==ChefHat||hat==Helmet)locks=woman&&hat!=HoodUp?Bun:Buzz;else if(hat==Beanie&&(locks==Bun||locks==Bob))locks=Long;}
 if(locks<pieces)kit|=bit(locks);l.kit=kit;return l;
}
// ---- Drawing -----------------------------------------------------------------
constexpr char figureVS[]=R"GLSL(
struct Person {vec4 joint[72];uint colour[16];vec4 shape;uvec4 word;};
layout(std430,binding=6) readonly buffer Crowd {Person people[];};
layout(std430,binding=7) readonly buffer Roll {uint roll[];};
layout(location=0) in vec3 xyz;layout(location=1) in vec2 folded;layout(location=2) in uint code;layout(location=3) in vec4 extra;
layout(location=60) uniform float start;
#ifndef SUN_PASS
out vec3 pos,nrm,q,rn,flow;flat out uint slot,wear,grain,text;flat out vec3 dye,second,hairs;flat out float open;flat out float woman;out vec3 vary;
#endif
void main(){
 uint who=roll[uint(start)+uint(gl_InstanceID)];uvec3 b=uvec3(code&255u,(code>>8)&255u,(code>>16)&255u)*3u;uint s=code>>24;vec3 p=xyz/16000.;
 vec3 n=vec3(folded.x,1.-abs(folded.x)-abs(folded.y),folded.y);if(n.y<0.)n.xz=(1.-abs(n.zx))*vec2(n.x<0.?-1.:1.,n.z<0.?-1.:1.);n=normalize(n);
 vec3 at0=p;float belly=people[who].shape.y;if(belly>0.)p.x+=belly*exp(-pow((p.y-1.06)/.13,2.))*smoothstep(-.02,.09,p.x)*.55*(1.-smoothstep(.17,.21,abs(p.z)));
 vec2 w=extra.xy;float w0=1.-w.x-w.y;
 mat3x4 m=mat3x4(people[who].joint[b.x],people[who].joint[b.x+1u],people[who].joint[b.x+2u])*w0;
 if(w.x>0.)m+=mat3x4(people[who].joint[b.y],people[who].joint[b.y+1u],people[who].joint[b.y+2u])*w.x;
 if(w.y>0.)m+=mat3x4(people[who].joint[b.z],people[who].joint[b.z+1u],people[who].joint[b.z+2u])*w.y;
 vec3 at=vec4(p,1.)*m;
#ifdef SUN_PASS
 gl_Position=casterSpace(at+eye);
#else
 bvec3 onArm=bvec3(b.x>=15u&&b.x<33u,b.y>=15u&&b.y<33u,b.z>=15u&&b.z<33u);
 pos=at;q=at0;rn=n;nrm=vec4(n,0.)*m;vec3 t=vec3(0.,-1.,0.);t-=n*dot(t,n);flow=vec4(t,0.)*m;slot=s;wear=people[who].word.x;grain=people[who].word.y;text=people[who].word.z;open=people[who].shape.w;woman=people[who].shape.z;
 vary=vec3(extra.z,extra.w,(onArm.x?w0:0.)+(onArm.y?w.x:0.)+(onArm.z?w.y:0.));
 dye=linearPaint(rgb(people[who].colour[s]));second=linearPaint(rgb(people[who].colour[8]));hairs=linearPaint(rgb(people[who].colour[1]));
 gl_Position=camera(at+eye);
#endif
}
)GLSL";
constexpr char figureFS[]=R"GLSL(
in vec3 pos,nrm,q,rn,flow;flat in uint slot,wear,grain,text;flat in vec3 dye,second,hairs;flat in float open;flat in float woman;in vec3 vary;
layout(location=0) out vec4 result;
float cell3(vec3 p){p=fract(p*vec3(.1031,.11369,.13787));p+=dot(p,p.yzx+19.19);return fract((p.x+p.y)*p.z);}
float n3(vec3 x){vec3 i=floor(x),f=fract(x);f=f*f*(3.-2.*f);
 return mix(mix(mix(cell3(i),cell3(i+vec3(1,0,0)),f.x),mix(cell3(i+vec3(0,1,0)),cell3(i+vec3(1,1,0)),f.x),f.y),mix(mix(cell3(i+vec3(0,0,1)),cell3(i+vec3(1,0,1)),f.x),mix(cell3(i+vec3(0,1,1)),cell3(i+vec3(1,1,1)),f.x),f.y),f.z);}
bool on(uint k){return (wear&k)!=0u;}
float blob(vec2 p,vec2 c,vec2 r){p=(p-c)/r;return exp(-dot(p,p));}
// Five by five letters: enough to read a back across the street.
const uint letters[19]=uint[19](0u,15269425u,32045630u,16269839u,33061407u,33061392u,18415153u,14815374u,17318431u,18732593u,18667121u,15255086u,32045584u,32045649u,16267326u,32641156u,18400814u,18157700u,32032318u);
// A1 B2 C3 E4 F5 H6 I7 L8 M9 N10 O11 P12 R13 S14 T15 U16 Y17 D18
const uint said[60]=uint[60](0u,0u,0u,0u,0u,0u,0u,0u,0u,0u, 12u,11u,8u,7u,3u,4u,0u,0u,0u,0u, 5u,7u,13u,4u,0u,0u,0u,0u,0u,0u, 1u,9u,2u,16u,8u,1u,10u,3u,4u,0u, 14u,4u,3u,16u,13u,7u,15u,17u,0u,0u, 13u,1u,7u,8u,0u,0u,0u,0u,0u,0u);
const float long_[6]=float[6](1.,6.,4.,9.,8.,4.);
float write(vec2 p){if(p.x<0.||p.x>=1.||p.y<0.||p.y>=1.)return 0.;float n=long_[min(text,5u)],x=p.x*n;uint c=said[text*10u+uint(x)];vec2 g=vec2(fract(x)*6.2-.6,p.y*5.);if(g.x<0.||g.x>=5.)return 0.;uint k=uint(g.y)*5u+(4u-uint(g.x));return float((letters[c]>>k)&1u);}
void main(){
 vec3 n=normalize(nrm),v=normalize(-pos);float d=length(pos);if(!gl_FrontFacing&&dot(n,v)<0.)n=-n;vec3 face=n;
 vec3 a=dye;float rough=.86,sheen=0.,shine=0.,glow=0.,through=0.,ao=vary.x*vary.x,tone=vary.y,sleeve=vary.z,wet=0.;
 float side=abs(q.z),s0=float(grain%89u);bool front=q.x>.0;vec2 fz=vec2(side,q.y);float fine=1.-smoothstep(5.,16.,d);
 // How far down the sleeve, or up the body.
 float along=side>.17&&sleeve>.5?dot(vec2(q.y-1.42,side-.176),vec2(-.913,.408)):1.44-q.y;
 if(slot==0u){
  rough=.50;through=1.;float light=clamp(dot(a,vec3(.33))*2.2,.25,1.);vec3 red=mix(vec3(1.05,.86,.84),vec3(1.10,.74,.68),light);
  if(q.y>1.47&&side<.12){
   float cheek=blob(fz,vec2(.043,1.597),vec2(.020,.017))*step(.03,q.x),nose=blob(fz,vec2(0.,1.603),vec2(.016,.013))*step(.09,q.x),ear=smoothstep(.074,.082,side)*step(q.x,.03);
   a*=mix(vec3(1.),red,min(1.,.24*cheek+.30*nose+.42*ear+(on(512u)?.30*cheek:0.)));
   if(q.x>.04){
    // Under the eyes, the lids, the lips, the brows.
    a*=1.-.14*blob(fz,vec2(.032,1.6235),vec2(.015,.006));vec3 e=vec3(q.x-.0708,q.y-1.6375,side-.0318);float r=length(e);
    a*=mix(vec3(1.),vec3(.80,.66,.62),smoothstep(.0185,.0135,r)*.55);if(q.y>1.638)a*=1.-(woman>.5?.72:.45)*smoothstep(.0148,.0130,r);
    float w=side/.0248,lip=smoothstep(1.,.80,abs(q.y-1.5665)/(.0082*(1.-w*w)+.0004))*step(w,1.)*step(.070,q.x);vec3 lips=mix(vec3(.36,.125,.105),a*vec3(.86,.55,.52),on(512u)?.25:.80);a=mix(a,lips,lip*.85);rough=mix(rough,.34,lip);
    a*=1.-.55*smoothstep(.0016,.0002,abs(q.y-1.5665+.0010*cos(side*180.)))*step(w,.98)*step(.066,q.x);
    float arch=1.6570+(woman>.5?.0035:.0012)*sin(clamp((side-.012)/.036,0.,1.)*2.3),thick=(woman>.5?.0019:.0032)*smoothstep(.055,.040,side)*(.55+.45*smoothstep(.011,.020,side));
    float brow=smoothstep(thick+.0014,thick*.55,abs(q.y-arch))*smoothstep(.0105,.0135,side)*smoothstep(.0555,.050,side);brow*=.72+.28*n3(vec3(q.z*900.+q.y*500.,q.y*260.,s0));a=mix(a,mix(hairs*.75,a*.35,.25),brow*.88);
   }
   if(on(256u)||(on(32768u)&&woman<.5)){float beard=smoothstep(1.592,1.572,q.y-max(0.,side-.035)*.95)*smoothstep(1.492,1.512,q.y)*step(.0,q.x);a=mix(a,mix(a*.55,hairs,.35),beard*(on(256u)?.52:.18)*(.72+.45*n3(q*1500.)*fine));}
  }else if(q.y<1.){a*=mix(vec3(1.),red,.30*smoothstep(.55,.75,n3(q*38.)));}
  a*=.955+.09*n3(q*95.+s0);if(d<6.)a*=.965+.07*n3(q*520.+s0);ao=mix(vary.x,1.,.10+.38*step(1.52,q.y)*step(.02,q.x));
  if(on(32768u)&&d<9.){float line=n3(vec3(q.x*30.,q.y*230.,q.z*30.));a*=1.-.10*smoothstep(.62,.80,line);}
 }else if(slot==1u){ // hair, combed the way it grows
  float r=atan(q.z,q.x+.045),strand=n3(vec3(r*62.,q.y*16.,q.x*11.)+s0),thin=n3(vec3(r*190.,q.y*24.,q.x*30.)+s0);a*=(.50+.62*strand+.36*thin*fine)*(.72+.5*tone);if(on(32768u))a*=.82+.4*thin;rough=.42;shine=.6;
 }else if(slot==2u||slot==8u||slot==3u){
  bool cloth=slot!=3u,body=sleeve<.5;float turned=atan(q.x,(side-.176)*.913+(q.y-1.42)*.408)*.05;float grainy=0.;
  if(slot==2u){
   if(on(1u)&&fract(along*17.+.2)<.38)a=mix(a,second,.9);
   if(on(2u)){float across=body?q.z:turned,u=step(.5,fract(across*13.)),t=step(.5,fract(along*13.));a*=1.-.30*u-.30*t;if(fract(across*13.+.25)<.08||fract(along*13.+.25)<.08)a=mix(a,second,.45);}
   if(on(2048u)&&body&&front&&(abs(q.z-.042)<.007||abs(q.z+.042)<.007)&&fract(q.y*14.)<.17)a=vec3(.05);
   if(on(128u)&&body&&front&&abs(q.z+.080)<.028&&abs(q.y-1.300)<.008)a=vec3(.78);
   if(on(8192u)&&!body&&along>.11&&along<.135)a=vec3(.62,.64,.66);
   if(text==4u&&body&&q.x<-.02&&abs(q.y-1.30)<.030&&side<.125){float ink=write(vec2((q.z+.115)/.23,(q.y-1.283)/.034));a=mix(a,vec3(.80),ink);}
   if(on(1024u)){float bands=min(min(abs(q.y-1.06),abs(q.y-.86)),abs(q.y-1.27));bool band=body?bands<.030:abs(along-.36)<.028||abs(along-.50)<.028;if(band){bool mid=body?bands<.013:abs(along-.36)<.012||abs(along-.50)<.012;a=mid?vec3(.62,.64,.66):vec3(.60,.66,.10);glow=mid?.9:.35;}
    if(body&&q.x<-.02&&abs(q.y-1.355)<.036&&side<.105){float ink=write(vec2((q.z+.09)/.18,(q.y-1.335)/.044));a=mix(a,vec3(.62,.66,.12),ink);}}
   grainy=on(8u)?1.:on(16u)?.15:.6;
  }else if(slot==8u){
   if(on(64u)){float bands=min(abs(q.y-1.005),abs(q.y-1.125)),strap=q.y>1.125?abs(side-.098):1.;if(min(bands,strap)<.024){a=vec3(.60,.62,.64);glow=.9;}else a*=1.12;
    if(text!=0u&&q.x<-.02&&abs(q.y-1.262)<.040&&side<.125){a=text==3u?vec3(.020,.10,.045):vec3(.015,.02,.055);glow=0.;float wide=text==1u||text==5u?.088:.112;float ink=write(vec2((q.z+wide)/(2.*wide),(q.y-1.240)/.044));a=mix(a,vec3(.78),ink);if(ink>.5)glow=.6;}
   }else if(on(8192u)){ // a stab vest, POLICE back and front
    if(q.x<-.02&&abs(q.y-1.300)<.0265&&side<.0955){float ink=write(vec2((q.z+.088)/.176,(q.y-1.2815)/.037));a=mix(vec3(.02,.025,.06),vec3(.80),ink);glow=.5*ink;}
    if(front&&abs(q.y-1.335)<.0145&&abs(q.z-.085)<.0365){float ink=write(vec2((.119-q.z)/.068,(q.y-1.3255)/.019));a=mix(vec3(.02,.025,.06),vec3(.80),ink);glow=.5*ink;}
   }grainy=.5;
  }else{
   if(on(4u)){a*=.80+.55*tone;a=mix(a,a*1.35+.012,.35*n3(q*vec3(60.,26.,60.)));grainy=.9;float seam=abs(side-.200+(.95-q.y)*.12);if(seam<.0022&&d<7.)a*=.62;}
   else grainy=.5;
   if(on(16384u)&&abs(q.y-.62)<.075&&q.x<.055&&q.x>-.075&&side>.13){float edge=max(abs(q.y-.62)-.070,abs(q.x+.01)-.060);if(edge>-.004||abs(q.y-.665)<.003)a*=.6;}
   if(on(1024u)&&abs(q.y-.22)<.030){bool mid=abs(q.y-.22)<.013;a=mid?vec3(.62,.64,.66):vec3(.60,.66,.10);glow=mid?.9:.35;}
   if(on(64u)&&!on(8192u)&&text!=3u&&abs(q.y-.30)<.022){a=vec3(.60,.62,.64);glow=.9;}
   if(q.y>1.008&&q.y<1.05&&!on(4u))a*=.55;
  }
  bool slick=slot==2u&&on(16u),hide=slot==2u&&on(4096u);rough=slick?.50:hide?.36:.90;shine=slick?.12:hide?.35:0.;sheen=slick||hide?0.:.07;
  // Small creases on top of the modelled folds, and the weave itself close to.
  if(d<22.){float soft=(slot==2u&&on(8u)?.35:slick?1.1:.8)*(1.-smoothstep(12.,22.,d));vec3 k=q*vec3(24.,13.,24.)+s0;float f0=n3(k);vec3 g=vec3(n3(k+vec3(.3,0,0)),n3(k+vec3(0,.3,0)),n3(k+vec3(0,0,.3)))-f0;g-=n*dot(g,n);n=normalize(n-g*soft*.55);a*=1.-.10*soft*smoothstep(.5,.2,f0);}
  if(d<7.&&grainy>0.){float near=1.-smoothstep(2.5,7.,d);
   if(slot==2u&&on(8u)){float across=body?atan(q.z,q.x)*.14:turned,row=along*150.,rib=abs(fract(across*170.+.5*abs(fract(row*.5)-.5))-.5);a*=1.-near*.30*smoothstep(.30,.5,rib);}
   a*=1.+near*grainy*.16*(n3(q*vec3(760.,760.,760.))-.5);}
 }else if(slot==4u){rough=.45;shine=.25;a*=.9+.2*n3(q*60.+s0);if(q.y<.03)a*=.8;}
 else if(slot==10u){rough=.8;a*=.72+.30*n3(q*30.+s0)*(q.y<.012?.6:1.);if(d<8.&&fract(q.x*110.)<.18)a*=.7;}
 else if(slot==5u||slot==9u||slot==11u){rough=slot==11u?.55:.62;shine=.12;if(slot==11u&&(text==1u)&&abs(q.y-1.700)<.012){float k=step(.5,fract(atan(q.z,q.x)*8.+step(1.700,q.y)*.5));a=mix(vec3(.02),vec3(.75),k);}if(d<9.)a*=.94+.12*n3(q*140.);}
 else if(slot==6u){rough=.5;shine=.1;if(on(64u)&&!on(8192u)&&text==0u)glow=.7;}
 else if(slot==7u){ // eyes
  vec2 e=vec2(side-.0318,q.y-1.6375);float r=length(e),ang=atan(e.y,e.x);vec3 white=vec3(.60,.565,.54)*(1.-.18*smoothstep(.004,.012,abs(e.x)));vec3 iris=dye*(.65+.9*n3(vec3(ang*9.,r*900.,s0)))*(1.+.7*smoothstep(.0035,.0022,abs(r-.0035)+.0012));
  a=mix(iris,white,smoothstep(.0055,.0062,r));a*=1.-.75*smoothstep(.0009,.0,abs(r-.0057));a=mix(vec3(.004),a,smoothstep(.0021,.0025,r));a*=.35+.65*smoothstep(.0125,.004,e.y+.004);rough=.06;shine=1.;wet=1.;ao=max(ao,.55);
 }else if(slot==12u){rough=.08;shine=.7;a*=.6;glow=2.4;}
 if(dot(n,v)<.04)n=normalize(n+v*(.05-dot(n,v)));
 float shut=ao*mix(.80,1.,smoothstep(0.,.5,q.y));
 vec3 l=sun,key=sunlight();float lit=dot(n,l),vis=lightAt(eye+pos,face,dot(face,l)),nl=max(0.,lit);
 // Skin lets light round the corner, the red furthest.
 vec3 wrap=through>0.?vec3(max(0.,(lit+.36)/1.36),max(0.,(lit+.11)/1.11),max(0.,(lit+.05)/1.05)):vec3(nl);
 vec3 c=key*vis*a*.42*mix(vec3(nl),wrap,through)*mix(1.,shut,.35);
 float up=.5+.5*n.y;vec3 ambient=mix(vec3(.20,.175,.15),vec3(.47,.55,.66),up)*skyLight()*open*shut;if(through>0.)ambient=mix(ambient,ambient*vec3(1.15,.97,.92),1.-shut);c+=a*ambient;
 vec3 h=normalize(l+v);float nh=max(0.,dot(n,h)),nv=max(.04,dot(n,v));
 if(slot==1u){ // two bands of light across the strands
  vec3 t=normalize(flow+n*(n3(vec3(atan(q.z,q.x+.045)*40.,q.y*9.,s0))-.5)*.35);float th=dot(t,h),sn=sqrt(max(0.,1.-th*th)),dir=smoothstep(-1.,0.,th);c+=key*vis*(nl*.7+.3*max(0.,lit+.3))*dir*(vec3(.10)*pow(sn,90.)+(a*1.6+.01)*pow(sn,22.))*shut;c+=a*skyLight()*open*.35*pow(1.-abs(dot(t,v)),2.)*up*shut;
 }else{
  c+=key*vis*nl*pow(nh,mix(70.,7.,rough))*mix(.30,.012,rough)*(.35+shine)*shut;if(through>0.)c+=key*vis*nl*.045*pow(nh,34.)*shut;
  c+=air(reflect(-v,n))*(.02+.9*fifth(1.-nv)*(1.-rough))*open*(.2+shine)*shut;
 }
 if(wet>0.){c+=key*vis*pow(nh,420.)*2.2;c+=skyLight()*open*.55*smoothstep(.955,.985,dot(reflect(-v,n),normalize(vec3(.35,.80,.25)+v*.9)));}
 c+=(sheen+.03*through)*pow(1.-nv,3.)*skyLight()*open*shut;c+=a*glow*.10*skyLight()*open;
 // Rooms are lit; nobody indoors is a silhouette.
 c+=a*(1.-open)*vec3(.40,.36,.31)*(.55+.45*up)*shut;if(slot==12u)c+=a*.5;
 for(int j=0;j<32;j+=2){vec4 lamp=lamps[j];if(lamp.w==0.)break;vec3 ray=lamp.xyz-eye-pos;float d2=dot(ray,ray),reach=lamps[j+1].w>1.5?168.:lamps[j+1].w>.5?70.:36.;if(d2>=reach)continue;
  ray*=inversesqrt(max(.0001,d2));float gain=lamp.w*(1.+skyState.w*2.2)*sq(1.-d2/reach)/(.8+.47*d2);c+=lamps[j+1].rgb*lamps[j+1].rgb*gain*a*(max(0.,dot(n,ray))*.9+.06+glow*1.6*max(0.,dot(v,ray)))*mix(1.,shut,.5);}
 for(int j=0;j<4;j++){vec3 ray=flashes[j].xyz-eye-pos;float d2=dot(ray,ray);ray*=inversesqrt(max(.0001,d2));c+=vec3(1.,.47,.16)*min(1.6,max(0.,flashes[j].w)/(1.4+d2))*a*(.12+.88*max(0.,dot(n,ray)));}
 result=vec4(haze(c,v,d),1.);
}
)GLSL";
static U vao,vbo,ebo,people,roll,shader,shadowShader;static U* rolls;static float reaching[levels]={6.5f,19,52,1e9f};
static int drawn,triangles;static bool missing;
static bool prepareGpu(){
 using namespace Render::GPU;if(shader&&shadowShader)return true;if(missing)return false;
 if(!build()){missing=true;if(isTest)fail("people.bin is missing");return false;}
 shadowShader=program("People shadows",figureVS,sunFS,"#define SUN_PASS 1\n");shader=program("People",figureVS,figureFS,"","",shadowing);
 if(!shader||!shadowShader){if(isTest)fail("people program");return false;}
 GenVertexArrays(1,&vao);GenBuffers(1,&vbo);GenBuffers(1,&ebo);GenBuffers(1,&people);GenBuffers(1,&roll);
 BindVertexArray(vao);BindBuffer(ARRAY,vbo);BufferData(ARRAY,size_t(nv)*sizeof(Vert),verts,0x88e4);
 EnableVertexAttribArray(0);VertexAttribPointer(0,3,0x1402,0,sizeof(Vert),nullptr);EnableVertexAttribArray(1);VertexAttribPointer(1,2,0x1402,1,sizeof(Vert),(void*)8);
 EnableVertexAttribArray(2);VertexAttribIPointer(2,1,UINT32,sizeof(Vert),(void*)12);EnableVertexAttribArray(3);VertexAttribPointer(3,4,0x1401,1,sizeof(Vert),(void*)16);
 BindBuffer(ELEMENTS,ebo);BufferData(ELEMENTS,size_t(ni)*4,order,0x88e4);BindVertexArray(0);
 sent=make<Entry>(most);rolls=make<U>(most*40);return true;
}
struct Batch {Range part;int first,n;};static Batch batches[2][2*levels*pieces];static int nb[2];
static V packedEye{1e9f,0,0};static int packedCount=-1,packedTotal=-1;
// One list for the picture and one, of those near enough to cast a shadow worth
// having, for the sun. Everyone wearing the same thing is one draw.
static void pack(V eye){
 using namespace Render::GPU;
 static B lod[most];int fill=0;nb[0]=nb[1]=0;
 for(int i=0;i<count;i++){V d=seen[i].foot+V{0,1,0}-eye;const float l=len(d);seen[i].sort=l;lod[i]=l<reaching[0]?0:l<reaching[1]?1:l<reaching[2]?2:3;}
 parallel(count,16,[](int from,int to){for(int i=from;i<to;i++)solve(seen[i],sent[i],packedEye);});
 for(int pass=0;pass<2;pass++){
  static int n[2*levels][pieces];memset(n,0,sizeof n);
  for(int turn=0;turn<2;turn++){
   for(int i=0;i<count;i++){if(pass&&seen[i].sort>=70)continue;const int l=pass?mn(levels-1,lod[i]+1):lod[i],w=seen[i].look.woman>.5f,g=w*levels+l;const int thing=seen[i].thing;for(uint64_t k=thing?1:seen[i].look.kit;k;k&=k-1){const int p=thing?thing:__builtin_ctzll(k);if(!parts[w][l][p].count)continue;if(!turn)++n[g][p];else if(n[g][p]>=0)rolls[n[g][p]++]=U(i);}}
   if(!turn)for(int g=0;g<2*levels;g++)for(int p=0;p<pieces;p++){const int m=n[g][p];n[g][p]=fill;if(!m)continue;if(fill+m>most*40){n[g][p]=-1;continue;}batches[pass][nb[pass]++]={parts[g/levels][g%levels][p],fill,m};fill+=m;}}
 }
 BindBuffer(0x90d2,people);BufferData(0x90d2,size_t(count)*sizeof(Entry),sent,STREAM);BindBuffer(0x90d2,roll);BufferData(0x90d2,size_t(fill)*4,rolls,STREAM);
 packedCount=count;packedTotal=total;
}
static void flush(V eye,bool shadow){
 if(!count||!prepareGpu())return;using namespace Render::GPU;
 if(packedCount!=count||packedTotal!=total||len(packedEye-eye)>1e-4f){packedEye=eye;pack(eye);}
 BindVertexArray(vao);BindBufferBase(0x90d2,6,people);BindBufferBase(0x90d2,7,roll);UseProgram(shadow?shadowShader:shader);Disable(CULL);const int p=shadow;if(!shadow){drawn=count;triangles=0;}
 for(int i=0;i<nb[p];i++){auto& b=batches[p][i];Uniform1f(60,float(b.first));DrawElementsInstanced(TRIS,int(b.part.count),UINT32,(const void*)(size_t(b.part.first)*4),b.n);if(!shadow)triangles+=int(b.part.count)/3*b.n;}
 Enable(CULL);BindBufferBase(0x90d2,6,0);BindBufferBase(0x90d2,7,0);BindVertexArray(shadow?boxVao:0);
}
static void begin(){count=0;}
}
