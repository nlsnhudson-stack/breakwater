// London only, inside HighStreet::Junctions. Original row indices are
// stable through dressing. Leave routes, station geometry and trees alone.
namespace RepairsC2 {
static bool match(int i,float x,float z){
 const Box& b=boxes.plain[i];
 return !b.group&&ab(b.p.x-x)<.02f&&ab(b.p.z-z)<.02f;
}
static void lamp(int i,float x,float z){
 if(!match(i,i==67612?-64.f:64.f,3630)||boxes.plain[i].rgb!=0x617787)return;
 V shift=V{x,boxes.plain[i].p.y,z}-boxes.plain[i].p;
 for(int j=i;j<i+4;j++)boxes.plain[j].p=boxes.plain[j].p+shift;
}
// The road bends past the station stair and the corner of the train
// shed. Keep its outside kerb fixed. Reduce the inside shoulder before
// the stair, then flare back out into the turning area at the far end.
static float inset(float z){
 return 10.2f*mx(0.f,mn(1.f,mn((z-3666.f)/49.f,(3750.f-z)/31.f)));
}
// Follow both edges of the actual carriageway. The station-side kerb
// straightens into the parking apron with room for the last wall post.
static float edge(float z,bool station){
 float fixed=361.2465f+(z-3642.f)*(104.f/488.f);
 if(!station)return fixed;
 float x=fixed-22.493f+inset(z);
 return z>3720.f?mx(x,362.86f):x;
}
static U lean(float dx){return U(int((4.f+dx)*4096.f+.5f))<<16;}
static void verge(float a,float b,bool station){
 float x=edge(a,station),y=edge(b,station),side=station?-1.f:1.f;
 U k=lean((y-x)/(b-a));
 F f={{(x+y)*.5f,0,(a+b)*.5f},1,0,0,street};
 // A single edge datum for the white line, granite and flags. Each
 // strip is an actual sheared box, with no overhang into the lane.
 f.b(-side*.42f,.179f,0,.114f,.018f,b-a,0xefece2,2|k);
 f.b(side*.103f,.038f,0,.206f,.253f,b-a,0xd2cbbb,k);
 float width=2.66f;
 if(station&&a>=3719.5f)width=mn(width,mn(x,y)-361.02f);
 f.b(side*(width+.194f)*.5f,.037f,0,width-.194f,.23f,b-a,0xbdb7a9,k);
 if(!station)return;
 // Join the stair landing, and close the narrow strip of grass
 // between the back of the pavement and the side of the train shed.
 float back=a>=3719.5f?361.02f:a>=3696.375f&&b<=3706.f?352.89f:0.f;
 float end=mn(x,y)-.62f;
 if(back&&end>back){
  F apron={{(end+back)*.5f,0,(a+b)*.5f},1,0,0,street};
  apron.b(0,.026f,0,end-back,.228f,b-a,0xbdb7aa);
 }
}
static void approach(){
 if(!match(65363,367.553f,3724.421f)||!match(704788,360.45f,3750)
    ||!match(7371893,356.335f,3722.188f)||boxes.plain[65363].rgb!=0x454e57||
    length+1300>=londonCapacity)return;
 for(int i=65317;i<=65383;i++){
  Box& b=boxes.plain[i];
  if(b.group||(b.flags&255)!=2)continue;
  float delta=inset(b.p.z),a=b.p.z-b.s.z*.5f,d=b.p.z+b.s.z*.5f;
  if(b.s.x>20.f){
   // Keep the collision envelope of the repaired carriageway.
   delta=mn(inset(a),inset(d));
   b.s.x-=delta;b.p.x+=delta*.5f;
  }else if(b.rgb==0xf5ebd4){
   float left=.5f*(edge(a,true)+edge(a,false));
   float right=.5f*(edge(d,true)+edge(d,false));
   b.p.x=.5f*(left+right);b.s.x=.155f;
   b.flags=(b.flags&65535u)|lean((right-left)/b.s.z);
  }
 }
 float light=inset(3673.f);
 for(int i=7371790;i<=7372095;i++){
  Box& b=boxes.plain[i];
  if((i>=7371910&&i<=7371913)||i==7372068||i==7372073||i==7372074||i==7372079||i==7372080){
   b.p.x+=light;
   continue;
  }
  float x=b.p.x,z=b.p.z;
  if(b.group||!(b.flags&1024)||z<3666||z>3753||x<338||x>389||b.p.y>1.f)continue;
  // Retire the old staggered panels, repair overlays and paint together.
  // Preserve row identities, the lamp assemblies and each two-part stud.
  if((b.flags&255)<=2){b.p.y-=.55f;continue;}
  if(i>=7372068&&i<=7372080)continue;
  float right=edge(z,false),left=edge(z,true);
  float t=clamp((x-right+22.493f)/22.493f,0,1);
  b.p.x=t<.09f?left+.73f:t>.91f?right-.73f:left+t*(right-left);
 }
 // Split at changes of grade and the station entrances. Short chords
 // keep the physical (axis-aligned) step close to the visible kerb.
 constexpr float stops[]={3666.f,3696.375f,3706.f,3715.f,3719.f,3719.5f,3731.85f,3740.6f,3750.f};
 for(int j=1;j<9;j++){
  float a=stops[j-1],b=stops[j];
  int n=int((b-a)/.54f)+1;
  for(int i=0;i<n;i++){
   float u=a+(b-a)*i/n,v=a+(b-a)*(i+1)/n;
   verge(u,v,true);
   if(b<=3731.85f)verge(u,v,false);
  }
 }
}
static void apply(int n){
 if(n<=7372095)return;
 approach();
 // Carry the viaduct on an offset pier clear of the two intersecting
 // roads. The existing deck seat keeps its entire bearing footprint.
 if(match(664091,350,3661)&&match(664094,350,3661)&&boxes.plain[664091].rgb==0xc3c8c6){
  boxes.plain[664091].p.x=boxes.plain[664094].p.x=339.f;
  Box& seat=boxes.plain[664092];seat.p.x=347.25f;seat.s.x=20.12f;
  Box& haunch=boxes.plain[664093];haunch.p.x=344.f;haunch.s.x=13.2f;
  haunch.s.y=1.32f;haunch.p.y=6.8f;
 }
 // Retain the full sign, catwalk, light bars and both supports as a
 // single assembly. The new span lies beyond the emergency lay-by.
 if(match(746725,716.2f,2228)&&match(7335281,716.2f,2228.554f)
    &&match(747532,716.82f,2213)&&match(7335677,702.957f,2225.707f)){
  for(int i=746725;i<=746841;i++)boxes.plain[i].p.z+=36.f;
  for(int i=7335281;i<=7335344;i++)boxes.plain[i].p.z+=36.f;
  for(int i=7335626;i<=7335677;i++)boxes.plain[i].p.z+=36.f;
 }
 lamp(67612,-72.f,3630.f);
 lamp(67620,68.f,3629.f);
}
}
