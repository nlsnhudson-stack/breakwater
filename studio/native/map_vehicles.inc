// The vehicles of a Studio map. Weight, power, grip, wheels and size come from
// map-cars.bin, one record for each vehicle that differs from the built-in
// ones, plus those the player made. A made vehicle has a number of its own and
// stands in that slot after the 28 built-in ones, so adding or removing one
// never moves another. Nothing here runs outside map mode.
namespace MapVehicles {
using namespace Cars06;
struct Entry {
 int model,base;U flags,paint;char name[32];
 float mass,power,grip,limit,strength,toughness,steer;
 float l,w,roof,belt,front,rear,track,radius,back;
 float seat,lift,stretch,spare,ride[4];
};
static_assert(sizeof(Entry)==144);
static bool sound(const Entry& e){
 auto in=[](float v,float lo,float hi){return v>=lo&&v<=hi;};
 return U(e.model)<U(merseyModels+maxMade)&&U(e.base)<U(merseyModels)&&(e.model>=merseyModels||e.base==e.model)&&
  in(e.mass,.03f,60)&&in(e.power,1,90)&&in(e.grip,.4f,3.5f)&&in(e.limit,3,140)&&in(e.strength,.1f,20)&&in(e.toughness,1,20000)&&in(e.steer,.3f,2.5f)&&
  in(e.l,.3f,12)&&in(e.w,.15f,3)&&in(e.roof,.3f,8)&&in(e.belt,.1f,7)&&in(e.front,.1f,11)&&in(e.rear,.1f,11)&&in(e.track,.02f,3)&&
  in(e.radius,.15f,1.4f)&&in(e.back,.15f,1.4f)&&in(e.seat,-11,11)&&in(e.lift,-3,5)&&in(e.stretch,.1f,10)&&
  in(e.ride[0],.2f,4)&&in(e.ride[1],.2f,3)&&in(e.ride[2],0,3)&&in(e.ride[3],0,3);
}
static float length(int design){return Coach::Street::MerseyCars::tunes[int(clamp(float(design),0,float(merseyModels+maxMade-1)))].shape.l;}
static void open(){
 using namespace Coach::Street;
 using MerseyCars::tunes;
 for(int i=0;i<merseyModels;i++){tunes[i]=MerseyCars::range[i];modelBase[i]=i;known[i]=true;}
 for(int s=0;s<merseySlots;s++)slotModel[s]=stock(merseyFirst+s);
 static Entry list[merseyModels+maxMade];U head[4]={};
 H f=openf("map-cars.bin");
 if(valid(f)){
  if(!get(f,head,16)||head[0]!=0x53565742u||head[1]!=2||head[2]>U(merseyModels+maxMade)||GetFileSize(f,nullptr)!=16+144*head[2]||!get(f,list,144*head[2]))fail("Map vehicles");
  closef(f);
 }
 for(U i=0;i<head[2];i++){
  auto& e=list[i];e.name[31]=0;if(!sound(e))fail("Map vehicle settings");
  auto& t=tunes[e.model];const auto& was=MerseyCars::range[e.base];t=was;
  if(e.model>=merseyModels)t.name=e.name;
  t.mass=e.mass;t.power=e.power;t.grip=e.grip;t.limit=e.limit;t.strength=e.strength;t.toughness=e.toughness;
  auto& p=t.shape;p.colour=e.paint&0xffffff;p.l=e.l;p.w=e.w;p.roof=e.roof;p.belt=e.belt;p.front=e.front;p.rear=e.rear;p.track=e.track;p.radius=e.radius;
  p.seat=e.seat;p.screen*=e.stretch;p.peak*=e.stretch;p.back*=e.stretch;p.tail*=e.stretch;
  steer[e.model]=e.steer;rearWheel[e.model]=e.back;seatLift[e.model]=e.lift;traffic[e.model]=e.flags&1;
  for(int k=0;k<4;k++)Cars06::ride[e.model][k]=e.ride[k];
  modelBase[e.model]=e.base;known[e.model]=true;if(e.model>=merseyModels)slotModel[e.model]=e.model;
  logline("MAP CAR model=%d base=%d name=%s mass=%.2f power=%.1f top=%.0f wheels=%.2f/%.2f at %.2f/%.2f",e.model,e.base,t.name,e.mass,e.power,e.limit,e.radius,e.back,e.front,-e.rear);
 }
 drawn=true;WorldTraffic::assign();
 // Every slot gets the shape of its own vehicle. Traffic keeps its mixed paint.
 for(int s=0;s<merseySlots;s++){
  auto& m=MerseyCars::city.cars[s];U paint=m.colour;int d=slotModel[s];bool mixed=s>=merseyModels&&d==stock(merseyFirst+s)&&d<merseyModels;
  m=tunes[d].shape;m.kind=s+merseyFirst;if(mixed)m.colour=paint;
 }
}
}
