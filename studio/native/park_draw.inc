// Hudson Land as it is seen: the moving parts, the tubes of track and frame over the blocks
// that hold them up, and everybody in their seats.
namespace Park {
static void put(V p,V h,U c,U mat,const Pose& a){emit({p,h,c|0x08000000u,mat|a.pitch,a.yaw,a.tilt});++pieces_;}
static void tube(V a,V b,float w,float d,U c,U mat){V x=b-a;const float l=len(x);if(l<.001f)return;x=x/l;const V z=norm(cross(x,ab(x.y)>.96f?V{0,0,1}:V{0,1,0}));put((a+b)*.5f,{l*.5f+.11f*w,w*.5f,d*.5f},c,mat,posed(x,cross(z,x),z));}
static void parts(const Ride& r,float t){
 for(int j=0;j<r.d->groups;j++){const int id=r.d->group+j;auto& g=groupRows[id];if(group[id].gone)continue;const Frame f=between(frameOf(r,g,true),frameOf(r,g,false),t);const V to=f.at(g.c)-camera.eye;const float dist=len(to),size=len(g.h);if(!inView(to,size,dist*dist))continue;const float least=dist*.00030f;const Pose a=posed(f.x,f.y,f.z);
  for(int i=0;i<g.shapes;i++){auto& s=shapeRows[g.shape+i];if(s.kind){if(s.w<least)continue;tube(f.at(s.a),f.at(s.b),s.w,s.d,s.c,s.mat);}else{const float m=mx(s.b.x,mx(s.b.y,s.b.z));if(m<least*1.5f)continue;put(f.at(s.a),s.b,s.c,s.mat,a);}}}
}
// Tubes over what still stands, or over the length that fell with them on it.
static void tubes(){
 for(U i=0;i<sizes[5];i++){auto& q=rodRows[i];const V mid=(q.a+q.b)*.5f;const int c=q.cell;V p=mid;Pose a=rodPose[i];const int id=cellBody[c];
  if(cellHome[c]>=0&&(cellGone[c]||(removed[cellHome[c]]&&id>=0))){if(id<0)continue;const auto& b=Phys::bodies[id];if(b.buried)continue;Phys::Basis m=b.r;V at=b.p;if(!b.asleep&&Phys::blend<1){const float t=Phys::blend;at=b.prev+(b.p-b.prev)*t;m=Phys::rotation(b.oldYaw+(b.yaw-b.oldYaw)*t,b.oldTilt+(b.tilt-b.oldTilt)*t,b.oldPitch+(b.pitch-b.oldPitch)*t);}p=at+m.turn(mid-b.center);if(len(p-camera.eye)>900)continue;a=rodWay(m.turn(q.b-q.a));}
  const V to=p-camera.eye;const float d=dot(to,to),l=len(q.b-q.a);const float w=mx(q.w,.01f);if(w*w<d*(q.fine?1.0e-7f:3.e-8f)||!inView(to,l*.5f+w,d))continue;put(p,{l*.5f+.10f*w,q.w*.5f,q.d*.5f},q.c,q.mat,a);}
}
// One rider: into the seat, holding on, arms in the air over the top.
static void rider(const Ride& r,int k,int i,const Frame& f,float t){
 auto& s=seatOf(r,k,i);if(!s.how||s.how==2)return;auto& p=place_(r,i);const auto& c=car[r.car0+k];const V at=f.at(p.p);const float tall=s.look.tall,clock=Actors::clockTime;const U h=s.who*2654435761u>>3;const bool kid=C::spared(s.look);
 const int kind=r.d->type;float drop=.46f;if(kind==Comet)drop=.24f;if(kind==Waltzer)drop=.38f;if(kind==Dodgems)drop=.20f;
 const V x=faceOf(f,p.face);const float v=len(c.v);float thrill=0;if(kind==Comet)thrill=soft(8,15,v)+soft(-.1f,-.5f,f.x.y)*.5f;else if(kind==Ship)thrill=soft(.35f,.9f,acosTop(r));else if(kind==Tower)thrill=soft(5,12,-r.vy)+(r.hold==1?.45f:0);else if(kind==Chairs)thrill=.55f*r.lift;else if(kind==Waltzer)thrill=.8f*soft(.2f,.6f,r.rate);else if(kind==Dodgems)thrill=.35f*(r.phase==Run)+.5f*c.c;if(c.off)thrill=1;thrill=clamp(thrill,0,1);
 F::Stance q=F::sit(clock,h,.46f);const float hip=.56f;
 if(p.pose==1){const float legs=.60f,top=legs/tall+.07f;q.sink=F::hipHigh-top;for(int j=0;j<2;j++){F::leg(q,j,.13f,F::ankleHigh,top,.16f);q.splay[j]=.40f;q.out[j]=-.05f;F::reach(q,j,{.30f,j?1.42f:1.24f,-.10f+.02f*j},.35f,.2f,.95f);}drop=legs;q.lean=.03f;}
 else if(p.pose==2||kind==Chairs){const float swing=.14f*sinf(clock*2.3f+h%7)+.35f*(kind==Tower?soft(3,12,-r.vy):0);for(int j=0;j<2;j++){F::leg(q,j,.40f+swing*.5f+.03f*j,F::ankleHigh+.02f+mx(0,swing)*.35f,hip,-.35f);q.splay[j]=.05f;}}
 else if(drop<.44f)for(int j=0;j<2;j++){const float y=(.46f*tall-drop)/tall+F::ankleHigh,d=hip-y;F::leg(q,j,mn(.62f,__builtin_sqrtf(mx(.01f,.70f-d*d))),y,hip,.35f);q.splay[j]=.04f;}
 const bool up=!kid&&thrill>.5f&&(h>>3)%5<3;const float lift=up?soft(.5f,.85f,thrill):0;if(p.pose!=1)for(int j=0;j<2;j++){F::Stance g=q;
   if(kind==Dodgems)F::reach(g,j,{.36f,1.20f,.11f},.45f,.5f,.95f);else if(kind==Chairs)F::reach(g,j,{.10f,1.50f,.27f},.7f,.2f,1);else if(kind==Tower)F::reach(g,j,{.16f,1.30f,.15f},.5f,.4f,1);else if(kind==Wheel){if((h>>(6+j))%3)continue;F::reach(g,j,{.22f,1.10f,.20f},.35f,1.1f,.5f);}else F::reach(g,j,{.34f,1.13f,.16f},.35f,1.1f,.95f);
   if(lift>0){F::Stance a=g;F::reach(a,j,{.06f+.05f*sinf(clock*9+j*2+h%5),1.93f,.24f},.7f,.3f,.15f);g=F::mix(g,a,lift);}q.arm[j]=g.arm[j];q.bend[j]=g.bend[j];q.wide[j]=g.wide[j];q.cross[j]=g.cross[j];q.palm[j]=g.palm[j];q.curl[j]=g.curl[j];}
 if(thrill>.15f){const bool brave=(h>>5)%4!=0&&!c.off;F::feel(q,brave?F::Laughing:F::Scared,clock,h,thrill);if(brave&&thrill>.6f)q.mouth=mx(q.mouth,.55f);q.lean+=kind==Ship?clamp(-f.x.y*(p.face?-1.f:1.f)*.25f,-.2f,.2f):.05f*thrill;}else F::feel(q,F::Happy,clock,h,.6f);if(kind==Wheel){q.yaw=.9f*sinf(clock*.17f+h%19);q.gaze=.5f*q.yaw;}
 V foot=at-f.y*((p.pose==1?drop:.46f*tall)),face=x,above=f.y;const float b=clamp(s.blend+(s.how==4?-1.f:1.f)*0,0,1);
 if(b<1){const float u=soft(0,1,b);const F::Stance stand_=F::stand(clock,h);q=F::mix(stand_,q,soft(.15f,1,b));V from=s.from;if(s.how==3)from.y-=1.68f;foot=from+(foot-from)*u;foot.y+=.16f*sinf(3.14159f*u);face=C::level(s.face)*(1-u)+x*u;if(len(face)<.1f)face=x;face=norm(face);above=norm(V{0,1,0}*(1-u)+f.y*u);}
 (void)t;F::add(foot,face,above,s.look,q,1);++shown;
}
static void draw(){
 shown=pieces_=0;if(!mapMode||!there)return;const float away_=len(V{camera.eye.x-parkMid.x,0,camera.eye.z-parkMid.z})-parkReach;if(away_>2600)return;const float t=replay?1:clamp(Phys::blend,0,1);tubes();Parade::draw(t);C::adriftDraw();
 for(int i=0;i<gates;i++){auto& g=gate_[i];const V to=g.f.p+V{0,1.4f,0}-camera.eye;const float d=dot(to,to);if(g.gone||d>420*420||!inView(to,4,d))continue;for(int s=0;s<2;s++){ShapeRow q[12];int n;leafShapes(s,q,n);const Frame f=leafOf(g,s);const Pose a=posed(f.x,f.y,f.z);for(int k=0;k<n;k++)put(f.at(q[k].a),q[k].b,q[k].c,q[k].mat,a);}}
 for(int i=0;i<rides;i++){auto& r=ride[i];parts(r,t);if(!awake_&&on[0]<0&&on[1]<0)continue;
  for(int k=0;k<r.d->cars;k++){const auto& c=car[r.car0+k];if(c.age<0)continue;const Frame f=between(c.was,c.now,t);const V to=f.p-camera.eye;const float d=dot(to,to);if(d>170*170||!inView(to,r.d->type==Ship?10.f:3.f,d))continue;for(int j=0;j<r.d->seats;j++){const auto& s=seatOf(r,k,j);if(s.how==3){const int w=int(s.who)-1;if(len(f.at(place_(r,j).p)+f.y*.75f-camera.eye)<.6f)continue;(void)w;}rider(r,k,j,f,t);}}}
}
}
