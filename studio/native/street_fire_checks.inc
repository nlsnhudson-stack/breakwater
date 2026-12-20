// Loaded by street_checks.inc inside BellQA after pose(). Exercise the
// production fixed-step, event ring and both lighting conditions.
static void fire(){
 start();Menu::act(Menu::DAY);
 int car=Actors::nRoad;
 auto& taxi=Actors::states[car];
 auto& panel=Actors::dents[car];
 check(Actors::seeds[car].kind==2&&taxi.parked,"fire scene taxi");
 // Exercise the same mark and material damage path as a direct edit on
 // each shell. Three successive strong blows to each end or the door must
 // not detonate it. Use fresh damage so no model inherits the previous case.
 int trials=0;
 for(const auto& vehicle:Coach::Street::fleet)for(int side=0;side<3;side++){
  Actors::Damage d={};
  V at=side==2?V{0,.79f,vehicle.w}:V{side?vehicle.l:-vehicle.l,.61f,0};
  for(int strike=0;strike<3;strike++){
   bool disabled=d.disabled;d.add(at,.33f+6.5f*.169f);d.disabled=disabled;
   Actors::tear06(d,vehicle.kind,at,6.5f*7.8f);
  }
  check(!d.fire,"three direct strikes do not ignite");
  ++trials;
 }
 // Exercise an isolated engine fire and a leak with an intact rear shell.
 // Neither should scatter body panels, even after the fire runs its course.
 for(int j=0;j<2;j++){
  Actors::Damage localFire={};
  localFire.count=6;localFire.fire=.12f;localFire.wear=j?.85f:.57f;localFire.fuel=j?.56f:.26f;
  localFire.crumple[0]=.84f;
  if(!j)localFire.missing=1u<<Coach::Street::Engine;
  int result=Cars06::FireNone;
  for(int i=0;i<1200&&!result;i++)result=Actors::stepCarFire06(localFire,1.f/60);
  check(result==Cars06::FireBurnedOut&&localFire.disabled,"local fire retains body");
 }
 panel.count=6;panel.fire=.28f;panel.fuel=.57f;panel.wear=.76f;panel.crumple[1]=.68f;
 int hedge=-1;
 query(local({-5.63f,1.f,-37.28f}),{.17f,.27f,.22f},[&](int row){
  if((boxes[row].flags&255)==8&&boxes[row].s.z>4.f)hedge=row;
 });
 check(hedge>=0&&Fire06::ignite(hedge,.81f,false),"fire scene hedge");
 const float initialHedgeFuel=Fire06::cells[Fire06::nCells-1].fuel;
 int charTick=0,elapsedTicks=0;
 int hot=0,stationary=0,moving=0,peak=0,blast=0;
 auto advance=[&](int n){
  for(int k=0;k<n;k++){
   tick();++elapsedTicks;
   if(!charTick&&Fire06::isCharred(hedge))charTick=elapsedTicks;
   if(elapsedTicks==360)check(charTick>0,"hedge burnout within six seconds");
   for(int i=0;i<eventCount;i++){
    const auto& e=events[i];if(!(e.mat&524288u))continue;
    check(e.mat&PuffVisualOnly,"fire is visual only");
    if((e.mat&255)==7)++stationary;
    if((e.mat&255)==4){++hot;if(ab(e.velocity.x)>2.f)++moving;}
   }
   if(Fire06::nCells>peak)peak=Fire06::nCells;
   check(eventCount<MAX_EVENTS,"fire event capacity");
   Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
  }
 };
 advance(47);
 pose("fire-spread",{-1.1f,2.94f,-35.45f},{-5.81f,1.76f,-37.48f},.49f);
 advance(117);
 V dayFrom={-20.8f,1.71f,-3.1f},dayTo={-15.71f,1.92f,2.84f};
 pose("fire-day",dayFrom,dayTo,.47f);
 check(Render::GPU::fireLights>0,"fire casts light");
 Menu::act(Menu::SUNSET);
 pose("fire-dusk",dayFrom,dayTo,.47f);
 pose("fire-engine",{-19.42f,1.59f,.58f},{-16.17f,1.55f,2.78f},.43f);
 // Check active consumption at 164 ticks, then require complete charring by tick 360.
 // This hedge starts with ~5.2 fuel and cannot burn out in 2.73 seconds.
 float remaining=initialHedgeFuel;
 for(int i=0;i<Fire06::nCells;i++)if(Fire06::cells[i].row==hedge)remaining=Fire06::cells[i].fuel;
 logline("STUDIO FIRE elapsed=%d fuel=%.3f remaining=%.3f stationary=%d hot=%d",elapsedTicks,initialHedgeFuel,remaining,stationary,hot);
 check(stationary>0&&hot>0&&(Fire06::isCharred(hedge)||remaining<initialHedgeFuel-1.f),"fire progression");
 taxi.speed=7.f;
 advance(24);
 pose("fire-moving",{-21.7f,1.43f,-4.1f},{-17.7f,1.81f,2.73f},.44f);
 check(moving>0,"moving fire inertia");
 while(!panel.exploded&&blast<390){advance(1);++blast;}
 check(panel.exploded&&panel.disabled&&blast>110&&panel.fire>.81f,"sustained fuel fire");
 V centre=taxi.p-streetOrigin;
 advance(8);
 pose("fire-flash",centre+V{-5.8f,1.98f,-7.5f},centre+V{-.65f,1.5f,0},.52f);
 advance(1002);
 pose("fire-cooling",centre+V{-5.61f,3.67f,-6.81f},centre+V{-1.2f,.81f,0},.45f);
 check(panel.fire<.14f,"wreck cooling");
 advance(220);
 check(panel.fire<=0,"burnout");
 check(charTick>0&&charTick<=360&&Fire06::isCharred(hedge),"hedge burnout");
 logline("STUDIO FIRE hedge charred at tick=%d",charTick);
 logline("BELL FIRE PASS three_hit_trials=%d local_burnouts=2 cells=%d spread=%d consumed=%d timber=%d engine=%d moving=%d blast=%d heat=%.3f",
  trials,peak,Fire06::spreadIgnitions,Fire06::burnouts,stationary,hot,moving,blast,panel.fire);
}
