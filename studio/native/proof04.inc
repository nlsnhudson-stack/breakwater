// Hidden integration suite. All photos are separate from frame timing.
#include "support_graph.inc"
void proof04(){
 auto& a=Flight::plane;
 bool photos=opt("--shots");
 int failed=0,passed=0;
 auto check=[&](bool ok,const char*s){if(ok)passed++;else failed++;logline("PROOF %s %s",ok?"PASS":"FAIL",s);};
 auto reset=[](){
  if(split)toggleSplit();numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();
 };
 auto shot=[&](const char* name,Camera c,bool hud=false){
  if(!photos)return;
  if(Menu::page)Menu::renderMenu();else render(c,hud,0,0);
  targets();capture(name);SwapBuffers(dc);
 };
 auto step=[](int n){while(n--){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 auto key=[](int v){pressed[v]=true;input(1.f/60);};
 auto height=[](V p){return Terrain::floor(p,4,floorY(p,4));};
 constexpr V road{-298,.16f,152.5f};
 for(int kind=0;kind<3;kind++){
  reset();Flight::roadTest(kind,road,1.57079632679f);
  if(!kind){a.p.y+=9;user.eye=a.p;}
  step(kind?245:25);
  logline("ROAD kind=%d p=(%.3f %.3f %.3f) skid_m=%.3f crash=%d strikes=%d layers=%d spans=%d rubble=%d",kind,a.p.x,a.p.y,a.p.z,a.skidDistance,a.crashed,Terrain::strikes,Terrain::layers.n,Terrain::spans.n,Phys::pieces);
  if(!kind){
   check(!a.crashed&&!Terrain::strikes&&!numEdits,"road near miss");
   check(!Terrain::touch(road,road,60,0)&&!Terrain::airTouch(road,road,14),"ordinary car and gentle belly contact do not excavate asphalt");
   continue;
  }
  V above=a.p;above.y=1.6f;float bed=height(above);
  if(kind==1){
   int good=0,boundaries=0;float worst=0,highest=-10;
   for(int j=0;j<=48;++j){
    V probe={-292.f+.25f*j,1.5f,road.z};V normal;float dist=3;
    float edge=height(probe);
    if(Terrain::ray(probe,{0,-1,0},dist,normal)&&ab(edge-probe.y+dist)<.002f&&edge<-.06f)boundaries++;
    probe.x+=.125f;probe.z+=.125f;dist=3;
    float y=height(probe);highest=mx(highest,y);
    if(y<-.06f&&Terrain::ray(probe,{0,-1,0},dist,normal)&&Terrain::overlap({probe.x,y-.018f,probe.z},{.005f,.008f,.005f})&&!Terrain::overlap({probe.x,y+.025f,probe.z},{.005f,.008f,.005f})){
     worst=mx(worst,ab(y-probe.y+dist));good++;
    }
   }
   logline("ROAD seam x=-288 samples=%d/49 boundaries=%d/49 ray_delta=%.6f high=%.3f",good,boundaries,worst,highest);
   check(good==49&&boundaries==49&&worst<.002f&&a.skidDistance>17&&a.crashed&&Terrain::layers.n>2&&Phys::pieces,"continuous channel across asphalt seam with displaced rubble, ray and contact");
   shot("channel.tga",look({-302,8,161},{-282,0,152}));
   shot("tarmac.tga",look({-297,2.55f,155},{-284,0,152.5f}));
  }else{
   auto& spec=Flight::fleet[a.model].spec;
   logline("ROAD crater ground=%.3f shellBottom=%.3f",bed,a.p.y-spec.radius);
   check(a.crashed&&a.grounded&&bed<-.14f&&a.p.y-spec.radius<.02f&&ab(a.p.y-spec.radius*.92f-bed)<.04f,"hard landing embeds wreck into actual pavement depression");
   shot("pavement.tga",look(a.p+V{14,4,10},a.p));
  }
  U digest=stateHash();int until=simTick;V rest=a.p;
  save();reset();replayStart(true,true);bool began=replay;step(until);replayCommands();
  check(began&&!replay&&digest==stateHash()&&len(rest-a.p)<.001f,"road cut and aircraft state restore from save");
  spot(9);step(3);face(above+V{3,4,5},above);
  check(ab(height(above)-bed)<.001f,"road surface persists on return");
 }
 reset();spot(9);step(1);
 for(int k=0;k<9;k++){
  motorChoice=k;motorReset();
  V at=user.eye;float r=k==8?2.24f:1.f;
  const char* names[]={"car-detail.tga","taxi.tga","wagon.tga","four.tga","saloon.tga","coupe.tga","van.tga","police.tga","double.tga"};
  shot(names[k],look(at+V{3.95f,.94f,-4.36f}*r,at+V{0,k==8?1.07f:-.36f,0}));
  check(Road::spec(k).mesh<12&&(!photos||Coach::submittedCars>0),"driven original mesh instance");
 }
 motorChoice=0;
 reset();Flight::estateTest(2);key(113);key(27);shot("sharing.tga",getCamera());Menu::act(Menu::BOARD2);
 check(split&&a.pilot==1&&Flight::rider[1].inside,"pause menu places guest on moving cabin deck");
 step(1);shot("duo.tga",getCamera(),true);key('M');
 check(a.pilot==2&&Flight::rider[0].inside&&!Flight::rider[1].inside,"split keyboard exchanges controls");
 key(27);Menu::act(Menu::PILOT1);key('C');step(46);shot("crashview.tga",getCamera());
 check(a.cockpit&&a.crashed&&a.pilot==1&&Flight::rider[1].inside,"cockpit and passenger view both stay in crash");
 step(9);shot("duocrash.tga",getCamera());logline("DUO pilot=%d cockpit=%d guest=%d crash=%d",a.pilot,a.cockpit,Flight::rider[1].inside,a.crashed);
 U shared=stateHash();V inside=guestView().eye;save();reset();replayStart(true,true);step(56);replayCommands();
 check(split&&stateHash()==shared&&a.pilot==1&&a.cockpit&&Flight::rider[1].inside&&len(inside-guestView().eye)<.001f,"shared occupants and crash views survive save and reload");
 reset();Flight::estateTest(2);a.p={0,260,1740};user.eye=a.p;step(2);key('V');
 auto& rider=Flight::rider[0];shot("cabin.tga",getCamera());
 rider.local={0,Flight::cabin[2].floor,2.5f};rider.v={};rider.yaw=1.57079633f;rider.pitch=0;
 hitClick=true;input(1.f/60);step(1);shot("hatch.tga",getCamera());
 Flight::walk(0,1,0,0,0);step(53);Flight::walk(0,0,0,0,0);step(7);
 check(rider.outside&&rider.support,"walk through cut onto wing");
 rider.pitch=-.39f;shot("wing.tga",getCamera());rider.pitch=0;
 rider.jump=1;rider.yaw=-1.57079633f;Flight::walk(0,1,0,0,0);step(44);Flight::walk(0,0,0,0,0);step(60);rider.yaw=0;rider.pitch=-.47f;
 check(rider.outside&&rider.support&&rider.local.y>1.2f,"jump onto moving roof");shot("roof.tga",getCamera());
 reset();face({493,17,1416},{493,17,1336});pointCamera(getCamera(),false);
 key(116);check(Menu::page==Menu::WHEEL,"F5 quick wheel opens");key(37);Menu::sector=12;
 shot("wheel.tga",getCamera());key(13);check(!Menu::page&&Toy::selected==12,"wheel equips plane run");
 V target=aimPoint;key('X');
 logline("RUN target=%.3f %.3f %.3f distance=%.2f pitch=%.3f speed=%.3f",target.x,target.y,target.z,len(a.p-target),a.pitch,len(a.v));
 check(a.exists&&!a.pilot&&len(a.p-target)>210&&ab(a.pitch)<.11f,"uncrewed long shallow approach");
 int cross=0;
 for(int j=1;j<=172;j++){
  step(1);for(auto& piece:a.piece)if(piece.away&&piece.p.z<1327)cross++;
  auto cam=look({528,24,1378},{493,17,1340});
  if(j==74)shot("run.tga",cam);
  if(j==95)shot("contact.tga",cam);
  if(j==106)shot("through.tga",look({458,22,1302},{493,16,1336}));
  if(j==126)shot("exit.tga",look({447,26,1297},{493,14,1320}));
 }
 check(a.crashed&&a.perforations>0&&toolHits>0&&cross,"arcade plane enters, sheds and carries parts out the other side");
 logline("RUN crash=%d z=%.3f crossing_ticks=%d cuts=%d events=%d",a.crashed,a.p.z,cross,a.perforations,toolHits);
 step(235);shot("opening.tga",look({474,16,1307},{493,16,1336}));
 reset();int id=10749;
 for(int k=ownerStart[id];k<ownerStart[id+1];k++){
  const auto& b=boxes[ownerRows[k]];
  if((b.flags&256)&&!(b.flags&Phys::Structure::fixedFlags)&&!(b.group%100)&&b.p.z<1332)
   execute({simTick,0,b.p,{0,0,1},.83f},true);
 }
 auto cam=look({424,30,1293},{493,24,1334});
 auto measure=[&](){ 
  double mass=0,lean=0,drop=0;int count=0,core=0,stopped=0;
  for(int j=0;j<Phys::bodies.n;j++){
   auto& b=Phys::bodies[j];if(b.owner!=10749||b.story<12||b.pinned||b.chip)continue;
   double m=b.mass;mass+=m;lean+=(b.center.z-b.p.z)*m;drop+=(b.center.y-b.p.y)*m;
   count++;core+=b.core;stopped+=b.asleep;
  }
  logline("UPPER tick=%d count=%d bonded=%d stopped=%d toward=%.3f fall=%.3f",simTick,count,core,stopped,mass?lean/mass:0,mass?drop/mass:0);
  if(simTick==84)check(mass>0&&drop/mass>3&&lean/mass>1&&stopped*2<count,"upper assembly continues falling towards missing row");
  return mass?lean/mass:0;
 };
 step(4);shot("stand.tga",cam);step(7);measure();step(27);measure();shot("lean.tga",cam);step(46);measure();shot("shear.tga",cam);
 step(90);measure();shot("edge.tga",cam);step(515);
 for(int i=0;i<720&&Phys::moving;i++)step(1);
 check(measure()>3.0,"upper mass moves towards the lost side");shot("remnant.tga",cam);
 auto* base=Phys::Structure::find(id,0);
 logline("PARTIAL mask=%d/%d moving=%d parts=%d queue=%d",base?base->shed:0,base?base->all:0,Phys::moving,Phys::pieces,Phys::queuedStructure());
 check(!Phys::moving&&!Phys::queuedStructure()&&base&&base->shed&&base->shed!=base->all,"opposite structure still standing after falling side lands");
 check(disconnected()==0,"all pieces in settled remnant connected to anchored geometry");
 logline("PROOF CHECKS passed=%d failed=%d",passed,failed);
 if(failed)fail("native London integration");
}
