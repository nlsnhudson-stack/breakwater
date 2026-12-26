// The guided missile. Whoever fires it flies it: the view goes with it, it
// bores through walls, cars and whatever else is in the way, and it goes off
// only when told to, when its fuel is spent, or when it can get no further.
// While it is out, the player's eye is the missile's, so everything that looks
// after the place where the player is does so there. The body stays behind.
struct Guide {
 bool on,nose,boost,brake,fire;int born,over,stuck,struckRow,struckAt,sang,cut,near;
 V p,was,dir,up;float speed,yaw,pitch,roll,fuel,swing;User home;
};
static Guide guides[2];
static float tilt(V d){return atan2f(d.y,__builtin_sqrtf(d.x*d.x+d.z*d.z));}
constexpr float bore=1.05f;
static bool guiding(int who){return guides[who].on;}
static const User& standing(int who){return guides[who].on?guides[who].home:who?guest:user;}
static bool canGuide(int who){
 if(replay||Flight::aboard(who)||(who?guest:user).mode!=1)return false;
 return who?!passengerCar&&!ShipGuest::active():!Marine::active()&&Actors::riding<0&&!watching;
}
static void homeward(int who){
 auto& g=guides[who];if(!g.on)return;g.on=false;User& u=who?guest:user;
 if(u.mode==0&&!Flight::aboard(who)){u=g.home;u.v=u.vy=0;u.grounded=false;}
 seats[who].fired=seats[who].picked=simTick;g.sang=0;
}
static void guideAway(int who,const Camera& cam){
 auto& g=guides[who];User& u=who?guest:user;
 g={};g.near=-100;g.on=true;g.home=u;g.dir=cam.dir;g.up=cam.up;g.yaw=atan2f(cam.dir.x,-cam.dir.z);g.pitch=tilt(cam.dir);
 g.p=g.was=cam.eye+cam.dir*1.2f;g.speed=26;g.fuel=1;g.born=simTick;
 u.mode=0;u.eye=g.p;u.v=u.vy=0;
 notice("Steer it    /    Fire again to set it off");
}
static void guideBang(int who){
 auto& g=guides[who];if(!g.on||g.over)return;
 g.over=simTick;explode(g.p,g.dir,5.6f,who);
}
static Camera guideView(int who){
 auto& g=guides[who];const V p=g.was+(g.p-g.was)*Phys::blend;V eye=p+g.dir*.75f;
 Camera c;
 if(g.over){
  // Drop back along the way it came, to see what it did.
  const float t=clamp((simTick-g.over+Phys::blend)/26.f,0,1),back=3.f+15.f*t*(2-t);V to=norm(V{-g.dir.x,.16f-.25f*g.dir.y,-g.dir.z});V n;float d=back;
  ray(p,to,d,n);eye=p+to*mx(.4f,d-.4f);c=look(eye,p);
 }else{
  // Behind it in the open, and at its nose wherever there is no room for that.
  if(!g.nose){V back=g.up*1.15f-g.dir*4.3f;const float whole=len(back);float d=whole+.3f;V n;back=back/whole;ray(p,back,d,n);if(d<whole)g.near=simTick;if(simTick-g.near>14)eye=p+back*whole;}
  c=look(eye,p+g.dir*60.f);
  const float r=g.roll;const V x=c.right,y=c.up;c.right=norm(x*cosf(r)+y*sinf(r));c.up=norm(y*cosf(r)-x*sinf(r));
 }
 c.tanHalfY=.62f+.10f*clamp((g.speed-46)/36,0,1);
 return c;
}
// Turning, in radians asked for since the last picture, and the four buttons.
static void guideInput(int who,float dx,float dy,bool boost,bool brake,bool fire,bool swap){
 auto& g=guides[who];if(!g.on)return;
 if(g.over){if(fire&&simTick-g.over>14)homeward(who);return;}
 g.yaw+=dx;g.pitch=clamp(g.pitch+dy,-1.45f,1.45f);g.boost=boost;g.brake=brake;
 // The nose is never asked to be far from where the missile is going.
 V want=forward(g.yaw,g.pitch);float c=dot(want,g.dir);
 if(c<.76f){V side=want-g.dir*c;const float s=len(side);if(s>.001f){want=norm(g.dir*.76f+side*(.65f/s));g.yaw=atan2f(want.x,-want.z);g.pitch=tilt(want);}}
 if(swap)g.nose=!g.nose;
 if(fire&&simTick-g.born>8)g.fire=true;
}
// Whatever cannot be cut turns it aside.
static void glance(Guide& g,V n){
 const float into=dot(g.dir,n);if(into>=0)return;
 g.dir=norm(g.dir-n*(into*1.12f)+n*.03f);g.yaw=atan2f(g.dir.x,-g.dir.z);g.pitch=tilt(g.dir);
 g.speed=mx(16.f,g.speed*(1+into*.5f));++g.stuck;
}
static void guideStep(int who){
 auto& g=guides[who];if(!g.on)return;User& u=who?guest:user;
 if(u.mode!=0||Flight::aboard(who)){g.on=false;if(!g.over)explode(g.p,g.dir,5.6f,who);return;}
 g.was=g.p;
 if(g.over){if(simTick-g.over>80)homeward(who);else{u.eye=g.p;u.v=u.vy=0;}return;}
 const float want=g.brake?24.f:g.boost?82.f:48.f;g.speed+=clamp(want-g.speed,-1.1f,.9f);
 g.fuel-=(g.boost?1.7f:1.f)/(60*50);
 {const V aim=forward(g.yaw,g.pitch);const float c=clamp(dot(aim,g.dir),-1,1),turn=.052f-.00026f*g.speed;V side=aim-g.dir*c;const float s=len(side);
  const V old=g.dir;if(s>.0001f)g.dir=s<turn&&c>0?aim:norm(g.dir+side*(turn/s));
  const V right=norm(cross(g.dir,V{0,1,0}));g.roll+=(clamp(dot(g.dir-old,right)*-16.f,-.6f,.6f)-g.roll)*.10f;g.up=norm(cross(right,g.dir));}
 const float path=g.speed/60;const int legs=path>.8f?2:1;bool cut=false;
 if(g.stuck)--g.stuck;
 for(int i=0;i<legs;i++){
  const float leg=path/legs;V at=g.p+g.dir*(leg+.55f);
  if(Phys::Patch::occluded(at,bore*.62f)&&numEdits<maxEdits()-90){
   const bool enters=simTick-g.cut>6;g.cut=simTick;
   const int got=execute({simTick,0,at,g.dir*62.f,bore,.72f,0},true);
   if(got&&Phys::lastDamage.rows>0){cut=true;g.speed=mx(26.f,g.speed*.965f);if(enters){Audio::cue(Audio::Burst,at,.55f);jolt(at,2,.55f);puff({at-g.dir*1.2f,.5f,0x8f8677,PuffVisualOnly|1048576u|3u,g.dir*-5.f});}}
  }
  // What is still there cannot be cut. The road and the hills are the usual case.
  Meet m=trace(g.p,g.dir,leg+.5f);
  if(m.row==-13)Crowd::shot(g.p,g.p+g.dir*(leg+2.f));
  else if(m.row!=-1&&m.row!=-3&&m.source<0&&m.row!=-2){
   if(m.row!=g.struckRow||simTick-g.struckAt>16){
    g.struckRow=m.row;g.struckAt=simTick;strike(m,1.5f,.7f,1,1.1f);jolt(at,2,.7f);Audio::cue(Audio::CarCrash,m.p,.9f);
    if(m.row<=-100&&!Marine::tagged(m.row)){auto& a=Actors::states[-100-m.row];if(a.parked){const float w=Actors::halfLength(Actors::seeds[-100-m.row].kind);Road::giveVelocity(a,Road::parkedVelocity(a)+norm(V{g.dir.x,.001f,g.dir.z})*(11.f/mx(1,w*.55f)));a.moving=true;}}
    g.speed*=.9f;
   }
  }else if(m.row!=-1&&!cut)glance(g,m.n);
  g.p+=g.dir*leg;
 }
 // Never into the ground, however hard it is pushed.
 {V n;float d=1.9f;const int row=ray(g.p+V{0,1.4f,0},{0,-1,0},d,n);if(row!=-1&&d<1.75f&&(row==-3||!cut)&&g.dir.y<.05f){g.p.y+=1.75f-d;if(g.dir.y<-.02f)glance(g,V{0,1,0});}}
 // Rubble lying on the street must not hide the street, nor a cut kerb let it through.
 if(g.p.y<1.4f){const float top=floorY(g.p+V{0,1.4f,0},2.2f);if(top>-900&&top<.9f&&g.p.y<top+.35f){g.p.y=top+.35f;if(g.dir.y<-.02f)glance(g,V{0,1,0});}}
 if(g.p.y>900)g.p.y=900;
 u.eye=g.p;u.yaw=g.yaw;u.pitch=g.pitch;u.v=u.vy=0;u.mode=0;
 if(simTick-g.sang>34){g.sang=simTick;Audio::cue(Audio::MissileRun,g.p,g.boost?.9f:.6f);}
 if((simTick-g.born)%2==0)puff({g.p-g.dir*5.2f,.13f+.05f*dice(U(simTick),7),0xbdb8b0,PuffVisualOnly|257u,g.dir*-6.f});
 if(g.fire||g.fuel<=0||g.stuck>70||numEdits>=maxEdits()-90||g.p.y<-30)guideBang(who);
}
