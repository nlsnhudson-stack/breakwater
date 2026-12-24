// Cruise ship regression suite. Run on Test-Native's private desktop.
// All route probes use the in-game cylinder, moving leaves and gravity.
namespace CruiseQA {
namespace M=Live::Marine;
namespace H=Actors::Hull;
namespace D=Live::Marine::OnDeck;
static void run(){
 Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);tick();Phys::blend=1;
 Menu::open(Menu::NONE);M::reset();Menu::act(Menu::DEST+113);
 int j=M::pilot();BellQA::check(j>=0&&M::vessel(j)==M::Kit::first,"Cruise helm");
 auto& b=M::fleet.boats[j];int v=M::vessel(j);
 auto& plan=H::Cabin::plan(v);float base=H::deck[6];
 logline("CRUISE panels=%d compartments=%d doors=%d stairwells=%d",M::Kit::craft(v).count,plan.count,plan.doors,plan.nWells);
 int errors=0,routes=0;
 auto verify=[&](bool good,const char* name,V p){
  if(!good){logline("CRUISE BLOCKED %s at %.2f %.2f %.2f",name,p.x,p.y,p.z);errors++;}
  routes++;
 };
 for(auto stop:D::stops[0])verify(D::standing(v,b.damage,stop.foot),stop.name,stop.foot);
 auto walk=[&](const char* name,V p,V q){
  V flat=q-p;flat.y=0;
  D::motion[0]={};
  M::Walker w={1,p,0,0};H::Cabin::Water doors={};
  int n=int(len(flat)/.06f+.5f);
  for(int k=0;k<n;k++){
   H::Cabin::advance(doors,b.damage,v,0,1.f/60);
   D::moveFeet(w,v,b.damage,&doors,norm(flat),1.f/60,0,false);
  }
  for(int k=0;k<10;k++)D::moveFeet(w,v,b.damage,&doors,{},1.f/60,0,false);
  verify(len(q-w.foot)<.19f,name,w.foot);
 };
 H::upperFlights(v,[&](V lip,float width,float run){
  V a=lip-V{run*.5f+1.24f,3.4f,0},z=lip+V{run*.5f+.8f,0,0};
  walk("up",a,z);walk("down",z,a);
 });
 for(int d=0;d<4;d++){
  auto& p=M::Kit::cruisePlan[d];float y=base+3.4f*d;
  for(int s=-1;s<=1;s+=2){
   float z=(d<2?3.15f:1.63f)*s;
   walk("passage",{p.aft+.91f,y,z},{p.fore-.91f,y,z});
   if(d>=2)for(int i=0;i<p.bays;i++){
    float x=p.centre(i);
    walk("room entry",{x,y,z},{x,y,6.43f*s});
    walk("across cabin",{x,y,6.43f*s},{x+p.offset,y,6.43f*s});
    walk("balcony",{x+p.offset,y,6.43f*s},{x+p.offset,y,10.93f*s});
   }
  }
 }
 for(int side=-1;side<=1;side+=2){
  walk("sun deck",{-41,base+13.6f,4.04f*side},{29,base+13.6f,4.04f*side});
 }
 walk("aft galley",{-42.56f,base,-5.59f},{-27.95f,base,-5.59f});
 walk("fore galley",{19.38f,base,5.59f},{33.87f,base,5.59f});
 walk("bridge",{25.3f,base+13.6f,0},{33,base+13.6f,0});
 for(int side=-1;side<=1;side+=2){
  walk("WC",{-50.43f,base,3.11f*side},{-50.43f,base,5.62f*side});
  constexpr float exits[]={-45.f,-3.f,39.f};for(float x:exits)walk("promenade",{x,base,3.14f*side},{x,base,10.94f*side});
 }
 auto shot=[&](const char* label,V from,V to,float lens=.55f){
  V drop={0,H::drop(6),0};
  auto c=look(M::at(b,from-drop),M::at(b,to-drop));c.tanHalfY=lens;
  BellQA::frame(c,label);
 };
 BellQA::frame(FleetQA::broadside(j),"cruise-profile");
 shot("cruise-stairs",{-34.6f,6.45f,0},{-28.5f,7.82f,0},.65f);
 shot("cruise-gallery",{-24,9.83f,1.1f},{-31,8.95f,0});
 shot("cruise-dining",{-26.4f,6.42f,-4.01f},{-18.8f,5.94f,-7.34f});
 shot("cruise-kitchen",{-41.01f,6.49f,-5.52f},{-35.41f,6.13f,-7.63f});
 shot("cruise-desk",{-1.5f,6.41f,3.5f},{3.2f,6.12f,6.8f});
 shot("cruise-piano",{-1.4f,9.85f,3.61f},{-6.3f,9.21f,6.4f});
 shot("cruise-library",{-31.46f,9.82f,-4.34f},{-37.41f,9.23f,-7.46f});
 shot("cruise-theatre",{28,10.17f,-6.14f},{41,9.4f,-6.4f},.39f);
 shot("cruise-cafe",{-46.9f,9.83f,-4.21f},{-50.43f,9.5f,-7.5f});
 shot("cruise-gym",{-14.09f,9.89f,-4.43f},{-7.8f,9.21f,-7.2f});
 shot("cruise-crew",{31.69f,-1.43f,4.31f},{40.17f,-1.81f,5.42f});
 shot("cruise-twin",{-32.4f,13.21f,6.33f},{-34.88f,12.54f,4.29f});
 shot("cruise-suite",{12.75f,16.6f,6.23f},{9.24f,15.87f,4.31f},.65f);
 shot("cruise-corridor",{-6.3f,13.21f,1.44f},{-18.71f,12.94f,.36f});
 shot("cruise-lido",{-43,22.92f,-5.16f},{-26.1f,18.89f,0},.48f);
 shot("cruise-sun",{-56,37,-26},{-9,16,0},.47f);
 Menu::act(Menu::SUNSET);
 shot("cruise-evening",{-34.6f,6.45f,0},{-28.5f,7.82f,0},.65f);
 logline("CRUISE routes=%d failures=%d",routes,errors);
 BellQA::check(!errors&&plan.nWells==8,"Cruise circulation");
 Menu::act(Menu::DAY);
 V start=b.m.p;
 keys['W']=true;keys['D']=true;inputSample06(.016f);
 FleetQA::waitFrames(48);keys['W']=keys['D']=false;inputSample06(.016f);
 BellQA::check(M::active()&&len(b.m.p-start)>1&&b.m.yaw>.0001f,"Cruise steering");
 FleetQA::hole(j,3.6f);FleetQA::waitFrames(90);
 logline("CRUISE sea trial distance=%.2f cuts=%d water=%.6f",len(b.m.p-start),b.damage.count,H::flood(b.damage,6));
 BellQA::check(b.damage.count&&H::valid(b.damage,v)&&H::flood(b.damage,6)>0,"Cruise damage and ingress");
 BellQA::frame(FleetQA::broadside(j),"cruise-damage");
 logline("CRUISE PASS");
}
}
