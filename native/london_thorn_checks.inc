// Inside LondonRoadQA. Thorn Yard opens onto a footway alongside an
// existing diagonal crossing. The estate axis cuts across a normal kerb.
namespace Thorn {
static void inspect(Profile& road,float& primaryLow,float& primaryHigh){
 constexpr int base=5482682,bars=10,pads[]={5482704,5482888};
 V a=J::landing[20][0],b=J::landing[20][1];
 a.y=b.y=0;
 V axis=norm(b-a),across={-axis.z,0,axis.x};
 float distance=len(b-a);
 V middle=boxes[base].p;middle.y=0;
 float deck=boxes[base].p.y+.5f*boxes[base].s.y;
 BellQA::check(distance>14&&distance<16&&len((a+b)*.5f-middle)<.01f,
               "Thorn Yard pads straddle original zebra");
 int badPads=0,badPaint=0,unsupported=0;
 for(int side=0;side<2;side++){
  int r=pads[side];
  if(len(J::landing[20][side]-boxes[r].p)>.005f)badPads++;
  // Check all seven raised tactile bands, including the two outside
  // the clear walking width, against their actual supporting slab.
  float slab=boxes[r].p.y+.5f*boxes[r].s.y;
  for(int j=1;j<=7;j++){
   const Box& ridge=boxes[r+j];
   V q=ridge.p;q.y=0;
   Sample s=probe(q);
   float top=ridge.p.y+.5f*ridge.s.y;
   if(ridge.rgb!=0xe7b674||ab(top-ridge.s.y-slab)>.001f||s.row!=r+j||
      ab(s.visual-top)>.001f||ab(s.body-top)>.001f||s.wall>=0)badPads++;
  }
 }
 // Imported white bars are thin material-2 boxes. Probe their centres
 // and shoulders independently so a missing or buried bar cannot pass
 // by disappearing from the set of visible paint samples.
 for(int j=1;j<=bars;j++){
  const Box& bar=boxes[base+j];
  V centre=bar.p;centre.y=0;
  float top=bar.p.y+.5f*bar.s.y;
  if(bar.rgb!=0xf1efe2||(bar.flags&255)!=2||bar.s.x<1.f||bar.s.z<3.f||
     ab(dot(centre-a,across))>.01f||ab(top-bar.s.y-deck)>.001f)
   badPaint++;
  for(int jx=-1;jx<=1;jx++)for(int jz=-6;jz<=6;jz++){
   Sample s=probe(centre+V{jx*.36f,0,jz*.2f});
   if(s.row!=base+j||ab(s.visual-top)>.001f||ab(s.body-top)>.001f||s.wall>=0)badPaint++;
  }
 }
 // Trace a 2.4 m corridor from pavement to pavement. Report the height
 // above asphalt on the road bed separately from the graded kerb ramps,
 // whose upper steps overlap the sheared asphalt at the two corners.
 Profile path{};path.low=100;
 int steps=int((distance+2.8f)/.04f)+1;
 for(int j=-12;j<=12;j++){
  float last=-1;
  for(int n=0;n<=steps;n++){
   float t=-1.4f+(distance+2.8f)*n/steps;
   Sample s=probe(a+axis*t+across*(.1f*j));
   path.add(s,last);
   if(s.row>=base&&s.row<=base+bars){
    if(s.row!=base)s.paint=boxes[s.row].p.y+.5f*boxes[s.row].s.y;
    if(s.asphalt<.1f)unsupported++;
    primaryLow=mn(primaryLow,s.asphalt);primaryHigh=mx(primaryHigh,s.asphalt);
    road.add(s,last);
   }else if(t>2.f&&t<distance-2.f)unsupported++;
   last=s.body;
  }
 }
 logline("LONDON THORN id=20 centre=%.3f/%.3f length=%.3f stripes=%d badPaint=%d badPads=%d unsupported=%d path=%d low=%.3f high=%.3f step=%.4f mismatch=%.4f wall=%d gaps=%d rampLift=%.4f",
  boxes[base].p.x,boxes[base].p.z,distance,bars,badPaint,badPads,unsupported,
  path.samples,path.low,path.high,path.peak,path.mismatch,path.blocked,path.gaps,path.raised);
 BellQA::check(!badPads&&!badPaint&&road.paint>0&&!road.buried&&!unsupported,
               "Thorn Yard original zebra and tactile surfaces");
 BellQA::check(!path.gaps&&!path.blocked&&path.peak<.025f&&path.mismatch<.002f&&
               road.raised<.06f&&path.raised<.08f,"Thorn Yard continuous dropped kerbs");
}
} // namespace Thorn
