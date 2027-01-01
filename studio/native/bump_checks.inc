// What one car in the way does to an aircraft on the ground, coming in to land and
// flying low. --map --map-bump [--bump=N] Part of namespace BellQA.
static void mapBump(){
 using namespace Flight;namespace W=WorldTraffic;namespace A=Actors;mapStart();int bad=0;const int only=option("--bump=",-1);char name[60];
 auto test=[&](bool ok,int c,const char* how,const char* what){if(!ok){++bad;logline("FAIL %s %s: %s",Flight::name(c),how,what);}};
 struct Way {const char* name;float v,up;bool gear;};
 constexpr Way ways[]={{"taxiing",7,0,true},{"rolling",18,0,true},{"landing",45,0,true},{"fast",70,0,true},{"flaring",50,.9f,true},{"belly",32,0,false}};
 for(int c=0;c<count;c++)if(offered(c)&&(only<0||only==c))for(auto& w:ways){
  user.mode=0;clearWorld();visitStreet();consume();Flight::reset();startMode=1;launch06(0,c,false);startMode=2;auto& a=plane;if(!a.exists||!a.grounded){test(false,c,w.name,"It stands on the runway");continue;}
  for(int k=0;k<20;k++){tick();eventCount=0;}
  a.assist=0;a.engine=1;a.throttle=0;const V f=forward(a.yaw);
  int slot=-1;for(int s=W::merseyModels;s<Cars06::merseySlots&&slot<0;s++)if(W::pooled(s)&&W::role[s]<=W::Moving&&!Rail::mine(W::role[s]))slot=s;if(slot<0){test(false,c,w.name,"A car to hit");continue;}
  W::leave(slot);W::refit(slot,Cars06::Hatch,0);auto& car=A::states[A::nRoad+slot];const float ahead=length(c)*.5f+6+w.v*.35f;const V up{0,1,0};
  V p=a.p+f*ahead;p.y=a.p.y-fleet[c].spec.height+.05f;const float g=Terrain::floor(p+up*2.f,6,-1000);if(g>-900)p.y=g;
  car={};car.sign=1;car.parked=true;car.p=p;car.dir={-f.z,0,f.x};A::dents[A::nRoad+slot]={};W::role[slot]=W::Free;W::paused=true;
  if(!w.gear){a.gear=a.gearDown=0;}
  a.v=f*w.v;if(w.up>0){a.p.y+=w.up;a.grounded=0;a.v.y=-1.2f;}
  const float sat=w.v;int first=-1;const int before=a.impacts;
  for(int k=0;k<(w.v<20?900:150)&&(first<0||k<first+120);k++){const State was=a;if(!a.crashed){a.v=(k<2||(w.v<20&&first<0))&&!w.up?f*w.v:a.v;}tick();eventCount=0;for(int j=0;j<fragmentCount;j++)if(j<6&&((a.spar[j].due&&!was.spar[j].due)||(a.piece[j].away&&!was.piece[j].away)))logline("BUMP   tick %d part %d due %d away %d strain %.2f health %.2f reach %.1f",k,j,a.spar[j].due?a.spar[j].due-a.age:0,int(a.piece[j].away),a.spar[j].strain,a.spar[j].health,a.spar[j].reach);if(a.crashed&&!was.crashed)logline("BUMP   tick %d crashed, v %.0f to %.0f, bank %.2f gear %d up %.2f",k,len(was.v),len(a.v),a.bank,int(a.gearLost),a.p.y-was.p.y);if(first<0&&a.impacts>before)first=k;if(first>=0&&k==first+12){const auto q=a.orient();sprintf(name,"bump%d-%s",c,w.name);frame(look(a.p+q.rotate({9+length(c)*.35f,5,-length(c)*.75f}),a.p+q.rotate({0,0,-length(c)*.25f})),name);}}
  int off=0;for(int j=1;j<fragmentCount;j++)off+=a.piece[j].away!=0;const auto& d=A::dents[A::nRoad+slot];
  logline("BUMP %-16s %-8s at %.0f: hit %d crashed %d gearlost %d holes %d off %d snapped %d, now %.0f m/s pitch %.2f bank %.2f crush %.2f, car dents %d missing %x",Flight::name(c),w.name,sat,first,int(a.crashed),int(a.gearLost),int(a.tears),off,int(a.snapped),len(a.v),a.pitch,a.bank,a.crush,int(d.count),U(d.missing));
  test(first>=0,c,w.name,"It meets the car");
  if(w.v<20)test(!a.crashed&&!a.gearLost,c,w.name,"A slow knock does not wreck it");
  test(!a.snapped&&off==0,c,w.name,"One car does not pull it apart");
  if(w.gear)test(!a.crashed,c,w.name,"It is still an aircraft afterwards");
  W::paused=false;
 }
 logline("MAP BUMP %s",bad?"FAIL":"PASS");if(bad)fail("one car and an aircraft");
}
