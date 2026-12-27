// What a hit does. The shot is followed to the very part of the body it meets, in
// the pose that body is in, and stays there: a hole and a stain on that spot of the
// skin or the cloth. An arm that is hit hangs and swings from the shoulder while the
// rest of them runs; a leg gives way, and then they limp, or crawl; the head or a
// second one in the chest and all of them goes. They lose blood until somebody sees
// to them. Included by crowd.inc. Children are never hit.
static bool spared(const F::Look& l){return l.tall<.82f;}
static B sideOf(int limb){return B((limb-F::UpperL)&1);}
static void addWound(F::Look& l,V at,float size,bool hole){
 int k=0;for(int i=0;i<4;i++){if(l.wound[i][3]==0){k=i;break;}if(ab(l.wound[i][3])<ab(l.wound[k][3]))k=i;}
 l.wound[k][0]=at.x;l.wound[k][1]=at.y;l.wound[k][2]=at.z;l.wound[k][3]=hole?size:-size;
}
// Knocked about in a crash or a fall: grazes and cuts, wherever they happen to be.
static void bruise(F::Look& l,U seed,int n){
 if(spared(l)||!F::build())return;static constexpr U parts_[]={F::HeadA,F::HeadA,F::Trousers,F::Jumper,F::Jumper,F::BareLegs};
 for(int i=0;i<n;i++){const U h=Phys::mix(seed+U(i)*131u);const auto& a=F::parts[l.woman>.5f][0][parts_[h%6]];if(!a.count)continue;V p{};for(U k=0;k<12;k++){const auto& v=F::verts[F::order[a.first+Phys::mix(h+k*7u)%a.count]];p=V{v.p[0]/16000.f,v.p[1]/16000.f,v.p[2]/16000.f};if(p.x>-.02f&&p.y>.25f)break;}addWound(l,p,.030f+.035f*rnd(h+3),false);}
}
// From a place on the body as it stands now to the same place on the body as it was made.
static V restOf(const F::Seen& q,int limb,V at,V* out=nullptr){
 static constexpr U bone[]={F::Pelvis,F::Chest,F::Head,F::ArmL,F::ArmR,F::ForeL,F::ForeR,F::ThighL,F::ThighR,F::ShinL,F::ShinR};
 const U b=bone[limb];V pos[F::bones];F::Axes turn[F::bones],drawn[F::bones];F::place(q,at,pos,turn,drawn);const auto& m=drawn[b];const bool w=q.look.woman>.5f;const V d=-pos[b];auto back=[&](V a){return V{dot(a,m.x)/dot(m.x,m.x),dot(a,m.y)/dot(m.y,m.y),dot(a,m.z)/dot(m.z,m.z)};};V p=F::rest[w][b]+back(d);
 // On to the surface: the nearest point of whatever they have on there.
 float best=1e9f;const F::Vert* v=nullptr;for(int k=0;k<F::worn;k++){if(!(q.look.kit>>k&1)||k>=F::Phone)continue;const auto& a=F::parts[w][0][k];for(U i=0;i<a.count;i+=1){const auto& e=F::verts[F::order[a.first+i]];const V o=V{e.p[0]/16000.f,e.p[1]/16000.f,e.p[2]/16000.f}-p;const float l=dot(o,o);if(l<best){best=l;v=&e;}}}
 if(v&&best<.12f*.12f){const V o{v->p[0]/16000.f,v->p[1]/16000.f,v->p[2]/16000.f};p=p+(o-p)*.85f;}if(out)*out=at;return p;
}
struct Met {int limb;float t;V at;};
static F::Seen posed(const Soul& s,F::Limp& l){F::Seen q=posture(s);if(limp(s)){l=Dolls::shown(s.doll,1,1);q.limp=&l;}return q;}
// Which part of them the line from `from` along `d` meets first.
static Met meets(const Soul& s,V from,V d,float reach){
 Dolls::prepare();Met got={-1,reach,{}};float best=reach;V c[Dolls::ballN];float r[Dolls::ballN];
 if(limp(s))Dolls::ballsNow(Dolls::doll[s.doll-1],c,r);else{F::Spin spin[F::limbs];V hips;const auto q=posture(s);Dolls::posed(q,hips,spin);Dolls::ballsOf(q.look,hips,spin,c,r);}
 for(int i=0;i<Dolls::ballN;i++){const V o=c[i]-from;const float t=dot(o,d);if(t<.2f)continue;const V off=o-d*t;const float a=dot(off,off),R=r[i]+.012f;if(a>R*R)continue;const float at=t-__builtin_sqrtf(R*R-a);// Of two about as near, the one it goes through the middle of.
  if(at<reach&&at+.12f*a/(R*R)<best){best=at+.12f*a/(R*R);got={int(Dolls::build_[0].ball[i].part),at,from+d*at};}}
 return got;
}
static void runFrom(Soul& s,V threat,float speed){s.post=-1;s.pose=Stand;carry(s);s.threat=threat;s.fear=1;s.state=Flee;s.since=simTick;s.until=simTick+60*(10+U(8*rnd(s.seed+simTick)));s.speed=speed;++fled;}
static void dropAll(Soul& s){const F::Kit had=s.look.kit&(F::bit(F::Phone)|F::bit(F::Cup)|F::bit(F::Shopping)|F::bit(F::Basket)|F::bit(F::Paper)|F::bit(F::Snack)|F::bit(F::Clip)|F::bit(F::Broom));if(had)s.look.kit&=~had;}
static void wounded(Soul& s,const Met& m,V d){
 F::Limp l;const auto q=posed(s,l);addWound(s.look,restOf(q,m.limb,m.at+d*.01f),.030f,true);++struck;
 Stain::spray(m.at,d,3.6f,16,s.seed+simTick);Stain::spray(m.at,-d,1.5f,6,s.seed+simTick+91);
 // What goes through lands on whatever is behind them.
 if(Stain::much())for(float t=.35f;t<2.6f;t+=.07f){const V p=m.at+d*t;if(!overlap(p,{.02f,.02f,.02f}))continue;const V n=ab(d.x)>ab(d.z)?V{d.x>0?-1.f:1.f,0,0}:V{0,0,d.z>0?-1.f:1.f};Stain::put(p-d*.05f,n,.10f+.10f*rnd(s.seed+simTick+5),Stain::Splat);break;}
 const V push=d*2.6f+V{0,.25f,0};const bool lying=s.state==Down;dropAll(s);
 auto fall=[&](float force){if(!lying){throwDown(s,limp(s)?V{}:V{d.x,0,d.z}*1.2f,force);if(limp(s))for(auto& v:Dolls::doll[s.doll-1].v)v=s.f*s.pace;}if(limp(s))Dolls::hit(s.doll,m.at,push,.30f);};
 if(m.limb==F::Skull){s.dead=1;s.hurt=1;s.bleed=4;fall(9);if(limp(s))Dolls::doll[s.doll-1].tone=.05f;}
 else if(m.limb==F::Trunk||m.limb==F::Hips){const bool again=s.bleed>=3;s.bleed=3;s.hurt=1;if(again)s.dead=1;fall(9);if(m.limb==F::Trunk&&limp(s))Dolls::doll[s.doll-1].tone*=again?.1f:.6f;}
 else if(m.limb<=F::LowerR){const int i=sideOf(m.limb);s.armOff|=B(1<<i);s.bleed=mx(s.bleed,1);s.armV[i][0]+=dot(d,s.f)*9;s.armV[i][1]+=4;if(lying)fall(0);else if(!s.unit&&s.state!=Fall&&s.state!=Rise&&s.state!=Crawl)runFrom(s,m.at-d*8.f,3.2f+rnd(s.seed+3));}
 else{const int i=sideOf(m.limb);const bool both=(s.legOff|1<<i)==3,again=s.legOff>>i&1;s.legOff|=B(1<<i);s.bleed=mx(s.bleed,m.limb<=F::LegR||both?2:1);if(both||again||m.limb<=F::LegR)s.lame=1;s.fear=1;s.threat=m.at-d*8.f;
  if(s.state==Crawl){s.state=Down;s.hurt=1;s.doll=0;s.tilt=1;}else fall(2);if(limp(s)&&!lying){auto& q_=Dolls::doll[s.doll-1];q_.v[F::CalfL+i]-=s.f*1.8f;q_.tone=.9f;}s.until=simTick+60*(2+U(2*rnd(s.seed+simTick)));}
 if(s.bleed>2)s.until=simTick+60*200;
}
// Losing blood: it falls from them as they go and gathers under them where they lie.
static void bleeding(Soul& s){
 if(!s.bleed||s.carried||s.part==99)return;const float rate[]={0,.010f,.022f,.016f,.03f};if(!s.dead){s.lost+=rate[s.bleed]/60;
  if(s.lost>1&&!s.hurt&&s.state!=Rise){if(s.state==Crawl){s.state=Down;s.doll=0;s.tilt=1;s.since=simTick;}else throwDown(s,s.f*.4f,0);s.hurt=1;s.until=simTick+60*200;}
  if(s.lost>1.9f&&s.state==Down){s.dead=1;}}
 for(auto& w:s.look.wound)if(w[3]>0&&w[3]<.085f+.03f*s.bleed)w[3]+=.0016f/60*(4+6*s.bleed);
 if(Stain::much()<1||away(s.p)>60)return;const bool down=s.state==Down&&(!limp(s)||Dolls::doll[s.doll-1].quiet>6||Dolls::doll[s.doll-1].asleep);
 if(down){if((simTick+s.seed)%20==0){auto* m=Stain::poolOf(s.key);const float want=Stain::much()>1?mn(.62f,.12f+.05f*(simTick-s.since)/60.f*(.4f+.3f*s.bleed)):mn(.24f,.10f+.02f*(simTick-s.since)/60.f);if(m&&flat2(m->p-s.p)<1.2f){m->want=mx(m->want,want);m->born=mx(m->born,float(simTick)/60-30);}
   else{V p=s.p;if(limp(s)){const auto& d=Dolls::doll[s.doll-1];int limb=F::Trunk;if(s.legOff&&s.bleed<3)limb=s.legOff&1?F::LegL:F::LegR;else if(s.armOff&&s.bleed<3)limb=s.armOff&1?F::LowerL:F::LowerR;else if(s.dead&&s.bleed==4)limb=F::Skull;p=d.p[limb];}const float y=groundY(p+V{0,.12f,0},.9f);if(y>-900)Stain::put({p.x,y,p.z},{0,1,0},.03f,Stain::Pool,s.key,want);}}return;}
 const U every=s.state==Crawl?22:s.bleed>1?16:34;if((simTick+s.seed)%every==0&&s.state!=Fall&&s.state!=Rise){const V r={-s.f.z,0,s.f.x};const float side=(s.armOff&1||s.legOff&1)?-.22f:.22f;V p=s.p+r*(side+.10f*(rnd(s.seed+simTick)-.5f));const float y=groundY(p+V{0,.3f,0},.7f);if(y>-900)Stain::put({p.x,y,p.z},{0,1,0},s.state==Crawl?.10f+.05f*rnd(simTick):.018f+.035f*rnd(simTick+s.seed),s.state==Crawl?Stain::Splat:Stain::Dot);}
}
// Somebody has seen to them.
static void bandaged(Soul& s){s.bleed=0;s.lost=mn(s.lost,.5f);if(s.look.wound[0][3]!=0)s.look.kit|=F::bit(F::Bandage);}
static void crawling(Soul& s){
 V d=s.p-s.threat;d.y=0;const V want=level(level(d)+s.go*.5f);if(limp(s)){Dolls::keep(s.doll);Dolls::doll[s.doll-1].asleep=true;s.loose-=1/50.f;if(s.loose<=0){Dolls::drop(s.doll);s.doll=0;}s.pace=0;return;}s.doll=0;
 const float heave=.5f+.5f*sinf(s.stride*2);const bool goes=simTick-s.since<60*26&&dot(d,d)<30*30;if(!goes||!steer(s,want,.16f+.42f*heave)){if(!goes||simTick-s.since>60*8){s.state=Down;s.hurt=1;s.tilt=1;s.since=simTick;s.until=simTick+60*200;s.prone=true;}s.pace=0;}else s.stride+=.030f+.012f*heave;footing(s);
}
// ---- How it looks -------------------------------------------------------------
// The arm that is hit: a weight on a weight, hung from the shoulder of whoever carries it.
static void hang(Soul& s,F::Stance& k,float dt){
 dt=clamp(dt,0,.05f);const float push=dt>0?clamp((s.pace-s.paceWas)*60,-9,9):0;s.paceWas=s.pace;const float bob=s.pace>.1f?s.pace*sinf(s.stride*2)*5.5f:0;
 for(int i=0;i<2;i++)if(s.armOff>>i&1){auto &a=s.armA[i],&v=s.armV[i];const int n=3;const float h=dt/n,lean=-k.lean*.9f;
  for(int j=0;j<n;j++){const float g0=a[0]-lean;v[0]+=(-26*sinf(g0)-push*2.2f+bob-v[0]*2.6f+3.f*(a[1]))*h;v[1]+=(-34*sinf(g0+a[1])-v[0]*1.2f+bob*1.4f-v[1]*3.0f)*h;a[0]+=v[0]*h;a[1]+=v[1]*h;if(a[1]<.04f){a[1]=.04f;v[1]=mx(0,-v[1]*.2f);}if(a[1]>1.9f){a[1]=1.9f;v[1]=mn(0,v[1]);}a[0]=clamp(a[0],-1.1f,1.5f);}
  k.arm[i]=a[0];k.bend[i]=a[1];k.wide[i]=.05f+.05f*sinf(s.stride);k.cross[i]=0;k.palm[i]=.1f;k.wrist[i]=0;k.curl[i]=.55f;k.shrug[i]=-.10f;
  // The other hand goes to it.
  if(!(s.armOff>>(1-i)&1)&&s.state!=Crawl&&s.pace<4)F::reach(k,1-i,{.17f,1.215f,-.165f},.35f,.2f,.75f);k.cock+=(i?1:-1)*.10f;k.sway+=(i?1:-1)*.05f;}
}
static void lamely(Soul& s,F::Stance& k){ // on one good leg
 if(!s.legOff)return;const bool left=s.legOff&1;const float t=s.stride/6.2831853f;Moves::play(k,Moves::limp.get(),t-fl(t),s.look.woman>.5f,1,nullptr,left);
}
// Flat out on their front, dragging themselves along by the elbows.
static F::Stance crawlPose(const Soul& s,float t,V& p,V& f,V& up){
 using namespace F;Stance k;const float u=s.stride,a=-1.44f,c=cosf(a),n=sinf(a),tall=s.look.tall;const V g=s.f;up={-g.x*n,c,-g.z*n};f={g.x*c,n,g.z*c};
 for(int i=0;i<2;i++){const float w=sinf(u+i*3.14159f),lift=mx(0,cosf(u+i*3.14159f));if(s.armOff>>i&1){k.arm[i]=.1f;k.bend[i]=.2f;k.wide[i]=.25f;}else reach(k,i,{.16f-.07f*lift,1.52f+.20f*w,.24f},1.1f,1.3f,.3f);
  const bool off=s.legOff>>i&1;k.thigh[i]=off?-.02f:.15f+.45f*mx(0,w);k.knee[i]=off?.06f:.25f+1.0f*mx(0,w);k.splay[i]=off?.08f:.12f+.42f*mx(0,w);k.foot[i]=-1.0f;k.out[i]=off?.5f:.8f;}
 k.nod=-.55f-.10f*sinf(u*2);k.lean=-.16f;k.twist=.16f*sinf(u);k.sway=.10f*sinf(u);p=p+V{0,(.155f)*tall,0}-up*((.965f-k.sink)*tall);feel(k,Hurt,t,s.seed);feel(k,Straining,t,s.seed,.6f);k.lids=.1f;return k;
}
