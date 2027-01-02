// Movements made on the Moves page of Breakwater Studio: a few key poses on a line
// of time, in moves.bin, and everything in between. The same sums as moves.mjs in
// Studio, so what was made there is what is seen here. A key says where the hips,
// hands and feet are, so a hand can be put on something real instead.
namespace Moves {
namespace F=Figures;using F::Stance;using F::Axes;
enum Channel:U {Hip,Lean,Twist,Sway,Turn,Shift,Yaw,Nod,Cock,Feet,FootX=0,FootY,FootZ,FootP,FootT,FootO,perFoot,Hands=Feet+2*perFoot,HandX=0,HandY,HandZ,HandE,HandP,HandC,HandW,HandS,perHand,Face=Hands+2*perHand,width=Face+7};
enum Kind:U {Loop,Walk,Once,Scrub};enum Part:U {All,Arms,Legs};
struct Row {char name[24];U kind,part,first,n,pinned;float seconds,ground,drag;U spare[2];};static_assert(sizeof(Row)==64);
struct Key {float t,soft,v[width];};static_assert(sizeof(Key)==184);
constexpr int most=120;static Row* row;static Key* key;static int count;static bool tried;
static bool build(){
 if(row||tried)return row!=nullptr;tried=true;H f=openf("moves.bin");if(!valid(f))return false;U h[4];int n=0;
 bool ok=get(f,h,16)&&h[0]==0x45564f4du&&h[1]==1&&h[2]&&h[2]<=U(most)&&h[3]==width;Row* r=nullptr;
 if(ok){r=make<Row>(h[2]);ok=get(f,r,h[2]*64);for(U i=0;ok&&i<h[2];i++){r[i].name[23]=0;ok=r[i].n&&r[i].n<=32&&r[i].first==U(n)&&r[i].kind<4&&r[i].part<3&&r[i].seconds>=.1f;n+=int(r[i].n);}}
 if(ok){key=make<Key>(n);ok=get(f,key,U(n)*sizeof(Key));}closef(f);if(!ok){if(isTest)fail("moves.bin does not match this game");return false;}
 row=r;count=int(h[2]);logline("MOVES %d movements, %d key poses",count,n);return true;
}
static int find(const char* name){if(build())for(int i=0;i<count;i++)if(!strcmp(row[i].name,name))return i;return -1;}
// Where a move is looked up by name once only.
struct Named {const char* name;int at=-2;int get(){if(at==-2)at=find(name);return at;}};
static Named escapeRun{"Panic run"},coverPose{"Take cover"},flinch{"Flinch"},fallBrace{"Brace for fall"};
static Named guard{"Guard arm"},shield{"Duck and shield"},rest{"Catch breath"},signalHelp{"Signal help"},hobble{"Hobble"};
static Named juggle{"Juggle"},mascotWave{"Mascot wave"},swordFight{"Sword fight"},lassoSpin{"Lasso"},robotDance{"Robot dance"},playHorn{"Play horn"},beatDrum{"Beat drum"};
static Named liftCasualty{"Lift casualty"},supported{"In rescuers arms"};
static Named limp{"Limp"},shove{"Shove"},climb{"Climb a ladder"},saw{"Use the saw"},treat{"Kneel and treat"};
// One number at `t`: a curve through the keys that never swings past one.
static float curve(const Row& m,U c,float t){
 const Key* k=key+m.first;const int n=int(m.n);const bool round_=m.kind<=Walk;if(n==1)return k[0].v[c];if(round_)t-=fl(t);else t=clamp(t,0,1);
 int i=n-1;while(i>=0&&k[i].t>t)i--;if(!round_&&(i<0||i>=n-1))return k[i<0?0:n-1].v[c];
 struct At {float t,v,soft;};auto at=[&](int j){if(round_){const int turns=j<0?-1:j>=n?1:0,w=j-turns*n;return At{k[w].t+turns,k[w].v[c],k[w].soft};}const int w=j<0?0:j>=n?n-1:j;return At{k[w].t,k[w].v[c],j<0||j>=n?0:k[w].soft};};
 const At a=at(i-1),b=at(i),d=at(i+1),e=at(i+2);const float h=d.t-b.t;
 auto slope=[](At p,At q,At r){const float u=q.t-p.t,v=r.t-q.t;if(u<=0||v<=0)return 0.f;const float x=(q.v-p.v)/u,y=(r.v-q.v)/v;return x*y<=0?0.f:q.soft*3*(u+v)/((2*v+u)/x+(v+2*u)/y);};
 const float s0=slope(a,b,d),s1=slope(b,d,e),w=(t-b.t)/h,w2=w*w,w3=w2*w;return b.v*(2*w3-3*w2+1)+s0*h*(w3-2*w2+w)+d.v*(3*w2-2*w3)+s1*h*(w3-w2);
}
static void numbers(const Row& m,float t,float* o){
 for(U c=0;c<width;c++){float lag=0;if(c>=Hands&&c<Face)lag=m.pinned>>((c-Hands)/perHand)&1?0.f:.055f;else if(c>=Yaw&&c<=Cock)lag=.035f;else if(c==Twist)lag=.02f;o[c]=curve(m,c,lag>0?t-lag*m.drag/m.seconds:t);}
}
// Hips, waist and chest, as F::place has them: what the arms hang from.
static void chestOf(const Stance& s,bool woman,V& at,Axes& m){
 const auto& R=F::rest[woman];const Axes root={{1,0,0},{0,1,0},{0,0,1}};const float lean=-s.lean;const Axes hips=F::about(F::about(F::about(root,2,lean*.35f),0,s.sway),1,s.hips);
 const V p=V{0,R[F::Pelvis].y-s.sink,s.shift};const Axes waist=F::about(F::about(F::about(hips,1,s.twist*.4f-s.hips*.8f),0,-s.sway*.9f),2,lean*.30f);m=F::about(F::about(F::about(waist,1,s.twist*.6f-s.hips*.9f),0,-s.sway*.5f),2,lean*.35f);
 at=p+hips.turn(R[F::Waist]-R[F::Pelvis])+waist.turn(R[F::Chest]-R[F::Waist]);
}
// A place over the ground (ahead, up, right; in metres of somebody 1.75 m tall) as the body sees it.
static V fromGround(const Stance& s,bool woman,int i,V p){V at;Axes m;chestOf(s,woman,at,m);const V d=p-at;V q=V{dot(d,m.x),dot(d,m.y),dot(d,m.z)}+F::rest[woman][F::Chest];if(!i)q.z=-q.z;return q;}
struct Pins {U hand=0,foot=0;V h[2],f[2];}; // bits: which are held to something
static Stance pose(const float* p,const Row& m,bool woman,const Pins* pins=nullptr){
 Stance s;s.sink=F::hipHigh-p[Hip];s.lean=p[Lean];s.twist=p[Twist];s.sway=p[Sway];s.hips=p[Turn];s.shift=p[Shift];s.yaw=p[Yaw];s.nod=p[Nod];s.cock=p[Cock];
 s.mouth=p[Face];s.smile=p[Face+1];s.brow=p[Face+2];s.slant=p[Face+3];s.gaze=p[Face+4];s.above=p[Face+5];s.lids=p[Face+6];
 for(int i=0;i<2;i++){
  const float o=i?1.f:-1.f;const float* q=p+Feet+i*perFoot;const float* g=p+Hands+i*perHand;V f={q[FootX],q[FootY],q[FootZ]};if(pins&&pins->foot>>i&1)f=pins->f[i];
  const float down=mx(.12f,p[Hip]-f.y),side=f.z-.088f-o*p[Shift];F::leg(s,i,f.x,p[Hip]-mn(F::stretch+.005f,__builtin_sqrtf(down*down+side*side)),p[Hip],q[FootP],q[FootT]);s.splay[i]=atan2f(side,down);s.out[i]=q[FootO];
  V to={g[HandX],g[HandY],g[HandZ]};if(pins&&pins->hand>>i&1)to=fromGround(s,woman,i,pins->h[i]);else if(m.pinned>>i&1)to=fromGround(s,woman,i,{to.x,to.y,o*to.z});
  F::reach(s,i,to,g[HandE],g[HandP],g[HandC]);s.wrist[i]=g[HandW];s.shrug[i]=g[HandS];
 }
 return s;
}
// The other way about: right for left.
static void mirror(float* p){
 for(U c=0;c<perFoot;c++){const float a=p[Feet+c];p[Feet+c]=p[Feet+perFoot+c];p[Feet+perFoot+c]=a;}for(U c=0;c<perHand;c++){const float a=p[Hands+c];p[Hands+c]=p[Hands+perHand+c];p[Hands+perHand+c]=a;}
 p[Twist]=-p[Twist];p[Sway]=-p[Sway];p[Turn]=-p[Turn];p[Shift]=-p[Shift];p[Yaw]=-p[Yaw];p[Cock]=-p[Cock];p[Face+4]=-p[Face+4];
}
// `t` runs from 0 to 1 over the movement. False when the file has no such movement.
static bool take(int move,float t,bool woman,Stance& out,const Pins* pins=nullptr,bool flip=false){
 if(move<0||!row)return false;float p[width];numbers(row[move],t,p);if(flip)mirror(p);out=pose(p,row[move],woman,pins);return true;
}
static float seconds(int move){return move<0||!row?1.f:row[move].seconds;}
// Lay part of one pose over another: the legs go on walking while the arms do something else.
static void over(Stance& s,const Stance& a,Part part,float w){
 if(w<=0)return;const Stance m=F::mix(s,a,w);if(part==All){s=m;return;}
 if(part==Arms){for(int i=0;i<2;i++){s.arm[i]=m.arm[i];s.bend[i]=m.bend[i];s.wide[i]=m.wide[i];s.cross[i]=m.cross[i];s.curl[i]=m.curl[i];s.palm[i]=m.palm[i];s.wrist[i]=m.wrist[i];s.shrug[i]=m.shrug[i];}
  s.lean=m.lean;s.twist=m.twist;s.yaw=m.yaw;s.nod=m.nod;s.cock=m.cock;s.mouth=m.mouth;s.smile=m.smile;s.brow=m.brow;s.slant=m.slant;s.gaze=m.gaze;s.above=m.above;s.lids=m.lids;s.twistFace=m.twistFace;s.clench=m.clench;return;}
 for(int i=0;i<2;i++){s.thigh[i]=m.thigh[i];s.knee[i]=m.knee[i];s.foot[i]=m.foot[i];s.toe[i]=m.toe[i];s.splay[i]=m.splay[i];s.out[i]=m.out[i];}s.sink=m.sink;s.hips=m.hips;s.shift=m.shift;s.sway=m.sway;
}
static void play(Stance& s,int move,float t,bool woman,float w=1,const Pins* pins=nullptr,bool flip=false){Stance a;if(w>0&&take(move,t,woman,a,pins,flip))over(s,a,Part(row[move].part),w);}
// Answers for Studio to compare its own with: --map --map-moves
static void check(){
 if(!build()){fail("There is no moves.bin");return;}
 for(int i=0;i<count;i++)for(int w=0;w<2;w++)for(int k=0;k<4;k++){Stance s;take(i,k*.27f+.03f,w,s,nullptr,k==3);F::Seen q{{0,0,0},{1,0,0},{0,1,0},{},s,1,0,nullptr,{},0};q.look.woman=float(w);V at[F::bones];Axes t[F::bones],d[F::bones];F::place(q,{},at,t,d);
  logline("MOVE %s|%d|%d|%.4f %.4f %.4f|%.4f %.4f %.4f|%.4f %.4f %.4f|%.4f %.4f %.4f|%.4f %.4f %.4f",row[i].name,w,k,at[F::Head].x,at[F::Head].y,at[F::Head].z,at[F::HandL].x,at[F::HandL].y,at[F::HandL].z,at[F::HandR].x,at[F::HandR].y,at[F::HandR].z,at[F::FootL].x,at[F::FootL].y,at[F::FootL].z,at[F::ToeR].x,at[F::ToeR].y,at[F::ToeR].z);}
}
}
