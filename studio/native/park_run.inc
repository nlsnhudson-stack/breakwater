// How each ride goes round: the trains of the coaster under their own weight, the wheels a
// car at a time, the ships on their pendulum, the tower up and then down. Once a tick.
namespace Park {
static float acosTop(const Ride& r){return __builtin_sqrtf(mx(0,2*(1-cosf(r.swing))+r.pace_*r.pace_*(8.2f/9.8f)));} // how high it will swing
static float pressing(const Ride& r){return wait_[0]==int(&r-ride)||wait_[1]==int(&r-ride)||r.sent?1.f:0.f;}
static void begin(Ride& r,int phase){r.phase=phase;r.t=0;if(phase==Load)r.sent=0;}
// How long is left of it. Somebody waiting brings the end nearer.
static bool over_(Ride& r,float long_){if(pressing(r)&&r.t<long_-5)r.t=long_-5;if(r.closed&&r.t<long_)r.t=long_;return r.t>=long_;}
static bool lapped(float s,float a,float b,float& left){ // s between a and b going round, and how far short of b
 float u=s-a,v=b-a;u-=fl(u/lapLong)*lapLong;v-=fl(v/lapLong)*lapLong;left=v-u;return u<=v;
}
static void comet(Ride& r){
 int st=-1;for(int i=0;i<2;i++){auto& t=train[i];if(t.phase<0)continue;int left=0;for(int k=0;k<4;k++)left+=!car[r.car0+i*4+k].off;if(!left){t.phase=-1;t.running=false;continue;}
  t.t+=1/60.f;auto& o=train[1-i];
  if(!t.running){st=i;
   if(t.phase==Unload){r.phase=Unload;if(unloaded(r)){t.phase=Load;t.t=0;r.sent=0;}}
   else{r.phase=Load;r.t=t.t;if(!r.closed){admit(r);float gap=1e9f,g;if(o.running&&o.phase>=0&&lapped(o.s,stopAt,liftEnd+25,g))gap=0;if(t.t>4&&loaded(r)&&gap>0&&!inBay(r,2)){t.running=true;t.phase=Run;t.t=0;if(!replay&&close_(r))Audio::cue(Audio::BearingCrack,lineAt(t.s).p,.25f);}}}
   t.v=0;
  }else{
   float slope=0;for(int k=0;k<4;k++)slope+=lineDir(t.s-1.55f-k*2.78f).y*.25f;t.v+=(-9.8f*slope-.045f-.00042f*t.v*ab(t.v))/60;float gap;
   if(lapped(t.s,stopAt-.3f,leaveAt+6,gap))t.v=chase(t.v,3.2f,1.6f/60);
   if(lapped(t.s,leaveAt,liftEnd,gap)&&slope>.02f&&t.v<4.8f)t.v=chase(t.v,4.8f,2.5f/60)+mx(0,9.8f*slope/60);
   const bool held=!o.running&&o.phase>=0;if(t.t>8&&lapped(t.s,brakeAt,stopAt,gap)){float go=gap;if(held)lapped(t.s,brakeAt,holdAt,go);if(held&&go<-1)go=gap;
    t.v=mn(t.v,__builtin_sqrtf(mx(0,2*4.6f*mx(0,go)))+.05f);if(go>.15f)t.v=mx(t.v,mn(1.6f,.3f+go));else t.v=0;
    if(!held&&gap<.3f){t.s=stopAt;t.v=0;t.running=false;t.phase=Unload;t.t=0;}}
   else if(t.v<1.1f&&t.t>6)t.v=1.1f; // never left hanging
   t.s+=t.v/60;t.s-=fl(t.s/lapLong)*lapLong;}
  // Where the track has gone there is nothing under the wheels.
  for(int k=0;k<4;k++){auto& c=car[r.car0+i*4+k];if(c.off)continue;const float s=t.s-1.55f-k*2.78f;if(railThere(s)&&railThere(s-.9f))continue;const V d=lineDir(s);carOff(r,i*4+k,d*t.v);}}
 if(st<0)r.phase=Run;
}
static void wheel(Ride& r){
 const int n=r.d->cars;const float step=6.2831853f/n,base=-r.stop*step;if(r.phase!=Run){r.angle=base;r.rate=0;
  if(r.phase==Unload){if(unloaded(r))begin(r,Load);}else{admit(r);bool any=false;if(r.closed)for(int k=0;k<n*r.d->seats;k++)any|=seat[r.seat0+k].how!=0;if(r.closed?any&&r.t>.6f:r.t>1.6f&&loaded(r)){begin(r,Run);r.hold=base;}}
  return;}
 const float long_=r.d->r>10?3.4f:2.3f,u=clamp(r.t/long_,0,1);const float a=r.hold+step*soft(0,1,u);r.rate=(a-r.angle)*60;r.angle=a;for(int k=0;k<n;k++)car[r.car0+k].b+=r.rate*.010f*cosf(r.angle+step*k);if(u>=1){r.stop=(r.stop+n-1)%n;r.angle=-r.stop*step;begin(r,Unload);}
}
static void dodge(Ride& r){
 const int n=r.d->cars;const float X=rink[0]-.98f,Z=rink[1]-.98f;const bool live=r.phase==Run&&r.t<46;for(int k=0;k<n;k++){auto& c=car[r.car0+k];if(c.off)continue;const auto& q=seatOf(r,k,0);float push=0,steer=0;const V f{cosf(c.a),0,-sinf(c.a)};
  if(live&&q.how==3){const V& d=drive_[on[0]==int(&r-ride)&&seatOn[0]==int(&q-seat)?0:1];push=d.z;steer=d.x;}
  else if(live&&q.how==1){ // after somebody, or round the floor
   const U h=Phys::mix(U(k)*77u+U(simTick/150)*13u);V to{(rnd(h)-.5f)*2*X,0,(rnd(h+1)-.5f)*2*Z};const int o=int(h>>5)%n;if(h&1&&o!=k&&!car[r.car0+o].off)to=car[r.car0+o].q;const V d=to-c.q;const float side=dot(d,V{-f.z,0,f.x}),ahead=dot(d,f);steer=clamp(1.6f*atan2f(side,ahead),-1,1);push=c.age>0?-.8f:1;if(c.age>0)steer=-steer;c.age=mx(0,c.age-1/60.f);if(len(c.u)<.35f&&(simTick+k*31)%110==0)c.age=.9f;}
  const float v=dot(c.u,f);const V r_{-f.z,0,f.x};c.u+=f*(push*(push>0?3.6f:2.4f)/60)-r_*(dot(c.u,r_)*.10f);c.u=c.u*(1-(live?.9f:2.6f)/60);if(len(c.u)>3.4f)c.u=norm(c.u)*3.4f;c.a-=steer*clamp(v*.9f+(ab(v)<.5f?.5f*push:0),-1.9f,1.9f)/60;c.q+=c.u/60;
  if(ab(c.q.x)>X){c.q.x=clamp(c.q.x,-X,X);c.u.x*=-.45f;}if(ab(c.q.z)>Z){c.q.z=clamp(c.q.z,-Z,Z);c.u.z*=-.45f;}}
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){auto&a=car[r.car0+i],&b=car[r.car0+j];if(a.off||b.off)continue;V d=b.q-a.q;d.y=0;const float l=len(d);if(l>1.84f||l<.01f)continue;d=d/l;const float over=(1.84f-l)*.5f;a.q-=d*over;b.q+=d*over;const float v=dot(a.u-b.u,d);if(v>0){a.u-=d*(v*.85f);b.u+=d*(v*.85f);if(v>1.2f){a.c=b.c=1;if(!replay&&close_(r))Audio::cue(Audio::StreetContact,a.now.p,clamp(v*.14f,.1f,.5f));}}}
 for(int i=0;i<n;i++){auto& c=car[r.car0+i];c.c=mx(0,c.c-1/20.f);}
}
static void machine(Ride& r){
 auto& d=*r.d;r.t+=1/60.f;if(d.type==Comet){comet(r);return;}if(d.type==Wheel){wheel(r);return;}
 if(d.type==Dodgems)dodge(r);
 if(r.phase==Unload){if(r.t>.4f&&unloaded(r))begin(r,Load);return;}
 if(r.phase==Load){if(r.closed)return;admit(r);if(r.t>4&&loaded(r)){begin(r,Run);r.want=0;r.hold=0;}return;}
 switch(d.type){
 case Ship:{const float w=9.8f/8.2f;const bool stop=over_(r,38);r.pace_-=w*sinf(r.swing)/60;const float top=acosTop(r);if(!stop&&top<1.12f)r.pace_+=(r.pace_>=0?1:-1)*(r.t<1?.16f:.085f)/60*(1+top);if(stop)r.pace_*=1-.55f/60-(top<.25f?1.3f/60:0);r.swing+=r.pace_/60;if(stop&&ab(r.swing)<.012f&&ab(r.pace_)<.03f){r.swing=r.pace_=0;begin(r,Unload);}}break;
 case Gallopers:{const bool stop=over_(r,40);r.rate=chase(r.rate,stop?0:.60f,.11f/60);r.lift=clamp(r.rate/.60f,0,1);r.angle+=r.rate/60;if(stop&&r.rate<=0)begin(r,Unload);}break;
 case Chairs:{const bool stop=over_(r,42);if(!stop||r.rate<.25f)r.lift=chase(r.lift,stop?0:1,.17f/60);r.rate=chase(r.rate,stop?0:r.lift>.45f?1.12f:.25f,.13f/60);r.angle+=r.rate/60;const float want=atan2f(r.rate*r.rate*(d.r+5*sinf(r.lean)),9.8f);r.lean+=(want-r.lean)*.02f;if(stop&&r.rate<=0&&r.lift<=0&&r.lean<.02f)begin(r,Unload);}break;
 case Tower:{const float top=26.5f;if(r.hold==0){r.vy=chase(r.vy,mn(4.2f,.35f+1.1f*(top-r.high)),2.f/60);r.high+=r.vy/60;if(r.high>top-.3f){r.hold=1;r.vy=0;r.t=0;}}else if(r.hold==1){if(r.t>2.6f+1.6f*rnd(U(simTick/600))){r.hold=2;}}
  else{const float left=r.high-.9f;if(left>9)r.vy-=9.8f/60;else{const float stop=-__builtin_sqrtf(2*19.f*mx(0,left));r.vy=mx(r.vy-9.8f/60,mn(-.55f,stop));}r.high=mx(0,r.high+r.vy/60);if(r.high<=0){r.vy=0;r.want+=1;if(r.want<2&&!r.closed&&!pressing(r)){r.hold=0;}else begin(r,Unload);}}}break;
 case Waltzer:{const bool stop=over_(r,40);r.rate=chase(r.rate,stop?0:.62f,.12f/60);r.angle+=r.rate/60;bool still=r.rate<=0;for(int k=0;k<d.cars;k++){auto& c=car[r.car0+k];const float a=r.angle+6.2831853f*k/8;float push=r.rate*(1.5f*sinf(a*3+k)+1.1f*sinf(r.t*.7f+k*2.1f));for(int w=0;w<2;w++)if(on[w]==int(&r-ride)&&(seatOn[w]-r.seat0)/d.seats==k)push+=drive_[w].x*2.2f*(r.rate>0);c.b+=push/60;c.b*=1-(stop?1.1f:.35f)/60;c.b=clamp(c.b,-3.6f,3.6f);c.a+=c.b/60;still&=ab(c.b)<.06f;}if(stop&&still){for(int k=0;k<d.cars;k++)car[r.car0+k].b=0;begin(r,Unload);}}break;
 case Dodgems:if(r.t<40)over_(r,46);if(r.closed&&r.t<46)r.t=46;if(r.t>47.5f)begin(r,Unload);break;
 }
}
static void step(){
 if(!mapMode||replay)return;find();if(!there)return;paths();const float away_=C::away(parkMid)-parkReach;
 for(int w=0;w<2;w++)if(on[w]>=0||wait_[w]>=0){const auto& u=w?guest:user;if(u.mode!=1||(w&&!split)||Flight::aboard(w)){if(on[w]>=0)seat[seatOn[w]].how=0;on[w]=wait_[w]=-1;}else if(wait_[w]>=0&&on[w]<0){const int i=atRide(u,true);if(i!=wait_[w]||ride[wait_[w]].closed){if(ride[wait_[w]].closed)notice("This ride is closed");wait_[w]=-1;}}}
 if(away_>1500)return;if(close_()){if(!awake_)wake();}else if(awake_&&!near_(C::eyeOf(0),230)&&!(split&&near_(C::eyeOf(1),230)))sleep();
 hold();gatesStep();for(int i=0;i<rides;i++){auto& r=ride[i];if(!r.fallen)machine(r);settleCars(r);seatsStep(r);}loose();aircraft(0);aircraft(1);visitors();Parade::step();C::adriftStep();
}
}
