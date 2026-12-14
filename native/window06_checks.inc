void windowShots06(){
 if(split)toggleSplit();
 for(int i=0;i<7;i++){
  Menu::open(Menu::NONE);numEdits=0;replay=false;clearWorld();consume();
  Flight::startMode=0;Flight::launch(0,i);auto& a=Flight::plane;
  a.p={0,238,1720};a.yaw=0;a.pitch=0;a.bank=-.095f;user.eye=a.p;
  auto snap=[&](const char* angle){
   char path[80];sprintf(path,"view%d-%s.tga",i,angle);
   render(getCamera(),false,0,0);targets();capture(path);SwapBuffers(dc);
  };
  if(i==2){snap("external");a.cockpit=1;snap("pilot");a.cockpit=0;}
  if(!Flight::enter(0))fail("board");
  auto& s=a.walkers[0];Toy::selected=0;third06[0]=false;
  s.local.z=Flight::cabin[i].z0+.34f;s.yaw=0;s.pitch=0;snap("front");
  s.yaw=1.57f;snap("side");
  constexpr float row[]={-.708f,-3.374f,-5.44f,-7.59f,-5.f,-2.86f,-8.393f};
  s.local.z=row[i];s.pitch=-.14f;snap("right");
  s.yaw=-1.39f;snap("left");
  if(i==2){
   s.yaw=1.18f;s.local.z=2.5f;snap("wing");
   s.yaw=1.57f;s.local.z=8.5f;snap("rear");
   s.yaw=-1.57f;snap("door");
   s.yaw=0;s.local.z=5;snap("aisle");
  }
  if(i==2){
   s.yaw=1.18f;s.local.z=-7.3f;third06[0]=true;snap("third");
   third06[0]=false;
  }
  if(a.tears||a.impacts||!s.inside)fail("test cabin changed");
 }
 logline("WINDOWS06 intact all models");
}
