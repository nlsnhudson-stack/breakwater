// Bell-only narrow phase. The nominal envelope is just a search volume.
// The actual contact belongs to a surviving block, never to an empty bay.
struct HullPose {
 V foot;
 Phys::Basis b;
 float heave,pitch,lean;
 float wheel[4];
 float rise(V q,int zone)const{
  return heave+pitch*q.x+lean*q.z+(zone>=20?wheel[zone-20]:0.f);
 }
 V at(V q,int zone)const{return foot+b.turn(q)+V{0,rise(q,zone),0};}
};
static HullPose drivePose(V foot,float yaw){
 auto& a=wheelState.tyres;
 return {foot,axes(yaw),a.heave,wheelState.pitch,a.lean,{a.offset[0],a.offset[1],a.offset[2],a.offset[3]}};
}
static HullPose parkedPose(V foot,V f,U kind=0,U missing=0){
 auto a=Actors::parkRide06(kind,missing);
 return {foot,{f,{0,1,0},{-f.z,0,f.x}},a.lift(),a.pitch,a.lean,
         {a.offset[0],a.offset[1],a.offset[2],a.offset[3]}};
}
struct HullHit {
 Contact contact;
 V local;
 float fraction=1.001f,span=0,lip=0;
 int zone=-1;
 bool overhead=false;
};
static HullHit streetHit;
// These values are live only during the damage callback. A tyre strike,
// shed panel or editor hit cannot inherit the previous bridge contact.
static int hullZone=-1;
static V hullLocal;
static bool hullOverhead;
static float hullSpan,hullLip;
static void hitHull(const HullHit& hit,float speed){
 hullZone=hit.zone;hullLocal=hit.local;hullOverhead=hit.overhead;
 hullSpan=hit.span;hullLip=hit.lip;
 CarCuts::narrow=hit.contact.car<0&&(hit.contact.flags&(256|1024));
 motorImpact(hit.contact.point,speed);CarCuts::narrow=false;
 hullZone=-1;hullOverhead=false;hullSpan=hullLip=0;
}
static float scoreLintel(const HullHit& hit,V velocity,float closing,float weight){
 // A roof can chip a brick arch or knock out a fascia. There is no
 // bypass for supporting steel or a permanent row. Only charge additional
 // work when the normal fracture code actually removes material.
 auto& c=hit.contact;
 if(c.row<0||replay||numEdits>maxEdits()-6||Phys::Patch::immune(c.row))return 0;
 float hardness=Phys::hardnessForFlags(c.flags);
 float load=closing*clamp(__builtin_sqrtf(weight),.91f,1.6f);
 // Bearing multipliers already shrink the carve inside Patch. Capping
 // them here lets the lower courses chip without making a load-bearing
 // wall immune to fast impacts just because it carries the post flag.
 U material=c.flags&255u;
 float threshold=material==3?12.f+2.f*mn(3,hardness):material==4?27.f+6.f*hardness:
                 7.8f+9.f*mn(2.55f,hardness);
 if(load<=threshold)return 0;
 float radius=clamp(.555f+.013f*(load-threshold)-.035f*mn(2.5f,hardness),.42f,.76f);
 // Keep the lip fracture local. A glancing roof scrape cannot punch a
 // path through the opposite face like a full bumper impact.
 V shear=velocity*(mn(9.8f,len(velocity))/mx(.001f,len(velocity)));
 V edge=c.point+c.toward*.043f+V{0,.045f,0};
 int hits=execute({simTick,0,edge,shear,radius,.51f,5},true);
 if(isTest)logline("CAR LINTEL type=%x speed=%.2f threshold=%.2f radius=%.3f face=%.2f/%.2f/%.2f hits=%d rows=%d",
     c.flags,closing,threshold,radius,edge.x,edge.y,edge.z-streetOrigin.z,hits,Phys::lastDamage.rows);
 return hits&&Phys::lastDamage.rows?mn(1.63f,.17f+.36f*Phys::lastDamage.work):0;
}
struct HullSweep {
 HullPose from,to;
 U kind,missing;
 bool placement,vertical;
 HullHit best{};
 V centre,extent;
 HullSweep(HullPose a,HullPose b,U mesh,U absent,bool place=false,bool rise=false):
  from(a),to(b),kind(mesh),missing(absent),placement(place),vertical(rise){
  auto& plan=Coach::Street::plan(mesh);
  V h={plan.l+.22f,plan.roof*.5f,plan.w+.23f};
  V da=Phys::mag(b.foot-a.foot)*.5f;
  extent=Phys::most(a.b.extent(h),b.b.extent(h))+da;
  extent.y+=.54f+h.x*mx(ab(a.pitch),ab(b.pitch))+h.z*mx(ab(a.lean),ab(b.lean));
  centre=(a.foot+b.foot)*.5f+V{0,h.y,0};
 }
 // Travel intervals on the separating axes. Use the previous and proposed
 // corners, including suspension shear (p.y += pitch*x + bank*z in coach).
 // Thin trim can cross a thin beam entirely in one 16 cm substep.
 bool clip(V q,V h,int zone,V p,const Phys::Basis& r,V k,Contact hit){
  V old=from.at(q,zone),now=to.at(q,zone);
  V d0=p-old,d1=p-now;
  float enter=-1.f,leave=1.f,minimum=1.e8f;
  V normal{},inside{};
  auto axis=[&](V n){
   float m2=dot(n,n);if(m2<.000001f)return true;
   float radius=dot(Phys::mag(r.back(n)),k);
   auto size=[&](const HullPose& pose){
    V d=pose.b.back(n);d.x+=pose.pitch*n.y;d.z+=pose.lean*n.y;
    return dot(Phys::mag(d),h)+radius;
   };
   float l0=size(from),l1=size(to),a=dot(d0,n),b=dot(d1,n);
   float gap=ab(b)-l1;
   if(gap<=0&&gap*gap<minimum*minimum*m2){
    float len=__builtin_sqrtf(m2);minimum=-gap/len;
    inside=n*((b<0?-1.f:1.f)/len);
   }
   for(float side=-1.f;side<=1;side+=2.f){
    float start=a*side-l0,end=b*side-l1;
    if(start>=-.00012f){
     if(end>=-.00012f)return false;
     float t=mx(0,start)/(start-end);
     if(t>enter){enter=t;normal=n*side;}
    }else if(end>=0)leave=mn(leave,start/(start-end));
   }
   return enter<leave&&enter<best.fraction;
  };
  V up={0,1,0},x=to.b.x+up*to.pitch,z=to.b.z+up*to.lean;
  if(!axis(to.b.x)||!axis(to.b.z)||!axis(up)||!axis(r.x)||!axis(r.z))return false;
  if(ab(to.pitch)+ab(to.lean)>.00001f&&!axis(up-to.b.x*to.pitch-to.b.z*to.lean))return false;
  if(ab(r.y.y)<.99999f){
   if(!axis(r.y))return false;
   for(int j=0;j<3;j++)if(!axis(cross(x,r.col(j)))||!axis(cross(up,r.col(j)))||
                         !axis(cross(z,r.col(j))))return false;
  }else if(ab(to.pitch)+ab(to.lean)>.00001f){
   if(!axis(cross(x,r.x))||!axis(cross(x,r.z))||
      !axis(cross(z,r.x))||!axis(cross(z,r.z)))return false;
  }
  if(enter<0){
   // Separation from a piece already touching the car is always legal.
   if(!placement&&(leave<1.f||dot(now-old,inside)<=.00003f))return false;
   enter=0;normal=inside;
  }
  if(enter>=best.fraction)return false;
  normal=norm(normal);
  if(vertical&&normal.y<=.18f)return false;
  V at=old+(now-old)*enter;
  V obstacle=p+r.turn(Phys::least(Phys::most(r.back(at-p),-k),k));
  V local=q+Phys::least(Phys::most(to.b.back(obstacle-at),-h),h);
  float lip=p.y-r.extent(k).y-to.foot.y-to.rise(local,zone);
  bool overhead=hit.car<0&&lip>Coach::Street::plan(kind).belt+.014f&&zone<20;
  if(vertical&&!overhead)return false;
  if(overhead)local.y=clamp(lip+.008f,q.y-h.y,q.y+h.y);
  hit.toward=normal;
  hit.point=from.at(local,zone)+(to.at(local,zone)-from.at(local,zone))*enter;
  best={hit,local,enter,dot(Phys::mag(r.back(to.b.z)),k),lip,zone,overhead};
  return true;
 }
 void object(V p,const Phys::Basis& r,V k,Contact hit){
  V ext=r.extent(k);
  if(!Phys::together(p-centre,extent+ext))return;
  auto& body=Coach::Street::outline(Coach::streetType(kind));
  V lower=p-ext,upper=p+ext;
  // Reject zones in local space before testing the individual cells.
  V local=to.b.back(p-to.foot),reach=Phys::mag(to.b.back(to.foot-from.foot));
  float turn=len(to.b.x-from.b.x)*(Coach::Street::plan(kind).l+1.5f);
  reach.x+=dot(Phys::mag(r.back(to.b.x)),k)+turn;
  reach.z+=dot(Phys::mag(r.back(to.b.z)),k)+turn;
  for(U mask=body.available&~missing;mask;mask&=mask-1){
   int zone=__builtin_ctz(mask);
   auto& cells=body.zone[zone];
   for(int j=0;j<cells.n;j++){
    auto& block=cells[j];V q=block.p,h=block.h;
    if(ab(q.x-local.x)>=reach.x+h.x||ab(q.z-local.z)>=reach.z+h.z)continue;
    float y0=from.foot.y+q.y+from.rise(q,zone),y1=to.foot.y+q.y+to.rise(q,zone);
    float dy=h.y+mx(ab(from.pitch),ab(to.pitch))*h.x+mx(ab(from.lean),ab(to.lean))*h.z;
    if(mx(y0,y1)+dy<=lower.y||mn(y0,y1)-dy>=upper.y)continue;
    if(clip(q,h,zone,p,r,k,hit)&&best.fraction==0)return;
   }
  }
 }
 void fixed(float step,bool* loose){
  // A ceiling lining or a carpet met edge on tears; it never holds a vehicle.
  const bool sheet=!placement&&ploughing();
  query(centre,extent,[&](int row){
   const auto& b=boxes[row];
   if((b.flags&16384)||(b.flags&255u)==8||Terrain::ignore(row)||b.p.y+b.s.y*.5f<=step)return;
   if(sheet&&b.s.y<.03f&&(b.flags&255u)!=5u)return;
   object(b.p,Phys::flat,b.s*.5f,{{},{},-1,row,b.flags});
  });
  Phys::soilQuery(centre,extent,[&](int row,const Box& b){
   if(b.p.y+b.s.y*.5f>step)object(b.p,Phys::flat,b.s*.5f,{{},{},-1,row,b.flags});
  });
  visitBodies(centre,extent,[&](int,Phys::Rigid& b){
   if(b.material==8&&!b.vehicle)return false;
   if(streetRubble(b)&&!placement){
    if(loose)*loose=true;
    return false;
   }
   // A storey on its way down breaks round a vehicle driving out from under it.
   if(b.core&&!b.pinned&&!placement&&ploughing())return false;
   if(b.p.y+b.ext.y<=step)return false;
   int row=b.pinned?b.base:-1;
   U flags=row<0?4096u:boxes[row].flags;
   for(int i=b.first;i>=0;i=Phys::parts[i].next){
    auto& cell=Phys::parts[i];V p=Phys::world(b,cell);
    if(p.y+b.r.extent(cell.h).y<=step)continue;
    if(sheet&&b.pinned&&cell.h.y<.015f&&(flags&255u)!=5u)continue;
    object(p,b.r,cell.h,{{},{},-1,row,flags});
   }
   return false;
  });
 }
 void other(HullPose pose,U mesh,U absent,int id){
  auto& t=Coach::Street::plan(mesh);
  V h={t.l+.22f,t.roof*.5f+.44f,t.w+.23f};
  V c=pose.foot+pose.b.turn({0,t.roof*.5f,0});
  if(!Phys::together(c-centre,extent+pose.b.extent(h)))return;
  // The two bumpers may already overlap after a shove. Interior seams
  // of the opposite bumper must not catch the car on the way back out.
  // Only release a shallow end overlap during straight separation.
  V travel=to.foot-from.foot;
  if(!placement&&dot(from.b.x,to.b.x)>.999999f&&len(travel)>.00001f){
   V axis=from.b.x;
   float along=dot(travel,axis),offset=dot(pose.foot-from.foot,axis);
   float reach=Coach::Street::plan(kind).l+ab(dot(axis,pose.b.x))*t.l+ab(dot(axis,pose.b.z))*t.w;
   if(along*offset<0&&ab(along)>.998f*len(travel)&&ab(offset)>reach-.19f)return;
  }
  auto& body=Coach::Street::outline(Coach::type06(mesh));
  Contact hit={{},{},id,-1,65536u|4u};
  for(U mask=body.available&~absent;mask;mask&=mask-1){
   int zone=__builtin_ctz(mask);auto& cells=body.zone[zone];
   for(int j=0;j<cells.n;j++){
    auto& block=cells[j];V half=block.h;
    half.y+=ab(pose.pitch)*half.x+ab(pose.lean)*half.z;
    const V p=pose.at(block.p,zone);if(!Phys::together(p-centre,extent+pose.b.extent(half)))continue;
    object(p,pose.b,half,hit);
   }
  }
 }
};
static bool streetBlocked(V foot,float yaw,bool placement,bool* loose){
 bool commit=loose&&!placement;
 if(commit){sweep={};streetHit={};}
 auto& t=spec(motorChoice);
 auto from=drivePose(user.eye-V{0,1.12f,0},user.yaw),to=drivePose(foot,yaw);
 if(placement)from=to=parkedPose(foot,to.b.x);
 HullSweep scan(from,to,t.mesh,placement?0:wheelState.panel.missing,placement);
 scan.fixed(placement?foot.y+.012f:foot.y-.012f+climbHeight(t),loose);
 for(int j=0;j<Actors::nNear;j++){
  int id=Actors::neighbours[j];auto& a=Actors::states[id];
  if(a.hidden||Actors::riding==id)continue;
  U kind=Actors::seeds[id].kind;if(Cars06::ship(kind)||kind==4)continue;
  U gone=Actors::dents[id].missing;
  HullPose pose=parkedPose(a.p,a.dir,kind,gone);if(mapMode&&Rail::lost(id))pose.b=Rail::lying(id);scan.other(pose,kind,gone,id);
 }
 if(scan.best.zone>=0){
  if(commit){
   streetHit=scan.best;sweep=streetHit.contact;witness=sweep.point;
   hasWitness=true;barrier06=sweep.flags;
  }
  return true;
 }
 // Parked aircraft expose point/box queries only. Refine the
 // broad query against the actual cells so a torn-off bay stays clear.
 auto overlaps=[](V p,V h){return Flight::wreckOverlap(p,h);};
 if(overlaps(scan.centre,scan.extent)){
  auto& body=Coach::Street::outline(Coach::type06(t.mesh));
  for(U mask=body.available&~scan.missing;mask;mask&=mask-1){
   int zone=__builtin_ctz(mask);auto& cells=body.zone[zone];
   for(int j=0;j<cells.n;j++){
    auto& b=cells[j];V p=to.at(b.p,zone),h=to.b.extent(b.h);
    if(p.y+h.y<=foot.y+.035f||!overlaps(p,h))continue;
    if(!placement&&overlaps(from.at(b.p,zone),from.b.extent(b.h)))continue;
    if(commit){
     V q=b.p;q.x+=user.v>=0?b.h.x:-b.h.x;
     sweep={{},to.at(q,zone)};streetHit={sweep,q,0,0,0,zone,false};
    }
    return true;
   }
  }
 }
 return false;
}
