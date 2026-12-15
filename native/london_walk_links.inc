// Inside HighStreet::Junctions, before the street survey. The two west-
// facing shop aprons sit below both their door sills and the public path.
namespace WalkLinks {
static bool link(int first,int pavement,int owner,float centre,U field){
 const Box& apron=boxes[first];
 const Box& threshold=boxes[first+3];
 const Box& foot=boxes[pavement];
 if(apron.rgb!=0xb5aca2||threshold.group!=U(owner*100)||foot.rgb!=0xbdb7a9||
    ab(threshold.p.z-centre)>.025f)return false;
 float z=threshold.p.z;
 float x0=foot.p.x+foot.s.x*.5f-.012f;
 float x1=apron.p.x-apron.s.x*.5f;
 float x2=threshold.p.x-threshold.s.x*.5f;
 if(x1-x0<3.f||x1-x0>4.f||x2-x1<4.f||x2-x1>4.6f)return false;
 F f={{0,0,z},1,0,0,street};
 auto lay=[&](float a,float b,float left,float right,float h,U colour){
  f.b(.5f*(a+b),-.015f,-.5f*(left+right),b-a,h+.015f,right-left,colour);
 };
 // Stay clear of the bakery's original tactile pad. Its older footway
 // changes width partway across the entrance, behind the first course.
 if(owner==7143){
  const Box& inset=boxes[5508776];
  if(inset.rgb!=0xb9b4a9)return false;
  lay(inset.p.x+.5f*inset.s.x-.012f,x0,-1.08f,-.60f,.302f,field);
 }
 lay(x0,x1,-.94f,.94f,.302f,field);
 lay(x1,x2+.01f,-.94f,.94f,.308f,0xbdb7aa);
 for(int side=-1;side<=1;side+=2){
  float a=side<0?-1.08f:.94f;
  lay(x0,x2+.01f,a,a+.14f,.305f,0xd2cbbb);
  // Return the flanks into the lower apron. The displays and their
  // feet stay on the original slab, outside the tapered shoulders.
  for(int k=0;k<5;k++){
   float v=1.08f+.182f*k;
   lay(x1,x2-.19f,side<0?-v-.182f:v,side<0?-v:v+.182f,.282f-.023f*k,0xbdb7aa);
  }
 }
 return true;
}
static bool cabinet(){
 const Box& slab=boxes[4563289];
 const Box& base=boxes[4563500];
 if(base.rgb!=0xb3aca0||boxes[4563501].rgb!=0x343c3a||
    slab.rgb!=0xbdb7a9||ab(base.p.x-226.323f)>.01f||ab(base.p.z+1855.888f)>.01f)return false;
 // Back of the same slab, beyond the inset utility cover. Move every
 // part together including the plinth, door, vents and warning plate.
 for(int r=4563500;r<=4563509;r++){
  const Box& b=boxes[r];
  if(b.group||!(b.flags&street)||
     ab(b.p.x+2.36f-slab.p.x)+.5f*b.s.x>.5f*slab.s.x-.08f||
     ab(b.p.z-slab.p.z)+.5f*b.s.z>.5f*slab.s.z-.08f)return false;
 }
 for(int r=4563500;r<=4563509;r++)boxes[r].p.x+=2.36f;
 return true;
}
static void build(int n){
 if(n<5508873||sourceCount<5508873||length+32>=londonCapacity)return;
 bool holm=link(3112426,5508271,7179,-1991.5f,0xb4a48f);
 bool harrow=link(3099420,5508872,7143,-2054.833f,0xbdaa8b);
 bool moved=cabinet();
 logline("LONDON WALK LINKS holm=%d harrow=%d cabinet=%d",holm,harrow,moved);
}
}
