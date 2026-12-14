// Store the release pose in the edit stream. A traffic simulation at a
// different viewpoint can never change the restored physics result.
static void detached06(const Command& cmd){
 int type=int(cmd.d.z);auto& shell=Coach::shells[type];
 float speed=cmd.d.y,yaw=cmd.d.x;auto r=Phys::rotation(yaw,0);
 for(U mask=U(cmd.energy)&shell.available;mask;mask&=mask-1){
  int j=__builtin_ctz(mask);auto& cells=shell.zone[j];
  int id=Phys::body(0,false);float mass=0;
  for(int k=0;k<cells.n;k++){
   auto& c=cells[k];U pigment=c.ink;
   if(!(pigment&0xffffffu))pigment|=U(cmd.mode);
   Phys::attach(id,c.p,c.h,0);
   Phys::parts[Phys::bodies[id].first].paint=pigment;
   mass+=8*Phys::volume(c.h)*.145f;
  }
  Phys::seal(id);auto& b=Phys::bodies[id];
  b.owner=b.story=0;b.vehicle=b.chip=true;b.material=j>=10&&j<20?5:4;
  b.mass=clamp(mass,.036f,.52f);b.r=r;b.yaw=b.oldYaw=yaw;b.ext=r.extent(b.half);
  float side=b.center.z<0?-1.f:1.f;
  b.p=b.prev=cmd.p+r.turn(b.center+V{0,.082f,.13f*side});
  U seed=Phys::mix(id*317u+j*77u+simTick);
  float energy=clamp(ab(speed)*.033f,.4f,1);
  b.v=r.turn({speed*(.39f+.36f*Phys::noise(seed)),1.7f+energy*(1+Phys::noise(seed+1)*4),side*(3+5*energy)});
  b.roll=(Phys::noise(seed+2)-.5f)*8;b.spin=side*(2+4*energy);b.spinPitch=side*(3+4*energy);
  puff({b.p,.41f*energy,U(cmd.mode),U(b.material)|PuffVisualOnly,b.v});
 }
 Phys::updateCounts();
}
static void release06(V ground,V f,float speed,U mesh,U mask,U rgb){
 if(!mask||replay||numEdits>=8192)return;
 Command cmd={simTick,-9,ground,{atan2f(-f.z,f.x),clamp(speed,-100,100),float(Coach::type06(mesh))},0,float(mask),int(rgb&0xffffffu)};
 edits[numEdits++]=cmd;detached06(cmd);
}
