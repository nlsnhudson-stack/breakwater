// Entertainers at their posts. What they do goes by what they wear, each with its own
// movement from Studio; what flies about by itself is drawn here in time with the hands.
static Moves::Named& turnOf(U job){switch(job){case F::Clown:return Moves::juggle;case F::Pirate:return Moves::swordFight;case F::Cowboy:return Moves::lassoSpin;case F::Spaceman:return Moves::robotDance;case F::Bugler:return Moves::playHorn;case F::Drummer:return Moves::beatDrum;default:return Moves::mascotWave;}}
// Two who fight face each other half a movement apart; a band and a troupe keep time.
static float beatOf(const Soul& s,float t,int move){const float u=t/Moves::seconds(move);return s.job==F::Pirate?u+(s.go.x+.31f*s.go.z>0?.5f:0):s.job==F::Clown||s.job==F::Cowboy||s.job==F::Mascot?u+float(s.seed%97)/97:u;}
static F::Stance perform(const Soul& s,float t,F::Kit& held){
 F::Stance k=F::stand(t,s.seed);const int m=turnOf(s.job).get();Moves::play(k,m,beatOf(s,t,m),s.look.woman>.5f);
 if(s.job==F::Pirate)held|=F::bit(F::Cutlass);else if(s.job==F::Bugler)held|=F::bit(F::Trumpet);else if(s.job==F::Drummer)held|=F::bit(F::MarchDrum)|F::bit(F::Sticks);return k;
}
static V palmOf(const F::Seen& q,int i){static V at[F::bones];static F::Axes a[F::bones],d[F::bones];F::place(q,{},at,a,d);return at[F::HandL+i]+norm(q.f)*.085f+V{0,.045f,0};}
// Three balls: each is thrown every third beat, over to the other hand, and carried there.
static void actProps(const Soul& s,const F::Seen& q,float t){
 if(s.fade<1)return;const int m=turnOf(s.job).get();if(m<0)return;const float u=beatOf(s,t,m);
 if(s.job==F::Clown){
  const bool woman=s.look.woman>.5f;auto then=[&](float at,int i){F::Seen z=q;Moves::take(m,at,woman,z.stance);return palmOf(z,i);};
  const V from[2]={then(.875f,0),then(.375f,1)},to[2]={then(.5f,0),then(0,1)};const V now[2]={palmOf(q,0),palmOf(q,1)};
  static const U dye[]={0xe0342c,0xf2c02e,0x2f7fd8};const float beat=u*2-.75f;const int k=int(fl(beat));
  for(int b=0;b<3;b++){const int n=k-((k-b)%3+3)%3;const float since=beat-n;const int hand=n&1?0:1,other=1-hand;constexpr float fly=2.25f;V p;
   if(since<fly){const float w=since/fly;p=from[hand]+(to[other]-from[hand])*w+V{0,4*.40f*w*(1-w),0};}else p=now[other];
   U c[F::room]={};c[F::Trim]=dye[b];F::addObject(F::JuggleBall,p,q.f,{0,1,0},c);}
 }else if(s.job==F::Cowboy){const float a=u*6.2831853f;const V side=norm(cross(q.f,V{0,1,0})),d=q.f*cosf(a)+side*sinf(a);U c[F::room]={};c[F::Trim]=0xc9a46a;F::addObject(F::Lasso,palmOf(q,1)+V{0,.34f,0},d,norm(V{0,1,0}+d*.13f),c);}
}
// A balloon, or a bear somebody has won. Whoever runs for it lets go of the balloon.
static const U prizeDye[]={0xd8322c,0xf0b429,0x2a6fd0,0x2f9a5a,0xd8327a,0x1f8f97};
struct Adrift {V p,v;U dye,at;};static Adrift adrift[24];static int drifted;
static int treatOf(const Soul& s){if(s.part!=77||s.dropped)return 0;const U h=(s.seed>>9)%16;return spared(s.look)?h<6?1:h<9?2:0:h<1?1:h<3?2:0;}
static void prizeObject(int kind,U seed,V p,V f,V up){U c[F::room]={};const U d=prizeDye[(seed>>4)%6];c[F::Trim]=d;c[F::White]=0xf3eedf;c[F::Hat]=(seed>>7)&1?d:0xa8743c;c[F::Prop]=0x1b2228;F::addObject(kind==1?F::Balloon:F::ToyBear,p,f,up,c);}
static void prizePose(const Soul& s,F::Stance& k){const int w=treatOf(s);if(!w||s.state>=Startled&&s.state!=Board&&s.state!=AtPost&&s.state!=Gaze)return;const int j=s.seed>>8&1;if(w==1)F::reach(k,j,{.20f,1.12f,.20f},.35f,1.f,1.1f);else F::reach(k,j,{.20f,1.16f,.03f},.45f,.3f,.9f);}
static void prizeDraw(const Soul& s,const F::Seen& q,float t){
 const int w=treatOf(s);if(!w||s.fade<1||s.state>=Startled&&s.state!=Board&&s.state!=Gaze)return;const int j=s.seed>>8&1;const V p=palmOf(q,j)-V{0,.045f,0};
 if(w==1){const float a=.10f*sinf(t*1.1f+s.seed%19);prizeObject(1,s.seed,p,q.f,norm(V{0,1,0}-s.f*mn(.35f,.20f*s.pace)+V{-s.f.z,0,s.f.x}*a));}else prizeObject(2,s.seed,p+q.f*.05f+V{0,.05f,0},norm(q.f+V{.15f,0,0}),{0,1,0});
}
static void prizeStep(Soul& s){const int w=treatOf(s);if(!w||(s.state!=Startled&&s.state!=Flee&&s.state!=Down&&s.state!=Fall))return;s.dropped=1;if(w==1){auto& a=adrift[drifted++%24];a={s.p+V{0,1.1f,0},{s.v.x*.3f,.4f,s.v.z*.3f},s.seed,U(simTick)};}}
static void adriftStep(){for(auto& a:adrift)if(a.at){a.v+=V{.35f*sinf(simTick*.013f+a.dye%9)-a.v.x*.5f,(1.9f-a.v.y)*.8f,.35f*cosf(simTick*.011f+a.dye%7)-a.v.z*.5f}*(1/60.f);a.p+=a.v/60;if(U(simTick)-a.at>60*70)a.at=0;}}
static void adriftDraw(){for(auto& a:adrift)if(a.at){const V d=a.p-camera.eye;const float l=dot(d,d);if(l<170*170&&inView(d,1.3f,l))prizeObject(1,a.dye,a.p,{1,0,0},norm(V{a.v.x*.12f,1,a.v.z*.12f}));}}
// Arms busy, legs marching: somebody in the parade of Hudson Land.
static void marchPose(const Soul& s,F::Stance& k,float t,F::Kit& held){
 const int m=s.job==F::Clown||s.job==F::Spaceman||s.job==F::Pirate?Moves::mascotWave.get():turnOf(s.job).get();if(m<0)return;const float u=s.job==F::Bugler||s.job==F::Drummer?t/Moves::seconds(m):t/Moves::seconds(m)+float(s.seed%97)/97;F::Stance a=k;if(Moves::take(m,u-fl(u),s.look.woman>.5f,a))Moves::over(k,a,Moves::Arms,1);
 if(s.job==F::Bugler)held|=F::bit(F::Trumpet);else if(s.job==F::Drummer)held|=F::bit(F::MarchDrum)|F::bit(F::Sticks);else if(s.job==F::Pirate)held|=F::bit(F::Cutlass);F::feel(k,F::Happy,t,s.seed,.8f);
}
