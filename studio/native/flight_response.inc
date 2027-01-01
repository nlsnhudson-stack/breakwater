// Contacts feed the ordinary, replayable world edit path. The debris impulse
// receives real velocity; severity and incision radius are independent.
static int cut(V p,V v,float radius,float energy){
 auto& a=currentAir();
 ++a.cutCount;
 int n=execute({simTick,0,p,v,radius,energy,0},true);
 if(n){a.impacts+=n;++a.perforations;}
 return n;
}
static void roof(const Contact& h,float mass,V v){
 auto& a=currentAir();
 if(h.normal.y>.56f&&h.group>0&&mass>1.2f&&a.age>=a.nextRoof){
  execute({simTick,-4,h.point,{float(h.group),mx(0,-v.y),0},mass},true);
  a.nextRoof=a.age+12;
 }
}
static bool paid(int row){
 for(int i=0;i<currentAir().braceCount;i++)if(currentAir().brace[i]==row)return true;
 return false;
}
static bool carry(Contact h,int k,V position,V& v,V& w){
 auto& a=currentAir();auto& part=a.spar[k];bool main=!k;
 if(h.flags&4096)return false;
 a.lastContact=a.age;
 int& next=part.next;
 if(a.age<next||a.cutCount>=3)return false;
 float speedNow=len(v),cruise=speed(a.model);
 if(speedNow<.01f)return false;
 float edge=h.incoming/speedNow;if(edge<.17f&&h.depth<.28f)return false;
 V aim=v/speedNow;
 float r=main?fleet[a.model].spec.impact:clamp(h.r*1.12f+.79f,.88f,1.93f);
 V centre=h.sample*.55f+h.point*.45f+aim*(r*.33f);
 float cost=h.resistance*(mn(h.size.x,mn(h.size.y,h.size.z))<.38f?.32f:1);
 int brace=h.flags&256?h.row:-1;
 if(main){
  query(centre,V{.5f,.5f,.5f}*r,[&](int row){
   const auto& box=boxes[row];
   if(brace>=0||Terrain::ignore(row)||Phys::dist2(centre,box.p,box.s*.5f)>.25f*r*r)return;
   if(box.flags&256)brace=row;
   else if(mn(box.s.x,mn(box.s.y,box.s.z))>.45f)cost=mx(cost,hardness(box.flags));
  });
  if(brace>=0)cost=paid(brace)?.22f:3.4f;
  else if(edge<.27f)cost*=.29f;
 }
 float mass=massFor(0),arm2=dot(cross(h.point-position,h.normal),cross(h.point-position,h.normal));
 float inertia=.052f*length(a.model)*length(a.model)+.019f*span(a.model)*span(a.model);
 float effective=mass/(1+arm2/mx(.1f,inertia));
 if(k)effective=mn(effective,massFor(k));
 Materials::Strike impact(mx(.01f,effective),h.incoming);
 float thickness=clamp(h.thickness,.065f,3.2f);
 cost=mx(cost,.045f);
 r=impact.radius(r,thickness,cost);
 float work=Materials::perforation(r,thickness,cost);
 if(r<.12f||impact.energy<=work)return false;
 centre=h.point+aim*mn(r*.46f,.5f*thickness);
 float energy=clamp(impact.momentum/(mass*cruise),.12f,1);
 next=a.age+(main?2:3);
 int n=cut(centre,v,r,energy*(main?1:.48f));
 if(!n)return h.row<0||removed[h.row];
 if(main&&brace>=0&&!paid(brace)&&a.braceCount<24)a.brace[a.braceCount++]=brace;
 --a.budget;
 // Charge for the stock actually removed, including overlapping layers.
 float spent=mx(.35f*work,Phys::lastDamage.work*Materials::workPerVolume);
 {
  h.resistance=mx(cost,.12f);
  if(k&&(h.flags&255)<5)part.strain+=.23f*energy;
  tear(k,h,v);
 }
 float loss=mn(speedNow,impact.loss(spent)*impact.mass/mass);
 v-=aim*loss;
 V turn=cross(h.point-position,-aim)*loss;
 w=limit(w+turn*(main?.00046f:.0016f),.27f);
 return true;
}
// A free fragment cannot act as a fixed ramp. Give it the opposite
// impulse through the replay journal and limit overlap correction to
// the aircraft's share of the relative motion.
static bool displace(const Contact& h,float mass,V& velocity,V& next){
 if(!h.rigidId||h.rigidId>Phys::bodies.n)return false;
 auto& r=Phys::bodies[h.rigidId-1];
 if(r.core||r.pinned||(r.vehicle&&r.mass>.6f)||r.mass<=0)return false; // a loose car panel is no wall
 float share=r.mass/(r.mass+mass);
 float closing=mx(0,-dot(velocity-r.v,h.normal));
 float kick=mn(8.f,closing*(1-share));
 if(r.asleep&&kick>.14f&&execute({simTick,-3,h.point,-h.normal*kick,0,float(h.rigidId-1),2},true)){
  velocity+=h.normal*(kick*r.mass/mass);
 }else{
  velocity+=h.normal*(closing*share);
 }
 next+=h.normal*(share*mn(.024f,h.depth));
 return true;
}
static bool breach(const Contact& h,int body,int part,V p,float mass,V& v,V& w){
 auto& a=currentAir();V n=h.normal,arm=h.point-p;
 float speed2=dot(v,v);if(speed2<15||(h.flags&4096))return false;
 float vn=mx(0,-dot(v,n)),glance=mx(0,speed2-vn*vn);
 float strike=vn+clamp(-dot(n,cross(w,arm)),-vn*.35f,6);
 bool deck=n.y>.56f;
 if(strike<2.65f&&(!deck||v.y>=-.8f||glance<365))return false;
 if(!body&&part)mass=mn(mass,massFor(part)*1.5f);
 float energy=.5f*mass*mn(speed2,strike*strike+glance*(deck?clamp(strike*.008f,0,.073f):.017f));
 float thickness=clamp(h.thickness,.08f,3.2f);
 float r=clamp(h.r*1.36f+.39f,.62f,1.76f),radius=fleet[a.model].spec.radius;
 if(!body&&!part)r=mx(r,radius*1.34f);
 if(part==4||part==5)r=mx(r,.48f+.38f*radius);
 float strength=h.resistance*(.38f+1.46f*thickness)*((h.flags&256)?3.25f:1);
 float work=Materials::perforation(r,thickness,h.resistance*((h.flags&256)?3.25f:1));
 if(energy<work)return false;
 auto& patch=a.piece[body];V offset=h.point-patch.cutPoint;
 if(a.age-patch.cutTick<=1&&dot(offset,offset)<patch.cutRadius*patch.cutRadius*.37f)return true;
 if(a.cutCount>=4)return deck&&v.y<-3&&a.age-patch.cutTick<=1;
 float margin=clamp(__builtin_sqrtf(energy/work),1,4);
 float reach=mn(3.95f,r*(.9f+.105f*margin));
 V centre=h.point-n*mn(.24f*reach,thickness*.5f);
 if(deck)centre+=norm(v+n*vn)*(.21f*reach);
 if(!cut(centre,v,reach,clamp(__builtin_sqrtf(energy)*.01f,.12f,1)))return false;
 patch.cutTick=a.age;patch.cutPoint=centre;patch.cutRadius=reach;
 float fraction=clamp(Phys::lastDamage.lostVolume/mx(.04f,reach*reach*thickness*2.5f),.2f,1.55f);
 float spent=work*fraction*(.76f+.24f*margin);
 float ratio=mn(1,spent/mx(.1f,.5f*mass*speed2));
 float impulse=mn(.36f*vn,2*spent/mx(.1f,mass*(vn+.32f*__builtin_sqrtf(glance))));
 if(!body&&a.age>=a.spar[part].next){tear(part,h,v);a.spar[part].next=a.age+3;}
 if(v.y<-2)roof(h,mass,v);
 v=norm(v+n*impulse)*(__builtin_sqrtf(speed2*(1-ratio))*(1-mn(.095f,.008f*strength*fraction)));
 w=limit(w+cross(arm,n*impulse)*(.35f/mx(2.8f,dot(arm,arm)*.54f)),body?3.7f:1.7f);
 return true;
}
static void resolve(const Contact& h,int body,int part,V p,V& next,V& v,V& w){
 auto& a=currentAir();auto& b=a.piece[body];
 float mass=body?b.mass:massFor(0),q=len(v);
 if(!body&&a.carrying&&a.budget>0&&carry(h,part,p,v,w))return;
 if(breach(h,body,part,p,mass,v,w))return;
 if(!body&&part&&a.spar[part].due&&q>5)return;
 // Out of cuts for this tick is not the same as a wall that holds.
 if(mapMode&&!(h.flags&4096)&&a.cutCount>=4&&q>14&&h.normal.y<.56f){v=v*.88f;return;}
 V n=h.normal,arm=h.point-p;float inward=mn(0,dot(v,n));
 if(!body&&q>5&&a.age>=a.spar[part].next){
  tear(part,h,v);a.spar[part].next=a.age+9;
 }
 if(!body&&(!part||!a.spar[part].due))roof(h,mass,v);
 float ratio=q>12&&-inward<q*.45f?.61f:body?1.13f:1.04f;
 V impulse=n*(-inward*ratio);
 v+=impulse;
 w=limit(w+cross(arm,impulse)*(.35f/mx(2.8f,dot(arm,arm)*.54f)),body?3.7f:1.7f);
 // Resolve just the inward component at the time of impact. Preserve
 // tangential travel and avoid snapping the whole airframe to a roof.
 float into=mn(0,dot(next-p,n));
 next+=n*(-into*(1-h.t)+clamp((h.depth-.008f)*.32f,0,.035f));
 if(n.y>.56f){
  if(q<3&&ab(v.y)<.35f)v.y=0;
  v=v*(1.f-(body?.075f:.035f));w=w*.84f;
  if(q<.2f){v={};w={};}
 }
}
#include "contact06.inc"
#include "plough.inc"
// Leaves and twigs give way to a plane as well. They cost it a little speed.
static void rustle(V before,Attitude q){
 auto& a=currentAir();const float v=len(a.v);if(!mapMode||replay||v<4||before.y>70)return;
 const float l=length(a.model)*.5f,s=span(a.model)*.5f,r=fleet[a.model].spec.radius;
 const Greenery::Shape parts[2]={{{0,0,0},{l,r*.9f,r*.9f}},{{0,-.2f*r,0},{mx(1.1f,l*.18f),mx(.35f,r*.3f),s*.97f}}};
 const float felt=Greenery::brush(before,q.rotate({0,0,-1}),q.rotate({1,0,0}),q.rotate({0,1,0}),parts,2,a.v,mx(l,s)+2,16);
 if(felt>0)a.v=a.v*(1-mn(.05f,.006f*felt/__builtin_sqrtf(mx(.5f,massFor(0)*.1f))));
}
static void sweep(V before,Attitude previous,V& next,Attitude after){
 rustle(before,previous);
 if(Plough::step(before,previous,next,after))return;
 auto& a=currentAir();Contact h[6]={};survey(h,0,before,previous,next,after,{});
 for(int j=0;j<6;++j){
  int k=-1;
  for(int i=0;i<6;i++)if(h[i].found&&(k<0||h[i].t<h[k].t))k=i;
  if(k<0)break;
  auto& hit=h[k];hit.found=false;
  if(hit.rigidId&&displace(hit,massFor(0),a.v,next))continue;
  if(!a.crashed&&wing(k)){
   if(wingTrack(hit,k,next)&&a.cutCount<4){
    // A second contact along the span must be against material left
    // after the first edit. Never reuse a body pointer across that edit.
    Contact again[6]={};
    survey(again,0,before,previous,next,after,{},k);
    auto& other=again[k];
    if(other.found&&len(other.local-hit.local)>.93f*(hit.r+other.r))
     wingTrack(other,k,next);
   }
   continue;
  }
  if(!a.crashed&&k){
   auto& spar=a.spar[k];if(a.age<spar.next)continue;
   // An attached tail or nacelle can transfer only its share of the
   // airframe momentum before its mount yields.
   float mass=massFor(0),partMass=mx(.01f,massFor(k));
   Materials::Strike strike(partMass,hit.incoming);
   float thickness=clamp(hit.thickness,.04f,3.2f);
   float stock=mx(.05f,Phys::hardness06(hit.row));
   float radius=mn(1.74f,strike.radius(hit.r+.33f,thickness,stock));
   float work=Materials::perforation(radius,thickness,stock);
   float spent=strike.energy;
   if(!(hit.flags&4096)&&a.cutCount<3&&radius>.1f&&strike.energy>work&&
      cut(hit.point,a.v,radius,clamp(strike.energy/2500.f,.08f,1)))
    spent=mx(work,Phys::lastDamage.work*Materials::workPerVolume);
   tear(k,hit,a.v);spar.next=a.age+4;
   float inward=mx(0,-dot(a.v,hit.normal));
   a.v+=hit.normal*mn(inward,strike.loss(spent)*partMass/mass);
   a.assist=0;
   continue;
  }
  if(!a.crashed)crash(hit.point,false,false);
  resolve(hit,0,k,before,next,a.v,a.omega);
 }
}
static float runway(V p,float depth){
 // Do not accidentally snap the aircraft up onto an interior floor, a
 // building edge or its own freshly detached rubble. Deck support and
 // moving slabs use the swept contact solver above.
 if(p.y-depth>.28f)return -1000;
 float highest=-1000;
 query({p.x,p.y-depth*.5f,p.z},{.001f,depth*.5f,.001f},[&](int row){
  if(Terrain::ignore(row))return;
  const auto& b=boxes[row];float top=b.p.y+.5f*b.s.y;
  if(top<=.28f&&top<=p.y+.0001f&&top>=p.y-depth)highest=mx(highest,top);
 });
 return Terrain::floor(p,depth,highest);
}
#include "flight_fragments.inc"
