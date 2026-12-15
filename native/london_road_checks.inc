// Private road audit. Survey both the visible, sheared source geometry
// and the actual collision datum at identical horizontal coordinates.
namespace LondonRoadQA {
namespace J=HighStreet::Junctions;
struct Sample {
 V p;float asphalt,visual,body,paint;
 int row,wall;
};
static Sample probe(V p){
 Sample s={p,-1,-1,-1,-1,-1,-1};
 // Imported roads shear the long face, but city.query uses the unsheared
 // footprint. Include adjacent rows when looking up the visible surface.
 query({p.x,.94f,p.z},{4.2f,1.1f,4.2f},[&](int row){
  auto& b=boxes[row];
  if((b.flags&16384)||(b.flags&255)==8||Terrain::ignore(row))return;
  float x=p.x-b.p.x,z=p.z-b.p.z,y=b.p.y+.5f*b.s.y;
  if(y<0||b.p.y-.5f*b.s.y>.66f)return;
  if(ab(x)<=b.s.x*.5f&&ab(z)<=b.s.z*.5f){
   if(y>.65f)s.wall=row;
   else if(y>s.body){s.body=y;s.row=row;}
  }
  float k=float(int(b.flags)>>16)/4096.f;
  if(k>=2)x-=(k-4)*z;else z-=k*x;
  if(ab(x)>b.s.x*.5f||ab(z)>b.s.z*.5f||y>.65f)return;
  if(row<sourceCount&&!b.group&&(b.flags&255)==2&&b.s.y>.03f)
   s.asphalt=mx(s.asphalt,y);
  if((b.flags&255)==7&&b.s.y<.06f)s.paint=mx(s.paint,y);
  s.visual=mx(s.visual,y);
 });
 return s;
}
struct Profile{
 int samples,gaps,blocked,lips,paint,buried;
 float low,high,peak,mismatch,raised;
 V worst,wall;
 int row;
 void add(const Sample& s,float previous){
  samples++;
  if(s.body<.02f)gaps++;
  if(s.wall>=0){
   if(!blocked)wall=s.p;
   blocked++;
  }
  low=mn(low,s.body);high=mx(high,s.body);
  if(s.paint>0){paint++;buried+=s.paint<s.visual-.002f;}
  if(s.asphalt>0)raised=mx(raised,s.visual-s.asphalt);
  mismatch=mx(mismatch,ab(s.visual-s.body));
  if(previous<0)return;
  float step=ab(s.body-previous);
  lips+=step>.045f;
  if(step>peak){peak=step;worst=s.p;row=s.row;}
 }
};
static void run(){
 using BellQA::check;
 check(isTest,"London roads private test");
 if(streetMode)leaveStreet();
 if(split)toggleSplit();
 replay=false;numEdits=0;clearWorld();Menu::open(Menu::NONE);Menu::act(Menu::DAY);
 tick();Phys::blend=1;
 // This is the original junction-03 camera even if view order changes.
 auto f=HighStreet::LondonVillages::entry(HighStreet::LondonVillages::places[6]);
 BellQA::frame(look(f.at(6,7,-9),f.at(0,.3f,3)),"london-kerb-after");
 BellQA::frame(look(f.at(.71f,1.18f,-5.7f),f.at(.04f,.34f,4.8f)),"london-kerb-low");
 BellQA::frame(look(f.at(-.82f,1.01f,13.55f),f.at(.26f,.28f,5.3f)),"london-kerb-reverse");
 int drives=0,walks=0,blocked=0,steps=0,missing=0,paint=0,buried=0,checks=0;
 int severe=0;float biggest=0;
 for(int i=0;i<J::junctionCount;i++){
  auto& m=J::mouths[i];Profile p{};p.low=100;
  if(m.drive)drives++;else walks++;
  float primaryLow=1,primaryHigh=-1;
  // The centreline, both tyre tracks, outer shoulders and zebra paint.
  for(int j=-8;j<=8;j++){
   float x=j*(m.drive?.224f:.125f);
   float edge=m.edge[12+int(x*4)];
   float start=m.drive?clamp(edge-2.4f,-11.f,0):m.farEdge+.45f;
   float stop=m.drive?14.f:m.nearEdge+.71f;
   float last=-1;
   for(int n=0;start+.10f*n<=stop;n++){
    auto s=probe(m.f.at(x,0,start+.10f*n));
    if(s.asphalt>0){primaryLow=mn(primaryLow,s.asphalt);primaryHigh=mx(primaryHigh,s.asphalt);}
    p.add(s,last);last=s.body;
   }
  }
  if(!p.samples||primaryHigh<0)missing++;
  blocked+=p.blocked!=0;steps+=p.lips!=0;checks+=p.samples;
  paint+=p.paint;buried+=p.buried;
  biggest=mx(biggest,p.peak);
  bool outlier=p.gaps||p.blocked||p.peak>.045f||p.raised>.06f||p.mismatch>.045f||p.buried;
  logline("LONDON ROAD %s id=%d %s xz=%.2f/%.2f primary=%.3f..%.3f profile=%.3f..%.3f maxStep=%.4f at=%.3f/%.3f row=%d lifts=%.4f shearGap=%.4f wall=%d at=%.2f/%.2f missing=%d paint=%d buried=%d",
   outlier?"OUTLIER":"OK",i,m.drive?"drive":"walk",m.f.o.x,m.f.o.z,primaryLow,primaryHigh,p.low,p.high,
   p.peak,p.worst.x,p.worst.z,p.row,p.raised,p.mismatch,p.blocked,p.wall.x,p.wall.z,p.gaps,p.paint,p.buried);
  if(m.drive&&(p.peak>londonClimb||p.blocked||p.gaps))severe++;
 }
 logline("LONDON ROAD summary mouths=%d drives=%d walks=%d samples=%d blocked=%d lips=%d worst=%.4f missing=%d painted=%d buried=%d severe=%d",
  J::junctionCount,drives,walks,checks,blocked,steps,biggest,missing,paint,buried,severe);
 // Drive the exact reported seam on the production suspension. Isolate
 // static road geometry by leaving unrelated traffic outside the query.
 motorChoice=4;motorReset();
 V from=f.at(0,1.75f,13),dir=norm(f.at(0,0,0)-f.at(0,0,1));
 face(from,from+dir);Actors::nNear=0;
 check(groundUser(from,2)&&len(user.eye-from)<1,"Mill Square drive start");
 V begin=user.eye;user.v=12;
 float up=0,down=0,slowed=0,patch=0;int airborne=0,unloaded=0;
 for(int j=0;j<87;j++){
  float y=user.eye.y,v=user.v;
  travel(1.f/60,0,0,false,false);
  float grip=0,low=100,high=-100;
  for(int k=0;k<4;k++){
   auto& a=wheelState.tyres;
   low=mn(low,a.height[k]);high=mx(high,a.height[k]);grip+=a.grip[k];
  }
  patch=mx(patch,high-low);up=mx(up,user.eye.y-y);down=mx(down,y-user.eye.y);
  slowed=mx(slowed,v-user.v);airborne+=!user.grounded;unloaded+=grip<.001f;
  if(ab(user.eye.y-y)>.045f||v-user.v>.6f)
   logline("LONDON ROAD transition tick=%d xz=%.3f/%.3f dy=%.4f dv=%.4f",j,user.eye.x,user.eye.z,user.eye.y-y,v-user.v);
 }
 float travelMetres=dot(user.eye-begin,dir);
 logline("LONDON ROAD Mill Square m=%.3f up=%.4f down=%.4f axleSpread=%.4f worstDV=%.4f air=%d unloaded=%d",
  travelMetres,up,down,patch,slowed,airborne,unloaded);
 check(drives+walks==58&&checks>50000&&paint>0,"London 58 approaches and paint survey");
 check(travelMetres>14&&slowed<1&&up<.147f&&down<.147f,"Mill Square drive over crossing");
 check(!severe,"London approach obstruction");
 logline("LONDON ROAD PASS");
}
} // namespace LondonRoadQA
