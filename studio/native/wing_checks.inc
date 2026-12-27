// Wings bow with the load on them, swing at their own pace and settle.
// --map --map-wings [--wings=N] [--wings-shots]
static void mapWings(){
 using namespace Flight;mapStart();int bad=0;const bool shots=opt("--wings-shots");const int only=option("--wings=",-1);char name[60];auto go=[&](int n){while(n--){tick();eventCount=0;}Phys::blend=1;};
 auto test=[&](bool ok,const char* what,int c){if(!ok){++bad;logline("FAIL %s: %s",Flight::name(c),what);}};
 for(int c=0;c<count;c++)if(offered(c)&&(only<0||only==c)){
  user.mode=0;clearWorld();Aboard::clear();HullSkin::clear();visitStreet();consume();Flight::reset();launch06(0,c,false);auto& a=plane;Bind use(a);a.p=streetOrigin+World::middle+V{0,900,0};a.yaw=.6f;a.pitch=a.bank=0;a.v=forward(.6f)*speed(c)*.8f;a.gear=a.gearDown=0;a.grounded=0;a.throttle=.7f;a.assist=0;
  int shot=0;auto pic=[&](const char* what){if(!shots)return;sprintf(name,"wings%d-%d-%s",c,shot++,what);const auto q=a.orient();const float l=length(c);Camera v=look(a.p-q.z*(l*.95f)+q.y*(l*.06f)+q.x*(l*.18f),a.p);v.tanHalfY=.42f;frame(v,name);};
  go(240);const float cruise=a.wings[1].bend.y;float lo=1e9f,hi=-1e9f;for(int k=0;k<360;k++){go(1);lo=mn(lo,a.wings[1].bend.y),hi=mx(hi,a.wings[1].bend.y);}pic("cruise");
  float most=0,g=0;for(int k=0;k<70;k++){a.pilot=1;a.pitchStick=1;go(1);most=mx(most,a.wings[1].bend.y);g=mx(g,harmOf(a).g);}pic("pull");a.pitchStick=0;
  float least=1e9f;for(int k=0;k<90;k++){a.pitchStick=-1;go(1);least=mn(least,a.wings[1].bend.y);}pic("push");a.pitchStick=0;
  a.bank=a.pitch=a.rollRate=a.pitchRate=0;a.v=forward(a.yaw)*speed(c)*.7f;go(120);float apart=0;for(int k=0;k<40;k++){a.bankStick=1;go(1);apart=mx(apart,ab(a.wings[1].bend.y-a.wings[0].bend.y));}pic("roll");
  logline("WINGS %s half span %.1f m: tip up %.2f m in the cruise, %.2f to %.2f in the bumps, %.2f in a %.1f g pull, %.2f pushed over, %.2f m apart rolling",Flight::name(c),span(c)*.5f,cruise,lo,hi,most,g,least,apart);
  const float bow=wingKinds[c].bow*span(c)*.5f;test(cruise>bow*.6f&&cruise<bow*1.7f,"They carry the aircraft",c);test(hi-lo<bow*.6f,"The bumps hardly move them",c);test(most<span(c)*.022f,"They are stiff",c);test(most>cruise+bow*.5f,"A pull bends them up",c);test(least<cruise-bow*.4f,"A push lets them down",c);test(most<span(c)*.112f,"They stay in one piece",c);
  // Standing, and set down hard.
  int at_=-1;for(int i=0;i<totalPlanes();i++)if(at(i).exists&&at(i).grounded&&!at(i).crashed&&at(i).model==c&&dot(at(i).v,at(i).v)==0)at_=i;if(at_>=0){auto& b=at(at_);Bind on(b);b.wings[1].rate.y+=.01f;go(400);const float rest=b.wings[1].bend.y;wingsLand(b,4);{auto& f=b.wings[1];logline("WINGS   touch %.2f",f.rate.y);}float down=0,back=-1e9f;for(int k=0;k<90;k++){go(1);down=mn(down,b.wings[1].bend.y);if(k>20)back=mx(back,b.wings[1].bend.y);}go(400);logline("WINGS   standing %.2f, a hard touchdown takes them to %.2f and back up to %.2f, at rest %.2f",rest,down,back,b.wings[1].bend.y);test(rest<=0&&rest>-bow,"They hang on the ground",c);test(down<rest-bow*.18f&&ab(b.wings[1].bend.y-rest)<bow*.1f,"They bounce and settle",c);}
 }
 if(bad)fail("Wings do not bend as they should");logline("MAP WINGS PASS");
}
