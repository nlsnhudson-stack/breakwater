// Called once per tick, following the accepted motion (never the unbounded
// input). The swept interval covers all steering and braking substeps.
void People::drive(V prior,float dt,float entry){
 using namespace Actors;
 if(!active()||replay||dt<=0)return;
 V d=user.eye-V{0,1.132f,0}-prior;d.y=0;
 float reach=len(d);if(reach<.00002f)return;
 V f=forward(user.yaw),side={-f.z,0,f.x};
 U mesh=Road::spec(motorChoice).mesh;
 V centre=prior+d*.5f;
 float l=halfLength(mesh)+.5f*ab(dot(d,f)),w=halfWidth(mesh)+.5f*ab(dot(d,side));
 float speed=mn(mx(entry,ab(user.v))+.5f,reach/dt);
 if(speed<1)return;
 V v=d*(speed/reach);
 int struck=S::vehicle(centre,f,v,l,w);
 for(int i=nFleet;i<nAgents;i++){
  auto& a=states[i];if(a.hidden||C::missing(a)||(C::down(a)&&a.t<.55f))continue;
  V rel=a.p-centre;
  if(ab(rel.x)>l+10||ab(rel.z)>l+10||rel.y>1.28f||rel.y< -1.22f)continue;
  float across=dot(rel,side),front=dot(rel,f);
  if(ab(across)<w+.18f&&ab(front)<l+.17f&&speed>=4){
   V at=a.p+V{0,.62f,0}-norm(v)*.17f-side*clamp(across,-.18f,.18f);
   struck+=C::hit(i,at,v,speed,C::Vehicle);
  }else if(speed>3&&dot(rel,v)>0&&ab(front)<l+mn(9.f,speed*.55f)&&ab(across)<w+.69f)
   F::alert(i,a.p-side*(across<0?-1.2f:1.2f),1.2f);
 }
 if(struck)F::alarm(centre,13.f);
}
