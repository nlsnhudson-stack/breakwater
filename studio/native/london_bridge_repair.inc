// The east-west pavement continues through the curved bridge landing in
// the original map. Keep its source indices and move the two assemblies
// intact; the bridge asphalt and all of its sheared paint are already there.
namespace BridgeRepair {
static void fieldRoad(int n){
 if(n<=5670538||sourceCount<=5670538)return;
 const Box& road=boxes.plain[141569];
 if(road.rgb!=0x525d63||ab(road.p.z+378)>.001f||ab(road.s.z-13.8f)>.001f||
    boxes.plain[5670315].rgb!=0xb4a48f||boxes.plain[5670485].rgb!=0x34453f||
    boxes.plain[5670492].rgb!=0x232d35)return;
 constexpr int banks[]={5670435,5670501};
 for(int start:banks)for(int j=0;j<8;j+=2)
  if(boxes.plain[start+j].rgb!=0xb4a48f||boxes.plain[start+j+1].rgb!=0xd2cbbb)return;
 // The two bags belong together. The next full slab is at the same
 // elevation and has room on the pavement side of its existing drain.
 float shift=boxes.plain[5670315].p.z-boxes.plain[5670485].p.z;
 for(int row=5670485;row<=5670492;row++)boxes.plain[row].p.z+=shift;
 float lo=road.p.z-.5f*road.s.z,hi=road.p.z+.5f*road.s.z;
 for(int start:banks){
  for(int i=2;i<=5;i++)boxes.plain[start+i].p.y-=.155f;
  for(int j=0;j<2;j++){
   Box& a=boxes.plain[start+j];Box& b=boxes.plain[start+j+6];
   float near=a.p.z-.5f*a.s.z,far=b.p.z+.5f*b.s.z;
   a.p.z=.5f*(near+lo);a.s.z=lo-near;
   b.p.z=.5f*(far+hi);b.s.z=far-hi;
  }
 }
 // Retain the existing rear post, shorten all rails at their road end.
 if(boxes.plain[5670535].rgb==0x665040&&boxes.plain[5670538].rgb==0x8c6543){
  Box& post=boxes.plain[5670535];float cut=hi+.5f-post.p.z;
  post.p.z+=cut;
  for(int i=5670536;i<=5670538;i++){
   boxes.plain[i].p.z+=cut*.5f;boxes.plain[i].s.z-=cut;
  }
 }
 // Break the two continuous shoulder stripes at the side-road mouths.
 constexpr int edges[]={141553,141554,141557,141558,141562,141563,141566,141567};
 for(int row:edges)if(boxes.plain[row].rgb==0xfaeed5)boxes.plain[row].s.x=1.32f;
 logline("LONDON FIELD ROAD bags=%.3f/%.3f fenceZ=%.3f",boxes.plain[5670485].p.x,
         boxes.plain[5670485].p.z,boxes.plain[5670535].p.z);
}
// B3. The 3.8 m deck sections follow the curve in plan, but previously
// made a 15 cm step across both lanes. Interpolate the road, margins and
// paint together. Keep one slice at each source ID for saved edits.
static void grade(){
 if(sourceCount<=144744||length+7300>=londonCapacity)return;
 int ids[90],count=0;
 for(int r=143844;r<=144744;r++){
  const Box& b=boxes.plain[r];
  if(b.rgb!=0x525d63||b.group||(b.flags&65535)!=2)continue;
  if(count>=90||ab(b.s.x-13.8f)>.01f||ab(b.s.z-3.85f)>.04f)return;
  if(count){
   const Box& prev=boxes.plain[ids[count-1]];
   if(ab(b.p.z-prev.p.z-.5f*(b.s.z+prev.s.z))>.004f||ab(b.p.y-prev.p.y)>.16f)return;
  }
  ids[count++]=r;
 }
 if(count!=86||ids[0]!=143844||ids[count-1]!=144744)return;
 constexpr int slices=14;
 int start=length;
 float previous=boxes.plain[ids[0]].p.y,peak=0;
 for(int i=1;i<count-1;i++){
  int id=ids[i];
  const Box mid=boxes.plain[id];
  float next=boxes.plain[ids[i+1]].p.y,low=.5f*(previous+mid.p.y),high=.5f*(next+mid.p.y);
  previous=mid.p.y;
  peak=mx(peak,ab(high-low)/slices);
  for(int r=id-13;r<id+4;r++){
   const Box src=boxes.plain[r];
   if(src.group||ab(src.p.z-mid.p.z)>.001f||(src.flags>>16)!=(mid.flags>>16))continue;
   bool asphalt=r==id,paint=src.rgb==0xfaeed5;
   bool walk=src.rgb==0xa0a399&&ab(src.s.x-3.56f)<.001f;
   if(!asphalt&&!paint&&!walk)continue;
   float dx=float(int(src.flags)>>16)/4096.f-4;
   bool saved=false;
   for(int j=0;j<slices;j++){
    float a=mx(-.5f*src.s.z,mid.s.z*(float(j)/slices-.5f));
    float b=mn(.5f*src.s.z,mid.s.z*(float(j+1)/slices-.5f));
    if(b-a<.0001f)continue;
    Box q=src;float z=.5f*(a+b);
    q.p.x+=dx*z;q.p.z+=z;
    q.s.z=b-a+.00015f;
    q.p.y+=low+(high-low)*(j+.5f)/slices-mid.p.y;
    // Bed each strip into the existing girder to close the underside.
    if(asphalt||walk){q.s.y+=.082f;q.p.y-=.041f;}
    if(!saved){boxes.plain[r]=q;saved=true;}else out[length++]=q;
   }
  }
 }
 logline("LONDON BRIDGE grade sections=%d rows=%d maxRise=%.5f",count-2,length-start,peak);
}
static void apply(int n){
 fieldRoad(n);
 if(sourceCount<=5668524||n<sourceCount)return;
 const Box& bridge=boxes.plain[143857];const Box& opposite=boxes.plain[143839];
 if(bridge.rgb!=0x525d63||opposite.rgb!=0x525d63||
    ab(bridge.p.x-2930.503f)>.01f||ab(opposite.p.z+264.758f)>.01f||
    boxes.plain[5668490].rgb!=0x232d32||boxes.plain[5668504].rgb!=0xf5f0dc||
    boxes.plain[5668346].rgb!=0x79766d||boxes.plain[5668349].rgb!=0x363b3b)return;
 constexpr int slabs[]={5668341,5668343,5668350,5668414,5668416,5668418,5668519,5668522};
 for(int i:slabs)if(boxes.plain[i].rgb!=0xbdb7a9||boxes.plain[i+1].rgb!=0xd2cbbb)return;
 auto relocate=[](int first,int last,int target,float lateral,float setback){
  const Box& floor=boxes.plain[target];const Box& foot=boxes.plain[first];
  V delta={floor.p.x+lateral-foot.p.x,
           floor.p.y+.5f*floor.s.y-(foot.p.y-.5f*foot.s.y),
           floor.p.z+setback-foot.p.z};
  for(int i=first;i<=last;i++)boxes.plain[i].p+=delta;
 };
 // Retain over two metres of clear walkway behind the postbox. Offset
 // the opposite lid away from both the cycle stands and inspection tag.
 relocate(5668490,5668504,5668418,.23f,-1.01f);
 relocate(5668346,5668349,5668350,0,-.61f);
 // Bury the short, wholly intersecting slabs as a unit. Lower the tiny
 // kerb joints as well. The lowest original road surface here is .175 m.
 constexpr int buried[]={5668341,5668342,5668345,5668414,5668415,
                         5668519,5668520,5668521,5668522,5668523,5668524};
 for(int row:buried)boxes.plain[row].p.y-=.155f;
 // Retain the ends beyond the shoulder. At the curved end the next
 // higher bridge strip naturally covers the small change in bearing.
 auto trim=[](int slab,float edge){
  for(int i=slab;i<=slab+1;i++){
   Box& b=boxes.plain[i];float far=b.p.x+.5f*b.s.x;
   b.p.x=.5f*(edge+far);b.s.x=far-edge;
  }
 };
 trim(5668343,opposite.p.x+.5f*opposite.s.x);
 trim(5668416,bridge.p.x+.5f*bridge.s.x);
 constexpr int edges[]={143846,143851,143855};
 for(int row:edges)if(boxes.plain[row].rgb==0xfaeed5)boxes.plain[row].s.z=1.32f;
 logline("LONDON BRIDGE postbox=%.3f/%.3f parcels=%.3f/%.3f footways=2",
         boxes.plain[5668490].p.x,boxes.plain[5668490].p.z,boxes.plain[5668499].p.x,boxes.plain[5668499].p.z);
}
}
