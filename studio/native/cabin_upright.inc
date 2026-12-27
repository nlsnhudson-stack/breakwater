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
   if(currentAir().tears&&ab(p.x)>.4f*reach){const float deck=currentAir().model==7&&p.y>.2f?upDeck:cabin[currentAir().model].floor,x=p.x<0?-reach:reach;if(p.y<deck+.6f){int open=0;for(int k=0;k<4;k++)open+=emptySkin({x,deck+.4f+.35f*k,p.z});if(open==4)return;}}
   if(!(currentAir().tears&&emptySkin(p)&&emptySkin(p+V{0,0,.14f})&&emptySkin(p-V{0,0,.14f})))f(a,d);
  }
 }
 void add(V lo,V hi,int skin=0){if(n<160&&hi.x>lo.x&&hi.z>lo.z)slab[n++]={(lo+hi)*.5f,(hi-lo)*.5f,skin};}
};
static bool tellShell; // the checks ask what holds somebody
// On the way down in half an aircraft everybody grabs what they can reach: the back
// of a seat, or the wall. Hands hold about three times a body's weight, and a knock
// takes them off for a moment. Held, somebody can still pull themselves along.
struct Hands {float strain;int off;bool on;};static Hands hands[2];
static bool handhold(const State& a,V chest){
 for(U j=0;j<chairs[a.model].n;j++){const V p=centreOfSeat[a.model][j],o=Phys::mag(chest-p)-extentOfSeat[a.model][j];if(o.z<.75f&&o.x<.75f&&o.y<1.3f&&CabinKit06::mounted(a,j))return true;}
 return __builtin_sqrtf(chest.x*chest.x+chest.y*chest.y)>wallAt(a,chest)-.95f*grown-.12f&&!(a.tears&&emptySkin(norm(V{chest.x,chest.y,0})*wallAt(a,chest)+V{0,0,chest.z}));
}
static bool holdOn(const State& a,int who,V chest,V felt,bool jump,float dt){
 auto& h=hands[who];const bool was=h.on;h.on=false;if(!a.snapped||!a.crashed||(len(carried(a))<2.5f&&len(a.omega)<.5f)){h={};return false;}
 h.strain=mx(0,h.strain*(1-3*dt)+(len(felt)-30)*dt);if(h.strain>3.2f){h.strain=0;h.off=50;}if(jump)h.off=30;
 if(h.off>0){--h.off;return false;}
 return h.on=handhold(a,chest)||(was&&handhold(a,chest*.97f));
}
static void moveTilted(int who,V wish,float dt){
 auto& a=currentAir();auto& s=a.walkers[who];auto& c=cabin[a.model];auto q=a.orient();
 auto& front=fore[a.model];const bool ahead=inFore(a.model,s.local);
 static Shell w;float lo,hi;reachOf(a,pieceNow,lo,hi);w.n=0;w.z0=w.round=lo;w.end=hi;w.reach=c.half;
 bool jumbo=a.model==7;float h=c.half,top=jumbo?topDeck:c.floor+c.ceiling;
 w.add({-h,c.floor-.4f,w.z0},{h,c.floor,w.end},1);w.add({-h,top,w.z0},{h,top+.4f,w.end},1);
 if(pieceNow){} // open where it tore
 else if(front.n)for(int i=0;i<front.n;i++){auto& b=front.box[i];if(b.lo.z<s.local.z+3.2f&&b.hi.z>s.local.z-3.2f&&b.lo.z<w.end)w.add(b.lo,b.hi,1);}
 else w.add({-h,-h,w.z0-.4f},{h,h,w.z0},1);
 if(!a.snapped||w.end<(!pieceNow?a.seam:pieceNow==aftBay?a.piece[aftBay].hi:1e9f))w.add({-h,-h,w.end},{h,h,w.end+.4f},1);
 if(jumbo){
  const float under=.18f*grown;w.add({-h,under,w.z0+(front.n&&!pieceNow?2.f*grown:0.f)},{h,upDeck,mn(stairsFrom,w.end)},1);w.add({stairsSide,under,mx(stairsFrom,w.z0)},{h,upDeck,mn(stairsTo,w.end)},1);w.add({-h,under,mx(stairsTo,w.z0)},{h,upDeck,w.end},1);
  for(int i=0;i<14;i++)w.add({-h,lowDeck+.2f*grown*i,mx(w.z0,stairsFrom+.357f*grown*i)},{stairsSide,lowDeck+.2f*grown*(i+1),mn(w.end,stairsFrom+(.36f+.357f*i)*grown)});
 }
 for(U j=0;j<chairs[a.model].n;j++){V p=centreOfSeat[a.model][j],e=extentOfSeat[a.model][j];if(ab(p.z-s.local.z)>e.z+2.6f||ab(p.y-s.local.y)>4.f||!CabinKit06::mounted(a,j))continue;
  // Seat bases are solid. Backs give way, or nobody could lean along a tilted aisle.
  w.add(p-e,{p.x+e.x,p.y+e.y*.1f,p.z+e.z});
  // Hanging from the floor over somebody on the roof, or nearly upright, the backs hold as well.
  if(ab(q.y.y)>.6f)w.add({p.x-e.x*.9f,p.y,p.z},{p.x+e.x*.9f,p.y+e.y,p.z+e.z});}
 if(front.n&&!pieceNow)w.z0=deckFront(a.model);
 float tall=mn(c.ceiling-.04f,c.eyes*1.12f);if(ahead)tall=mn(tall,front.tall);
 Upright::Shape shape={stanceUp(a,who),mn(.23f,.145f*c.eyes),Gait::body[who].down?tall*.6f:tall,mn(.62f,.5f*tall),.3f*c.eyes,0,weight07[who]-1};
 auto& b=standing07[who];b.foot=s.local;b.v=s.v;b.grounded=s.support!=0;
 // Thrown right over, the body turns about its middle, not its feet.
 {V& was=lastUp07[who];if(dot(was,shape.up)<.97f&&dot(was,was)>.5f)b.foot+=(was-shape.up)*(.5f*tall);was=shape.up;}
 V shock={};if(a.crashed)shock=-q.inverse(limit((carried(a)-s.lastVelocity)/dt,34.f));
 {const V blow=airPull(a,s.local+shape.up*.9f)*(1-.45f*Gait::body[who].low);const float gale=len(blow);if(gale>.5f)shock+=blow*(s.support?mx(0,1-5.5f/gale):1.f);}
 const V jolt_=(carried(a)-s.lastVelocity)*(1/dt);s.lastVelocity=carried(a);
 bool held=false;if(holdOn(a,who,b.foot+shape.up*1.1f,q.inverse(V{0,-9.81f,0}-jolt_),s.jump!=0,dt)){Upright::Shape light=shape;light.heavy=-1;light.reach=0;b.grounded=false;b.v=q.inverse(wish)*.4f;Upright::move(w,light,b,q.inverse(wish)*.4f,dt,false);b.grounded=held=true;
  // However it turns over about them, they keep hold inside it.
  for(int k=0;k<8;k++){const V m=b.foot+shape.up*(b.tall*.5f);const float r=__builtin_sqrtf(m.x*m.x+m.y*m.y),low=c.floor+.1f;V in={};if(r>h-.1f)in-=V{m.x,m.y,0}*(mn(.08f,r-h+.1f)/r);if(m.y<low)in.y+=mn(.08f,low-m.y);if(m.y>top-.1f)in.y-=mn(.08f,m.y-top+.1f);if(dot(in,in)<1e-6f)break;b.foot+=in;}}
 else Upright::move(w,shape,b,q.inverse(wish),dt,s.jump!=0,shock);s.jump=0;
 // Nobody is squeezed out through a floor, a roof or a wall that is still whole.
 if(!held&&a.crashed){const V m=b.foot+shape.up*(b.tall*.5f);const V side=norm(V{m.x,m.y+.0001f,0})*wallAt(a,m)+V{0,0,m.z};
  const bool open=(a.tears&&(emptySkin(side)||emptySkin({m.x,c.floor-.2f,m.z})))||(doorOpen(a)&&ab(m.z-doorway[a.model].z)<1.6f);
  if(!open&&!ahead){held=true;const float r=__builtin_sqrtf(m.x*m.x+m.y*m.y);if(r>h)b.foot-=V{m.x,m.y,0}*((r-h)/r);if(m.y<c.floor+.05f){b.foot.y+=c.floor+.05f-m.y;b.v.y=mx(0,b.v.y);}if(m.y>top-.05f){b.foot.y-=m.y-top+.05f;b.v.y=mn(0,b.v.y);}}}
 if(tellShell){tellShell=false;const V d=norm(q.inverse(wish)+V{.0001f,0,0});logline("HOLD tall %.2f of %.2f grounded %d wish %.2f %.2f %.2f reach %.2f",b.tall,shape.tall,b.grounded,d.x,d.y,d.z,w.reach);
  for(int k=0;k<5;k++){const V p=b.foot+shape.up*(shape.radius+k*.35f)+d*.12f;for(int i=0;i<w.n;i++){Shell one=w;one.n=1;one.slab[0]=w.slab[i];one.reach=99;one.each(p,shape.radius,[&](V n,float g){logline("HOLD  %d slab %.2f %.2f %.2f half %.2f %.2f %.2f tag %d n %.2f %.2f %.2f deep %.3f",k,w.slab[i].p.x,w.slab[i].p.y,w.slab[i].p.z,w.slab[i].h.x,w.slab[i].h.y,w.slab[i].h.z,w.slab[i].tag,n.x,n.y,n.z,g);});}Shell one=w;one.n=0;one.each(p,shape.radius,[&](V n,float g){logline("HOLD  %d round n %.2f %.2f deep %.3f",k,n.x,n.y,g);});}}
 s.local=b.foot;s.v=b.v;s.support=b.grounded;
 V mid=b.foot+shape.up*(b.tall*.5f);
 float out=__builtin_sqrtf(mid.x*mid.x+mid.y*mid.y);
 if((!held&&(out>h+.12f||mid.y<c.floor-.15f||mid.y>top+.15f))||mid.z<w.z0-.12f||mid.z>w.end+.12f){
  s.outside=1;
  if(a.crashed||q.y.y<.5f){
   V eye=leaveSeat(who);auto& u=who?guest:user;float ground=bed(eye,3.f);
   if(ground>eye.y-1.69f){u.eye.y=ground+1.692f;lastFallEye06[who]=s.exit=u.eye;}
   return;
  }
 }
 auto& u=who?guest:user;u.eye=a.p+q.rotate(localEyes(s));u.grounded=s.support!=0;
}
