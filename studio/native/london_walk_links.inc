// Inside HighStreet::Junctions, before the street survey. The two west-
// facing shop aprons sit below both their door sills and the public path.
namespace WalkLinks {
static bool link(int first,int pavement,int owner,float centre,U field){
 const Box& apron=boxes.plain[first];
 const Box& threshold=boxes.plain[first+3];
 const Box& foot=boxes.plain[pavement];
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
 // The graded pavement is later sheared to the direction of the street.
 // Slip the full width beneath that edge, clear of the tactile pad.
 lay(x0-(owner==7143?.92f:.66f),x0+.01f,-1.08f,1.08f,.291f,field);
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
static bool terrace(){
 // At Harrow Bakes the street dressing generator placed a table and
 // chairs on the entrance axis. Use the open bay beyond the display
 // cabinet on the same apron, retaining every part and its anchor.
 namespace C=ClutterHouses;
 int start=londonBase-C::nParts;
 if(start<sourceCount||boxes.plain[3099421].rgb!=0xbcb9ae)return false;
 for(int j=0;j<C::nItems;j++){
  auto& set=C::items[j];
  if(set.kind!=C::KindCafeSet||ab(set.p.x+2931.793f)>1.4f||
     ab(set.p.z+2054.833f)>1.25f||!set.n)continue;
  if(len(boxes.plain[start+set.first].p-C::parts[set.first].p)>.01f)return false;
  V target={-2931.38f,.17f,-2049.f},move=target-set.p;
  for(int i=set.first;i<set.first+set.n;i++){
   boxes.plain[start+i].p+=move;C::parts[i].p+=move;
  }
  set.p=target;return true;
 }
 return false;
}
static bool cabinet(){
 const Box& slab=boxes.plain[4563289];
 const Box& base=boxes.plain[4563500];
 if(base.rgb!=0xb3aca0||boxes.plain[4563501].rgb!=0x343c3a||
    slab.rgb!=0xbdb7a9||ab(base.p.x-226.323f)>.01f||ab(base.p.z+1855.888f)>.01f)return false;
 // Back of the same slab, beyond the inset utility cover. Move every
 // part together including the plinth, door, vents and warning plate.
 for(int r=4563500;r<=4563509;r++){
  const Box& b=boxes.plain[r];
  if(b.group||!(b.flags&street)||
     ab(b.p.x+2.36f-slab.p.x)+.5f*b.s.x>.5f*slab.s.x-.08f||
     ab(b.p.z-slab.p.z)+.5f*b.s.z>.5f*slab.s.z-.08f)return false;
 }
 for(int r=4563500;r<=4563509;r++)boxes.plain[r].p.x+=2.36f;
 return true;
}
static void build(int n){
 if(n<5508873||sourceCount<5508873||length+32>=londonCapacity)return;
 bool holm=link(3112426,5508271,7179,-1991.5f,0xb4a48f);
 bool harrow=link(3099420,5508872,7143,-2054.833f,0xbdaa8b);
 bool moved=cabinet();
 bool seating=harrow&&terrace();
 logline("LONDON WALK LINKS holm=%d harrow=%d cabinet=%d seating=%d",holm,harrow,moved,seating);
}
}
