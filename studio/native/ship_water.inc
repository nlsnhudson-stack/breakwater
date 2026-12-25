// Inside Hull. Water aboard a ship drawn in Studio. Every room, and each
// compartment below the main deck, is a vessel in one connected system. Port and
// starboard compartments are apart, so a ship holed on one side leans that way.
// Water moves through each opening in turn and the two levels are updated at
// once, so places that are open to each other come to the same level and stay
// there. A place that is full passes the pressure on, up the stairs too.
namespace ShipWater {
constexpr int seaNode=-1,holdNode=Cabin::holdBase,nodes=holdNode+mostCells,linkLimit=3600;
struct Link {int a,b;Breach hole;short door;B flat,wide;float rate;};
struct Node {Sounding g;float cap,fill,level,area,foot;Node():g({},{},Frame(Damage{})){}};
struct Work {
 G::Curve curve[mostCells]; // how full each hold is at every height, as the ship lies now
 const Cabin::Water* of;int vessel;U cuts;bool split,turn;int links,seen;float over[mostCells];
 Link link[linkLimit];Node node[nodes];
};
static Work* works[24];static int nextWork;
static Work* workFor(const Cabin::Water& w,bool create){
 for(auto* k:works)if(k&&k->of==&w)return k;
 if(!create)return nullptr;
 auto*& k=works[nextWork++%24];if(!k)k=make<Work>(1);
 k->of=&w;k->vessel=-1;k->cuts=0;k->links=0;for(float& q:k->over)q=0;return k;
}
// The most a shut door bears before it bursts, in metres of water, and the crack
// round its edges. A steel door below decks stands far more than one of glass.
// The gates in the walls between holds stand up to one flooded hold, with the
// ship still near her marks. When she has gone well down they give as well.
static bool gateway(int v,int door){return U(door)>=MarineKit::design(v).head->doors;}
static float bears(int v,int door){
 if(gateway(v,door))return (1.25f*MarineKit::design(v).head->spec[6]+1.3f)*(.94f+.16f*random01(door*7+3));
 constexpr float by[]={.78f,.62f,2.1f,.85f,1.1f,.95f};const U look=MarineKit::design(v).doors[door].style&255;
 return by[look<6?look:0]*(.86f+.28f*random01(door*7+3));
}
static float crack(int v,int door){return gateway(v,door)?.0012f:(MarineKit::design(v).doors[door].style&255)==2?.005f:.012f;}
// The openings only change when the ship is cut.
static void connect(Work& k,const Damage& d,int v,const Skin& m){
 const auto& plan=Cabin::plan(v);k.links=0;k.vessel=v;k.cuts=d.count;k.split=parted(d);k.seen=m.leaks+m.hatches;
 auto node=[&](int room,float x){return room<0?seaNode:room>=holdNode?room:room+(Cabin::bowRoom(d,plan,room,x)?Cabin::limit:0);};
 auto add=[&](int a,int b,const Breach& hole,int door,bool flat,bool wide){
  if(a==b||k.links>=linkLimit)return;
  k.link[k.links++]={a,b,hole,short(door),B(flat),B(wide),0};
 };
 for(int i=0;i<plan.total;i++){auto& p=plan.ports[i];float x=p.aperture.sill.x;if(i>=plan.doors&&parted(d)&&plan.across[i]&&ab(x-d.seam)<.2f)continue;add(node(p.room,x),node(p.other,x),p.aperture,i,false,Cabin::passage(v,i)&&p.aperture.width>1.5f);}
 static const Cabin::Water shut={};
 Cabin::openings(plan,d,v,shut,[&](const Cabin::Port& p){
  for(int i=0;i<plan.doors;i++){auto& q=plan.ports[i];if(q.room==p.room&&q.other==p.other&&!memcmp(&q.aperture.sill,&p.aperture.sill,sizeof(V)))return;}
  float x=p.aperture.sill.x;add(node(p.room,x),node(p.other,x),p.aperture,-1,false,false);
 });
 auto well=[&](V lip,float width,float length,float reach){
  int a=plan.find(lip),b=plan.find(lip-V{0,.39f,0});
  if(a<0||b<0||a==b||lip.y-reach>plan.rooms[b].hi.y)return;
  add(node(a,lip.x),node(b,lip.x),Breach{lip,length,width,0},-1,true,false);
 };
 for(int n=0;n<plan.nWells;n++){auto& w=plan.wells[n];for(int j=0;j<4;j++)well(w.lip+V{w.length*((j+.5f)*.25f-.5f),0,0},w.width,w.length*.25f,.4f);}
 for(U n=0;n<d.count;n++){
  auto& cut=d.cuts[n];V p=cut.point();float r=cut.radius();
  for(int j=1;j<plan.levels;j++){float y=plan.storeys[j].lo.y;if(p.y+r<=y||p.y-r>=y-.16f)continue;well({p.x,y,p.z},mn(1.38f*r,3.f),2*r,y-p.y+r);}
 }
 // Below the main deck.
 U type=MarineKit::craft(v).type;auto& model=G::profile(v);
 auto same=[&](float x,int cell){return !parted(d)||(x>=d.seam)==(model.hold[cell].centroid.x>=d.seam);};
 for(int i=0;i<m.leaks;i++)add(seaNode,holdNode+m.leak[i].cell,m.leak[i],-1,false,false);
 for(int i=0;i<m.hatches;i++){auto& h=m.hatch[i];if(same(h.sill.x,h.cell))add(node(plan.find(h.sill),h.sill.x),holdNode+h.cell,h,-1,true,false);}
 auto& head=*MarineKit::design(v).head;
 for(U n=0;n<head.hatches;n++){
  V lip=head.hatch[n].lip;const int cell=bayAt(type,lip);
  if(same(lip.x,cell))add(node(plan.find(lip),lip.x),holdNode+cell,Breach{lip,1.6f,head.hatch[n].width,cell},-1,true,false);
 }
 // Every hold breathes through pipes that stand above the deck. Once those are
 // under, or she has rolled right over, the last of the air goes and so does she.
 for(int c=0;c<bays(type);c++){
  auto& h=model.hold[c];if(h.capacity<=0)continue;const float roof=h.bounds.hi.y,area=h.capacity/900;
  V lip={h.centroid.x,roof+.045f*mx(0,MarineKit::height[type]-roof),h.centroid.z};const float side=__builtin_sqrtf(area);
  add(seaNode,holdNode+c,Breach{lip,side,side,c},-1,true,false);
 }
 // The bilge of a small boat is open from side to side under the floor.
 if(MarineKit::length[type]<8)for(int c=0;c+1<bays(type);c+=2){auto& r=model.hold[c].bounds;add(holdNode+c,holdNode+c+1,Breach{{(r.lo.x+r.hi.x)*.5f,r.lo.y+.04f,0},.16f,.3f,c},-1,false,false);}
 // Holes through the walls between compartments.
 for(int i=0;i<m.paths;i++){int wall=m.path[i].wall,x=firstBay(wall,type),y=nextBay(wall,type);if(longitudinal(wall,type)||!parted(d)||ab(m.path[i].hole.sill.x-d.seam)>.2f)add(holdNode+x,holdNode+y,m.path[i].hole,-1,false,false);}
 if(parted(d))for(int j=0;j<joints(type);j++)if(ab(joint(type,j)-d.seam)<.1f)for(int k=2*j;k<2*j+4;k++){
  auto r=model.hold[k].bounds;add(seaNode,holdNode+k,Breach{{joint(type,j),r.lo.y,(r.lo.z+r.hi.z)*.5f},r.hi.y-r.lo.y,r.hi.z-r.lo.z,k},-1,false,false);
 }
}
static Cabin::Load flow(Damage& d,int v,Cabin::Water& w,const Skin& m,float sea,float dt){
 Work& k=*workFor(w,true);const auto& plan=Cabin::plan(v);auto& model=G::profile(v);
 if(k.vessel!=v||k.cuts!=d.count||k.split!=parted(d)||k.seen!=m.leaks+m.hatches)connect(k,d,v,m);
 const Frame frame[]={Frame(d,-100),Frame(d,100)};const bool split=parted(d);
 auto frameAt=[&](float x)->const Frame&{return frame[split&&x>=d.seam];};
 Cabin::Load load={};
 const int cells=bays(MarineKit::craft(v).type);
 // Volumes below a level.
 auto part=[&](int n,float y){
  if(n<holdNode)return k.node[n].g.fraction(y);
  return clamp(k.curve[n-holdNode].below(y)/k.node[n].cap,0,1);
 };
 auto top=[&](int n){auto& q=k.node[n];return q.g.mid+q.g.span();};
 auto bottom=[&](int n){auto& q=k.node[n];return q.g.mid-q.g.span();};
 auto slot=[&](int n){return .02f*k.node[n].foot;};
 auto settle=[&](int n){
  auto& q=k.node[n];
  if(q.fill<=0){q.fill=0;q.level=bottom(n);q.area=slot(n);return;}
  if(q.fill>=1){q.area=slot(n);q.level=top(n)+(q.fill-1)*q.cap/q.area;return;}
  if(n>=holdNode){float wide;q.level=k.curve[n-holdNode].height(q.fill*q.cap,&wide);q.area=mx(slot(n),wide);return;}
  float lo=bottom(n),hi=top(n),y=q.level>lo&&q.level<hi?q.level:lo+(hi-lo)*q.fill;
  for(int i=0;i<24;i++){
   float off=part(n,y)-q.fill;
   if(off>0)hi=y;else lo=y;
   q.area=mx(slot(n),q.cap*(part(n,y+.02f)-part(n,y-.02f))*25);
   if(ab(off)*q.cap<q.area*.00005f||hi-lo<.00005f)break;
   y-=off*q.cap/q.area;if(!(y>lo&&y<hi))y=(lo+hi)*.5f;
  }
  q.level=y;
 };
 auto set=[&](int n,Room r,const Frame& f,float cap,float fill){
  auto& q=k.node[n];q.g=r.sounding(f);q.cap=cap;q.fill=fill;V s=r.hi-r.lo;q.foot=mx(.1f,s.x*s.z);settle(n);
 };
 for(int i=0;i<plan.count;i++){
  auto& r=plan.rooms[i];bool two=split&&r.lo.x<d.seam&&r.hi.x>d.seam;
  Room a=two?Cabin::section(d,r,r.lo.x):r;set(i,a,frameAt(a.lo.x),Cabin::size(a),w.fill[i]);
  if(two){Room b=Cabin::section(d,r,r.hi.x);set(i+Cabin::limit,b,frame[1],Cabin::size(b),w.bow[i]);}
 }
 for(int c=0;c<cells;c++){
  auto& p=model.hold[c];float q=d.water[c];if(q>.99999f)q=1+k.over[c];
  k.curve[c].build(p,frameAt(p.centroid.x));
  set(holdNode+c,p.bounds,frameAt(p.centroid.x),p.capacity,q);
 }
 k.turn=!k.turn;
 for(int at=0;at<k.links;at++){
  Link& l=k.link[k.turn?at:k.links-1-at];l.rate=0;
  Node* a=l.a<0?nullptr:&k.node[l.a];Node* b=l.b<0?nullptr:&k.node[l.b];
  if((!a||a->fill<=0)&&(!b||b->fill<=0)&&a&&b)continue;
  const Frame& f=frameAt(l.hole.sill.x);Breach hole=l.hole;
  float shut=0,ya=a?a->level:sea,yb=b?b->level:sea,sill=l.flat?f.at(hole.sill).y:lowerLip(hole,f);
  if((!a&&sea<=sill&&b->fill<=0)||(!b&&sea<=sill&&a->fill<=0))continue;
  if(l.door>=0&&!Cabin::passage(v,l.door)){
   B& latch=w.latch[l.door];
   // Water piled against one side bursts a door. The same depth on both
   // sides does not. Until then it only finds the crack round the edges.
   if(!latch&&ab(mx(ya,sill)-mx(yb,sill))>(l.a<0||l.b<0?mx(1.15f,bears(v,l.door)):bears(v,l.door)))latch=129;
   if(latch){hole.width*=Cabin::travel(latch);if(hole.width<=0)continue;}
   else shut=l.a<0||l.b<0?.003f:crack(v,l.door);
  }
  int from=l.a,to=l.b;float high=ya,low=yb;bool down=true;
  if(low>high){from=l.b;to=l.a;float t=high;high=low;low=t;down=false;}
  if(from>=0&&k.node[from].fill<=0)continue;
  if(high<=sill||high-low<.00002f)continue;
  float rate;
  if(l.flat){
   float head=high-mx(low,sill);if(head<=0)continue;
   rate=.61f*hole.width*(down?mn(hole.height,mx(head,mn(high-sill,hole.height))):hole.height)*__builtin_sqrtf(19.62f*head);
  }else if(shut>0){
   Breach foot=hole;foot.height=shut;hole.width=2*shut;rate=ab(discharge(foot,f,high,low))+ab(discharge(hole,f,high,low));
  }else rate=ab(discharge(hole,f,high,low))*(l.wide?4.f:1.f);
  float move=rate*dt,bed=mx(low,sill);
  // Never past the level at which both would stand still.
  float give=1e9f,widthFrom=1e9f,take=1e9f,widthTo=1e9f;
  if(from>=0){auto& q=k.node[from];float above=q.fill>1?(q.fill-1)*q.cap+(1-part(from,bed))*q.cap:(q.fill-part(from,bed))*q.cap;give=mx(0,above);widthFrom=give/mx(.00001f,high-bed);}
  if(to>=0){auto& q=k.node[to];float t=top(to),room=q.fill>=1?(high-q.level)*q.area:(part(to,high)-q.fill)*q.cap+(high>t?(high-t)*slot(to):0);take=mx(0,room);widthTo=take/mx(.00001f,high-low);}
  move=mn(move,mn(give,take));
  if(from>=0&&to>=0)move=mn(move,(high-low)*widthFrom*widthTo/mx(.00001f,widthFrom+widthTo));
  if(!(move>0))continue;
  l.rate=(from==l.a?1.f:-1.f)*move/dt;
  if(from>=0){k.node[from].fill-=move/k.node[from].cap;settle(from);}
  if(to>=0){k.node[to].fill+=move/k.node[to].cap;settle(to);}
 }
 auto tally=[&](Node& q,Room r){float volume=mn(1,q.fill)*q.cap;V mid=(r.lo+r.hi)*.5f;load.volume+=volume;load.roll+=volume*mid.z;load.pitch-=volume*mid.x;};
 for(int i=0;i<plan.count;i++){
  auto& r=plan.rooms[i];auto& q=k.node[i];w.fill[i]=clamp(q.fill,0,1.9f);if(q.fill>0)tally(q,r);
  if(split&&r.lo.x<d.seam&&r.hi.x>d.seam){auto& o=k.node[i+Cabin::limit];w.bow[i]=clamp(o.fill,0,1.9f);if(o.fill>0)tally(o,r);}
 }
 for(int c=0;c<cells;c++){float q=k.node[holdNode+c].fill;k.over[c]=mx(0,q-1);d.water[c]=clamp(q,0,1);}
 return load;
}
}
