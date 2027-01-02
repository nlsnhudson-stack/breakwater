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
