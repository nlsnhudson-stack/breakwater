// Repeatable late-game load independent of render speed or input timing.
void settled06(){
 Phys::reset();
 for(int i=0;i<550000;i++){
  V p={float(i%1000)*.52f,650.f,float(i/1000)*.52f};
  int id=Phys::Patch::insertSingle(0,p,{.23f,.14f,.23f},false,-1);
  Phys::bodies[id].asleep=true;
 }
 for(int i=0;i<43;i++)Phys::Patch::insertSingle(0,{float(i*3),730,2},{.19f,.21f,.22f},false,-1);
 Phys::updateCounts();
 for(int i=0;i<6;i++)Phys::tick(1.f/60);
 double start=now();
 for(int i=0;i<120;i++)Phys::tick(1.f/60);
 double ms=1000*(now()-start)/120;
 logline("SETTLED06 120 ticks mean_ms=%.4f sleeping=%d moving=%d hash=%08x",ms,Phys::sleeping,Phys::moving,Phys::digest());
 if(Phys::moving!=43||Phys::sleeping!=550000)fail("settled count");
 Phys::impulse(7101,Phys::bodies[7101].p,{0,1,0},1);Phys::updateCounts();
 Phys::tick(1.f/60);
 if(Phys::moving!=44||Phys::bodies[7101].p.y<=650)fail("local wake");
 logline("SETTLED06 PASS local wake");
 int base=Phys::Patch::insertSingle(0,{0,830,0},{.5f,.5f,.5f},true,-1);
 for(int i=1;i<=64;i++){
  int id=Phys::Patch::insertSingle(0,{0,830.f+i,0},{.5f,.5f,.5f},false,-1);
  Phys::bodies[id].asleep=true;Phys::bodies[id].anchor=id-1;
 }
 Phys::updateCounts();
 Phys::impulse(base,{0,830,0},{1,0,0},1);Phys::updateCounts();
 logline("SUPPORT06 awake=%d sleeping=%d",Phys::moving,Phys::sleeping);
 if(Phys::moving!=109||Phys::sleeping!=549999)fail("support traversal");
 logline("SETTLED06 PASS linked pile wakes, unrelated pile stays asleep");
}

void dense06(){
 Phys::reset();
 // Compressed storeys. 57,120 pieces, each touching up to eight others.
 for(int j=0;j<17;j++)for(int z=0;z<56;z++)for(int x=0;x<60;x++){
  V p={x*.176f-4.68f,700.f+j*.248f,z*.176f-4.49f};
  int i=Phys::Patch::insertSingle(0,p,{.099f,.094f,.101f},false,-1);
  auto& b=Phys::bodies[i];b.chip=true;b.yaw=.108f*Phys::noise(i);
  b.v={.31f*Phys::noise(i+1),0,.14f*Phys::noise(i+2)};
 }
 Phys::updateCounts();
 int hits=0;double total=0;
 for(int i=0;i<10;i++){
  double begin=now();Phys::tick(1.f/60);
  double ms=(now()-begin)*1000;
  if(i>=2)total+=ms;
  hits+=Phys::contacts;
  logline("DENSE06 step=%d ms=%.4f contacts=%d hash=%08x",i,ms,Phys::contacts,Phys::digest());
 }
 if(Phys::moving!=57120||hits!=4432670||Phys::digest()!=0x75173db7u)fail("dense contact regression");
 logline("DENSE06 PASS mean_ms=%.4f contacts=%d",total/8,hits);
}
