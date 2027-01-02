// What somebody does about falling while they still can. For a moment they fight to
// stay up: the knees take weight, the feet go after the body and the arms go out.
// Once that is lost the hands go to the ground on the side they are going down, and
// hurt, they curl up. The dead and the senseless have no tone, and do none of it.
// Part of namespace Dolls, called once a tick from run().
static void reflex(Doll& d,float& tone){
 if(d.tone<=.05f||d.held||d.owner||d.swift>0||d.wet)return;
 const V up=turned(d.q[F::Trunk],{0,1,0}),face=turned(d.q[F::Trunk],{1,0,0}),right=turned(d.q[F::Trunk],{0,0,1});const V v=d.v[F::Trunk];
 const F::Axes id={{1,0,0},{0,1,0},{0,0,1}};auto two=[&](float pitch,float out){return F::spinOf(F::about(F::about(id,2,pitch),0,out));};auto blend=[&](int j,Spin to,float w){d.aim[j]=F::between(d.aim[j],to,w);};
 const float foot=mn(d.at[F::CalfL].y,d.at[F::CalfR].y),high=(d.at[F::Hips].y-foot)/d.tall,going=__builtin_sqrtf(v.x*v.x+v.z*v.z),ahead=(v.x*face.x+v.z*face.z)/(going+.6f),side=(v.x*right.x+v.z*right.z)/(going+.6f);
 const float ph=d.age*(9.f+mn(5.f,going*1.6f))+d.seed%5;
 const float balance=d.air>.07f?0:d.steady*F::ramp(1.45f,.55f,d.age)*F::ramp(.42f,.86f,up.y)*F::ramp(.26f,.46f,high);
 if(balance>.02f){
  const float lift=9.81f*dt*.80f*balance;for(int i=0;i<=int(F::LowerR);i++){d.v[i].y+=lift;const float g=1-1.5f*balance*dt;d.v[i].x*=g;d.v[i].z*=g;}
  const V right_=cross(up,V{0,1,0});d.w[F::Trunk]+=right_*(26*balance*dt);d.w[F::Hips]+=cross(turned(d.q[F::Hips],{0,1,0}),V{0,1,0})*(20*balance*dt);
  for(int i=0;i<2;i++){const float o=i?1.f:-1.f,swing=sinf(ph+i*3.14159265f),lifted=mx(0,cosf(ph+i*3.14159265f));
   blend(6+i,two(.14f+ahead*(.15f+.52f*swing)+.20f*lifted,-o*.10f-side*.34f*swing),.45f);blend(8+i,two(-.22f-.75f*lifted,0),.45f);
   blend(2+i,two(.75f+.65f*sinf(ph*.62f+i*2.3f),-o*(.85f+.35f*cosf(ph*.55f+i))),.30f);blend(4+i,two(.45f,0),.3f);}
  tone=mx(tone,.80f*balance);
 }
 // Going over: hands to where the ground is coming from, and the head kept off it.
 const float over=F::ramp(.90f,.55f,up.y)*F::ramp(1.9f,1.3f,d.age)*F::ramp(15,9,len(v))*F::ramp(.62f,.36f,d.air)*(1-balance); // off a tower there is no putting a hand out
 if(over>.02f&&d.quiet<8){
  const float l=__builtin_sqrtf(up.x*up.x+up.z*up.z)+.01f,front=(up.x*face.x+up.z*face.z)/l,aside=(up.x*right.x+up.z*right.z)/l;
  for(int i=0;i<2;i++){const float o=i?1.f:-1.f,mine=mx(0,aside*o);blend(2+i,two(front>-.25f?1.45f:-.45f,-o*(.22f+.85f*mine)),.35f*over);blend(4+i,two(front>-.25f?.38f:.25f,0),.35f*over);blend(6+i,two(.55f,-o*.10f),.2f*over);blend(8+i,two(-.75f,0),.2f*over);}
  blend(1,two(front>0?.32f:-.48f,0),.35f*over);tone=mx(tone,.52f*over);
 }
 // Down and feeling it: knees up and arms in, until they have no more in them.
 const float curl=d.knock>3.2f&&d.knock<14&&up.y<.5f?F::ramp(5,2,len(v))*F::ramp(.9f,1.5f,d.age)*F::ramp(4.2f,2.8f,d.age):0;
 if(curl>.02f&&d.air<.1f){for(int i=0;i<2;i++){const float o=i?1.f:-1.f,own=.75f+.25f*((d.seed>>i)&1);blend(6+i,two(1.15f*own,-o*.05f),.06f);blend(8+i,two(-1.35f*own,0),.06f);blend(2+i,two(.75f,o*.10f),.06f);blend(4+i,two(1.55f,0),.06f);}blend(1,two(-.35f,0),.06f);tone=mx(tone,.24f*curl);}
}
