// A route stays with one piece. The upper aisle passes the stair rail on
// the right, then doubles back to descend on the centre line.
struct Exit {V at,out;bool steps;int via;};
static bool stairOpen(const A::State& a,int part){
 if(a.model!=7||!aid[7].stairs)return false;
 for(int i=0;i<=14;i++){
  V p={0,A::upDeck-(A::upDeck-A::lowDeck)*(i/14.f),A::stairsTo-(A::stairsTo-A::stairsFrom)*(i/14.f)};
  if(partOf(a,p.z)!=part||A::emptySkinOf(a,p)||pastNose(a,p))return false;
 }
 return true;
}
static bool aisleOpen(const A::State& a,int part,float floor,float from,float to){
 if(!a.tears&&!a.snapped&&a.crush<.25f)return true;
 const int n=1+int(ab(to-from)*3);
 for(int i=0;i<=n;i++){
  const float z=from+(to-from)*(float(i)/n);
  const float x=a.model==7&&floor>.12f&&z>=A::stairsFrom&&z<=A::stairsTo?1.25f:0;
  const V p={x,floor,z};
  if(partOf(a,z)!=part||pastNose(a,p))return false;
  if(A::emptySkinOf(a,p)&&A::emptySkinOf(a,p+V{.15f,0,0})&&A::emptySkinOf(a,p-V{.15f,0,0}))return false;
 }
 return true;
}
static V nextLeg(const Rider& r){
 const float front=A::stairsFrom-.8f,back=A::stairsTo+.7f;
 if(r.leg==0)return {0,r.at.y,r.at.z};
 if(r.leg==2)return {r.hold.x!=0?r.to.x+r.hold.x*.15f:0,r.at.y,r.to.z+r.hold.z*.15f};
 switch(r.via){
 case 1:return {0,A::upDeck,front};
 case 2:return {1.27f,A::upDeck,front};
 case 3:return {1.27f,A::upDeck,back};
 case 4:return {0,A::upDeck,back};
 case 5:return {0,A::upDeck,A::stairsTo};
 case 6:return {0,A::lowDeck,A::stairsFrom};
 default:return {0,r.at.y,r.to.z};
 }
}
static void setExit(Rider& r,const Exit& e){
 r.to={e.at.x,e.steps?1.f:0.f,e.at.z};r.hold=e.out;r.via=e.via;r.trapped=false;
 r.review=U(simTick)+90;
}
static int queued(const Load& l,V p,U who){
 int n=0;for(int j=0;j<l.n+l.crew;j++){
  const auto& o=l.r[j];if(o.who!=who&&o.how==Going_&&ab(o.to.z-p.z)<.65f&&ab(o.to.x-p.x)<.5f)++n;
 }
 return n;
}
