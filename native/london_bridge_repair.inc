// The east-west pavement continues through the curved bridge landing in
// the original map. Keep its source indices and move the two assemblies
// intact; the bridge asphalt and all of its sheared paint are already there.
namespace BridgeRepair {
static void fieldRoad(int n){
 if(n<=5670538||sourceCount<=5670538)return;
 const Box& road=boxes[141569];
 if(road.rgb!=0x525d63||ab(road.p.z+378)>.001f||ab(road.s.z-13.8f)>.001f||
    boxes[5670315].rgb!=0xb4a48f||boxes[5670485].rgb!=0x34453f||
    boxes[5670492].rgb!=0x232d35)return;
 constexpr int banks[]={5670435,5670501};
 for(int start:banks)for(int j=0;j<8;j+=2)
  if(boxes[start+j].rgb!=0xb4a48f||boxes[start+j+1].rgb!=0xd2cbbb)return;
 // The two bags belong together. The next full slab is at the same
 // elevation and has room on the pavement side of its existing drain.
 float shift=boxes[5670315].p.z-boxes[5670485].p.z;
 for(int row=5670485;row<=5670492;row++)boxes[row].p.z+=shift;
 float lo=road.p.z-.5f*road.s.z,hi=road.p.z+.5f*road.s.z;
 for(int start:banks){
  for(int i=2;i<=5;i++)boxes[start+i].p.y-=.155f;
  for(int j=0;j<2;j++){
   Box& a=boxes[start+j];Box& b=boxes[start+j+6];
   float near=a.p.z-.5f*a.s.z,far=b.p.z+.5f*b.s.z;
   a.p.z=.5f*(near+lo);a.s.z=lo-near;
   b.p.z=.5f*(far+hi);b.s.z=far-hi;
  }
 }
 // Retain the existing rear post, shorten all rails at their road end.
 if(boxes[5670535].rgb==0x665040&&boxes[5670538].rgb==0x8c6543){
  Box& post=boxes[5670535];float cut=hi+.5f-post.p.z;
  post.p.z+=cut;
  for(int i=5670536;i<=5670538;i++){
   boxes[i].p.z+=cut*.5f;boxes[i].s.z-=cut;
  }
 }
 // Break the two continuous shoulder stripes at the side-road mouths.
 constexpr int edges[]={141553,141554,141557,141558,141562,141563,141566,141567};
 for(int row:edges)if(boxes[row].rgb==0xfaeed5)boxes[row].s.x=1.32f;
 logline("LONDON FIELD ROAD bags=%.3f/%.3f fenceZ=%.3f",boxes[5670485].p.x,
         boxes[5670485].p.z,boxes[5670535].p.z);
}
static void apply(int n){
 fieldRoad(n);
 if(sourceCount<=5668524||n<sourceCount)return;
 const Box& bridge=boxes[143857];const Box& opposite=boxes[143839];
 if(bridge.rgb!=0x525d63||opposite.rgb!=0x525d63||
    ab(bridge.p.x-2930.503f)>.01f||ab(opposite.p.z+264.758f)>.01f||
    boxes[5668490].rgb!=0x232d32||boxes[5668504].rgb!=0xf5f0dc||
    boxes[5668346].rgb!=0x79766d||boxes[5668349].rgb!=0x363b3b)return;
 constexpr int slabs[]={5668341,5668343,5668350,5668414,5668416,5668418,5668519,5668522};
 for(int i:slabs)if(boxes[i].rgb!=0xbdb7a9||boxes[i+1].rgb!=0xd2cbbb)return;
 auto relocate=[](int first,int last,int target,float lateral,float setback){
  const Box& floor=boxes[target];const Box& foot=boxes[first];
  V delta={floor.p.x+lateral-foot.p.x,
           floor.p.y+.5f*floor.s.y-(foot.p.y-.5f*foot.s.y),
           floor.p.z+setback-foot.p.z};
  for(int i=first;i<=last;i++)boxes[i].p+=delta;
 };
 // Retain over two metres of clear walkway behind the postbox. Offset
 // the opposite lid away from both the cycle stands and inspection tag.
 relocate(5668490,5668504,5668418,.23f,-1.01f);
 relocate(5668346,5668349,5668350,0,-.61f);
 // Bury the short, wholly intersecting slabs as a unit. Lower the tiny
 // kerb joints as well. The lowest original road surface here is .175 m.
 constexpr int buried[]={5668341,5668342,5668345,5668414,5668415,
                         5668519,5668520,5668521,5668522,5668523,5668524};
 for(int row:buried)boxes[row].p.y-=.155f;
 // Retain the ends beyond the shoulder. At the curved end the next
 // higher bridge strip naturally covers the small change in bearing.
 auto trim=[](int slab,float edge){
  for(int i=slab;i<=slab+1;i++){
   Box& b=boxes[i];float far=b.p.x+.5f*b.s.x;
   b.p.x=.5f*(edge+far);b.s.x=far-edge;
  }
 };
 trim(5668343,opposite.p.x+.5f*opposite.s.x);
 trim(5668416,bridge.p.x+.5f*bridge.s.x);
 constexpr int edges[]={143846,143851,143855};
 for(int row:edges)if(boxes[row].rgb==0xfaeed5)boxes[row].s.z=1.32f;
 logline("LONDON BRIDGE postbox=%.3f/%.3f parcels=%.3f/%.3f footways=2",
         boxes[5668490].p.x,boxes[5668490].p.z,boxes[5668499].p.x,boxes[5668499].p.z);
}
}
