// How a horse moves. Four gaits, each with its own order of footfalls, run into one
// another by speed. A hoof on the ground stays exactly where it landed until it is
// lifted, and the leg above is solved to reach it; the body, neck and tail follow.
namespace HorsePose {
using Figures::Axes;using Figures::about;using namespace HorseModel;
struct Hoof {V at,from,body;float yaw,pitch,w,w0,rise;bool down,timed,landed;};
struct State {
 V p;float yaw,turn,slope,speed,phase,gait,vy; // turn: how fast it is turning
 bool air,up;float airTime,lift0;
 Hoof hoof[4];
 float bob,pitch,roll,arch,graze,grazeTo,lookYaw,lookUp,lookTo,upTo,ear[2],earTo[2],tail,tailWay,swish,breath,toss,butt,shake,bend,gather;
 float clock;U seed;int landings;
};
// Left fore, right fore, left hind, right hind; walk, trot, canter, gallop.
static const float order_[4][4]={{.25f,.50f,.30f,.36f},{.75f,1.0f,.58f,.50f},{0,0,0,0},{.50f,.50f,.28f,.12f}};
static const float dutyOf[4]={.62f,.40f,.31f,.205f},highOf[4]={.085f,.16f,.20f,.27f};
static float along(const float* a,float g){g=clamp(g,0,2.9999f);const int i=int(g);const float t=g-i;return a[i]+(a[i+1]-a[i])*t;}
static float smooth(float a,float b,float x){x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static float ease(float x){return x*x*(3-2*x);}
static float cover(float v,float g){const float a[4]={.86f+.54f*v,1.42f+.36f*v,1.7f+.32f*v,2.1f+.32f*v};return mx(.5f,along(a,g));}
static float gaitFor(float v){return smooth(2.1f,3.0f,v)+smooth(5.0f,6.2f,v)+smooth(7.8f,9.6f,v);}
static float chase(float a,float b,float k){return a+(b-a)*clamp(k,0,1);}
static V flat(float yaw){return {sinf(yaw),0,-cosf(yaw)};}
static V stand(int i){const V& r=rest[Legs+i*perLeg+Hoof_];return {r.x,0,r.z};}
static V place_(const State& s,V q){const V f=flat(s.yaw),r={-f.z,0,f.x};return s.p+f*q.x+V{0,q.y,0}+r*q.z;}
static V local_(const State& s,V w){const V f=flat(s.yaw),d=w-s.p;return {dot(d,f),d.y,d.z*f.x-d.x*f.z};}
static float turnTo(float a,float b){float d=b-a;while(d>3.14159265f)d-=6.2831853f;while(d<-3.14159265f)d+=6.2831853f;return d;}
static float underfoot(const State& s,V q){return s.p.y+s.slope*q.x;}
static void setDown(State& s){for(int i=0;i<4;i++){auto& h=s.hoof[i];h={};h.at=place_(s,stand(i));h.at.y=underfoot(s,stand(i));h.yaw=s.yaw;h.down=true;}}
// Each hoof, in the air or on the ground. `ground` gives the height at a place.
template<class G> static void feet(State& s,float dt,G ground){
 const float v=ab(s.speed),sign=s.speed<-.01f?-1.f:1.f,g=s.gait,duty=along(dutyOf,g),S=cover(v,g),L=S*duty,period=S/mx(.3f,v);const bool moving=v>.18f&&!s.air;bool busy=false;
 for(auto& h:s.hoof)busy|=!h.down;
 if(moving)s.phase+=dt/period;s.phase-=fl(s.phase);
 for(int i=0;i<4;i++){
  auto& h=s.hoof[i];h.landed=false;const bool hind=i>1;V home=stand(i);if(g>1.6f)home.x+=hind?.10f*(g-1.6f):0;home.z*=1+(hind?.25f:-.25f)*clamp(g-2,0,1);if(!hind&&s.graze>.3f&&s.grazeTo>0)home.x+=i==int(s.seed&1)?.20f:-.12f;
  const float off=along(order_[i],g);float u=s.phase-off;u-=fl(u);
  auto lift=[&]{h.down=false;h.from=local_(s,h.at);h.from.y=h.at.y-underfoot(s,h.from);h.w=h.w0=0;h.rise=0;};
  auto fly=[&](V to,float w,float back,float high){ // from where it left to where it will land
   const float w2=w*w,w3=w2*w,a=2*w3-3*w2+1,b=w3-2*w2+w,c=3*w2-2*w3,d=w3-w2;V q;q.x=h.from.x*a+back*b+to.x*c+back*d;q.z=h.from.z*a+to.z*c;
   const float arc=sinf(3.14159265f*powf(clamp(w,0,1),.82f));q.y=h.from.y*(1-ease(w))+high*arc;h.body=q;V at=place_(s,{q.x,0,q.z});const float under=ground(i,at,underfoot(s,q));at.y=mx(under,under*ease(w)+(underfoot(s,q))*(1-ease(w)))+q.y;h.at=at;h.yaw+=turnTo(h.yaw,s.yaw+s.turn*.12f)*clamp(w,0,1);
   h.pitch=-.95f*(1-smooth(0,.55f,w))*(.55f+.15f*g)-.55f*(.4f+.25f*g)*sinf(3.14159265f*mn(1,w*1.55f))+.16f*smooth(.62f,.92f,w)*(1-smooth(.94f,1,w));h.rise=w;
  };
  auto land=[&]{h.down=true;h.timed=false;h.landed=true;++s.landings;h.w=h.w0=0;h.pitch=0;h.at.y=ground(i,h.at,underfoot(s,local_(s,h.at)));h.yaw=s.yaw+s.turn*.05f;};
  if(s.air){
   if(h.down){lift();h.timed=false;}
   // Over a jump: knees up, then reaching for the ground; the hind legs push, trail, and tuck.
   const float t=clamp((s.lift0-s.vy)/mx(.1f,2*s.lift0),0,1.15f);V to;
   if(!hind){const float tuck=smooth(.0f,.14f,t)*(1-smooth(.45f,.70f,t)),reach=smooth(.50f,.80f,t);to={home.x+.10f*tuck+.34f*reach,.60f*tuck+.05f,home.z};h.pitch=chase(h.pitch,-1.9f*tuck+.12f*reach,dt*18);}
   else{const float trail=1-smooth(.12f,.50f,t),tuck=smooth(.26f,.52f,t)*(1-smooth(.80f,1.05f,t)),under=smooth(.62f,1.02f,t);to={home.x-.46f*trail+.30f*under,.10f+.10f*trail+.44f*tuck,home.z*.92f};h.pitch=chase(h.pitch,-1.25f*trail-1.3f*tuck,dt*11);}
   V q=local_(s,h.at);const float k=dt*20.f;q.x=chase(q.x,to.x,k);q.y=chase(q.y,to.y,k);q.z=chase(q.z,to.z,k);h.at=place_(s,q);h.yaw=s.yaw;h.from=q;h.w=h.w0=0;h.rise=.5f;continue;
  }
  if(moving){
   const float way=sign*(L*.5f-(u<duty?L*u/duty:0)); // where it belongs under the body
   if(u<duty){
    if(!h.down){const float left=mx(.03f,(1-h.w)*.16f);h.w=mn(1,h.w+dt/left*.35f);if(h.timed||h.w<.985f){const V to={home.x+way,0,home.z};fly(to,mx(h.w,h.w0),0,0);}if(h.w>=.97f)land();}
    else{const float t=u/duty;h.pitch=sign>0?-.95f*(.55f+.15f*g)*smooth(.66f,1.02f,t):.35f*smooth(.7f,1,t)*-1.f;}
   }else{
    const float w=(u-duty)/(1-duty);if(h.down){if(w>.55f)continue;lift();h.w0=w;}if(h.timed){h.timed=false;const V now=local_(s,h.at);h.from={now.x,h.at.y-underfoot(s,now),now.z};h.w0=w;if(w>.9f)h.w0=.9f;}
    const float t=clamp((w-h.w0)/mx(.05f,1-h.w0),0,1);h.w=t;const float a=s.turn*duty*period*.5f;V to={home.x+sign*L*.5f,0,home.z};to={to.x*cosf(a)-to.z*sinf(a),0,to.z*cosf(a)+to.x*sinf(a)};
    fly(to,t,-s.speed*(1-duty)*period*(1-h.w0)*.55f,along(highOf,g)*(hind?.80f:1.f)*(.55f+.45f*mn(1,v/1.6f))*(1-h.w0*.6f));
   }
  }else if(h.down){
   const V q=local_(s,h.at);const float err=len(V{q.x-home.x,0,q.z-home.z});h.pitch=chase(h.pitch,0,dt*8);
   if((err>.10f||ab(turnTo(h.yaw,s.yaw))>.30f)&&!busy){busy=true;lift();h.timed=true;}
  }else{
   if(!h.timed){const V now=local_(s,h.at);h.from={now.x,h.at.y-underfoot(s,now),now.z};h.timed=true;h.w=0;}
   h.w=mn(1,h.w+dt/.34f);fly({home.x,0,home.z},h.w,0,.055f);if(h.w>=1)land();
  }
 }
}
// The rest of it: what the trunk, neck, ears and tail do at this pace, and alone.
static void carry(State& s,float dt){
 const float tau=6.2831853f,v=ab(s.speed),g=s.gait,f=s.phase,go=clamp(v/1.5f,0,1);s.clock+=dt;
 const float walk=go*(1-clamp(g,0,1)),trot=go*clamp(1-ab(g-1),0,1),canter=go*clamp(1-ab(g-2),0,1),gallop=go*clamp(g-2,0,1);
 float bob=walk*.014f*cosf(2*tau*(f-.10f))-trot*.040f*cosf(2*tau*(f-.20f))+canter*(.055f*cosf(tau*(f-.95f))-.012f)+gallop*(.060f*cosf(tau*(f-.86f))-.055f);
 float pitch=walk*.012f*sinf(2*tau*f)+canter*.085f*cosf(tau*(f-.10f))+gallop*.062f*cosf(tau*(f-.02f)),arch=canter*.12f*cosf(tau*(f-.93f))+gallop*.20f*cosf(tau*(f-.92f)),roll=walk*.022f*sinf(tau*(f+.05f));
 if(s.air){const float t=clamp(s.vy/mx(3,s.lift0),-1,1);pitch=.48f*t;arch=.10f*(1-ab(t));bob=0;}
 if(s.gather>0){s.gather=mx(0,s.gather-dt);pitch+=.10f;}
 const float k=dt*(s.air?9:16);s.bob=chase(s.bob,bob,k);s.pitch=chase(s.pitch,pitch,k);s.arch=chase(s.arch,arch,k);s.roll=chase(s.roll,roll-clamp(s.turn*v*.016f,-.16f,.16f),dt*8);
 s.bend=chase(s.bend,clamp(s.turn*.22f,-.30f,.30f),dt*5);
 s.graze=chase(s.graze,s.grazeTo*(1-go),dt*(s.grazeTo>s.graze?1.7f:2.6f));s.lookYaw=chase(s.lookYaw,s.lookTo,dt*2.6f);s.lookUp=chase(s.lookUp,s.upTo,dt*2.4f);
 for(int i=0;i<2;i++){const U key=U(s.clock*.8f+i*.5f)*7u+s.seed*31u+U(i);s.earTo[i]=s.butt>0?1.15f:gallop>.3f?.55f:(Phys::noise(key)-.5f)*.9f-.1f;s.ear[i]=chase(s.ear[i],s.earTo[i],dt*9);}
 // Tails: a swing with each stride, a flick at flies, and streaming out behind at speed.
 const U fly=U(s.clock*.22f+Phys::noise(s.seed)*9);const float in=s.clock*.22f+Phys::noise(s.seed)*9-float(fly);s.swish=(1-go)*(Phys::noise(fly*13u+s.seed)>.35f?sinf(in*tau*3)*sinf(mn(1,in*1.0f)*3.14159f)*(.30f+.4f*Phys::noise(fly+s.seed*3u)):.05f*sinf(s.clock*1.1f));
 s.tail=chase(s.tail,(.06f*walk+.22f*trot+.55f*canter+.95f*gallop)+(s.air?.5f:0)+(s.butt>0?.25f:0),dt*4);s.tailWay=chase(s.tailWay,s.swish+walk*.10f*sinf(tau*f)+trot*.07f*sinf(tau*f)-s.turn*.12f,dt*10);
 s.breath=sinf(s.clock*(1.5f+v*.5f));if(s.butt>0)s.butt=mx(0,s.butt-dt);
}
constexpr float buttLong=.62f,buttHit=.30f; // from drawing back to the blow
static void leg(int i,V top,V fetlock,const Axes& plane,V* at,Axes* turn,float& short_){
 const U b=Legs+U(i)*perLeg;const bool hind=i>1;const V a=rest[b+Lower]-rest[b+Upper],c=rest[b+Cannon]-rest[b+Lower],e=rest[b+Pastern]-rest[b+Cannon];
 const V d=fetlock-top;const float down=-dot(d,plane.y),side=dot(d,plane.z),x=dot(d,plane.x);const V low=norm(plane.y*down-plane.z*side);Axes P;P.x=plane.x;P.y=low;P.z=cross(P.x,P.y);const float y=-__builtin_sqrtf(down*down+side*side),want=__builtin_sqrtf(x*x+y*y);
 const float k2=hind?-.92f:.52f,k3=hind?.30f:-1.10f;
 auto end=[&](float t,float& ex,float& ey){const float c2=cosf(k2*t),s2=sinf(k2*t),c3=cosf(k3*t),s3=sinf(k3*t);ex=a.x+c.x*c2-c.y*s2+e.x*c3-e.y*s3;ey=a.y+c.x*s2+c.y*c2+e.x*s3+e.y*c3;return __builtin_sqrtf(ex*ex+ey*ey);};
 float lo=hind?-.62f:-.02f,hi=hind?1.5f:2.1f,ex,ey;const float far=end(lo,ex,ey);short_=mx(0,want-far);
 for(int k=0;k<15;k++){const float m=(lo+hi)*.5f;if(end(m,ex,ey)>want)lo=m;else hi=m;}
 const float t=(lo+hi)*.5f,got=end(t,ex,ey),grow=clamp(want/mx(.1f,got),.9f,1.045f);float swing=atan2f(y,x)-atan2f(ey,ex);while(swing>3.14159f)swing-=6.2831853f;while(swing<-3.14159f)swing+=6.2831853f;
 turn[b+Upper]=about(P,2,swing);turn[b+Lower]=about(P,2,swing+k2*t);turn[b+Cannon]=about(P,2,swing+k3*t);at[b+Upper]=top;at[b+Lower]=top+turn[b+Upper].turn(a)*grow;at[b+Cannon]=at[b+Lower]+turn[b+Lower].turn(c)*grow;at[b+Pastern]=at[b+Cannon]+turn[b+Cannon].turn(e)*grow;
}
static float worst; // for the check: the most any leg falls short of its hoof
static void solve(const State& s,V* at,Axes* turn){
 const V f=flat(s.yaw),r={-f.z,0,f.x};const float hit=s.butt>0?1-s.butt/buttLong:0;const float back=s.butt>0?smooth(0,.30f,hit)*(1-smooth(.34f,.50f,hit)):0,drive=s.butt>0?smooth(.34f,.50f,hit)*(1-smooth(.62f,1,hit)):0;
 const float tilt=atan2f(s.slope,1);const Axes plane={f,{0,1,0},r},body=about(about(plane,2,tilt+s.pitch-.10f*drive+.05f*back),0,s.roll);
 const V mid={-.05f,1.18f,0};const V c=s.p+V{0,mid.y+s.bob+.004f*s.breath-.025f*drive,0}+f*(mid.x-.10f*back+.30f*drive);
 auto joint=[&](U b,U from,const Axes& m){at[b]=at[from]+turn[from].turn(rest[b]-rest[from]);turn[b]=m;};
 turn[Barrel]=about(body,1,0);at[Barrel]=c+body.turn(rest[Barrel]-mid);joint(Pelvis,Barrel,about(about(body,2,-s.arch*.75f),1,s.bend*.35f));joint(Chest,Barrel,about(about(body,2,s.arch*.35f),1,-s.bend*.35f));
 const float tau=6.2831853f,go=clamp(ab(s.speed)/1.5f,0,1),g=s.gait,walk=go*(1-clamp(g,0,1)),trot=go*clamp(1-ab(g-1),0,1),canter=go*clamp(1-ab(g-2),0,1),gallop=go*clamp(g-2,0,1),z=s.graze;
 const float nod=walk*.075f*cosf(2*tau*(s.phase-.06f))+canter*.12f*cosf(tau*(s.phase-.02f))+gallop*.13f*cosf(tau*(s.phase-.0f))+trot*.012f*cosf(2*tau*s.phase);
 const float chew=z>.8f?.03f*sinf(s.clock*6.5f):0,pull=z>.8f?.05f*sinf(s.clock*1.3f)*sinf(s.clock*.37f):0,air=s.air?clamp(s.vy/6,-1,1):0;
 // Down to the grass, out at a gallop, tucked and then thrown forward to strike.
 float n1=-.10f*walk+.06f*trot-.06f*canter-.20f*gallop+nod*.6f-.80f*z+.32f*s.lookUp+.32f*back-.52f*drive-.10f*air+pull*.5f-s.pitch*.55f,n2=-.02f*canter-.12f*gallop+nod*.4f-.84f*z+.10f*s.lookUp+.12f*back-.22f*drive+pull*.5f-s.pitch*.2f;float h=-nod*.55f-.10f*trot+.05f*canter+.64f*gallop+.34f*z+.05f*s.lookUp-.52f*back-.22f*drive+chew*.4f-.16f*air+s.toss;
 // Down far enough for the lips to meet the grass, whatever the slope.
 if(z>.02f){const V p0=at[Chest]+turn[Chest].turn(rest[NeckLow]-rest[Chest]);const float want=s.p.y+s.slope*1.25f+.035f;float lo=-.5f,hi=1.3f;
  for(int k=0;k<11;k++){const float e=(lo+hi)*.5f;const float u=n1+.80f*z-.80f-e*.48f,v=n2+.84f*z-.84f-e*.52f;const Axes a=about(turn[Chest],2,u),b=about(a,2,v),c_=about(b,2,-u-v-.42f);const V tip=p0+a.turn(rest[NeckHigh]-rest[NeckLow])+b.turn(rest[Head]-rest[NeckHigh])+c_.turn(V{1.435f,1.445f,0}-rest[Head]);if(tip.y>want)lo=e;else hi=e;}
  const float e=(lo+hi)*.5f*z;n1-=e*.48f;n2-=e*.52f;h+=(-n1-n2-.42f+chew*.4f-h)*z;}
 const float y=-clamp(s.lookYaw,-1.5f,1.5f)-s.bend*1.1f;
 const Axes low=about(about(turn[Chest],2,n1),1,y*.36f);joint(NeckLow,Chest,low);const Axes high=about(about(low,2,n2),1,y*.36f);joint(NeckHigh,NeckLow,high);const Axes head=about(about(high,2,h),1,y*.28f);joint(Head,NeckHigh,head);
 joint(Jaw,Head,about(head,2,-.05f*mx(0,chew*20)-.10f*drive-.03f*gallop*mx(0,s.breath)));
 for(int i=0;i<2;i++)joint(EarL+i,Head,about(about(head,1,(i?-1.f:1.f)*(.15f-.9f*clamp(s.ear[i],-.6f,.4f))),2,.9f*mx(0,s.ear[i])));
 const Axes a=about(about(turn[Pelvis],2,-s.tail),0,s.tailWay);joint(TailA,Pelvis,a);const Axes b=about(about(a,2,-s.tail*.35f+.10f*s.bob*10*go),0,s.tailWay*.9f);joint(TailB,TailA,b);joint(TailC,TailB,about(about(b,2,s.tail*.25f),0,s.tailWay*1.1f));
 for(int i=0;i<4;i++){
  const auto& q=s.hoof[i];const U bone=Legs+U(i)*perLeg;const bool hind=i>1;const V hf=flat(q.yaw),hr={-hf.z,0,hf.x};const Axes foot=about(Axes{hf,{0,1,0},hr},2,tilt*(q.down?1.f:.3f));
  const V toe={.070f,-rest[bone+Hoof_].y,0};const Axes hoof=about(foot,2,q.pitch); // rolls over its toe
  const V ground=q.at+foot.turn(V{0,rest[bone+Hoof_].y,0});const V sole=ground+foot.turn(toe)-hoof.turn(toe);at[bone+Hoof_]=sole;turn[bone+Hoof_]=hoof;
  const V top0=at[hind?Pelvis:Chest]+turn[hind?Pelvis:Chest].turn(rest[bone+Upper]-rest[hind?Pelvis:Chest]);const V d=sole-top0;const float ahead=dot(d,f)-(rest[bone+Hoof_].x-rest[bone+Upper].x);
  const float load=q.down?clamp(1-ab(ahead)*1.7f,0,1)*(.10f+.10f*g*go):0,fold=q.down?q.pitch*.62f:q.pitch*.80f;const Axes past=about(foot,2,fold+load);
  const V fetlock=sole-past.turn(rest[bone+Hoof_]-rest[bone+Pastern]);
  // The shoulder blade slides with the reach of the leg.
  const V top=hind?top0:top0+f*clamp(ahead*.20f,-.11f,.11f)-V{0,clamp(ahead*ahead*.16f,0,.06f),0};
  float miss;leg(i,top,fetlock,plane,at,turn,miss);if(q.down)worst=mx(worst,len(at[bone+Pastern]-fetlock));
  const V gap=fetlock-at[bone+Pastern];at[bone+Pastern]+=gap;turn[bone+Pastern]=past;
 }
}
// A place on the back, the chest and barrel sharing it as the skin does.
static V onBack(const V* at,const Axes* turn,V q){return (at[Barrel]+turn[Barrel].turn(q-rest[Barrel])+at[Chest]+turn[Chest].turn(q-rest[Chest]))*.5f;}
}
