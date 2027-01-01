// Every aircraft: up from the controls, out through the cockpit door to the
// cabin and back again, level and in a banked turn. --map --map-deck [--deck=N]
// [--deck-shots]. The second player sees the first at the controls.
static void cabinTour();
static void mapDeck(){
 if(opt("--deck-tour"))return cabinTour();
 using namespace Flight;mapStart();const V over=streetOrigin+World::middle+V{0,420,0};char name[60];int bad=0;const int only=option("--deck=",-1);const bool shots=opt("--deck-shots");
 auto test=[&](bool ok,const char* what,int c){if(!ok){++bad;logline("FAIL %s: %s",Flight::name(c),what);}return ok;};
 auto fly=[&](int t){for(int k=0;k<t;k++){tick();eventCount=0;}Phys::blend=1;};
 auto shot=[&](const char* what,int c,Camera v){if(!shots)return;Phys::blend=1;sprintf(name,"deck%d-%s",c,what);frame(v,name);};
 for(int c=0;c<count;c++)if(offered(c)&&(only<0||only==c)){
  user.mode=0;clearWorld();visitStreet();consume();launch06(0,c,false);auto& a=plane;a.p=over;a.yaw=.6f;a.v=forward(.6f)*speed(c);a.gear=a.gearDown=0;a.throttle=.8f;fly(30);
  auto& f=fore[c];const V e=fleet[c].spec.eye;auto q=a.orient();
  {Camera v=look(a.p+q.rotate(V{-1.9f*cabin[c].half,e.y+.9f,e.z-(c==5?3.2f:5.f)}),a.p+q.rotate(V{0,e.y-.1f,e.z+.3f}));v.tanHalfY=.5f;shot("outside",c,v);v=look(a.p+q.rotate(V{.6f*cabin[c].half,e.y+1.6f,e.z-(c==5?4.f:7.f)}),a.p+q.rotate(V{0,e.y,e.z}));v.tanHalfY=.32f;shot("glass",c,v);}
  a.cockpit=1;a.crush=length(c)*.18f;test(len(Flight::view(0).eye-a.p-q.rotate(e))<.01f,"Cockpit stays aligned after a nose impact",c);a.crush=0;a.viewYaw=2.75f;a.viewPitch=-.1f;fly(1);shot("back",c,Flight::view(0));a.viewYaw=0;a.viewPitch=0;fly(1);shot("fly",c,Flight::view(0));a.viewYaw=-1.f;a.viewPitch=-.35f;fly(1);shot("port",c,Flight::view(0));a.viewYaw=a.viewPitch=0;a.cockpit=0;
  if(c==2){
   const State level=a;
   auto& rider=a.walkers[0];
   for(int climb=0;climb<2;climb++){
    a.bank=climb?.20f:-3.04f;a.pitch=climb?1.50f:.10f;
    a.v=forward(a.yaw,a.pitch)*(climb?119.7f:74.5f);
    pressed['F']=1;controls(1.f/60);pressed['F']=0;
    test(rider.inside&&!a.pilot,"Release the controls at an angle",c);
    for(int k=0;k<240&&rider.inside;k++){
     if(!climb&&k==90)walk(0,-1,0,0,0);
     seatTick(1.f/60);
    }
    test(rider.inside&&!rider.outside&&rider.support&&rider.local.z>cabin[c].z0+1,climb?"F084 falls back and stops inside":"F083 walks on the ceiling",c);
    test(!takeControls(0)&&!a.pilot,"No remote control from the cabin",c);
    a=level;
   }
  }
  if(!test(enter(0),"The pilot can get up",c))continue;auto& w=a.walkers[0];
  test(ab(w.local.z-f.stand)<.02f&&ab(w.local.y-f.floor)<.02f,"Up from the controls into the cockpit",c);
  third06[0]=false;fly(20);test(w.support&&w.inside&&!w.outside,"Feet on the cockpit floor",c);shot("stood",c,Flight::view(0));w.yaw=.55f;w.pitch=-.35f;fly(1);shot("stood2",c,Flight::view(0));
  for(int lean=0;lean<2;lean++){
   // Out to the cabin along the middle, on the double-decker down its front stairs.
   auto go=[&](V to,int most,bool turn){float step=0;int k=0;for(;k<most&&w.inside&&!w.outside;k++){V d=to-w.local;d.y=0;if(len(d)<.12f)break;w.yaw=atan2f(d.x,-d.z);w.pitch=-.2f;if(turn){a.bank=.5f;a.bankStick=0;}const V was=w.local;walk(0,1,0,0,0);fly(1);step=mx(step,len(w.local-was));}(void)turn;
    walk(0,0,0,0,0);w.fwd=0;const V d=to-w.local;const bool ok=w.inside&&!w.outside&&len(V{d.x,0,d.z})<.35f&&step<(c==5?.66f:.45f);logline("DECK %s to %.2f %.2f %.2f: at %.2f %.2f %.2f after %d, biggest step %.2f, support %d",Flight::name(c),to.x,to.y,to.z,w.local.x,w.local.y,w.local.z,k,step,w.support);return ok;};
   const float fl=cabin[c].floor;bool ok;
   if(c==7){ok=go({0,.4f*grown,-30.6f*grown},300,lean)&&go({1.28f*grown,.4f*grown,-30.4f*grown},300,lean);if(ok&&!lean){w.yaw=3.14159f;w.pitch=-.4f;fly(1);shot("stairs",c,Flight::view(0));}ok=ok&&go({1.28f*grown,fl,-26.7f*grown},400,lean);if(ok)ok=go({.2f*grown,fl,-26.9f*grown},300,lean);if(!lean){w.yaw=.45f;w.pitch=.1f;fly(1);shot("foot",c,Flight::view(0));}
    test(ok&&ab(w.local.y-fl)<.06f,"Down the front stairs",c);ok=ok&&go({.9f*grown,fl,-26.75f*grown},300,lean)&&go({1.28f*grown,fl,-26.9f*grown},300,lean)&&go({1.28f*grown,.4f*grown,-30.4f*grown},400,lean)&&go({0,.4f*grown,-30.3f*grown},300,lean)&&go({0,.4f*grown,-29.f*grown},300,lean);if(!lean){w.yaw=0;w.pitch=-.05f;fly(1);shot("door",c,Flight::view(0));}
    ok=ok&&go({0,.4f*grown,-25.f*grown},300,lean);test(ok&&ab(w.local.y-upDeck)<.06f,"Into the upper cabin",c);ok=ok&&go({0,.4f*grown,f.stand},500,lean);}
   else{ok=go({0,fl,f.near+1.6f},400,lean);if(!lean){w.yaw=0;w.pitch=-.05f;fly(1);shot("door",c,Flight::view(0));}test(ok&&ab(w.local.y-fl)<.06f,"Through the door to the cabin",c);ok=ok&&go({0,f.floor,f.stand},400,lean);}
   test(ok&&ab(w.local.y-f.floor)<.06f,"Back to the cockpit",c);
  }
  a.bank=0;fly(10);w.yaw=0;w.pitch=-.1f;fly(1);shot("behind",c,Flight::view(0));
  third06[0]=true;fly(1);shot("third",c,Flight::view(0));third06[0]=false;
  test(takeControls(0)&&a.pilot==1,"Back to the controls",c);
 }
 // A shot from the seat behind the controls: the wall, the side of the hull and the door.
 for(int c=0;c<count;c++)if(offered(c)&&!single[c]&&(only<0||only==c)){
  user.mode=0;clearWorld();visitStreet();consume();launch06(0,c,false);auto& a=plane;a.p=over;a.yaw=.6f;a.v=forward(.6f)*speed(c);a.gear=a.gearDown=0;a.throttle=.8f;fly(30);if(!enter(0))continue;auto& w=a.walkers[0];fly(12);
  const Aboard::Load* l=Aboard::of(a);test(l&&l->crew>=2&&l->r[l->n+1].how==Aboard::Belted,"Somebody in the other seat",c);w.yaw=1.f;w.pitch=-.12f;fly(1);shot("mate",c,Flight::view(0));w.yaw=0;w.pitch=0;
  static const struct {float yaw,pitch;const char* what;} ways[]={{1.5708f,-.1f,"side"},{0,-.75f,"panel"},{3.14159f,-.2f,"cabin"},{2.45f,.05f,"wall"}};for(auto& t:ways){
   w.yaw=t.yaw;w.pitch=t.pitch;fly(1);CabinKit06::Mark m={{},2,-1,1};int seat;V p;const bool hit=CabinKit06::target(a,w,m,seat,p);logline("DECK %s aim %s: %d face %d at %.2f %.2f %.2f",Flight::name(c),t.what,hit,m.face,m.p.x,m.p.y,m.p.z);test(hit&&(t.yaw!=3.14159f||m.p.z>cabin[c].z0+1),"Something solid that way",c);}
  Toy::selected=2;w.yaw=1.5708f;w.pitch=-.1f;fly(1);Arsenal::seats[0].fired=simTick;Arsenal::seats[0].used=0;cutFromSeat(w);fly(40);test(a.tears>0,"A hole in the side of the cockpit",c);w.yaw=1.2f;fly(1);shot("holed",c,Flight::view(0));
  {const auto q=a.orient();Camera v=look(a.p+q.rotate(V{4.5f*cabin[c].half,fleet[c].spec.eye.y+1.2f,fleet[c].spec.eye.z-3.f}),a.p+q.rotate(V{0,fleet[c].spec.eye.y-.4f,fleet[c].spec.eye.z+.3f}));v.tanHalfY=.4f;shot("holed2",c,v);}
 }
 if(bad)fail("The way to the cockpit");logline("MAP DECK PASS");
}
// Pictures from all over the inside of every aircraft, on the ground with its
// passengers in. --map --map-deck --deck-tour [--deck=N]
static void cabinTour(){
 using namespace Flight;mapStart();const V over=streetOrigin+World::middle+V{0,420,0};char name[60];const int only=option("--deck=",-1);
 for(int c=0;c<count;c++)if(offered(c)&&(only<0||only==c)){
  user.mode=0;clearWorld();visitStreet();consume();launch06(0,c,false);auto& a=plane;a.p=over;a.yaw=.6f;a.v=forward(.6f)*speed(c);a.gear=a.gearDown=0;a.throttle=.8f;for(int k=0;k<30;k++){tick();eventCount=0;}
  if(!enter(0))continue;auto& w=a.walkers[0];const auto& k=cabin[c];const float fl=k.floor,z0=k.z0,z1=cabinEnd[c];third06[0]=false;
  struct At {float x,y,z,yaw,pitch;const char* what;};At list[]={{0,fl,z0+.9f,3.1416f,-.12f,"front"},{0,fl,z0+1.1f,1.2f,-.2f,"starboard"},{0,fl,z0+1.1f,-1.2f,-.2f,"port"},{0,fl,z0+2.6f,0,-.1f,"nose"},{0,fl,(z0+(z1-z0)*.42f),3.1416f,-.15f,"middle"},{0,fl,(z0+(z1-z0)*.42f),1.35f,-.35f,"seats"},{0,fl,(z0+(z1-z0)*.42f),1.35f,.55f,"above"},{0,fl,(z0+(z1-z0)*.6f),0,-.5f,"floor"},{0,fl,z1-2.4f,3.1416f,-.1f,"tail"},{0,fl,z1-.9f,0,-.1f,"back"},{0,.4f,-20.f,3.1416f,-.12f,"upper"},{0,.4f,-26.5f,3.1416f,-.12f,"bar"},{0,.4f,8.5f,0,-.15f,"upperback"}};
  for(int i=0;i<(c==7?13:10);i++){auto& t=list[i];if(single[c]&&(t.z>z1-.2f||t.z<z0+.2f))continue;w.local={t.x,t.y,t.z};w.yaw=t.yaw;w.pitch=t.pitch;w.support=true;tick();eventCount=0;w.local={t.x,w.local.y,t.z};w.yaw=t.yaw;w.pitch=t.pitch;Phys::blend=1;sprintf(name,"tour%d-%s",c,t.what);frame(Flight::view(0),name);}
 }
 logline("MAP DECK PASS");
}
