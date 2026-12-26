// Inside an airframe lying at an angle. Its floor, ceiling, bulkheads, round
// shell and the seats still bolted in are all solid, and whichever of them is
// underneath is the ground. A hole cut through any of them is a way out.
struct Shell {
 Upright::Slab slab[160];int n;float reach,z0,end,round;
 template<class F>void each(V c,float r,F f){
  V a;float d;
  for(int i=0;i<n;i++){
   auto& s=slab[i];if(!Upright::against(c,r,s.p,s.h,a,d))continue;
   if(s.tag&&currentAir().tears){V p=c-a*(r-d);if(emptySkin(p)&&emptySkin(p+V{a.y?.13f:0,0,a.z?0:.13f})&&emptySkin(p-V{a.y?.13f:0,0,a.z?0:.13f}))continue;}
   f(a,d);
  }
  float out=__builtin_sqrtf(c.x*c.x+c.y*c.y);d=out+r-reach;
  if(d>0&&out>.01f&&out<reach+.05f&&c.z>round-.1f&&c.z<end+.1f){
   a={-c.x/out,-c.y/out,0};V p={-a.x*reach,-a.y*reach,c.z};
   {auto& m=currentAir();auto& e=doorway[m.model];if(inDoorway(m,p,.12f)&&p.y>e.sill-.15f&&p.y<e.sill+e.height+.25f)return;}
   // The strip between the floor and a hole somebody fits through is stepped over.
   if(currentAir().tears&&ab(p.x)>.4f*reach){const float deck=currentAir().model==7&&p.y>.2f?.4f:cabin[currentAir().model].floor,x=p.x<0?-reach:reach;if(p.y<deck+.6f){int open=0;for(int k=0;k<4;k++)open+=emptySkin({x,deck+.4f+.35f*k,p.z});if(open==4)return;}}
   if(!(currentAir().tears&&emptySkin(p)&&emptySkin(p+V{0,0,.14f})&&emptySkin(p-V{0,0,.14f})))f(a,d);
  }
 }
 void add(V lo,V hi,int skin=0){if(n<160&&hi.x>lo.x&&hi.z>lo.z)slab[n++]={(lo+hi)*.5f,(hi-lo)*.5f,skin};}
};
static bool tellShell; // the checks ask what holds somebody
static void moveTilted(int who,V wish,float dt){
 auto& a=currentAir();auto& s=a.walkers[who];auto& c=cabin[a.model];auto q=a.orient();
 auto& front=fore[a.model];const bool ahead=inFore(a.model,s.local);
 static Shell w;w.n=0;w.z0=w.round=c.z0;w.end=a.snapped?mn(a.seam,cabinEnd[a.model]):cabinEnd[a.model];w.reach=c.half;
 bool jumbo=a.model==7;float h=c.half,top=jumbo?2.98f:c.floor+c.ceiling;
 w.add({-h,c.floor-.4f,w.z0},{h,c.floor,w.end},1);w.add({-h,top,w.z0},{h,top+.4f,w.end},1);
 if(front.n)for(int i=0;i<front.n;i++){auto& b=front.box[i];if(b.lo.z<s.local.z+3.2f&&b.hi.z>s.local.z-3.2f&&b.lo.z<w.end)w.add(b.lo,b.hi,1);}
 else w.add({-h,-h,w.z0-.4f},{h,h,w.z0},1);
 if(!a.snapped||w.end<a.seam)w.add({-h,-h,w.end},{h,h,w.end+.4f},1);
 if(jumbo){
  w.add({-h,.18f,w.z0+(front.n?2.f:0.f)},{h,.4f,mn(10.f,w.end)},1);w.add({.67f,.18f,10},{h,.4f,mn(15.f,w.end)},1);w.add({-h,.18f,15},{h,.4f,w.end},1);
  for(int i=0;i<14;i++)w.add({-h,-2.4f+.2f*i,10+.357f*i},{.67f,-2.2f+.2f*i,mn(w.end,10.36f+.357f*i)});
 }
 for(U j=0;j<chairs[a.model].n;j++){V p=centreOfSeat[a.model][j],e=extentOfSeat[a.model][j];if(ab(p.z-s.local.z)>e.z+2.6f||ab(p.y-s.local.y)>4.f||!CabinKit06::mounted(a,j))continue;
  // Seat bases are solid. Backs give way, or nobody could lean along a tilted aisle.
  w.add(p-e,{p.x+e.x,p.y+e.y*.1f,p.z+e.z});
  // Hanging from the floor over somebody on the roof, or nearly upright, the backs hold as well.
  if(ab(q.y.y)>.6f)w.add({p.x-e.x*.9f,p.y,p.z},{p.x+e.x*.9f,p.y+e.y,p.z+e.z});}
 if(front.n)w.z0=deckFront(a.model);
 float tall=mn(c.ceiling-.04f,c.eyes*1.12f);if(ahead)tall=mn(tall,front.tall);
 Upright::Shape shape={stanceUp(a,who),mn(.23f,.145f*c.eyes),Gait::body[who].down?tall*.6f:tall,mn(.62f,.5f*tall),.3f*c.eyes,0,weight07[who]-1};
 auto& b=standing07[who];b.foot=s.local;b.v=s.v;b.grounded=s.support!=0;
 // Thrown right over, the body turns about its middle, not its feet.
 {V& was=lastUp07[who];if(dot(was,shape.up)<.97f&&dot(was,was)>.5f)b.foot+=(was-shape.up)*(.5f*tall);was=shape.up;}
 V shock={};if(a.crashed)shock=-q.inverse(limit((a.v-s.lastVelocity)/dt,34.f));
 {const V blow=airPull(a,s.local+shape.up*.9f)*(1-.45f*Gait::body[who].low);const float gale=len(blow);if(gale>.5f)shock+=blow*(s.support?mx(0,1-5.5f/gale):1.f);}
 s.lastVelocity=a.v;
 Upright::move(w,shape,b,q.inverse(wish),dt,s.jump!=0,shock);s.jump=0;
 if(tellShell){tellShell=false;const V d=norm(q.inverse(wish)+V{.0001f,0,0});logline("HOLD tall %.2f of %.2f grounded %d wish %.2f %.2f %.2f reach %.2f",b.tall,shape.tall,b.grounded,d.x,d.y,d.z,w.reach);
  for(int k=0;k<5;k++){const V p=b.foot+shape.up*(shape.radius+k*.35f)+d*.12f;for(int i=0;i<w.n;i++){Shell one=w;one.n=1;one.slab[0]=w.slab[i];one.reach=99;one.each(p,shape.radius,[&](V n,float g){logline("HOLD  %d slab %.2f %.2f %.2f half %.2f %.2f %.2f tag %d n %.2f %.2f %.2f deep %.3f",k,w.slab[i].p.x,w.slab[i].p.y,w.slab[i].p.z,w.slab[i].h.x,w.slab[i].h.y,w.slab[i].h.z,w.slab[i].tag,n.x,n.y,n.z,g);});}Shell one=w;one.n=0;one.each(p,shape.radius,[&](V n,float g){logline("HOLD  %d round n %.2f %.2f deep %.3f",k,n.x,n.y,g);});}}
 s.local=b.foot;s.v=b.v;s.support=b.grounded;
 V mid=b.foot+shape.up*(b.tall*.5f);
 float out=__builtin_sqrtf(mid.x*mid.x+mid.y*mid.y);
 if(out>h+.12f||mid.z<w.z0-.12f||mid.z>w.end+.12f||mid.y<c.floor-.15f||mid.y>top+.15f){
  s.outside=1;
  if(a.crashed||q.y.y<.5f){
   V eye=leaveSeat(who);auto& u=who?guest:user;float ground=bed(eye,3.f);
   if(ground>eye.y-1.69f){u.eye.y=ground+1.692f;lastFallEye06[who]=s.exit=u.eye;}
   return;
  }
 }
 auto& u=who?guest:user;u.eye=a.p+q.rotate(localEyes(s));u.grounded=s.support!=0;
}
