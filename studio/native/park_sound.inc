// What is to be heard from Hudson Land, for the mixer: see sound_fair.inc. Part of SoundScene.
static Call shriek_[2];static U shriekAt[8],shriekNo;static U tuneHeld[2],motorHeld;
static void parkSound(Camera cam,bool still){
 auto& s=requestedScene;const V e=cam.eye;for(auto& t:s.tunes)t.gain=0;s.motor.gain=0;
 if(!mapMode||!Park::there||still||!Park::near_(e,170)){for(auto& c:shriek_)c.gain=0;for(int k=0;k<2;k++)s.shriek[k]=shriek_[k];return;}
 struct Src {U id;int song;V p;float loud,power;};static Src src[40];int n=0,m=0;static Src hum[20];
 auto cry=[&](int w,V p,float much){if(U(simTick)<shriekAt[w]||len(p-e)>150)return;const U h=Phys::mix(++shriekNo*977u+U(simTick));shriekAt[w]=U(simTick)+70+h%90;auto& c=shriek_[shriekNo&1];const float d=len(p-e);const V to=p-e;c={0x50000000u+shriekNo,h,2,.62f*much/(1+d*.045f),clamp(dot(to,cam.right)/mx(.5f,d),-1,1)*.85f,d,232,1,.9f,.94f+.12f*Phys::noise(h),false};if(d<4)c.gain=mn(c.gain,.30f);};
 for(int i=0;i<Park::rides;i++){auto& r=Park::ride[i];const int t=r.d->type;if(t==Park::Comet){
   for(int k=0;k<2;k++){auto& q=Park::train[k];if(!q.running||q.phase<0)continue;const V p=Park::lineAt(q.s-5).p;const float slope=Park::lineDir(q.s-3).y;if(q.v>11&&(slope<-.30f||Park::lineAt(q.s-4).up.y<0))cry(k,p,1);}continue;}
  static constexpr signed char by[]={-1,-1,4,1,0,2,-1,3,2};int song=by[t];if(t==Park::Ship&&r.d->hub>0&&i&1)song=1;
  if(song>=0)src[n++]={U(i+1),song,r.base.p+V{0,4,0},t==Park::Gallopers?1.15f:t==Park::Wheel?.55f:.9f,r.closed||r.fallen?0.f:1.f};
  const bool run=r.phase==Park::Run&&!r.fallen;if(run)hum[m++]={U(i+1),0,r.base.p+V{0,1.5f,0},1,clamp(ab(r.rate)*1.3f+ab(r.pace_)*.5f+ab(r.vy)*.08f,.1f,1)};
  if(run&&t==Park::Ship&&Park::acosTop(r)>.95f&&ab(r.pace_)>.9f)cry(2+(i&1),r.base.p+V{0,5,0},.85f);if(run&&t==Park::Tower&&r.vy<-7)cry(4,r.base.p+V{0,r.high,0},1);}
 // Bands, wherever they are and as long as they are still playing.
 static V band;static U bandAt,march_;static V line_;if(simTick%15==0||U(simTick)<bandAt){bandAt=U(simTick);V a{},b{};int na=0,nb=0;for(int i=0;i<Crowd::count;i++){auto& q=Crowd::souls[i];if(q.job!=Figures::Bugler||q.dead||q.hurt)continue;if(q.part==78){b+=q.p;++nb;}else if(q.pose==Crowd::Act&&q.state==Crowd::AtPost){a+=q.p;++na;}}
  band=na>1?a/float(na):V{};line_=nb>1?b/float(nb):V{};march_=U(na>1)|U(nb>1)<<1;}
 if(march_&1)src[n++]={60,5,band+V{0,1.5f,0},.75f,1};if(march_&2)src[n++]={61,5,line_+V{0,1.5f,0},.8f,1};
 auto score=[&](const Src& q,bool held){const float d=len(q.p-e);return d>95?0.f:q.loud*(held?1.3f:1.f)/(1+d*.085f);};
 auto fill=[&](Tune& t,const Src& q,float gain){const V to=q.p-e;const float d=mx(.5f,len(to));t={q.id,q.song,gain*clamp((95-d)*.05f,0,1)/(1+d*.075f),clamp(dot(to,cam.right)/d,-1,1)*clamp(d*.12f,0,1),d,q.power};};
 // The two nearest; one that is playing keeps its place unless another is a good deal nearer.
 int pick[2]={-1,-1};for(int k=0;k<2;k++){float top=.02f;for(int i=0;i<n;i++){if(i==pick[0]||k&&pick[0]>=0&&src[i].song==src[pick[0]].song)continue;const float v=score(src[i],tuneHeld[0]==src[i].id||tuneHeld[1]==src[i].id);if(v>top){top=v;pick[k]=i;}}}
 if(pick[1]>=0&&(tuneHeld[0]==src[pick[1]].id||tuneHeld[1]==src[pick[0]].id)){const int a=pick[0];pick[0]=pick[1];pick[1]=a;}
 for(int k=0;k<2;k++){if(pick[k]>=0){fill(s.tunes[k],src[pick[k]],src[pick[k]].loud*.62f);tuneHeld[k]=src[pick[k]].id;}else tuneHeld[k]=0;}
 // Two tunes at once are a din: the further one gives way.
 if(s.tunes[0].gain>s.tunes[1].gain)s.tunes[1].gain*=.55f;else s.tunes[0].gain*=.55f;
 int best=-1;float top=.03f;for(int i=0;i<m;i++){const float d=len(hum[i].p-e),v=(motorHeld==hum[i].id?1.25f:1)/(1+d*.12f);if(d<55&&v>top){top=v;best=i;}}if(best>=0){fill(s.motor,hum[best],.55f);motorHeld=hum[best].id;}else motorHeld=0;
 for(int k=0;k<2;k++)s.shriek[k]=shriek_[k];
}
// The trains of the coaster go by like any other.
static void parkTrains(V e){if(!mapMode||!Park::there||!Park::near_(e,200))return;for(int k=0;k<2;k++){auto& q=Park::train[k];if(!q.running||q.phase<0)continue;const V p=Park::lineAt(q.s-5).p;const float d=len(p-e);if(d<230)offer(2000+k,0,p,Park::lineDir(q.s-5)*q.v,q.v,0,.95f/(1+d*.035f+d*d*.0002f),230);}}
