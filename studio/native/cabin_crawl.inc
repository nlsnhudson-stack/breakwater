// On a rolled wreck the bottom of the hull can be a wall or the roof.
// Probe in the settled section's gravity frame, reusing the player's support.
static bool crawlFloor(const A::State& a,int part,V up,V at,V& foot){
 if(partOf(a,at.z)!=part||!A::footIn(a,at+up*.58f,up,foot))return false;
 return ab(dot(foot-at,up))<.32f&&!pastNose(a,foot)&&A::roomFor(a,foot,up);
}
static bool crawlExit(const Load& l,const A::State& a,int part,Rider& r,V up){
 const auto& s=l.part[part];float best=1e6f;
 auto tryGap=[&](V p,V out){
  const V go=out-up*dot(up,out);if(len(go)<.55f)return;
  const V dir=norm(go),end=p-up*dot(p-r.at,up);
  if(ab(dot(p-r.at,up)-.55f)>.68f||len(end-r.at)>=best)return;
  const V w=s.o+s.q.rotate(end+dir*1.15f);const float y=groundY(w+V{0,.5f,0},2.65f);
  if(y<-900||y>w.y+.4f||!body({w.x,y,w.z}))return;
  best=len(end-r.at);r.to=end;r.hold=dir;
 };
 const auto& door=A::doorway[a.model];
 if(A::doorOpen(a))tryGap({-A::cabin[a.model].half,door.sill+door.height*.5f,door.z},{-1,0,0});
 if(a.snapped)tryGap({r.at.x+up.x*.55f,r.at.y+up.y*.55f,a.seam},{0,0,part?-1.f:1.f});
 for(int k=0;k<a.tears;k++){
  const auto& h=a.hole[k];if(h.h.z<.45f||len(V{h.p.x,h.p.y,0})<.4f)continue;
  const V out=norm(V{h.p.x,h.p.y,0});
  if(!A::emptySkinOf(a,h.p+up*.37f)||!A::emptySkinOf(a,h.p-up*.37f))continue;
  tryGap(h.p,out);
 }
 return best<1e5f;
}
static void crawlStep(Load& l,const A::State& a,int i,int part){
 auto& r=l.r[i];const Part& s=l.part[part];const V up=s.q.inverse({0,1,0});
 if(r.hurt||l.rest<1||s.q.y.y>.88f){
  if(loosen(l,i,part,.4f)){r.how=Loose;r.since=simTick;}
  return;
 }
 if(U(simTick)>=r.review){
  r.review=U(simTick)+80+r.who%27;
  r.trapped=!crawlExit(l,a,part,r,up);
 }
 if(r.trapped)return;
 V delta=r.to-r.at;delta-=up*dot(up,delta);const float dist=len(delta);
 if(dist<.34f){
  const V q=s.o+s.q.rotate(r.to+r.hold*1.15f);
  const float g=groundY(q+V{0,.5f,0},2.65f);
  if(g<-900||!body({q.x,g,q.z})||!wayClear(l,i,r.at,r.hold)){r.review=0;return;}
  r.turn={q.x,g,q.z,1};r.how=Going_;r.leg=4;r.to.y=0;r.loose=0;r.fast=1;return;
 }
 const V forward_=delta/dist,right=cross(forward_,up);
 for(int k=0;k<3;k++){
  const V dir=k?norm(forward_*.45f+right*(k==1?1.f:-1.f)):forward_;
  V step;if(!crawlFloor(a,part,up,r.at+dir*.09f,step))continue;
  if(!wayClear(l,i,r.at,dir))return;
  r.at+=(step-r.at)*.105f;r.f=dir;r.stride+=.014f;if(r.stride>=1)r.stride-=1;return;
 }
 r.trapped=true;
}
