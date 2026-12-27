// What holds a seat to the floor, and what becomes of it when that gives. Every
// seat has so much strength. Bullets, blasts, hard stops and the rush of air use
// it up. A loose one tumbles about inside the cabin, off the floor, the walls, the
// roof and the other seats, until it lies still or finds a hole. Hit it again and
// the back breaks off the base.
constexpr int inCabin=3; // Debris::away: everything about it is in the frame of the aircraft
struct SeatWear {const State* of;int model,age,stamp,shaken,off;V last,lastOff[2];float used[640];};
static SeatWear seatWears[8];
static SeatWear& wearOf(const State& a){
 SeatWear* k=nullptr;for(auto& q:seatWears)if(q.of==&a)k=&q;if(!k){k=seatWears;for(auto& q:seatWears){if(!q.of){k=&q;break;}if(q.stamp<k->stamp)k=&q;}k->of=nullptr;}
 if(k->of!=&a||k->model!=a.model||a.age<k->age){k->of=&a;k->model=a.model;k->shaken=k->off=0;k->last=a.v;memset(k->used,0,sizeof k->used);}k->age=a.age;k->stamp=simTick;return *k;
}
static V seatHalf(const State& a,const Fitting& f){V e=extentOfSeat[a.model][f.item];if(f.part==1)e.y*=.45f;if(f.part==2){e.y*=.55f;e.z=mn(e.z,.16f);}return e;}
static void turned(Debris& b,const Attitude& q){b.pitch=atan2f(-q.z.y,__builtin_sqrtf(q.z.x*q.z.x+q.z.z*q.z.z));b.yaw=atan2f(-q.z.x,q.z.z);const auto level=basis(b.yaw,b.pitch,0);b.bank=atan2f(-dot(q.x,level.y),dot(q.x,level.x));}
static Attitude together(const Attitude& a,const Attitude& b){return {a.rotate(b.x),a.rotate(b.y),a.rotate(b.z)};}
// Where a loose seat is in the world, wherever it is tumbling.
Debris fittingBody(const State& a,int i){
 Debris b=a.fittings[i].body;if(b.away!=inCabin)return b;InPiece in(a,shellOwner(a,b.pivot.z));const auto q=a.orient();const auto o=together(q,b.orient());b.p=a.p+q.rotate(b.p);b.v=a.v+q.rotate(b.v);turned(b,o);return b;
}
static int kept_=0; // room left for the ones somebody will want out of the way
static Fitting* spare(State& a,U item,U part){
 if(a.looseCount>=seatCap[a.model]-kept_)return nullptr;int slot=a.looseCount++;while(slot&&(a.fittings[slot-1].item>item||(a.fittings[slot-1].item==item&&a.fittings[slot-1].part>part))){a.fittings[slot]=a.fittings[slot-1];--slot;}
 auto& f=a.fittings[slot];f={};f.item=item;f.part=part;return &f;
}
// Off its mountings, at this speed through the cabin.
static bool seatComesOff(State& a,int item,V along,V spin={}){
 if(item<0||!CabinKit06::mounted(a,item))return false;Fitting* f=spare(a,U(item),0);if(!f)return false;auto& b=f->body;const V c=centreOfSeat[a.model][item];
 b.away=inCabin;b.pivot=c;b.p=c;b.mass=.075f;b.v=limit(along,24);const float n=Phys::noise(U(item)*31u+U(a.age));if(dot(spin,spin)<.01f)spin=cross(V{0,-.4f,0},b.v)*1.1f+V{n-.5f,Phys::noise(U(item)*7u+3)-.5f,n*2-1}*1.4f;b.omega=limit(spin,8);
 wearOf(a).used[item]=1;Audio::cue(Audio::Bend,a.p+a.orient().rotate(c),.34f);return true;
}
static bool strainSeat(State& a,int item,float by,V along){auto& w=wearOf(a);if(!CabinKit06::mounted(a,item))return false;w.used[item]+=by;return w.used[item]>=1&&seatComesOff(a,item,along);}
// The nearest one that is still standing.
static void loosenSeat(V point,V velocity){
 auto& a=currentAir();float distance=64;int item=-1;for(U i=0;i<chairs[a.model].n;i++){const V d=centreOfSeat[a.model][i]-point;const float l=dot(d,d);if(l<distance&&CabinKit06::mounted(a,i)){distance=l;item=int(i);}}
 V from=a.v;if(a.impactTick&&a.age-a.impactTick<16)from+=(a.impactV-a.v)*clamp(.5f-.04f*float(a.age-a.impactTick),0,.5f);const V way=a.orient().inverse(velocity-a.v);(void)from;
 kept_=mapMode&&!single[a.model]?10:0;seatComesOff(a,item,norm(way+V{0,.2f,0})*mn(len(way)*.6f,11.f));kept_=0;
}
// A blast in the cabin: near enough it takes them off, further away it only weakens them.
static void blastSeats(State& a,V p,V half){
 if(!mapMode)return;const float size=mx(.35f,mx(half.y,half.z));int freed_=0;
 for(U i=0;i<chairs[a.model].n&&freed_<9;i++){const V d=centreOfSeat[a.model][i]-p;const float l=len(V{d.x/(half.x+.35f),d.y/(half.y+.45f),d.z/(half.z+.35f)});if(l>1.7f)continue;const V in=norm(V{-p.x*.6f,.35f*size,0}+d*(.5f/size)+V{0,.001f,0});if(strainSeat(a,int(i),1.75f-l*.95f,in*(3.5f+3.5f*Phys::noise(i*13u+U(a.age)))))++freed_;}
}
// The back off the base.
static bool splitSeat(State& a,int slot){
 Fitting whole=a.fittings[slot];if(whole.part||a.looseCount>=seatCap[a.model]||!fore[a.model].cut[1])return false;for(int k=slot;k+1<a.looseCount;k++)a.fittings[k]=a.fittings[k+1];a.fittings[--a.looseCount]={};
 const V c=centreOfSeat[a.model][whole.item],e=extentOfSeat[a.model][whole.item];const auto q=whole.body.orient();
 for(U part=1;part<3;part++){Fitting* f=spare(a,whole.item,part);if(!f)return false;const V at=part==1?V{0,-.5f*e.y,0}:V{0,.38f*e.y,.45f*e.z};f->body=whole.body;auto& b=f->body;b.pivot=c+at;b.p+=q.rotate(at);b.v+=q.rotate(at)*(3.2f)+cross(b.omega,q.rotate(at));b.mass*=.5f;b.omega+=q.x*(part==1?-2.f:3.f);b.quiet=0;}
 return true;
}
static int looseHit(const State& a,V eye,V d,float& reach){
 int slot=-1;for(int i=0;i<a.looseCount;i++){auto& f=a.fittings[i];if(f.body.away!=inCabin||elsewhere(a,f.body.pivot.z))continue;const auto q=f.body.orient();V n;float t=reach;if(rayBox(q.inverse(eye-f.body.p),q.inverse(d),{},seatHalf(a,f),t,n)){slot=i;reach=t;}}return slot;
}
static void knockSeat(State& a,int slot,V dir,V at,float gain){
 auto& f=a.fittings[slot];auto& b=f.body;b.v+=dir*(5.f*gain);b.omega=limit(b.omega+cross(at-b.p,dir)*(7.f*gain),11);b.quiet=0;auto& u=wearOf(a).used[f.item];u+=.45f*gain;const V p=a.p+a.orient().rotate(at);Audio::cue(Audio::Bend,p,.3f);puff({p,.12f,0x8494a7,4,a.v});if(u>1.9f)splitSeat(a,slot);
}
// One loose in the cabin, for one step.
static void tumbleInside(State& a,int slot,V felt,float dt){
 auto& f=a.fittings[slot];auto& b=f.body;const auto& c=cabin[a.model];const V e=seatHalf(a,f);V pull=airPull(a,b.p)*.8f;b.v+=(pull-felt)*dt;if(len(pull)>3)b.quiet=0;
 if(b.quiet>50&&len(felt-b.cutPoint)<2.5f&&!(a.tears&&emptySkinOf(a,{b.p.x,c.floor,b.p.z}))){b.v=b.omega={};return;}
 b.v=b.v/(1+dt*.12f);b.omega=b.omega/(1+dt*.7f);tumble(b.yaw,b.pitch,b.bank,b.omega,dt);b.p+=b.v*dt;const auto q=b.orient();
 const bool jumbo=a.model==7;float from,end;reachOf(a,pieceNow,from,end);float low=c.floor,high=c.floor+c.ceiling;if(jumbo){if(b.p.y>.29f*grown&&b.pivot.y>.3f){low=upDeck;high=topDeck;}else high=.18f*grown;}
 const float inertia=1/(.36f*(e.x*e.x+e.y*e.y+e.z*e.z));int touched=0;V fix={};
 auto meet=[&](V arm,V n,float deep){if(deep<=0)return;++touched;if(deep>dot(fix,n))fix+=n*mn(.05f,deep-dot(fix,n));const V u=b.v+cross(b.omega,arm);const float in=-dot(u,n);if(in<=0)return;const V r=cross(arm,n);const float j=in*(in>2?1.22f:1.f)/(1+dot(r,r)*inertia);b.v+=n*j;b.omega+=r*(j*inertia);
  V s=b.v+cross(b.omega,arm);s-=n*dot(s,n);const float l=len(s);if(l<1e-4f)return;const V t=s/l,w=cross(arm,t);const float g=mn(l/(1+dot(w,w)*inertia),.55f*j);b.v-=t*g;b.omega-=w*(g*inertia);if(in>3.5f)Audio::cue(Audio::Bend,a.p+a.orient().rotate(b.p),clamp(in*.03f,.08f,.4f));};
 for(int k=0;k<8;k++){
  const V arm=q.rotate({k&1?e.x:-e.x,k&2?e.y:-e.y,k&4?e.z:-e.z}),p=b.p+arm;const bool gone=a.tears>0;
  if(!(gone&&emptySkinOf(a,{p.x,low,p.z})))meet(arm,{0,1,0},p.y<low-.6f?0:low-p.y);if(!(gone&&emptySkinOf(a,{p.x,high,p.z})))meet(arm,{0,-1,0},p.y>high+.6f?0:p.y-high);
  const float r=__builtin_sqrtf(p.x*p.x+p.y*p.y);if(r>c.half){const float side=wallAt(a,p),k_=(side+.1f)/r;if(r>side&&r<side+.7f&&!(gone&&emptySkinOf(a,{p.x*k_,p.y*k_,p.z})))meet(arm,{-p.x/r,-p.y/r,0},r-side);}
  if(!pieceNow&&p.z<from&&p.z>from-.7f)meet(arm,{0,0,1},from-p.z);if(p.z>end&&(!a.snapped||pieceNow==1))meet(arm,{0,0,-1},p.z-end);
  // The ones still bolted down stop it, unless it is going too hard for them.
  if(k<4||!(k&3))for(U j=0;j<chairs[a.model].n;j++){const V o=p-centreOfSeat[a.model][j],h=extentOfSeat[a.model][j];if(ab(o.z)>=h.z||ab(o.x)>=h.x||ab(o.y)>=h.y||j==f.item||!CabinKit06::mounted(a,j))continue;const float dz=h.z-ab(o.z),dy=h.y-o.y;const float hit=len(b.v);if(hit>7&&strainSeat(a,int(j),(hit-5)*.09f,b.v*.4f))break;if(dy<dz)meet(arm,{0,1,0},dy);else meet(arm,{0,0,o.z<0?-1.f:1.f},dz);break;}
 }
 for(int who=0;who<2;who++){auto& u=a.walkers[who];if(!u.inside||u.outside||pieceOf(a,who)!=pieceNow)continue;const V up=stanceUp(a,who),m=u.local+up*clamp(dot(b.p-u.local,up),.1f,1.5f);V o=b.p-m;const float l=len(o),want=.24f+.5f*(e.x+e.z);if(l<want&&l>.01f){o=o/l;b.v+=o*mx(0,1.2f+dot(u.v-b.v,o))*.5f;b.p+=o*mn(.03f,want-l);b.quiet=0;}}
 b.p+=fix;b.omega=limit(b.omega,12);if(touched&&len(b.v)<.55f&&len(b.omega)<1.1f){b.v=b.v*.8f;b.omega=b.omega*.75f;if(!b.quiet)b.cutPoint=felt;++b.quiet;}else if(len(b.v)>.8f)b.quiet=0;
 // Out through the side, the roof, or the torn end.
 const float r=__builtin_sqrtf(b.p.x*b.p.x+b.p.y*b.p.y);if(r<wallAt(a,b.p)+.35f&&b.p.y>low-.75f&&b.p.z<end+(a.snapped&&pieceNow!=1?.3f:2.f)&&b.p.z>from-(pieceNow?.3f:1.5f))return;
 const auto body=a.orient();const V arm=body.rotate(b.p);const V spin=a.crashed?a.omega:body.rotate({a.pitchRate,-a.yawRate,-a.rollRate});const Attitude o=together(body,q);b.p=a.p+arm;b.v=a.v*(a.grounded||a.crashed?1.f:.97f)+body.rotate(b.v)+cross(spin,arm);b.omega=spin+body.rotate(b.omega);turned(b,o);b.away=1;b.quiet=0;
}
// All of them, and what the aircraft's own motion does to the ones that hold.
static void tendSeats(State& a,float dt){
 if(!mapMode||single[a.model]||!chairs[a.model].n){for(int j=0;j<a.looseCount;j++)if(a.fittings[j].body.away!=inCabin)tumbleChair(a.fittings[j].body,dt);return;}
 const bool open=a.tears||a.snapped||a.swing>0;const float away_=mn(awayFrom(a,user.eye),split?awayFrom(a,guest.eye):1e9f);const bool near_=away_<length(a.model)+180;
 if(near_||open)breathe(a,dt);if(!a.looseCount&&!near_)return;
 const auto q=a.orient();auto& w=wearOf(a);static Ride rides[8];Ride& ride=rides[&w-seatWears];V felt;
 if(a.crashed||a.grounded){V acc=(a.v-w.last)*(1/dt);const float l=len(acc);if(l>420)acc=acc*(420/l);felt=q.inverse(acc+V{0,9.81f,0});ride.of=nullptr;}else felt=specific(a,ride,dt);w.last=a.v;
 // What came off carries its own loose seats, and feels its own bumps.
 V off[2]={felt,felt};for(int k=0;k<2;k++){const auto& b=a.piece[k?int(aftBay):1];const bool there=a.snapped&&b.away;if(there&&w.off>>k&1){V acc=(b.v-w.lastOff[k])*(1/dt);const float l=len(acc);if(l>420)acc=acc*(420/l);off[k]=b.orient().inverse(acc+V{0,9.81f,0});}w.lastOff[k]=b.v;w.off=(w.off&~(1<<k))|int(there)<<k;}
 for(int j=0;j<a.looseCount;j++){auto& f=a.fittings[j];if(f.body.away==inCabin){const int part=shellOwner(a,f.body.pivot.z);InPiece in(a,part);tumbleInside(a,j,!part?felt:off[part==aftBay],dt);}else tumbleChair(f.body,dt);}
 if(!near_)return;
 // A stop hard enough tears rows of them up, not all at once and not the same ones every time.
 const float hard=len(felt)/9.81f;if(hard>13&&a.looseCount<seatCap[a.model]-14){int freed_=0;const V way=-felt/mx(.1f,len(felt));for(U i=0;i<chairs[a.model].n&&freed_<4;i++){const float n=Phys::noise(i*97u+U(a.livery)*31u+11u),row=Phys::noise(U(int(centreOfSeat[a.model][i].z*1.3f)+200)*53u);if(n*.5f+row*.5f<.30f)continue;if(strainSeat(a,int(i),mn(.5f,(hard-13)*.007f)*(.4f+1.1f*row*n),way*mn(9.f,hard*.22f)))++freed_;}}
 if(open&&(a.age&3)==0)if(const CabinAir* k=airOf(a);k&&(k->left>.05f||len(a.v)>60))for(U i=0;i<chairs[a.model].n;i++){const V c=centreOfSeat[a.model][i];bool by=false;for(int g=0;g<k->n&&!by;g++)by=ab(k->gate[g].z-c.z)<1.6f+.4f*k->size[g];if(!by)continue;const V p=airPull(a,c);const float l=len(p);if(l>24)strainSeat(a,int(i),(l-24)*.0035f,p*.10f);}
}
