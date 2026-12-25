// A wreck that has come to rest costs nothing, and stirs again when what it
// lies on is taken away. Run with --map-rest.
static void mapRest(){
 using namespace Flight;mapStart();int bad=0;
 auto test=[&](bool ok,const char* what){if(!ok){++bad;logline("FAIL %s",what);}};
 auto go=[&](int n){while(n--){tick();eventCount=0;}};
 auto wreck=[&](V p,V v,float bank){user.mode=0;clearWorld();visitStreet();consume();launch06(0,2,false);auto& a=plane;a.p=p;a.v=v;a.yaw=0;a.pitch=0;a.bank=bank;};
 auto settle=[&](const char* what,int most){
  go(2);int t=0;for(;t<most&&!asleep(book.retired[book.count-1],planes+book.count-1);t++)go(1);auto& a=book.retired[book.count-1];int loose=0;for(int j=1;j<fragmentCount;j++)loose+=a.piece[j].away==1;
  logline("REST %s after %d ticks: height %.2f, parts still moving %d, %d hits",what,t,a.p.y,loose,a.impacts);test(t<most,"A wreck comes to rest");return t;
 };
 // Leaving a wreck the way the player does: by starting again somewhere else.
 auto away=[&]{launch06(0,2,false);plane.p=streetOrigin+V{-1800,340,-1500};plane.v=forward(-.8f)*110;};
 wreck(streetOrigin+V{0,60,330},V{0,-9,-100},.2f);go(200);test(plane.crashed,"It crashes in the street");away();settle("in the street",1500);
 double t0=now();for(int k=0;k<60;k++){const int i=planes+book.count-1;asleep(book.retired[i-planes],i);}t0=now()-t0;
 for(auto& v:stepSpent)v=0;go(60);logline("REST each step then takes %.2f ms to move everything",stepSpent[0]/60);
 // On a roof, which is then blown from under it.
 V top={};float even=99; // a broad flat roof between twenty and sixty metres up
 for(int x=-400;x<=400;x+=8)for(int z=-300;z<=300;z+=8){
  float lo=999,hi=-999;for(int k=0;k<9;k++){const float y=floorY(streetOrigin+V{x+(k%3-1)*9.f,70,z+(k/3-1)*15.f},70);lo=mn(lo,y);hi=mx(hi,y);}
  if(lo>20&&hi<60&&hi-lo<even){even=hi-lo;top=streetOrigin+V{float(x),hi,float(z)};}
 }
 test(even<3,"There is a flat roof to land on");
 wreck(top+V{0,4,0},V{0,-3,0},0);plane.crashed=1;plane.gear=plane.gearDown=plane.engine=0;go(60);away();settle("on a roof",1500);
 {auto& a=book.retired[book.count-1];const V was=a.p;const float yaw=a.yaw;go(240);test(len(a.p-was)<.02f&&ab(a.yaw-yaw)<.002f,"It does not creep while it lies there");
  for(int k=0;k<4;k++)for(int j=0;j<9;j++){Arsenal::explode(was+V{(j%3-1)*13.f,-4.f-k*4.f,(j/3-1)*13.f},{0,-1,0},9,0);go(2);}
  Bind use(a);for(int round=0;round<30&&len(a.p-was)<1.5f;round++){Contact h[6]={};survey(h,0,a.p,a.orient(),a.p+V{0,-.02f,0},a.orient(),{});for(auto& q:h)if(q.found){Arsenal::explode(q.point,{0,-1,0},7,0);go(2);}go(40);}
  int t=0;for(;t<600&&len(a.p-was)<1.5f;t++)go(1);logline("REST the roof blown away: moved %.2f in %d ticks",len(a.p-was),t);test(t<600,"It falls when its support goes");}
 if(bad)fail("Wrecks do not rest as they should");logline("MAP REST PASS");
}
