// Ways in and out of an aircraft that is down. From inside, a wall panel can be
// kicked out wherever somebody stands facing it. From outside, any hole that is
// big enough, an open door or a torn end is a way in, and from then on it is the
// same cabin, however it lies.
static bool settled(const State& a){return a.exists&&(a.crashed||a.grounded)&&len(a.v)<3;}
// The wall they are looking at, in the frame of the aircraft.
static bool wallBeyond(const State& a,const Seat& s,V& at){
 if(!s.inside||s.outside||!settled(a))return false;const auto head=headOf(a,s,s.pitch);const V eye=localEyes(s),d=a.orient().inverse(-head.z);float lo,end;reachOf(a,pieceNow,lo,end);
 // On its side, the floor and the roof of the cabin are the walls they stand between.
 if(const V up=stanceUp(a,&s==&a.walkers[1]);ab(up.y)<.62f){
  V h=d-up*dot(d,up);if(len(h)<.2f)return false;h=norm(h);if(ab(h.y)<.55f)return false;const bool upper=a.model==7&&s.local.y>.2f;if(a.model==7&&(h.y>0)!=upper)return false;
  const V o=s.local+up*1.f;for(float t=.1f;t<(a.model==7?5.6f:3.8f);t+=.08f){const V p=o+h*t;const float r=__builtin_sqrtf(p.x*p.x+p.y*p.y);if(r<wallAt(a,p)-.06f)continue;if(p.z<lo+.5f||p.z>end-.4f||ab(p.y)<ab(p.x)*.8f)return false;at=p;return true;}
  return false;}
 for(float t=.2f;t<(a.model==7?4.2f:2.3f);t+=.08f){const V p=eye+d*t;const float r=__builtin_sqrtf(p.x*p.x+p.y*p.y);if(r<wallAt(a,p)-.06f)continue;
  const float x=ab(p.x)/mx(.1f,r);if(x<.5f||p.z<lo+.5f||p.z>end-.4f)return false;
  const bool upper=a.model==7&&s.local.y>.2f;const float fl_=upper?.4f:cabin[a.model].floor;at={(p.x<0?-1.f:1.f)*cabin[a.model].half,fl_+1.0f,p.z};return true;}
 return false;
}
// And nothing built in between: no partition, no cupboard.
static bool wallFaced(const State& a,const Seat& s,V& at){
 if(!wallBeyond(a,s,at))return false;const V up=stanceUp(a,&s==&a.walkers[1]),from=s.local+up*1.05f;V d=at-from;const float far=len(d);if(far<.05f)return true;d=d/far;auto& front=fore[a.model];
 for(int i=0;i<front.n;i++){auto& b=front.box[i];V n;float t=far-.12f;const V m=(b.lo+b.hi)*.5f,h=(b.hi-b.lo)*.5f;if(rayBox(from,d,m,h,t,n))return false;
  // Lying on its side, the way between two partitions is up in the air: legs have to get there too.
  // Along the cabin first and then across.
  const float along=at.z-from.z;t=ab(along);if(ab(up.y)<.62f&&t>.02f&&rayBox(from-up*.7f,V{0,0,along<0?-1.f:1.f},m,h,t,n))return false;}return true;
}
static bool sideways(const State& a,V at){return ab(at.x)<cabin[a.model].half*.93f;}
static bool openThere(const State& a,V at){if(sideways(a,at)){const float y=at.y<0?cabin[a.model].floor-.15f:at.y;for(int k=0;k<5;k++)if(!emptySkinOf(a,{at.x-.6f+.3f*k,y,at.z}))return false;return true;}for(int k=0;k<5;k++)if(!emptySkinOf(a,{at.x,at.y-.7f+.35f*k,at.z}))return false;return true;}
// A panel big enough to climb through goes out whole.
static void openPanel(State& a,V at,const V* feet){
 Bind use(a);const float r=mx(.6f,CabinRush::skin(a.model,at.z,0));V lo,hi;if(sideways(a,at)){const float in=at.y<0?cabin[a.model].floor+.25f:at.y-.6f;lo={at.x-1.2f,mn(at.y,in)-.75f,0};hi={at.x+1.2f,mx(at.y,in)+.75f,0};}else{
  // Down to where the wall meets the floor, so there is no lip to be caught on.
  const float tall=a.model==7?1.6f:1.15f,low=at.y-tall,foot=mx(low,cabin[a.model].floor),turn=__builtin_sqrtf(mx(.1f,mn(r,cabin[a.model].half)*mn(r,cabin[a.model].half)-foot*foot)),deep=mx(mx(.5f,r-ab(at.x)+.35f),r-turn+.22f),x=at.x<0?-r:r;lo={x-deep,low,0};hi={x+deep,at.y+tall,0};}
 wound({(lo.x+hi.x)*.5f,(lo.y+hi.y)*.5f,at.z},{(hi.x-lo.x)*.5f,(hi.y-lo.y)*.5f,sideways(a,at)?.72f:a.model==7?.8f:.64f});
 // Lying over, the skin just ahead of their feet as well, or the way out would begin
 // a step above what they can climb.
 if(feet){const V f=*feet;const float flat=__builtin_sqrtf(f.x*f.x+f.y*f.y);V ahead={at.x-f.x,at.y-f.y,0};
  if(flat>.3f&&len(ahead)>.3f){const V out=V{f.x,f.y,0}*(mx(flat+.1f,wallAt(a,{f.x,f.y,at.z})+.13f)/flat),m=(V{f.x,f.y,0}+out)*.5f+norm(ahead)*.55f;wound({m.x,m.y,at.z},{ab(out.x-f.x)*.5f+.8f,ab(out.y-f.y)*.5f+.8f,.74f});}}
 Aboard::noticed(a);
 const V p=a.p+a.orient().rotate(at);Audio::cue(Audio::Tear,p,.5f);Audio::cue(Audio::Bend,p,.8f);
 // The row that stands in the way goes over.
 int moved=0;for(U j=0;j<chairs[a.model].n&&moved<7;j++){const V c=centreOfSeat[a.model][j],e=extentOfSeat[a.model][j];if(ab(c.z-at.z)>e.z+.38f||(!sideways(a,at)&&c.x*at.x<0)||ab(c.y-at.y)>1.3f)continue;moved+=seatComesOff(a,int(j),V{at.x<0?1.f:-1.f,.5f,.8f}*1.1f);}
}
struct Kicks {V at;int n;U when;};static Kicks kicks[2];
// Whatever row is between them and the way out goes over with it, or on its side
// an aircraft would hold them in behind the seats.
static void clearWay(State& a,V from,V at){
 Bind use(a);const V d=at-from;const float l2=mx(.01f,dot(d,d));int moved=0;
 for(U j=0;j<chairs[a.model].n&&moved<9;j++){if(!CabinKit06::mounted(a,int(j)))continue;const V c=centreOfSeat[a.model][j],e=extentOfSeat[a.model][j];const V near_=from+d*clamp(dot(c-from,d)/l2,0,1),o=Phys::mag(c-near_)-e;
  if(o.x<.30f&&o.y<.45f&&o.z<.30f)moved+=seatComesOff(a,int(j),norm(d)*1.2f+V{0,0,c.z<near_.z?-1.4f:1.4f});}
}
static bool kickPanel(int who){
 auto& a=currentAir();auto& s=a.walkers[who];V at;InPiece in(a,pieceOf(a,who));if(!mapMode||!wallFaced(a,s,at)||openThere(a,at))return false;auto& k=kicks[who];
 if(U(simTick)-k.when<14&&k.n)return true;if(len(k.at-at)>.9f||U(simTick)-k.when>420)k={at,0,0};k.when=simTick;++k.n;
 const V p=a.p+a.orient().rotate(at);Audio::cue(Audio::Bend,p,.4f+.15f*k.n);puff({p,.10f,0x8494a7,4,a.v});kitMotion06(who);
 if(k.n<3){notice(k.n==1?"The panel bends":"Once more");return true;}
 {const float lie=stanceUp(a,who).y;const bool over=lie<.62f&&lie>-.92f;openPanel(a,at,over?&s.local:nullptr);}clearWay(a,s.local+stanceUp(a,who)*.8f,at);k={};notice("The panel is out    /    Climb through");return true;
}
// ---- From outside ------------------------------------------------------------
struct WayIn {DoorFind plane;V at;float d;int part;};
static WayIn wayIn(V eye){
 WayIn best={};best.d=2.3f;
 auto test=[&](const State& a,int kind,int index,int part=0){
  InPiece into(a,part);if(!settled(a)||(!a.crashed&&!a.tears)||single[a.model]||awayFrom(a,eye)>length(a.model))return;const auto q=a.orient();const V up=q.inverse({0,1,0}),p=q.inverse(eye-a.p)-up*.75f;const auto& c=cabin[a.model];float lo,end;reachOf(a,part,lo,end);if(part&&end-lo<1.5f)return;
  auto offer=[&](V at,V in){const float d=len(p-at);if(d>=best.d||in.z>end-.3f||in.z<lo+.3f)return;best={{kind,index},in,d,part};};
  for(int deck_=0;deck_<(a.model==7?2:1);deck_++){const float y=(deck_?.4f:c.floor)+.9f;
   const float across=clamp(p.x,-c.half*.7f,c.half*.7f);
   if(part)offer({across,y,lo},{0,y,lo+.75f});
   if(part!=1&&a.snapped&&a.seam<cabinEnd[a.model]+.3f)offer({across,y,end},{0,y,end-.75f});
   if(!part&&doorOpen(a)&&!deck_)offer({-c.half,doorway[a.model].sill+.9f,doorway[a.model].z},{-c.half+.8f,y,doorway[a.model].z});
   for(int i=0;i<a.tears;i++){const auto& h=a.hole[i];if(mn(h.h.y,h.h.z)<.30f||ab(h.p.x)<.45f*c.half)continue;const V at{h.p.x<0?-c.half:c.half,y,h.p.z};if(ab(h.p.y-y)>h.h.y+.35f)continue;int open=0;for(int k=0;k<5;k++)for(int j=-1;j<2;j++)open+=emptySkinOf(a,{at.x,y-.6f+.3f*k,at.z+.22f*j});if(open>=9)offer(at,{at.x*.45f,y,at.z});}
  }};
 auto all=[&](const State& a,int kind,int index){test(a,kind,index);if(a.exists&&a.snapped)for(int k=1;k<=aftBay;k+=aftBay-1)if(a.piece[k].away)test(a,kind,index,k);};
 for(int i=0;i<2;i++)all(i?second:plane,1,i);for(int i=0;i<book.count;i++)all(book.retired[i],2,i);return best;
}
static bool canClimbIn(const User& u){return mapMode&&!replay&&u.mode==1&&wayIn(u.eye).plane.kind!=0;}
static bool crawlIn(const User& u,int who){
 if(!mapMode||replay||u.mode!=1||aboard(who))return false;auto w=wayIn(u.eye);if(!w.plane.kind)return false;const float yaw=u.yaw;const int livery=doorPlane(w.plane).livery;const bool old=w.plane.kind==2;if(!takePlane(w.plane,who))return false;
 auto& a=*aboard(who);Bind use(a);if(old)a.livery=livery;auto& s=a.walkers[who];berth[who]={&a,w.part,!a.snapped?0:a.piece[aftBay].away?2:1,a.age};InPiece in(a,w.part);const V up=worldUp(a.orient());s.lastVelocity=carried(a);s.local=w.at-up*.62f;s.v={};s.pitch=0;s.outside=0;s.support=0;s.yaw=yaw-a.yaw;stance07[who]=up;auto& out=who?guest:user;out.eye=a.p+a.orient().rotate(localEyes(s));
 notice("Inside the wreck    /    E at a wall   Kick a panel out");return true;
}
