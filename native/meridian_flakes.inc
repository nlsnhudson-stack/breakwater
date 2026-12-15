// Inside Actors::Hull after world(). Chip the same removed panels as the
// larger fragments. This is transient detail for every class of vessel.
// No extra cuts, leaks, stored state or physics objects are created.
static void splinters(const Damage& d,int vessel,Model model,float speed,
                      const Skin& s,U num,V centre,float sea,float r){
 if(!num)return;
 constexpr U capacity=sizeof(flakes)/sizeof(flakes[0]);
 // Budget for a small chip follows the breach perimeter. Cap the spray
 // so several simultaneous impacts can coexist in the shared ring.
 U count=U(20+mn(116.f,22*r+mn(24.f,1.5f*num)));
 U seed=hash(U(vessel)*1543u+d.count*83u+cursor);
 for(U i=0;i<count;i++){
  U k=hash(seed+i);
  const Piece& q=s.debris[k%num];
  float u=random01(k+1),v=random01(k+2),w=random01(k+3);
  V p=q.p+V{q.h.x*(2*u-1),q.h.y*(2*v-1),q.h.z*(2*w-1)}*.88f;
  V at=world(model,place(d,p));
  // A submerged chip must not teleport to the surface. The inlet and
  // surface foam simulation already covers deep damage.
  if(at.y<sea-.09f)continue;
  U mat=q.mat&255;
  bool timber=mat==6,glass=mat==5;
  float length=(.023f+.051f*random01(k+4))*(.63f+mn(.96f,r*.24f));
  float spread=.55f+random01(k+5);
  V h={length,.18f*length,length*(timber?.32f:glass?.56f:.79f)};
  // Fan from the cut in world space, inheriting the ship's momentum.
  V scatter={random01(k+6)-.5f,.22f+.61f*random01(k+7),random01(k+8)-.5f};
  V direction=norm(norm(at-centre)*.52f+scatter);
  float impulse=(2.25f+mn(4.1f,1.6f*r))*spread;
  V velocity=model.f*(speed*.86f)+direction*impulse;
  velocity.y=mx(.72f,velocity.y);
  float t=(velocity.y+__builtin_sqrtf(mx(0,velocity.y*velocity.y+19.62f*(at.y-sea))))/9.81f;
  U colour=q.rgb;
  if(glass)colour=i%2?0xb6dce3:0x7197a6;
  else if(i%3==0)colour=timber?0xcd9865:0x838789;
  flakes[(cursor++)%capacity]={&d,at,h,velocity,model.yaw+6.2831853f*u,
    (w-.5f)*25,clockTime,sea,t,colour,mat};
 }
}
