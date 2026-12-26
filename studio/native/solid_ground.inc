// Nobody ends up under the map. The ground is a skin of blocks with nothing below
// it, so whoever has got beneath it, by whatever accident, would fall for ever.
// Down there is told from a tunnel or a cellar by there being no floor under them.
namespace Safety {
static User good[2];static int kept[2]={-1,-1};static int saves[4];
static float landOver(V p,float up=70){float top=-1000;query({p.x,p.y+up*.5f,p.z},{.05f,up*.5f,.05f},[&](int i){const Box& b=boxes[i];if(b.flags&4096u&&ab(b.p.x-p.x)<=b.s.x*.5f&&ab(b.p.z-p.z)<=b.s.z*.5f)top=mx(top,World::topAt(i,p.x,p.z));});return top;}
// Off a high bridge there is a long way to go, but there is land at the end of it.
static bool landUnder(V p){bool any=false;query({p.x,p.y-60,p.z},{.05f,60,.05f},[&](int i){const Box& b=boxes[i];any|=b.flags&4096u&&ab(b.p.x-p.x)<=b.s.x*.5f&&ab(b.p.z-p.z)<=b.s.z*.5f&&World::topAt(i,p.x,p.z)<p.y+.35f;});return any;}
static bool buried(V p,float& top){
 if(p.y>-60&&floorY(p+V{0,.25f,0},16)>-900)return false;if(World::wet&&World::under(p,1.f)>.02f)return false;
 if(Terrain::floor(p+V{0,.25f,0},6,-1000)>-900)return false;top=landOver(p);return top>p.y+.35f&&!landUnder(p);
}
static void people(){
 for(int who=0;who<1+int(split);who++){
  auto& u=who?guest:user;if(u.mode<1||Flight::aboard(who)){kept[who]=-1;continue;}
  const float h=u.mode==1?1.68f:1.12f;const V foot=u.eye-V{0,h,0};float top;const bool lost=foot.y<-75;
  if(!lost&&u.grounded){if((simTick+who)%6==0){good[who]=u;kept[who]=simTick;}if(simTick%30)continue;}
  if(!lost&&(simTick+who)%4)continue;
  if(buried(foot,top)){++saves[u.mode-1];u.eye.y=top+h+.05f;u.vy=0;if(u.mode==2)u.v*=.3f;fallMotion06[who]={};lastFallEye06[who]=u.eye;}
  else if(lost){++saves[u.mode-1];const V at=kept[who]>=0?good[who].eye:streetOrigin+World::middle+V{0,60,0};const float yaw=u.yaw;const User was=u;if(kept[who]>=0)u=good[who];else{u.eye=at;const float g=floorY(at+V{0,200,0},400);if(g>-900)u.eye.y=g+h+.05f;}u.mode=was.mode;u.yaw=yaw;u.v=u.vy=0;fallMotion06[who]={};lastFallEye06[who]=u.eye;}
 }
}
static void bodies(){
 float top;for(int i=simTick&7;i<Dolls::most;i+=8){auto& d=Dolls::doll[i];if(!d.used||d.owner||d.held||!buried(d.p[0],top))continue;const V up{0,top+.35f-d.p[0].y,0};d.base+=up;for(U k=0;k<Dolls::limbs;k++){d.p[k]+=up;d.was[k]+=up;d.v[k]=d.v[k]*.2f;}if(d.asleep)Dolls::wake(i+1);++saves[2];}
 if(simTick&7)return;
 for(int i=0;i<Flight::totalPlanes();i++){
  auto& a=const_cast<Flight::State&>(Flight::at(i));if(!a.exists||(!a.breaks&&!a.looseCount))continue;
  auto lift=[&](Flight::Debris& b,float r){if((b.away!=1&&b.away!=2)||!buried(b.p,top))return;b.p.y=top+r;b.v={b.v.x*.4f,0,b.v.z*.4f};b.away=1;b.quiet=0;++saves[3];};
  for(int k=1;k<Flight::fragmentCount;k++)lift(a.piece[k],.8f);for(int k=0;k<a.looseCount;k++)lift(a.fittings[k].body,.4f);
 }
}
static void step(){if(!mapMode)return;people();bodies();}
}
