// Store the release pose in the edit stream. A traffic simulation at a
// different viewpoint can never change the restored physics result.
//
// Cars06: debris behaviour is part-aware. Wheels come off heavy and roll
// away along the car's heading, windows shatter into light fast-scattering
// glass, doors and quarters tumble out sideways, and bonnet/boot lift and
// flip. Every part is one rigid body built from its baked shell blocks, so
// it collides, settles and can be driven through like other rubble.
static void detached06(const Command& cmd){
 int type=int(cmd.d.z);auto& shell=Coach::shells[type];
 float speed=cmd.d.y,yaw=cmd.d.x;auto r=Phys::rotation(yaw,0);
 for(U mask=U(cmd.energy)&shell.available;mask;mask&=mask-1){
  int j=__builtin_ctz(mask);auto& cells=shell.zone[j];
  Cars06::Part part=Cars06::partForZone(j);
  int id=Phys::body(0,false);float mass=0;
  for(int k=0;k<cells.n;k++){
   auto& c=cells[k];U pigment=c.ink;
   if(!(pigment&0xffffffu))pigment|=U(cmd.mode);
   if(part==Cars06::PartGlass)pigment=(pigment&0xff000000u)|0x9fc4d4u;
   Phys::attach(id,c.p,c.h,0);
   Phys::parts[Phys::bodies[id].first].paint=pigment;
   mass+=8*Phys::volume(c.h)*.145f;
  }
  Phys::seal(id);auto& b=Phys::bodies[id];
  b.owner=b.story=0;b.vehicle=b.chip=true;b.material=j>=10&&j<20?5:4;
  float massScale=part==Cars06::PartWheel?1.9f:part==Cars06::PartGlass?.45f:1.f;
  b.mass=clamp(mass*massScale,part==Cars06::PartWheel?.12f:.03f,
               part==Cars06::PartWheel?.62f:.52f);
  b.r=r;b.yaw=b.oldYaw=yaw;b.ext=r.extent(b.half);
  float side=b.center.z<0?-1.f:1.f;
  b.p=b.prev=cmd.p+r.turn(b.center+V{0,.082f,.13f*side});
  U seed=Phys::mix(id*317u+j*77u+simTick);
  float energy=clamp(ab(speed)*.033f,.4f,1);
  float n0=Phys::noise(seed),n1=Phys::noise(seed+1),n2=Phys::noise(seed+2);
  V local;
  switch(part){
   case Cars06::PartWheel:   // rolls away, still spinning
    local={speed*(.78f+.18f*n0),.55f+energy*1.15f,side*(1.1f+2.1f*energy)};
    b.spinPitch=clamp(-speed*1.35f,-15.f,15.f);
    b.spin=side*(.8f+1.6f*energy);b.roll=(n2-.5f)*2.2f;
    break;
   case Cars06::PartGlass:   // shatters outward, light and fast
    local={speed*(.42f+.3f*n0),2.1f+energy*(1.5f+2.5f*n1),side*(4.2f+5.5f*energy)};
    b.roll=(n2-.5f)*13;b.spin=side*(3+5*energy);b.spinPitch=side*(4+5*energy);
    break;
   case Cars06::PartBonnet:  // lifts, flips back over the cabin
    local={speed*.24f-2.2f*energy,3.1f+energy*(2.f+2.4f*n1),side*(1.2f+2.f*energy)};
    b.roll=(n2-.5f)*5;b.spin=side*(1.5f+2.5f*energy);b.spinPitch=-(3.5f+4.5f*energy);
    break;
   case Cars06::PartBoot:    // pops up and tumbles behind
    local={speed*.30f-1.2f*energy,2.5f+energy*(1.8f+2.2f*n1),side*(1.6f+2.6f*energy)};
    b.roll=(n2-.5f)*6;b.spin=side*(2+3*energy);b.spinPitch=3.f+4.f*energy;
    break;
   default:                  // doors / quarters / bodywork tumble out
    local={speed*(.39f+.36f*n0),1.55f+energy*(1+3.2f*n1),side*(3.2f+4.6f*energy)};
    b.roll=(n2-.5f)*8;b.spin=side*(2+4*energy);b.spinPitch=side*(3+4*energy);
    break;
  }
  b.v=r.turn(local);
  puff({b.p,.41f*energy,part==Cars06::PartGlass?0x9fc4d4u:U(cmd.mode),
        U(b.material)|PuffVisualOnly,b.v});
 }
 Phys::updateCounts();
}
static void release06(V ground,V f,float speed,U mesh,U mask,U rgb){
 if(!mask||replay||numEdits>=8192)return;
 Command cmd={simTick,-9,ground,{atan2f(-f.z,f.x),clamp(speed,-100,100),float(Coach::type06(mesh))},0,float(mask),int(rgb&0xffffffu)};
 edits[numEdits++]=cmd;detached06(cmd);
}
