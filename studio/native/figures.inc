// The people of a Studio map: sculpted heads, bodies and clothes, all hung on
// one skeleton of twenty four joints. people/bake.mjs makes them once, each at
// four distances, into people.bin. A frame only sends the joints and a wardrobe
// for each person in view. x points the way they face, y up, z to their right.
namespace Figures {
enum Slot:U {Skin,Hair,Top,Bottom,Shoe,Trim,White,Eye,Under,Prop,Sole,Hat,Screen,Brow,Foil_,slots,room=16};
enum Bone:U {Pelvis,Waist,Chest,Neck,Head,ArmL,ArmR,ForeL,ForeR,HandL,HandR,FingersL,FingersR,ThighL,ThighR,ShinL,ShinR,FootL,FootR,ToeL,ToeR,Lids,ClavicleL,ClavicleR,bones};
// Weaves, markings and make-up, which the shader draws on.
enum Wear:U {Stripes=1,Check=2,Denim=4,Knit=8,Nylon=16,Wool=32,Tape=64,Badge=128,Stubble=256,Makeup=512,FireTape=1024,Whites=2048,Leather=4096,Patches=8192,Cargo=16384,Grey=32768,SoftHat=65536,Metal=131072,Blur=262144,Crushed=524288};
#define PEOPLE_PIECES(X) X(HeadA) X(HeadB) X(HeadC) X(HeadD) X(HeadE) X(HeadF) X(Eyes) X(Buzz) X(Crop) X(Side) X(Quiff) X(Receding) X(Curls) X(Long) X(Wavy) X(Bob) X(Bun) X(PonyTail) X(Afro) X(Mohawk) X(Beard) X(Moustache) X(Cap) X(Beanie) X(HardHat) X(Peaked) X(Helmet) X(FireHelmet) X(ChefHat) X(SunHat) X(HoodUp) \
 X(Tee) X(Jumper) X(Shirt) X(Hoodie) X(Blazer) X(Jacket) X(Puffer) X(Coat) X(Tunic) X(Dress) X(Bunker) X(HiVis) X(StabVest) X(Apron) X(LifeVest) X(Tie) X(Trousers) X(Jeans) X(Shorts) X(Skirt) X(BareLegs) X(BareArms) X(Hands) X(Trainers) X(Smart) X(Boots) X(Phone) X(Cup) X(Broom) X(Clip) X(Shopping) X(MedBag) X(Hose) X(Bag) X(Rucksack) X(Basket) X(Paper) X(Snack) X(Saw) X(Camera) X(Mic) X(Foil) X(Bandage) X(Specs) \
 X(MascotBear) X(MascotRabbit) X(Tricorn) X(Stetson) X(ClownNose) X(SpaceHelm) X(Cutlass) X(Trumpet) X(MarchDrum) X(Sticks) \
 X(Cone) X(TapePost) X(Stretcher) X(Ladder) X(Sheet) X(Suitcase) X(JuggleBall) X(Balloon) X(ToyBear) X(Lasso) \
 X(HeliBody) X(HeliGlass) X(HeliBoom) X(NewsWord) X(HeliBlade) X(HeliFan) X(Mast)
#define X(n) n,
enum Piece {PEOPLE_PIECES(X) pieces};
#undef X
#define X(n) #n,
static const char* const pieceNames[]={PEOPLE_PIECES(X)};
#undef X
constexpr int worn=85; // what a person can have on; the rest are things in the street
static_assert(pieces==worn+17);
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
 float mouth=0,smile=0,brow=0,slant=0,gaze=0,above=0; // the face: open, corners up, brows up, brows worried (or cross), and where the eyes are turned
 float toe[2]={},out[2]={.12f,.12f},curl[2]={.15f,.15f},palm[2]={},wrist[2]={},shrug[2]={},hips=0,shift=0,lids=0; // palm: the hand turned down over; lids: shut
 float twistFace=0,clench=0;
};
static Stance mix(const Stance& a,const Stance& b,float t){Stance r;const float *p=(const float*)&a,*q=(const float*)&b;float* o=(float*)&r;for(U i=0;i<sizeof(Stance)/4;i++)o[i]=p[i]+(q[i]-p[i])*t;return r;}
using Kit=unsigned __int128;
struct Look {U colour[room]={};U wear=0;float tall=1,girth=1,belly=0,woman=0,head=1,high=1,across=1,nose=0,jaw=0,cheer=.2f,heavy=.2f;U seed=0,text=0;Kit kit=0;float wound[4][4]={};B torn=0;}; // wound: a place on the body as it was made and how far round it the cloth is soaked; below nothing when there is no hole
static Kit bit(Piece k){return Kit(1)<<int(k);}
struct Axes {V x,y,z;V turn(V p)const{return x*p.x+y*p.y+z*p.z;}};
static Axes about(const Axes& m,int axis,float a){
 if(a==0)return m;const float c=cosf(a),s=sinf(a);
 if(axis==2)return {m.x*c+m.y*s,m.y*c-m.x*s,m.z}; // pitch in the walking plane
 if(axis==0)return {m.x,m.y*c+m.z*s,m.z*c-m.y*s}; // sideways
 return {m.x*c-m.z*s,m.y,m.z*c+m.x*s};
}
// ---- Loose bodies --------------------------------------------------------------
// A turn in space, and the eleven parts a falling body is made of. How they fall
// is worked out in dolls.inc; here a pose is only drawn towards what it is given.
struct Spin {float x=0,y=0,z=0,w=1;};
static Spin operator*(Spin a,Spin b){return {a.w*b.x+a.x*b.w+a.y*b.z-a.z*b.y,a.w*b.y-a.x*b.z+a.y*b.w+a.z*b.x,a.w*b.z+a.x*b.y-a.y*b.x+a.z*b.w,a.w*b.w-a.x*b.x-a.y*b.y-a.z*b.z};}
static Spin back(Spin a){return {-a.x,-a.y,-a.z,a.w};}
static Spin unit(Spin a){const float l=1/__builtin_sqrtf(a.x*a.x+a.y*a.y+a.z*a.z+a.w*a.w);return {a.x*l,a.y*l,a.z*l,a.w*l};}
static V turned(Spin q,V v){const V u={q.x,q.y,q.z},t=cross(u,v)*2;return v+t*q.w+cross(u,t);}
static Axes axesOf(Spin q){return {turned(q,{1,0,0}),turned(q,{0,1,0}),turned(q,{0,0,1})};}
static Spin spinOf(const Axes& m){ // of a pure turn
 const float t=m.x.x+m.y.y+m.z.z;Spin q;if(t>0){const float s=__builtin_sqrtf(t+1)*2;q={(m.y.z-m.z.y)/s,(m.z.x-m.x.z)/s,(m.x.y-m.y.x)/s,.25f*s};}
 else if(m.x.x>m.y.y&&m.x.x>m.z.z){const float s=__builtin_sqrtf(1+m.x.x-m.y.y-m.z.z)*2;q={.25f*s,(m.y.x+m.x.y)/s,(m.z.x+m.x.z)/s,(m.y.z-m.z.y)/s};}
 else if(m.y.y>m.z.z){const float s=__builtin_sqrtf(1+m.y.y-m.x.x-m.z.z)*2;q={(m.y.x+m.x.y)/s,.25f*s,(m.z.y+m.y.z)/s,(m.z.x-m.x.z)/s};}
 else{const float s=__builtin_sqrtf(1+m.z.z-m.x.x-m.y.y)*2;q={(m.z.x+m.x.z)/s,(m.z.y+m.y.z)/s,.25f*s,(m.x.y-m.y.x)/s};}
 return unit(q);
}
static Spin between(Spin a,Spin b,float t){if(a.x*b.x+a.y*b.y+a.z*b.z+a.w*b.w<0)b={-b.x,-b.y,-b.z,-b.w};return unit({a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t,a.z+(b.z-a.z)*t,a.w+(b.w-a.w)*t});}
enum Limb:U {Hips,Trunk,Skull,UpperL,UpperR,LowerL,LowerR,LegL,LegR,CalfL,CalfR,limbs};
struct Limp {V hips;Spin q[limbs];float w;int cut=0;}; // cut: the forearms and shins that are gone, a bit each; or below nothing, the only one that is there
#include "face_rig.inc"
#include "face_overrides.inc"
// Use the civilian head selection for a stable acting style even in uniform.
static U actingStyle(U seed){
 const U h=seed*2654435761u,q=h^(h>>13)*0x9e37u;
 const bool woman=(q>>4)&1;
 return (woman?3u:0u)+(!woman&&(q>>23)%9<2?2u:(Phys::mix(seed^0x51ed27u)>>9&255u)%3u);
}
struct Entry {float joint[bones*12];U colour[room];float shape[4];U word[4];float face[4],mood[4],wound[4][4],profile[8],expression[4];};
static_assert(sizeof(Entry)==1152+64+64+64+48);
struct Seen {V foot,f,up;Look look;Stance stance;float open,sort;const Limp* limp;V eyeAt;int thing;V wristGoal[2];U planted;V surface[2];float holding[2];}; // holding: how far the hand has got to it, where it is not the ground
static Limp limps[most];static int limpN;
static Seen seen[most];static int count;
static Entry* sent;static int total;
static void add(V foot,V f,V up,const Look& l,const Stance& s,float open=1){
 if(count>=most)return;++total;seen[count++]={foot,f,up,l,s,open,0,nullptr,{}};
}
// Something standing in the street, not a person at all.
static void addObject(Piece k,V foot,V f,V up,const U* colours){
 if(count>=most)return;++total;Look l;memcpy(l.colour,colours,sizeof l.colour);l.wear=Tape;Stance s;seen[count++]={foot,f,up,l,s,1,0,nullptr,{},int(k)};
}
static Seen* latest(){return count?seen+count-1:nullptr;}
constexpr float spread=.42f; // the arms are modelled this far out
static float ramp(float a,float b,float x){x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x);}
// Where every joint goes. `parts` is told how the loose body for this pose would lie.
static void place(const Seen& q,V eye,V* at,Axes* turn,Axes* drawn,Spin* parts_=nullptr){
 const auto& s=q.stance;const auto& R=rest[q.look.woman>.5f];const float k=q.look.tall;V f=norm(q.f),up=norm(q.up),r=norm(cross(f,up));f=cross(up,r);
 const Axes root={f*k,up*k,r*k};const Limp* const limp=q.limp;const float loose=limp?limp->w:0;
 // What the pose asks for, or as much of what the fall has made of it.
 auto give=[&](U part,const Axes& m){if(!limp&&!parts_)return m;const Spin a=spinOf({m.x/k,m.y/k,m.z/k});if(parts_)parts_[part]=a;if(!limp)return m;const Axes b=axesOf(loose>=1?limp->q[part]:between(a,limp->q[part],loose));return Axes{b.x*k,b.y*k,b.z*k};};
 const float wide=1+(q.look.girth-1)*.75f,deep=q.look.girth,limb=1+(q.look.girth-1)*.8f;
 auto joint=[&](U b,U parent,const Axes& m,float across=1){V d=R[b]-R[parent];d.z*=across;at[b]=at[parent]+turn[parent].turn(d);turn[b]=drawn[b]=m;};
 // The body leans from the hips up, a share in every part of the back.
 const float lean=-s.lean;turn[Pelvis]=give(Hips,about(about(about(root,2,lean*.35f),0,s.sway),1,s.hips));at[Pelvis]=q.foot-eye+root.y*(R[Pelvis].y-s.sink)+root.z*s.shift;if(limp)at[Pelvis]=at[Pelvis]*(1-loose)+(limp->hips-eye)*loose;drawn[Pelvis]=turn[Pelvis];
 // Of two parts of a fallen body, what is between them takes half the bend.
 auto midway=[&](const Axes& a,const Axes& b,float t){const Axes m=axesOf(between(spinOf({a.x/k,a.y/k,a.z/k}),spinOf({b.x/k,b.y/k,b.z/k}),t));return Axes{m.x*k,m.y*k,m.z*k};};
 Axes waist=about(about(about(turn[Pelvis],1,s.twist*.4f-s.hips*.8f),0,-s.sway*.9f),2,lean*.30f);const Axes chest=give(Trunk,about(about(about(waist,1,s.twist*.6f-s.hips*.9f),0,-s.sway*.5f),2,lean*.35f));
 if(limp)waist=midway(turn[Pelvis],chest,.5f);joint(Waist,Pelvis,waist);joint(Chest,Waist,chest);
 const float look=s.yaw-s.twist*.75f+s.hips*.7f,level_=s.lean*.62f-s.nod;
 Axes neck=about(about(about(turn[Chest],2,level_*.45f),1,look*.42f),0,s.cock*.4f+s.sway*.2f);const Axes skull=give(Skull,about(about(about(neck,1,look*.58f),2,level_*.55f),0,s.cock*.6f+s.sway*.2f));
 if(limp)neck=midway(turn[Chest],skull,.5f);joint(Neck,Chest,neck);joint(Head,Neck,skull);
 {auto& h=turn[Head];const float g=q.look.head;h={h.x*g,h.y*(g*q.look.high),h.z*(g*q.look.across)};drawn[Head]=h;}
 joint(Lids,Head,about(turn[Head],2,-1.36f*(q.look.heavy*(1-s.lids)+s.lids)));
 for(int i=0;i<2;i++){const float o=i?1.f:-1.f;Axes upper=about(about(turn[Chest],2,s.arm[i]),0,-o*s.wide[i]);float turn_=o*s.cross[i];if(limp||parts_){upper=give(UpperL+i,about(upper,1,turn_));turn_=0;}
  float lift=s.shrug[i]+.28f*mx(0,s.arm[i]-.9f)+.35f*mx(0,s.wide[i]-.8f);if(limp)lift=lift*(1-loose)+loose*.32f*mx(0,-dot(upper.y,turn[Chest].y)/(k*k)+.25f);
  joint(ClavicleL+i,Chest,about(about(turn[Chest],0,-o*lift*.5f),1,-o*.18f*clamp(s.arm[i]-.5f,-.8f,1)),wide);
  // Straight down, forward, then out; and back to how it was modelled.
  auto as=[&](const Axes& m){return about(m,0,o*spread);};auto plain=[&](const Axes& m){return about(m,0,-o*spread);};auto thick=[&](const Axes& m){Axes c=plain(m);c.x=c.x*limb;c.z=c.z*limb;return as(c);};
  joint(ArmL+i,ClavicleL+i,as(upper),wide);drawn[ArmL+i]=thick(turn[ArmL+i]);
  joint(ForeL+i,ArmL+i,as(give(LowerL+i,about(about(upper,1,turn_),2,s.bend[i]))));drawn[ForeL+i]=thick(turn[ForeL+i]);
  const Axes h=about(plain(turn[ForeL+i]),1,o*s.palm[i]);joint(HandL+i,ForeL+i,as(about(h,0,o*s.wrist[i])));
  if((q.planted&(1u<<i))&&loose<.001f){
   // Solve the two real bone lengths, with the elbow outside the ribcage.
   const V shoulder=at[ArmL+i],free=at[HandL+i],delta=(q.holding[i]>0?free+(q.wristGoal[i]-eye-free)*q.holding[i]:q.wristGoal[i]-eye)-shoulder;const bool wall=q.holding[i]>0;const Axes loose_=turn[HandL+i];
   const float a=k*len(R[ForeL+i]-R[ArmL+i]),b=k*len(R[HandL+i]-R[ForeL+i]);
   const float d=clamp(len(delta),ab(a-b)+.002f,a+b-.001f),along=(a*a-b*b+d*d)/(2*d);
   const V dir=norm(delta),pole=r*o-up*.32f+V{0,.15f,0};
   const V elbow=shoulder+dir*along+norm(pole-dir*dot(pole,dir))*__builtin_sqrtf(mx(0,a*a-along*along));
   const V wrist=shoulder+dir*d;
   auto bone=[&](V down){
    V y=-norm(down),x=norm(cross(y,r*-.28f+V{0,o,0}));
    return as(Axes{x*k,y*k,cross(x,y)*k});
   };
   turn[ArmL+i]=bone(elbow-shoulder);drawn[ArmL+i]=thick(turn[ArmL+i]);
   at[ForeL+i]=elbow;turn[ForeL+i]=bone(wrist-elbow);drawn[ForeL+i]=thick(turn[ForeL+i]);
   if(parts_)for(int j=0;j<2;j++){Axes m=plain(turn[(j?ForeL:ArmL)+i]);parts_[(j?LowerL:UpperL)+i]=spinOf({m.x/k,m.y/k,m.z/k});}
   const V face=wall?q.surface[i]:V{0,1,0},forward=wall?norm((ab(face.y)>.5f?f:up*.94f+f*.34f)-face*dot(ab(face.y)>.5f?f:up*.94f+f*.34f,face)):norm(V{up.x,0,up.z}),across=norm(cross(forward,face));
   at[HandL+i]=wrist;
   turn[HandL+i]=drawn[HandL+i]=as(Axes{across*(-o*k),forward*(-k),face*(o*k)});
   if(wall&&q.holding[i]<1){auto pure=[&](const Axes& m){return spinOf({m.x/k,m.y/k,m.z/k});};const Axes m=axesOf(between(pure(loose_),pure(turn[HandL+i]),q.holding[i]));turn[HandL+i]=drawn[HandL+i]={m.x*k,m.y*k,m.z*k};}
  }
  joint(FingersL+i,HandL+i,as(about(plain(turn[HandL+i]),0,o*s.curl[i])));
  joint(ThighL+i,Pelvis,give(LegL+i,about(about(about(root,2,s.thigh[i]),0,-o*s.splay[i]),1,-o*s.out[i])),wide);
  joint(ShinL+i,ThighL+i,give(CalfL+i,about(turn[ThighL+i],2,-s.knee[i])));joint(FootL+i,ShinL+i,about(turn[ShinL+i],2,s.foot[i]));joint(ToeL+i,FootL+i,about(turn[FootL+i],2,s.toe[i]));
  for(int j=0;j<2;j++){auto& m=drawn[(j?ShinL:ThighL)+i];m.x=m.x*limb;m.z=m.z*limb;}
 }
 constexpr U trunk[]={Pelvis,Waist,Chest,ClavicleL,ClavicleR};for(U b:trunk){auto& m=drawn[b];m.x=m.x*deep;m.z=m.z*wide;}
}
static void solve(const Seen& q,Entry& e,V eye){
 const auto& s=q.stance;const auto& R=rest[q.look.woman>.5f];V at[bones];Axes turn[bones],drawn[bones];place(q,eye,at,turn,drawn);
 for(U b=0;b<bones;b++){auto& m=drawn[b];V o=at[b]-m.turn(R[b]);float* p=e.joint+b*12;for(int i=0;i<3;i++){p[i*4]=(&m.x.x)[i];p[i*4+1]=(&m.y.x)[i];p[i*4+2]=(&m.z.x)[i];p[i*4+3]=(&o.x)[i];}}
 memcpy(e.colour,q.look.colour,sizeof e.colour);e.shape[0]=q.look.girth;e.shape[1]=q.look.belly;e.shape[2]=q.look.woman;e.shape[3]=q.open;e.word[0]=q.look.wear;e.word[1]=q.look.seed;e.word[2]=q.look.text;e.word[3]=(q.limp?U(q.limp->cut+32):32u)|(Quality::picks.blood==2?U(q.look.torn)<<6:0u);
 const auto& l=q.look;
 U head=0;while(head<6&&!(l.kit&bit(Piece(HeadA+head))))++head;
 const bool human=head<6;
 const auto& custom=faceBank.heads[human?head:0];
 memcpy(e.profile,custom.mask?custom.shape:portraits[human?head:0].shape,sizeof e.profile);
 e.profile[0]=clamp(e.profile[0]+l.jaw,-1,1);
 e.profile[2]=clamp(e.profile[2]+.45f*l.nose,-.8f,.8f);
 if(l.head>1.1f)e.profile[7]=0;
 e.expression[0]=clamp(s.lids+.35f*l.heavy*(1-ab(s.lids)),-.72f,1);
 e.expression[1]=s.twistFace;e.expression[2]=s.clench;e.expression[3]=human?1.f:0.f;
 e.face[0]=clamp(s.mouth,0,1);e.face[1]=clamp(s.smile+.32f*l.cheer*(1-mn(1,ab(s.smile)*1.3f+s.mouth)),-1,1);
 e.face[2]=s.brow;e.face[3]=s.slant;e.mood[0]=s.gaze;e.mood[1]=s.above;e.mood[2]=e.mood[3]=0;
 if(!Quality::picks.blood)memset(e.wound,0,sizeof e.wound);
 else{
  memcpy(e.wound,q.look.wound,sizeof e.wound);
  if(Quality::picks.blood==1)for(auto& w:e.wound)w[3]=-mn(.038f,ab(w[3])*.65f);
 }
}
// ---- Legs that reach the ground ------------------------------------------------
constexpr float hipHigh=.915f,thighLong=.425f,shinLong=.410f,ankleHigh=.080f,stretch=.8335f;
// Put an ankle where it has to be, `x` ahead of the hip and `y` over the ground.
static void leg(Stance& s,int i,float x,float y,float hip,float pitch,float toe=0){
 const float down=hip-y,d=clamp(__builtin_sqrtf(x*x+down*down),.12f,stretch+.005f),a=thighLong,b=shinLong,u=clamp((a*a+d*d-b*b)/(2*a*d),-1,1),v=clamp((a*a+b*b-d*d)/(2*a*b),-1,1);
 s.thigh[i]=atan2f(x,down)+atan2f(__builtin_sqrtf(1-u*u),u);s.knee[i]=3.14159265f-atan2f(__builtin_sqrtf(1-v*v),v);s.foot[i]=pitch-s.thigh[i]+s.knee[i];s.toe[i]=toe;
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
static Stance restingFace(U seed){
 const auto& p=performance(actingStyle(seed),PoseNormal);
 Stance s;s.mouth=p.mouth;s.clench=p.clench;s.above=p.above;s.gaze=p.gaze;s.smile=p.smile;s.brow=p.brow;s.slant=p.slant;s.lids=p.lids;s.twistFace=p.twistFace;
 return s;
}
static Stance walk(float phase,float pace,float style,U seed=1,bool woman=false,float heavy=0){
 Stance s=restingFace(seed);pace=mx(.3f,pace);const float run=running(pace),turn=phase/6.2831853f,own=(seed>>5&7)/7.f,other=(seed>>9&7)/7.f;Step feet[2]={stepAt(turn,pace),stepAt(turn+.5f,pace)};
 // The hips ride as high as both legs allow, and no higher.
 float top=(.9130f-.0025f*own)*(1-run)+(.868f-.030f*cosf(2*phase-(.40f)*6.2831853f))*run;
 for(auto& q:feet){const float ax=mn(.8f,ab(q.x)),lim=q.y+__builtin_sqrtf(stretch*stretch-ax*ax),d=lim-top,k=.012f;if(d<k&&(run<.5f||q.y<.2f)){const float h=d>-k?(k-d)*(k-d)/(4*k):-d;top-=h;}}
 for(int i=0;i<2;i++)leg(s,i,feet[i].x,feet[i].y,top,feet[i].pitch,feet[i].toe);
 s.sink=hipHigh-top;const float right=cosf(phase+3.14159265f),bear=cosf(phase+3.14159265f-6.2831853f*.29f*(1-run*.5f)),full=mn(1,pace/1.3f);
 s.hips=(.10f+(woman?.03f:0))*right*full*(1+.6f*run);s.sway=-(woman?.060f:.040f)*bear*full*(1-.3f*run);s.shift=(woman?.020f:.016f)*bear*(1-.6f*run);
 for(int i=0;i<2;i++){const float o=i?1.f:-1.f,t=phase+i*3.14159265f,c=cosf(t+.12f),late=cosf(t-.35f);s.splay[i]=((woman?.044f:.058f)-.088f-.02f*run-o*s.shift)/.82f;s.out[i]=(.07f+.13f*other)*(1-run*.7f);
  const float A=((.22f+.13f*own)*style*full)*(1-run)+(.50f+.045f*mn(6,pace))*run;s.arm[i]=(.03f-.10f*run)-A*c;s.bend[i]=(.20f+.10f*other+.22f*full*mx(0,-late))*(1-run)+(1.62f-.28f*late)*run;s.wide[i]=.088f+.03f*other+.07f*run;s.cross[i]=.12f+.34f*run-.16f*c*run;s.palm[i]=.15f*(1-run);s.curl[i]=.35f+.65f*run;s.shrug[i]=.05f*run;}
 s.twist=-(.09f+.03f*style)*right*full*(1+.9f*run);s.lean=.015f+.03f*full*own+.175f*run;s.nod=.02f+.030f*cosf(2*phase+.6f)+.05f*(own-.5f)-.06f*run;s.cock=.035f*bear*full;
 const float calm=full*(1-run);const U kind=heavy>.10f?4:(seed>>13)%6;
 if(kind==1){s.lean-=.075f*calm;s.nod-=.07f*calm;for(int i=0;i<2;i++){s.arm[i]*=1+.45f*calm;s.wide[i]+=.09f*calm;}s.twist*=1+.6f*calm;}                    // chest out
 else if(kind==2){s.lean+=.10f*calm;s.nod+=.12f*calm;for(int i=0;i<2;i++){s.arm[i]=s.arm[i]*(1-.55f*calm)+.10f*calm;s.shrug[i]+=.10f*calm;}}              // the weight of the world
 else if(kind==3){for(int i=0;i<2;i++){s.arm[i]*=1+.30f*calm;s.bend[i]+=.35f*calm;s.shrug[i]+=.06f*calm*mx(0,cosf(2*phase));}s.nod-=.05f*calm*cosf(2*phase);s.cock*=1+1.6f*calm;} // a spring in the step
 else if(kind==4){const float h=mn(1,.4f+heavy*3.f);s.sway-=.075f*bear*calm*h;s.cock+=.06f*bear*calm*h;for(int i=0;i<2;i++){s.wide[i]+=(.12f+.12f*h)*calm;s.arm[i]*=1-.25f*calm;}s.lean-=.05f*calm*h;} // a roll from side to side
 else if(kind==5){for(int i=0;i<2;i++)s.bend[i]+=.85f*calm;s.lean+=.045f*calm;s.twist*=1+.5f*calm;}                                                         // places to be
 return s;
}
// Weight on one leg, the other knee soft; then, after a while, the other way about.
static Stance stand(float t,U seed){
 Stance s=restingFace(seed);const float u=t*(.13f+.05f*(seed%5)*.25f)+seed%97,hip=ramp(-.28f,.28f,sinf(u)),side=2*hip-1,b=sinf(t*1.55f+seed%17);const float base=.075f+.016f*(seed>>4&3);
 s.shift=.026f*side;s.sway=-.032f*side;const float top=.9115f;
 for(int i=0;i<2;i++){const float o=i?1.f:-1.f,free=i?1-hip:hip;leg(s,i,(i?.015f:-.01f)+free*(.045f+.02f*(seed>>7&3)),ankleHigh,top-.006f*free,0);s.splay[i]=(base+.03f*free-.088f-o*s.shift)/.82f;s.out[i]=.14f+.16f*free;
  s.arm[i]=.02f+.012f*sinf(t*.9f+seed+i*2)+.03f*free;s.bend[i]=.20f+.05f*free;s.wide[i]=.092f+.02f*free;s.cross[i]=.18f;s.palm[i]=.35f;s.curl[i]=.32f;s.shrug[i]=.010f*b;}
 s.sink=hipHigh-top;s.lean=.006f*b+.01f;const float g=t*.23f+seed%31,glance=sinf(g)+.45f*sinf(g*2.7f+1);s.yaw=.42f*ramp(.25f,.95f,ab(glance))*(glance<0?-1:1);s.gaze=clamp(s.gaze+.9f*ramp(.10f,.60f,ab(glance))*(glance<0?-1:1),-1,1);s.twist=s.yaw*.18f;s.nod=.05f+.05f*sinf(t*.37f+seed%7);s.cock=.03f*side;return s;
}
static Stance sit(float t,U seed,float seat=.46f){
 Stance s=restingFace(seed);const float hip=seat+.100f,b=sinf(t*1.45f+seed%17);const U way=(seed>>3)%4;s.sink=hipHigh-hip;
 for(int i=0;i<2;i++){float x=.40f+.03f*((seed>>(5+i))&3);if(way==1)x+=i?.14f:.0f;if(way==2)x-=.06f;x=mn(x,__builtin_sqrtf(mx(.01f,stretch*stretch-(hip-ankleHigh)*(hip-ankleHigh))));leg(s,i,x,ankleHigh,hip,0);s.splay[i]=way==3?.02f:.05f+.05f*((seed>>(9+i))&1);s.out[i]=.10f;
  reach(s,i,{.235f+.05f*((seed>>(11+i))&1),1.055f,way==2&&i?.03f:.125f},.35f,1.25f,.35f);s.shrug[i]=.010f*b;}
 s.lean=(seed>>13&1?-.10f:.06f)+.006f*b;const float g=t*.21f+seed%29,glance=sinf(g)+.4f*sinf(g*2.3f+2);s.yaw=.5f*ramp(.3f,.95f,ab(glance))*(glance<0?-1:1);s.gaze=clamp(s.gaze+.9f*ramp(.12f,.60f,ab(glance))*(glance<0?-1:1),-1,1);s.nod=.08f+.04f*sinf(t*.3f+seed%5);return s;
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
enum Job:U {Civilian,Worker,Smartly,Police,Fire,Medic,Trader,Barista,Chef,Farmer,Docker,Postie,Shop,Nurse,Jogger,Child,Sailor,Steward,Officer,Engineer,Guest,Singer,Railway,Santa_,Lifeguard,Guard,Clown,Mascot,Pirate,Cowboy,Spaceman,Bugler,Drummer,jobs};
enum Words:U {NoWords,PoliceWords,FireWords,MedicWords,SecurityWords,RailWords};
static Look dress(U seed,U job,bool cabin=false){
 static const U skins[]={0xf2bd97,0x8a5232,0xdfa076,0x5e3a28,0xc48a5a,0xe8b28c,0xf4c8a8,0xa86a3e,0xeaa880,0x70452c,0xf6cfb4},hairs[]={0x2c1e18,0x171416,0x4a2d1a,0x5e3a22,0xb8562a,0xd8ac58,0x7a4c2a,0x241c1a,0xe0c078,0x9a9690,0x100f12,0x8a3c1e};
 // Plain strong colours: half of them dark enough for a British winter.
 static const U tops[]={0x27375c,0xc4442f,0x23262d,0x2f7f56,0x8c4a28,0x7d848c,0x2c62a8,0x3a4148,0xdc9a2a,0x6b4696,0x2a8f96,0x9c2c3c,0xe2d2b0,0x30333a,0x5888a0,0xb23a5c,0x4f6430,0xb96242,0x34508a,0xd6849c},knits[]={0x2a4878,0x9a948a,0xe0cfa8,0x883744,0x3a7a50,0xbe853d,0xb0552e,0x3a3f48,0x5a90b0,0xe6ded0},shirts[]={0xf0f2f2,0xbcd6ee,0xbcd8b4,0xf0dcb0,0x2f4468,0x7aaad8,0xeab4b0,0x20242c,0xe8e4da,0x4f86a0},
  bottoms[]={0x262a34,0x36405a,0x5c5e62,0x8a7450,0x1e2128,0xb89c70,0x46525e,0x57483c},denims[]={0x34508a,0x506d89,0x25304c,0x7c9cc8,0x2a2d36,0x3c5c94},accents[]={0x9a5a30,0xb03040,0x2a7a80,0xe0c890,0x3470b0,0x3a3c42,0x5c7a3a,0x7a4c9a,0x262a34,0xd8a030},shoes[]={0x1c1c20,0x5a3820,0xe6e6e2,0x23262e,0x7a4a26,0xc83c34},eyes[]={0x407996,0x62845b,0x6e3e1c,0x8a5a24,0x648fa4,0x4a2a16};
 const U h=seed*2654435761u,q=h^(h>>13)*0x9e37u,z=Phys::mix(seed^0x51ed27u);auto of=[&](const U* a,int n,int k){return a[((q>>k)^(h>>(k/2+3)))%U(n)];};auto roll=[&](int k,U n){return (z>>k&255u)%n;};
 Look l;l.seed=seed;bool woman=(q>>4)&1;if(job==Fire||job==Docker||job==Worker)woman=roll(3,8)==0;l.woman=woman?1.f:0.f;l.tall=(woman?.905f:.980f)+.105f*(((q>>9)&255)/255.f-.5f);const float full=((q>>17)&255)/255.f;l.girth=cabin?.90f+.50f*powf(full,1.9f):.895f+.445f*powf(full,1.75f);l.belly=mx(0,l.girth-1.f)*(woman?.24f:.62f);
 const float own[]={roll(18,256)/255.f,roll(20,256)/255.f,roll(21,256)/255.f,roll(22,256)/255.f};l.high=.95f+.12f*own[0];l.across=.93f+.13f*own[1]+.10f*(l.girth-1);l.nose=woman?-.20f+.45f*own[2]:-.18f+.85f*own[2]*own[2];l.jaw=(woman?-.12f:-.08f)+.18f*own[3]+.35f*mx(0,l.girth-1);l.cheer=-.22f+.75f*roll(23,256)/255.f;l.heavy=.04f+.22f*own[0]*own[2]+(woman?0:.05f);
 auto& c=l.colour;c[Skin]=of(skins,11,5);const bool dark=c[Skin]==0x8a5232||c[Skin]==0x5e3a28||c[Skin]==0x70452c||c[Skin]==0xa86a3e;c[Hair]=dark?hairs[(const B[]){1,10,0}[(q>>7)%3]]:of(hairs,12,8);c[Top]=of(tops,20,11);c[Bottom]=of(bottoms,8,14);c[Shoe]=of(shoes,6,19);c[Trim]=of(accents,10,16);c[White]=0xe4e2dc;c[Eye]=dark?eyes[(q>>21)%3?5:2]:eyes[(q>>21)%6];c[Under]=of(shirts,10,13);c[Prop]=0x17191d;c[Sole]=c[Shoe]==0xd2d0ca||roll(5,3)==0?0xd6d4ce:0x1c1c1e;c[Hat]=of(accents,10,18);c[Screen]=0x86b4dc;c[Brow]=c[Hair];
 const int age=(q>>23)%9;if(age==0){c[Hair]=0xdedcd8;l.wear|=Grey;}else if(age==1){c[Hair]=0x8e8c8a;l.wear|=Grey;}
 Kit kit=bit(Hands)|bit(Eyes)|bit(Piece((woman?HeadD:HeadA)+(l.wear&Grey&&!woman?2:roll(9,3))));
 c[Brow]=c[Hair];const Piece his[]={Crop,Side,Quiff,Side,Curls,Quiff,Buzz,Crop},hers[]={Long,Bun,PonyTail,Wavy,Bob,Long,Wavy,PonyTail};Piece locks=woman?hers[(q>>26)&7]:his[(q>>26)&7];if(!woman&&(l.wear&Grey)&&roll(1,2))locks=Receding;if(!woman&&roll(12,9)==0)locks=pieces;else if(!woman&&!(l.wear&Grey)&&roll(12,40)==1){locks=Mohawk;c[Hair]=(const U[]){0x38b04a,0xd0365c,0x3a78d8,0xe08a28}[roll(3,4)];}else if(dark)locks=woman?(const Piece[]){Afro,Bun,Curls,PonyTail}[roll(2,4)]:(const Piece[]){Buzz,Curls,Afro,Buzz}[roll(2,4)];
 if(!woman){if((q>>12)%5==0)kit|=bit(Beard);else if((q>>12)%5==1)kit|=bit(Moustache);else if((q>>12)%3==0)l.wear|=Stubble;}else if(roll(14,3))l.wear|=Makeup;
 if((q>>15)%7==0||(age<2&&(q>>15)&1))kit|=bit(Specs);
 Piece top=Jumper,legs=roll(6,5)<3?Jeans:Trousers,feet=roll(7,5)<3?Trainers:roll(8,2)?Smart:Boots,hat=pieces;bool sleeves=true;
 auto outfit=[&]{ // everyday clothes
  switch(roll(4,16)){
   case 0:case 1:top=Jacket;l.wear|=Nylon;break;case 2:case 3:top=Puffer;l.wear|=Nylon;break;case 4:case 5:top=Coat;l.wear|=Wool;if(roll(10,2))feet=Smart;break;
   case 6:case 7:top=Hoodie;c[White]=roll(11,2)?0xd8d6d0:c[Top];break;case 8:case 9:top=Jumper;l.wear|=Knit;c[Top]=of(knits,10,11);if(roll(10,4)==0)l.wear|=Stripes;break;
   case 10:top=Shirt;c[Top]=of(shirts,10,13);if(roll(10,3)==0){l.wear|=Check;}break;case 11:top=Tee;sleeves=false;c[Top]=roll(10,2)?of(shirts,10,13):c[Top];break;
   case 12:top=Blazer;l.wear|=Wool;feet=Smart;legs=roll(10,2)?Trousers:Jeans;break;case 13:top=Jacket;l.wear|=Leather;c[Top]=roll(10,2)?0x18181a:0x3a2719;break;case 14:top=Jacket;l.wear|=Wool;break;default:top=Hoodie;l.wear|=Nylon;c[White]=0xd8d6d0;break;}
 };
 U hair=0;switch(job){
  case Civilian:case Guest:case Jogger:case Child:{
   outfit();
   if(woman&&job!=Child&&roll(13,6)==0){if(roll(10,2)&&(top==Jumper||top==Shirt||top==Jacket)){legs=Skirt;}else if(top==Tee||top==Shirt||top==Jumper){top=Dress;sleeves=false;l.wear&=~(Knit|Stripes|Check);c[Top]=of(accents,10,11);}if(legs==Skirt||top==Dress)feet=roll(8,2)?Smart:Trainers;}
   if(job==Guest){static const U holiday[]={0xe4e0d6,0x4c8fa8,0xb98237,0xb05560,0x5f8a68,0xd0b468,0x6a6498,0xb8704a,0x2f5f82,0xb6a584,0x8f4668,0x3f7a72};top=roll(4,3)==0?Shirt:Tee;sleeves=top==Shirt;l.wear&=~(Nylon|Wool|Knit|Leather);c[Top]=holiday[(q>>5)%12];if((q>>10)%3==0)legs=Shorts;if(woman&&roll(10,4)==0){top=Dress;sleeves=false;}if((q>>18)%5==0){hat=SunHat;c[Hat]=0xc9b68c;}}
   if(job==Civilian){const U on=(q>>18)%12;if(on==0){hat=Beanie;c[Hat]=(const U[]){0x23262b,0x3a4a5c,0x6b2f33,0x6f7274,0x8a7440,0x2f4a3c}[roll(17,6)];}else if(on==1){hat=Cap;}else if(on==2&&top==Hoodie)hat=HoodUp;if(woman?roll(15,5)<2:false)kit|=bit(Bag);else if(roll(15,6)==0)kit|=bit(Rucksack);else if(roll(16,9)==0)kit|=bit(Shopping);}
   if(job==Jogger){static const U neon[]={0xc23a30,0x2a7fa8,0xb8cc3a,0xd07426,0x24272d};top=(q>>2)&1?Jacket:Tee;sleeves=top==Jacket;c[Top]=neon[(q>>5)%5];c[Bottom]=0x15181d;legs=(q>>3)&1?Shorts:Jeans;l.wear=(l.wear&(Stubble|Makeup|Grey))|Nylon;feet=Trainers;c[Shoe]=0xd9d8d4;c[Sole]=0xe2e1dc;l.girth=.93f;l.belly=0;l.jaw=0;kit&=~bit(Bag);}
   if(job==Child){static const U bright[]={0xb8463a,0x3a7aa8,0xc89a3a,0x4f8a52,0x74528f,0xc06f8a,0x2a3a5a};c[Top]=bright[(q>>5)%7];l.tall=.62f+.16f*((q>>9)&7)/7;l.head=1.13f;l.girth=.97f;l.belly=0;l.nose=-.30f;l.jaw=-.02f;l.cheer=.45f;c[Brow]=c[Hair];l.wear&=~(Stubble|Makeup|Leather|Grey);if(top==Blazer||top==Coat||top==Dress)top=Hoodie;sleeves=top!=Tee;feet=Trainers;kit&=~(bit(Beard)|bit(Moustache)|bit(Bag)|bit(HeadA)|bit(HeadB)|bit(HeadC));kit|=bit(woman?HeadE:HeadF);kit&=~(woman?bit(HeadD)|bit(HeadF):bit(HeadD)|bit(HeadE));if(age<2)c[Hair]=c[Brow]=0x5e3a22;if(locks==Receding||locks==pieces)locks=Crop;hat=(q>>18)%6==0?Beanie:pieces;}
  }break;
  case Smartly:top=roll(4,4)==0&&!woman?Coat:Blazer;l.wear|=Wool;if(!woman||(q&1))kit|=top==Blazer?bit(Tie):0;c[Top]=(const U[]){0x1d2331,0x30343c,0x2f4068,0x1b1c22,0x5a6070}[(q>>5)%5];c[Bottom]=c[Top];c[Under]=(const U[]){0xe6e8e8,0xc7d5e2,0xe6e8e8,0xdccfd0}[(q>>3)&3];c[Shoe]=0x161415;c[Sole]=0x111112;legs=woman&&(q>>10)%2?Skirt:Trousers;feet=Smart;if((q>>13)%3==0)kit|=bit(Bag);break;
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
  case Clown:top=Jumper;l.wear|=Stripes;c[Top]=(const U[]){0xd8322c,0x2a6fd0,0xf0b429,0x8a3fb0}[(q>>5)&3];c[Trim]=0xe02a24;c[Bottom]=(const U[]){0xf0b429,0xd8322c,0x2f9a5a,0xd8327a}[(q>>5)&3];legs=Trousers;l.wear|=Check;feet=Boots;c[Shoe]=(const U[]){0xd8322c,0x2a6fd0}[(q>>9)&1];l.girth=1.16f;l.cheer=.6f;kit&=~(bit(Beard)|bit(Moustache)|bit(Specs));kit|=bit(ClownNose);hair=(const U[]){0xe0452a,0x2f9a5a,0x3a78d8,0xf08a24}[(q>>3)&3];locks=Afro;break;
  case Mascot:top=Jumper;c[Top]=c[Bottom]=c[Hat]=c[Skin]=(const U[]){0x9a6234,0xd98aa8,0x5a8fc8,0xd8a24a}[(q>>5)&3];legs=Trousers;feet=Boots;c[Shoe]=c[Top];c[Sole]=0x2a2420;c[White]=0xf3e6cc;l.girth=1.30f;l.belly=.20f;l.tall=.99f;kit&=~(bit(Beard)|bit(Moustache)|bit(Specs));hat=(q>>6)&1?MascotRabbit:MascotBear;locks=pieces;break;
  case Pirate:if((q>>5)&1){top=Coat;c[Top]=0x8c1f26;c[Trim]=0xd8a83a;}else{top=Jumper;l.wear|=Stripes;c[Top]=0xe6e0d0;c[Trim]=0xa82228;}c[Bottom]=0x2a2430;legs=Trousers;feet=Boots;c[Shoe]=0x1c1614;hat=Tricorn;c[Hat]=0x1b1a1e;if(top==Jumper)c[Trim]=0xa82228;c[White]=0xcfd6da;if(!woman)kit|=bit(Beard);break;
  case Cowboy:top=Shirt;l.wear|=Check;c[Top]=(const U[]){0xa83228,0x2c5f9c,0x4f7a3a}[(q>>5)%3];c[Trim]=0x3a2416;legs=Jeans;feet=Boots;c[Shoe]=0x6b3f20;hat=Stetson;c[Hat]=(const U[]){0x8a5a30,0x2a2422,0xd2b88a}[(q>>7)%3];if(!woman)kit|=bit(Moustache);break;
  case Spaceman:top=Bunker;c[Top]=c[Bottom]=0xe8ebee;legs=Trousers;feet=Boots;c[Shoe]=0xd6dade;c[Sole]=0x3a4048;c[Trim]=0xd89a28;c[White]=0xf0f2f4;c[Skin]=0xe0702a;kit|=bit(Rucksack);hat=SpaceHelm;locks=pieces;kit&=~(bit(Beard)|bit(Moustache)|bit(Specs));break;
  case Bugler:case Drummer:top=Blazer;c[Top]=0xb3202a;c[Bottom]=0x1b2238;c[Under]=0xf0efe8;c[Trim]=0xe0ac34;legs=Trousers;kit|=bit(Tie);l.wear|=Wool;hat=Peaked;c[Hat]=job==Drummer?0x1f3f8c:0xf0efe8;feet=Smart;c[Shoe]=0x141415;kit&=~bit(Bag);break;
 }
 if(hair)c[Hair]=c[Brow]=hair;
 // Trousers go with denim or cloth; short sleeves need arms, and a dress needs legs.
 if(legs==Jeans&&job!=Farmer&&job!=Jogger){c[Bottom]=of(denims,6,14);l.wear|=Denim;}
 kit|=bit(top)|bit(feet);if(top==Dress)kit|=bit(BareLegs);else kit|=bit(legs);if(!sleeves)kit|=bit(BareArms);
 if(hat<pieces){kit|=bit(hat);if(hat==Beanie||hat==Cap||hat==SunHat||hat==ChefHat)l.wear|=SoftHat;if(locks==Curls||locks==Quiff||locks==Side||locks==Afro||locks==Mohawk)locks=woman?Bun:Crop;if(hat==HoodUp||hat==FireHelmet||hat==ChefHat||hat==Helmet||hat==Tricorn||hat==Stetson)locks=woman&&hat!=HoodUp?Bun:Buzz;else if(hat==Beanie&&(locks==Bun||locks==Bob))locks=Long;}
 if(locks<pieces)kit|=bit(locks);l.kit=kit;return l;
}
// ---- Drawing -----------------------------------------------------------------
constexpr char figureVS[]=R"GLSL(
struct Person {vec4 joint[72];uint colour[16];vec4 shape;uvec4 word;vec4 face,mood;vec4 wound[4],profileA,profileB,expressionA;};
layout(std430,binding=6) readonly buffer Crowd {Person people[];};
layout(std430,binding=7) readonly buffer Roll {uint roll[];};
layout(location=0) in vec3 xyz;layout(location=1) in vec2 folded;layout(location=2) in uint code;layout(location=3) in vec4 extra;
layout(location=60) uniform float start;
layout(location=70) uniform vec3 knuckle[8]; // elbows and knees as they were made, a man's and then a woman's
out float seamWeight;
#ifndef SUN_PASS
flat out int torn_;out vec3 pos,nrm,q,rn,flow;flat out uint slot,wear,grain,text;flat out vec3 dye,second,hairs;flat out float open;flat out float woman;flat out vec4 face,mood,detail,emotion;flat out vec3 skin;flat out vec4 wound[4];out vec3 vary;
#endif
void main(){
 uint who=roll[uint(start)+uint(gl_InstanceID)];uvec3 b=uvec3(code&255u,(code>>8)&255u,(code>>16)&255u)*3u;uint s=code>>24;vec3 p=xyz/16000.;
 vec3 n=vec3(folded.x,1.-abs(folded.x)-abs(folded.y),folded.y);if(n.y<0.)n.xz=(1.-abs(n.zx))*vec2(n.x<0.?-1.:1.,n.z<0.?-1.:1.);n=normalize(n);
 vec3 at0=p;float belly=people[who].shape.y;if(belly>0.)p.x+=belly*exp(-pow((p.y-1.06)/.13,2.))*smoothstep(-.02,.09,p.x)*.55*(1.-smoothstep(.17,.21,abs(p.z)));
 {
  vec4 face=people[who].face,profileA=people[who].profileA,profileB=people[who].profileB,expressionA=people[who].expressionA;
)GLSL"
#define FACE_VERTEX
#include "face_rig.inc"
#undef FACE_VERTEX
R"GLSL(
 }
 // What has come down hard: the nose pushed in, the roof caved, dents all over and the skids flat under it.
 if((people[who].word.x&524288u)!=0u){float e=float(people[who].word.y&63u);vec3 c=normalize(vec3(0.,p.y-.62,p.z)+1e-5);float dent=sin(p.x*21.+e)*sin(p.y*27.+e*1.7)+sin(p.z*24.+e*.6)*sin(p.x*33.-e);
  p-=c*(.020*max(0.,dent+.35))*smoothstep(.0,.06,length(vec2(p.y-.62,p.z)));p.x-=.055*smoothstep(.34,.56,p.x)*(.7+.3*sin(p.z*37.+p.y*31.+e));p.y-=.038*smoothstep(.72,.90,p.y)*exp(-pow((p.x-.12)/.20,2.))*(.7+.3*sin(p.z*30.+e));
  float low=smoothstep(.475,.405,p.y);p.y=mix(p.y,.452,low*.85);p.z*=1.+.16*low;}
 int torn=int(people[who].word.w>>6u)&3;
 // Blown open: the flesh is gone from the middle of it, and what is round it stands up.
 if(torn>0&&s!=7u&&s!=12u)for(int i=0;i<4;i++){vec4 h=people[who].wound[i];if(h.w<=.030)continue;float e=length(at0-h.xyz)/h.w;if(e>1.7)continue;float deep=min(h.y>1.5?.013:.034,h.w*(torn>1?.42:.20)),rag=.72+.28*sin(at0.x*210.+at0.y*170.)*sin(at0.z*190.+at0.y*90.);
  p-=n*deep*rag*exp(-e*e*2.4);p+=n*.22*deep*exp(-(e-1.05)*(e-1.05)*16.);}
 // An eye that has swollen shut, and a nose that is not where it was.
 if(torn>1&&(s==0u)&&p.y>1.55){float g=(people[who].word.y&4u)!=0u?1.:-1.;p+=n*.0085*exp(-dot((at0-vec3(.108,1.703,g*.048))/vec3(.04,.022,.026),(at0-vec3(.108,1.703,g*.048))/vec3(.04,.022,.026)));
  p.z+=g*.0085*exp(-dot((at0-vec3(.137,1.650,0.))/vec3(.04,.020,.022),(at0-vec3(.137,1.650,0.))/vec3(.04,.020,.022)));}
 vec2 w=extra.xy;float w0=1.-w.x-w.y;
 mat3x4 m=mat3x4(people[who].joint[b.x],people[who].joint[b.x+1u],people[who].joint[b.x+2u])*w0;
 if(w.x>0.)m+=mat3x4(people[who].joint[b.y],people[who].joint[b.y+1u],people[who].joint[b.y+2u])*w.x;
 if(w.y>0.)m+=mat3x4(people[who].joint[b.z],people[who].joint[b.z+1u],people[who].joint[b.z+2u])*w.y;
 // Studio previews the same three weighted bones on either side of the seam.
 int cut=int(people[who].word.w&63u)-32,stump=-1;
 seamWeight=1.;
 if(cut!=0){
  for(int k=0;k<4;k++){
   if(cut>0?(cut>>k&1)==0:k!=-cut-1)continue;
   uint first=uint(k<2?7+k:13+k)*3u;
   float part=0.;
   for(int j=0;j<3;j++)if(b[j]==first||b[j]==first+6u||b[j]==first+12u)part+=j==0?w0:w[j-1];
   float mine=cut>0?.5-part:part-.5;if(cut<0||mine<seamWeight){seamWeight=mine;stump=k;}
  }
 }
 vec3 at=vec4(p,1.)*m;
 // Everything past the tear is drawn in to the end of the bone, which closes what is left.
 if(stump>=0&&seamWeight<0.){bool mine=cut>0;uint j=uint(mine?(stump<2?5+stump:11+stump):(stump<2?7+stump:13+stump))*3u;vec3 r=knuckle[uint(stump)+(people[who].shape.z>.5?4u:0u)];
  vec3 far=r+vec3(0.,mine?-.050:.034,0.);at=vec4(far,1.)*mat3x4(people[who].joint[j],people[who].joint[j+1u],people[who].joint[j+2u]);}
#ifdef SUN_PASS
 gl_Position=casterSpace(at+eye);
#else
 bvec3 onArm=bvec3(b.x>=15u&&b.x<33u,b.y>=15u&&b.y<33u,b.z>=15u&&b.z<33u);
 torn_=torn;pos=at;q=at0;rn=n;nrm=vec4(n,0.)*m;vec3 t=vec3(0.,-1.,0.);t-=n*dot(t,n);flow=vec4(t,0.)*m;slot=s;wear=people[who].word.x;grain=people[who].word.y;text=people[who].word.z;open=people[who].shape.w;woman=people[who].shape.z;face=people[who].face;mood=people[who].mood;for(int i=0;i<4;i++)wound[i]=people[who].wound[i];
 vary=vec3(extra.z,extra.w,(onArm.x?w0:0.)+(onArm.y?w.x:0.)+(onArm.z?w.y:0.));
 detail=people[who].profileB;emotion=people[who].expressionA;skin=linearPaint(rgb(people[who].colour[0]));
 dye=linearPaint(rgb(people[who].colour[s]));second=linearPaint(rgb(people[who].colour[8]));hairs=linearPaint(rgb(people[who].colour[1]));
 gl_Position=camera(at+eye);
#endif
}
)GLSL";
constexpr char figureFS[]=R"GLSL(
in float seamWeight;flat in int torn_;in vec3 pos,nrm,q,rn,flow;flat in uint slot,wear,grain,text;flat in vec3 dye,second,hairs;flat in float open;flat in float woman;flat in vec4 face,mood,detail,emotion;flat in vec3 skin;flat in vec4 wound[4];in vec3 vary;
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
// Flesh that has been opened: fibres, a seam of fat under the skin, and bone at the bottom of it.
vec3 flesh(vec3 p,float e,float bone,inout vec3 n,inout float rough,inout float shine){
 float f=n3(p*vec3(260.,70.,260.)),g=n3(p*95.+3.7),k=n3(p*38.+9.);
 vec3 c=mix(vec3(.085,.004,.006),vec3(.40,.030,.026),f*.55+g*.45);c=mix(c,vec3(.15,.006,.012),smoothstep(.52,.75,k)*.7);
 c=mix(c,vec3(.50,.24,.10),smoothstep(.80,.90,e+(g-.5)*.22)*(1.-smoothstep(.94,1.02,e))*.55);
 float hard=bone*(1.-smoothstep(.20,.34,e+(g-.5)*.20));c=mix(c,vec3(.74,.64,.49)*(.72+.4*f),hard);
 n=normalize(n+(vec3(n3(p*120.),n3(p*120.+7.),n3(p*120.+13.))-.5)*(1.1-.6*hard));rough=mix(.24,.5,hard);shine=mix(.62,.2,hard);return c;}
void main(){if(dot(pos,pos)<.12)discard; /* whoever the eye is inside */
 vec3 n=normalize(nrm),v=normalize(-pos);float d=length(pos);
 // Blades too quick to follow, and glass, are seen through.
 float clear_=on(262144u)?(slot==4u?.26+.62*fifth(1.-abs(dot(n,v))):.17):1.;
 if(!gl_FrontFacing&&dot(n,v)<0.)n=-n;vec3 flat_=n;
 vec3 a=dye;float rough=.80,sheen=0.,shine=0.,glow=0.,through=0.,ao=vary.x,tone=vary.y,sleeve=vary.z,wet=0.;
 float side=abs(q.z),s0=float(grain%89u);bool front=q.x>.0;vec2 fz=vec2(side,q.y);float px=max(.0004,length(vec2(length(dFdx(q)),length(dFdy(q))))*.6);
 // How far down the sleeve, or up the body.
 float along=side>.17&&sleeve>.5?dot(vec2(q.y-1.42,side-.176),vec2(-.913,.408)):1.44-q.y;
 if(slot==0u){
  rough=.55;through=1.;float light=clamp(dot(a,vec3(.33))*2.2,.25,1.);vec3 red=mix(vec3(1.10,.74,.70),vec3(1.12,.56,.50),light);
  if(q.y>1.50&&side<.18){
   float cheek=blob(fz,vec2(.072,1.634),vec2(.026,.022))*step(.03,q.x),nose=blob(vec2(side,q.y),vec2(0.,1.648),vec2(.030,.026))*smoothstep(.108,.130,q.x),ear=smoothstep(.118,.130,side)*step(q.x,.03);
   a*=mix(vec3(1.),red,min(1.,(on(512u)?.36:.23)*cheek+.34*nose+.45*ear));
   if(on(256u)||(on(32768u)&&woman<.5)){float beard=smoothstep(1.625,1.590,q.y-max(0.,side-.050)*.9)*smoothstep(1.500,1.522,q.y)*smoothstep(-.02,.02,q.x);a=mix(a,mix(a*.62,hairs,.40),beard*(on(256u)?.42:.14));}
  }
 }else if(slot==1u||slot==13u){ // hair, in broad locks
  float r=atan(q.z,q.x+.045),strand=n3(vec3(r*15.,q.y*9.,q.x*8.)+s0);a*=(.74+.34*strand)*(.80+.36*tone);if(d<6.){float wisps=n3(vec3(69.*r+strand*4.,q.y*18.,q.x*31.)+s0);a*=1.+(wisps-.5)*.37*(1.-smoothstep(2.,6.,d));}if(slot==13u)a*=.80;rough=.46;shine=.45;
 }else if(slot==2u||slot==8u||slot==3u){
  bool body=sleeve<.5;float turned=atan(q.x,(side-.176)*.913+(q.y-1.42)*.408)*.05;
  if(slot==2u){
   if(on(1u)&&fract(along*10.+.2)<.42)a=mix(a,second,.92);
   if(on(2u)){float across=body?q.z:turned,u=step(.5,fract(across*8.5)),t=step(.5,fract(along*8.5));a*=1.-.34*u-.34*t;if(fract(across*8.5+.25)<.09||fract(along*8.5+.25)<.09)a=mix(a,second,.50);}
   if(on(2048u)&&body&&front&&(abs(q.z-.045)<.010||abs(q.z+.045)<.010)&&fract(q.y*11.)<.22)a=vec3(.05);
   if(on(128u)&&body&&front&&abs(q.z+.080)<.034&&abs(q.y-1.300)<.013)a=vec3(.82);
   if(on(8192u)&&!body&&along>.11&&along<.145)a=vec3(.62,.64,.66);
   if(text==4u&&body&&q.x<-.02&&abs(q.y-1.30)<.030&&side<.125){float ink=write(vec2((q.z+.115)/.23,(q.y-1.283)/.034));a=mix(a,vec3(.80),ink);}
   if(on(1024u)){float bands=min(min(abs(q.y-1.06),abs(q.y-.86)),abs(q.y-1.27));bool band=body?bands<.032:abs(along-.36)<.030||abs(along-.50)<.030;if(band){bool mid=body?bands<.014:abs(along-.36)<.013||abs(along-.50)<.013;a=mid?vec3(.66,.68,.70):vec3(.64,.72,.06);glow=mid?.9:.35;}
    if(body&&q.x<-.02&&abs(q.y-1.355)<.036&&side<.105){float ink=write(vec2((q.z+.09)/.18,(q.y-1.335)/.044));a=mix(a,vec3(.62,.66,.12),ink);}}
   if(on(8u)){float rib=.5+.5*cos((body?atan(q.z,q.x)*.14:turned)*340.);a*=1.-.13*rib*(1.-smoothstep(4.,14.,d));}
  }else if(slot==8u){
   if(on(64u)){float bands=min(abs(q.y-1.005),abs(q.y-1.125)),strap=q.y>1.125?abs(side-.098):1.;if(min(bands,strap)<.026){a=vec3(.68,.70,.72);glow=.9;}
    if(text!=0u&&q.x<-.02&&abs(q.y-1.262)<.040&&side<.125){a=text==3u?vec3(.020,.10,.045):vec3(.015,.02,.055);glow=0.;float wide=text==1u||text==5u?.088:.112;float ink=write(vec2((q.z+wide)/(2.*wide),(q.y-1.240)/.044));a=mix(a,vec3(.78),ink);if(ink>.5)glow=.6;}
   }else if(on(8192u)){ // a stab vest, POLICE back and front
    if(q.x<-.02&&abs(q.y-1.300)<.0265&&side<.0955){float ink=write(vec2((q.z+.088)/.176,(q.y-1.2815)/.037));a=mix(vec3(.02,.025,.06),vec3(.80),ink);glow=.5*ink;}
    if(front&&abs(q.y-1.335)<.0145&&abs(q.z-.085)<.0365){float ink=write(vec2((.119-q.z)/.068,(q.y-1.3255)/.019));a=mix(vec3(.02,.025,.06),vec3(.80),ink);glow=.5*ink;}
   }
  }else{
   if(on(4u)){a*=.88+.34*tone;float seam=abs(side-.200+(.95-q.y)*.12);if(seam<.0032&&d<12.)a*=.70;if(q.y<.105&&q.y>.030)a=mix(a,a*1.5+.02,.45);}
   if(on(16384u)&&abs(q.y-.62)<.075&&q.x<.055&&q.x>-.075&&side>.13){float edge=max(abs(q.y-.62)-.070,abs(q.x+.01)-.060);if(edge>-.006||abs(q.y-.665)<.004)a*=.66;}
   if(on(1024u)&&abs(q.y-.22)<.032){bool mid=abs(q.y-.22)<.014;a=mid?vec3(.66,.68,.70):vec3(.64,.72,.06);glow=mid?.9:.35;}
   if(on(64u)&&!on(8192u)&&text!=3u&&abs(q.y-.30)<.024){a=vec3(.68,.70,.72);glow=.9;}
   if(q.y>1.008&&q.y<1.05&&!on(4u))a*=.50;
  }
  if(d<10.&&slot!=8u){
   float close=1.-smoothstep(3.,10.,d);
   bool leg=slot==3u;
   float height=leg?.49:body?1.058:.30;
   float fold=(leg||body?q.y:along)-height;
   float bias=leg?q.x:body?q.z:turned;
   float field=fold+.041*sin(bias*18.+s0)+.012*sin(bias*47.+fold*29.);
   a*=1.+close*exp(-abs(fold)*9.)*(.106*sin(field*137.)+.055*sin(field*224.));
   float edge=abs(q.x+.012);
   if(leg&&side>.13&&edge<.005)a*=1.-close*(edge<.002?.29:-.12*step(.48,fract(q.y*94.)));
  }
  if(on(131072u)){rough=.24;shine=.80;sheen=0.;}else{bool slick=slot==2u&&on(16u),hide=slot==2u&&on(4096u);rough=slick?.46:hide?.34:.86;shine=slick?.16:hide?.35:0.;sheen=slick||hide?.03:.085;}
 }else if(slot==4u){rough=.40;shine=.30;if(q.y<.03)a*=.8;
  if(d<6.&&q.x>.024&&q.x<.122&&q.y>.067&&abs(side-.104)<.036&&n.y>.23&&!on(131072u)){
   float lace=abs(fract((q.x+abs(side-.104)*.42)*43.)-.5);
   a=mix(a,vec3(.48),.58*(1.-smoothstep(.055,.124,lace))*(1.-smoothstep(2.5,6.,d)));
  }if(on(131072u)){rough=.06;shine=1.;}}
 else if(slot==10u){rough=.7;if(q.y<.012)a*=.6;}
 else if(slot==5u||slot==9u||slot==11u){bool wool=slot==11u&&on(65536u);rough=wool?.92:slot==11u?.42:.52;shine=wool?0.:.18;sheen=wool?.08:0.;if(slot==11u&&(text==1u)&&abs(q.y-1.7775)<.015){float k=step(.5,fract(atan(q.z,q.x)*8.+step(1.7775,q.y)*.5));a=mix(vec3(.02),vec3(.75),k);}}
 else if(slot==6u){rough=.5;shine=.1;if(on(64u)&&!on(8192u)&&text==0u)glow=.7;}
 else if(slot==7u){rough=.42;through=.5;ao=mix(ao,1.,.35);}
 else if(slot==12u){rough=.08;shine=.7;a*=.6;glow=2.4;}
 else if(slot==14u){ // foil: a sheet of small bright facets
  vec3 g=q*vec3(26.,17.,26.)+s0,h=q*vec3(70.,44.,70.);vec3 crease=vec3(n3(g),n3(g+17.3),n3(g+41.7))-.5+.55*(vec3(n3(h),n3(h+9.1),n3(h+23.9))-.5);n=normalize(n+crease*1.15);a=vec3(.70,.72,.75);rough=.16;shine=1.;ao=mix(ao,1.,.5);}
 if(slot==0u||slot==7u){
  vec4 expressionA=emotion,profileB=detail;
)GLSL"
#define FACE_FRAGMENT
#include "face_rig.inc"
#undef FACE_FRAGMENT
R"GLSL(
  if(slot==7u&&shine>0.){rough=.14;wet=1.;through=0.;}
 }
 if(on(524288u)){float k=smoothstep(.36,.66,n3(q*15.+s0)*.55+n3(q*47.+s0)*.35+.32*smoothstep(.60,.86,q.y)*smoothstep(.35,-.1,q.x));a=mix(a,vec3(.013,.012,.011),k*.92);rough=mix(rough,.9,k);shine*=1.-k;n=normalize(n+(vec3(n3(q*38.),n3(q*38.+7.),n3(q*38.+13.))-.5)*.55);}
 if(on(262144u)&&slot==4u&&!gl_FrontFacing)discard;
 if(torn_>0){
  bool cloth=slot==2u||slot==3u||slot==8u,bare=slot==0u;
  if(torn_>1){
   float s1=n3(q*9.+s0)*.55+n3(q*29.+s0)*.45;
   // Cloth burnt through in places, with black edges; raw skin under it and wherever it was bare.
   float burn=n3(q*vec3(24.,17.,24.)+s0+40.)*.62+n3(q*71.+s0)*.38,bar=torn_>2?.565:.625;
   if(cloth||bare){float open_=smoothstep(bar,bar+.018,burn);vec3 raw=mix(skin*vec3(.62,.24,.18),vec3(.44,.055,.040),smoothstep(.35,.7,n3(q*52.+s0)));
    if(cloth)a=mix(a,vec3(.014,.011,.010),smoothstep(bar-.055,bar-.006,burn)*.92);a=mix(a,raw,bare?open_*.80*smoothstep(1.,.62,abs(s1-.5)*2.4):open_);rough=mix(rough,.36,open_);shine=mix(shine,.30,open_);sheen*=1.-open_;
    if(open_>.2)n=normalize(n+(vec3(n3(q*88.),n3(q*88.+7.),n3(q*88.+13.))-.5)*.55*open_);}
   float soot=smoothstep(torn_>2?.44:.52,.72,s1);a=mix(a,vec3(.021,.016,.013),soot*(bare?.58:.80));
   if(slot==1u||slot==13u)a=mix(a,vec3(.020,.014,.011),.35+.5*soot);
   float g=(grain&4u)!=0u?1.:-1.;
   if(bare&&q.y>1.60){float eye_=exp(-dot(vec2(q.z-g*.048,q.y-1.702)/vec2(.030,.021),vec2(q.z-g*.048,q.y-1.702)/vec2(.030,.021)))*step(.03,q.x);a=mix(a,mix(vec3(.17,.030,.055),vec3(.34,.03,.03),n3(q*130.)),eye_*.88);}
   if(slot==7u&&q.z*g>0.){float slit=exp(-sq((q.y-1.698)/.0022));a=mix(vec3(.20,.034,.050)*(.6+.8*n3(q*140.)),vec3(.10,.002,.003),slit);shine=.5;rough=.3;}
   if(bare&&q.x>.085&&q.y<1.640&&q.y>1.535){float way=.55*n3(vec3(q.z*90.,q.y*22.,s0)),nose_=1.-smoothstep(.006,.015,abs(q.z-g*.007)+way*.010),chin=(1.-smoothstep(.010,.026,abs(q.z-g*.018)+way*.016))*step(q.y,1.592);a=mix(a,vec3(.25,.006,.008),max(nose_,chin)*.9);rough=mix(rough,.22,max(nose_,chin));}
  }
  // Cuts across the face and the hands, each with a lip to it and blood run down from it.
  if(bare)for(int i=0;i<(torn_>1?4:2);i++){float h=cell3(vec3(float(i)*3.1,s0,7.)),h1=cell3(vec3(s0,float(i)*5.3,2.)),h2=cell3(vec3(float(i),9.,s0));
   vec2 m=vec2((h-.5)*.13,1.585+.17*h1),t=vec2(cos(h2*3.14),sin(h2*3.14)),o=vec2(q.z,q.y)-m;if(q.x<.02)continue;float u=dot(o,t),w_=abs(dot(o,vec2(-t.y,t.x))+.0035*sin(u*160.+h*9.)),L=.016+.022*h;float ends=1.-smoothstep(L*.72,L,abs(u)),wide_=.0030*ends;
   float core=(1.-smoothstep(wide_*.6,wide_+.0006,w_))*ends,lip=(1.-smoothstep(.0045,.0085,w_))*ends;
   float fell=m.y-q.y,run_=step(abs(q.z-m.x),L*abs(t.x))*smoothstep(.56,.70,n3(vec3(q.z*230.,h*20.,s0)))*smoothstep(0.,.004,fell)*(1.-smoothstep(.02,.030+.05*h1,fell));
   a=mix(a,a*vec3(.95,.34,.30),lip*.75);a=mix(a,vec3(.24,.006,.008),max(core,run_*.85));a=mix(a,vec3(.07,.002,.003),core*.6);rough=mix(rough,.22,max(core,run_));shine=mix(shine,.5,max(core,run_));}
 }
 // Where they are hurt: soaked cloth with a ragged edge that runs down, and the hole itself.
 if(slot!=7u&&slot!=12u)for(int i=0;i<4;i++){vec4 w=wound[i];if(w.w==0.)continue;vec3 o=q-w.xyz;float r=length(o),R=abs(w.w);if(r>R*2.6)continue;
  if(o.y<0.)o.y*=.55;float rag=(n3(q*34.+float(i)*7.+s0)-.5)*.75+(n3(q*95.+s0)-.5)*.30,e=length(o)/R+rag;float in_=w.w>0.?1.-smoothstep(.82,1.,e):(1.-smoothstep(.35,.95,e))*(.45+.55*step(.45,n3(vec3(q.xz*60.,q.y*260.))));if(slot==0u)in_*=.92;
  if(w.w>0.){
   // Broken edges, satellite drops and narrow runs in the same rest space
   // as the entry point, so bending a limb does not leave a floating decal.
   vec3 cell=floor(q*185.);float seed=cell3(cell+s0+float(i));
   float fleck=(1.-smoothstep(.08,.34,length(fract(q*185.)-.5)))*smoothstep(.73,.98,seed);
   float run=length(o.xz+vec2(.002*rag,.004*sin(o.y*95.+s0)));
   float drip=(1.-smoothstep(.001,.004,run))*smoothstep(.0,1.,-o.y/R)*(1.-smoothstep(.8,1.36,-o.y/R));
   in_=max(in_,max(drip,fleck*(1.-smoothstep(.8,1.55,e))));
  }
  float skinHit=slot==0u?1.:0.;
  vec3 red=mix(vec3(.10,.002,.004),vec3(.38,.012,.014),smoothstep(.08,.7,e));
  vec3 soaked=mix(a*vec3(.46,.045,.035)+red*.23,red,.6*skinHit+.28);
  a=mix(a,soaked,in_);rough=mix(rough,mix(.41,.23,skinHit),in_);
  shine=mix(shine,.39,in_);sheen*=1.-in_;through*=1.-in_;glow*=1.-in_;
  if(w.w>0.){
   // Fray the fabric along its weave. Bare skin keeps the smaller rim.
   float weave=sin(q.y*890.+s0)*cos(q.x*730.+q.z*530.);
   float snag=(1.-skinHit)*smoothstep(.006,.011,r)*(1.-smoothstep(.012,.029,r));
   a=mix(a,second*.76,snag*smoothstep(.12,.63,weave+rag)*.68);
   float edge=r+rag*.006+snag*.003*weave;
   float hole=1.-smoothstep(.005,.009,edge);
   float rim=smoothstep(.004,.009,edge)*(1.-smoothstep(.010,.016,edge));
   a=mix(a,vec3(.36,.012,.008),rim*.64);
   a=mix(a,vec3(.009,.0007,.001),hole);
   rough=mix(rough,.18,rim);shine+=.32*rim;ao*=1.-.7*hole;
   // Not a hole but a crater: cloth and skin are gone from it.
   if(torn_>0&&R>.030){float wide_=R*(torn_>1?.74:.46),e1=r/wide_+rag*.42;if(e1<1.06){vec3 fn=n;float fr=rough,fs=shine;vec3 c_=flesh(q,e1,torn_>1&&R>.045?1.:0.,fn,fr,fs);float in1=1.-smoothstep(.96,1.05,e1);a=mix(a,c_,in1);n=normalize(mix(n,fn,in1));rough=mix(rough,fr,in1);shine=mix(shine,fs,in1);sheen*=1.-in1;ao*=mix(1.,.62+.38*e1,in1);}
    else if(skinHit<.5)a*=mix(.35,1.,smoothstep(1.06,1.24,e1));}
  }
 }
 if(seamWeight<0.){ // the end of what is left
  vec3 face_=normalize(cross(dFdx(pos),dFdy(pos)));n=dot(face_,v)<0.?-face_:face_;flat_=n;float e=1.+seamWeight*2.;sheen=0.;through=0.;glow=0.;ao=.85;a=flesh(pos+eye*0.+q*.3,clamp(e*1.02,0.,1.),1.,n,rough,shine);
 }else if(seamWeight<.44){
  float edge=seamWeight+.08*(cell3(floor(q*165.))-.5);
  a=mix(vec3(.085,.003,.004),a*vec3(.46,.08,.06),smoothstep(.02,.18,edge))*(1.-smoothstep(.18,.42,edge))+a*smoothstep(.18,.42,edge);
 }
 if(dot(n,v)<.04)n=normalize(n+v*(.05-dot(n,v)));
 float shut=ao*mix(.80,1.,smoothstep(0.,.5,q.y));
 vec3 l=sun,key=sunlight();float lit=dot(n,l),vis=lightAt(eye+pos,flat_,dot(flat_,l)),nl=max(0.,lit);
 // Skin lets light round the corner, the red furthest.
 vec3 wrap=through>0.?vec3(max(0.,(lit+.36)/1.36),max(0.,(lit+.11)/1.11),max(0.,(lit+.05)/1.05)):vec3(nl);
 vec3 c=key*vis*a*.42*mix(vec3(nl),wrap,through)*mix(1.,shut,.35);
 float up=.5+.5*n.y;vec3 ambient=mix(vec3(.20,.175,.15),vec3(.47,.55,.66),up)*skyLight()*open*shut;if(through>0.)ambient=mix(ambient,ambient*vec3(1.15,.97,.92),1.-shut);c+=a*ambient;
 // Diffuse bounce from the sky keeps shaded skin legible. Scale with
 // daylight and occlusion so the face still goes dark at night.
 if(emotion.w>.5&&(slot==0u||slot==7u)){
  float bounce=1.-smoothstep(.025,.28,dot(skin,vec3(.30,.59,.11)));
  c+=a*skyLight()*open*shut*(.065+.56*bounce)*(.5+.5*up)*through;
 }
 vec3 h=normalize(l+v);float nh=max(0.,dot(n,h)),nv=clamp(dot(n,v),.04,1.);
 // A head-on dot product can round above 1. Keep the fractional rim
 // power finite so a single sample cannot contaminate the bloom buffer.
 if(slot==1u||slot==13u){ // two bands of light across the strands
  vec3 t=normalize(flow+n*(n3(vec3(atan(q.z,q.x+.045)*12.,q.y*6.,s0))-.5)*.30);float th=dot(t,h),sn=sqrt(max(0.,1.-th*th)),dir=smoothstep(-1.,0.,th);c+=key*vis*(nl*.7+.3*max(0.,lit+.3))*dir*(vec3(.10)*pow(sn,90.)+(a*1.6+.01)*pow(sn,22.))*shut;c+=a*skyLight()*open*.35*sq(1.-abs(dot(t,v)))*up*shut;
 }else{
  c+=key*vis*nl*pow(nh,mix(70.,7.,rough))*mix(.30,.012,rough)*(.35+shine)*shut;if(through>0.)c+=key*vis*nl*.045*pow(nh,34.)*shut;
  c+=air(reflect(-v,n))*(.02+.9*fifth(1.-nv)*(1.-rough))*open*(.2+shine)*shut;
 }
 if(slot==14u){vec3 to_=reflect(-v,n);float sky_=smoothstep(-.15,.55,to_.y);c=c*.20+air(to_)*vec3(.95,.97,1.)*mix(.05,.80,sky_*sky_)*open*mix(.5,1.,shut)+key*vis*pow(max(0.,dot(to_,l)),22.)*1.5+a*(1.-open)*.25;}
 if(wet>0.){c+=key*vis*pow(nh,420.)*2.2;c+=skyLight()*open*.55*smoothstep(.955,.985,dot(reflect(-v,n),normalize(vec3(.35,.80,.25)+v*.9)));}
 c+=(sheen*(.35+a*1.6)+.05*through)*pow(1.-nv,2.5)*skyLight()*open*shut;c+=a*glow*.10*skyLight()*open;
 // Rooms are lit; nobody indoors is a silhouette.
 c+=a*(1.-open)*vec3(.40,.36,.31)*(.55+.45*up)*shut;if(slot==12u)c+=a*.5;
 for(int j=0;j<32;j+=2){vec4 lamp=lamps[j];if(lamp.w==0.)break;vec3 ray=lamp.xyz-eye-pos;float d2=dot(ray,ray),reach=lamps[j+1].w>1.5?168.:lamps[j+1].w>.5?70.:36.;if(d2>=reach)continue;
  ray*=inversesqrt(max(.0001,d2));float gain=lamp.w*(1.+skyState.w*2.2)*sq(1.-d2/reach)/(.8+.47*d2);c+=lamps[j+1].rgb*lamps[j+1].rgb*gain*a*(max(0.,dot(n,ray))*.9+.06+glow*1.6*max(0.,dot(v,ray)))*mix(1.,shut,.5);}
 for(int j=0;j<4;j++){vec3 ray=flashes[j].xyz-eye-pos;float d2=dot(ray,ray);ray*=inversesqrt(max(.0001,d2));c+=vec3(1.,.47,.16)*min(1.6,max(0.,flashes[j].w)/(1.4+d2))*a*(.12+.88*max(0.,dot(n,ray)));}
 result=vec4(haze(c,v,d),clear_);
}
)GLSL";
static U vao,vbo,ebo,people,roll,shader,shadowShader;static U* rolls;static float reaching[levels]={6.5f,19,52,1e9f};
static int drawn,triangles;static bool missing;
static bool prepareGpu(){
 using namespace Render::GPU;if(shader&&shadowShader)return true;if(missing)return false;
 if(!build()){missing=true;if(isTest)fail("people.bin is missing");return false;}
 shadowShader=program("People shadows",figureVS,"void main(){}","#define SUN_PASS 1\n");shader=program("People",figureVS,figureFS,"","",shadowing);
 if(!shader||!shadowShader){if(isTest)fail("people program");return false;}
 for(int s=0;s<2;s++){UseProgram(s?shadowShader:shader);for(int w=0;w<2;w++)for(int k=0;k<4;k++){const V r=rest[w][k<2?ForeL+k:ShinL+k-2];Uniform3f(70+w*4+k,r.x,r.y,r.z);}}UseProgram(0);
 GenVertexArrays(1,&vao);GenBuffers(1,&vbo);GenBuffers(1,&ebo);GenBuffers(1,&people);GenBuffers(1,&roll);
 BindVertexArray(vao);BindBuffer(ARRAY,vbo);BufferData(ARRAY,size_t(nv)*sizeof(Vert),verts,0x88e4);
 EnableVertexAttribArray(0);VertexAttribPointer(0,3,0x1402,0,sizeof(Vert),nullptr);EnableVertexAttribArray(1);VertexAttribPointer(1,2,0x1402,1,sizeof(Vert),(void*)8);
 EnableVertexAttribArray(2);VertexAttribIPointer(2,1,UINT32,sizeof(Vert),(void*)12);EnableVertexAttribArray(3);VertexAttribPointer(3,4,0x1401,1,sizeof(Vert),(void*)16);
 BindBuffer(ELEMENTS,ebo);BufferData(ELEMENTS,size_t(ni)*4,order,0x88e4);BindVertexArray(0);
 sent=make<Entry>(most);rolls=make<U>(most*40);return true;
}
struct Batch {Range part;int first,n;};static Batch batches[3][2*levels*pieces];static int nb[3];
static V packedEye{1e9f,0,0};static int packedCount=-1,packedTotal=-1;
// One list for the picture and one, of those near enough to cast a shadow worth
// having, for the sun. Everyone wearing the same thing is one draw.
static void pack(V eye){
 using namespace Render::GPU;
 static B lod[most];int fill=0;nb[0]=nb[1]=nb[2]=0;
 for(int i=0;i<count;i++){applyFace(seen[i].look);V d=seen[i].foot+V{0,1,0}-eye;const float l=len(d)/(seen[i].thing?mx(1,seen[i].look.tall):1);seen[i].sort=l;lod[i]=l<reaching[0]?0:l<reaching[1]?1:l<reaching[2]?2:3;}
 parallel(count,16,[](int from,int to){for(int i=from;i<to;i++)solve(seen[i],sent[i],packedEye);});
 for(int pass=0;pass<3;pass++){ // what is solid, what shades, and what is seen through
  static int n[2*levels][pieces];memset(n,0,sizeof n);
  for(int turn=0;turn<2;turn++){
   for(int i=0;i<count;i++){if((pass==1&&seen[i].sort>=70)||((seen[i].look.wear&Blur)!=0)!=(pass==2))continue;const int l=pass==1?mn(levels-1,lod[i]+1):lod[i],w=seen[i].look.woman>.5f,g=w*levels+l;const int thing=seen[i].thing;for(Kit k=thing?Kit(1):seen[i].look.kit;k;k&=k-1){const int p=thing?thing:uint64_t(k)?__builtin_ctzll(uint64_t(k)):64+__builtin_ctzll(uint64_t(k>>64));if(!parts[w][l][p].count)continue;if(!turn)++n[g][p];else if(n[g][p]>=0)rolls[n[g][p]++]=U(i);}}
   if(!turn)for(int g=0;g<2*levels;g++)for(int p=0;p<pieces;p++){const int m=n[g][p];n[g][p]=fill;if(!m)continue;if(fill+m>most*40){n[g][p]=-1;continue;}batches[pass][nb[pass]++]={parts[g/levels][g%levels][p],fill,m};fill+=m;}}
 }
 BindBuffer(0x90d2,people);BufferData(0x90d2,size_t(count)*sizeof(Entry),sent,STREAM);BindBuffer(0x90d2,roll);BufferData(0x90d2,size_t(fill)*4,rolls,STREAM);
 packedCount=count;packedTotal=total;
}
static void flush(V eye,bool shadow,bool sheer=false){
 if(!count||!prepareGpu())return;using namespace Render::GPU;
 if(packedCount!=count||packedTotal!=total||len(packedEye-eye)>1e-4f){packedEye=eye;pack(eye);}
 BindVertexArray(vao);BindBufferBase(0x90d2,6,people);BindBufferBase(0x90d2,7,roll);UseProgram(shadow?shadowShader:shader);Disable(CULL);const int p=sheer?2:shadow;if(sheer&&!nb[2]){Enable(CULL);BindVertexArray(boxVao);return;}if(!shadow&&!sheer){drawn=count;triangles=0;}
 for(int i=0;i<nb[p];i++){auto& b=batches[p][i];Uniform1f(60,float(b.first));DrawElementsInstanced(TRIS,int(b.part.count),UINT32,(const void*)(size_t(b.part.first)*4),b.n);if(!shadow)triangles+=int(b.part.count)/3*b.n;}
 Enable(CULL);BindBufferBase(0x90d2,6,0);BindBufferBase(0x90d2,7,0);BindVertexArray(shadow?boxVao:0);
}
static void begin(){count=limpN=0;refreshFaces();}
// Whoever was added last hangs as loose as this.
static void slack(const Limp& l){if(count&&limpN<most){limps[limpN]=l;seen[count-1].limp=limps+limpN++;}}
}
