// The anti-aircraft gun and the guided missile, used as a player uses them.
namespace ArsenalQA {
static void press(U key,bool on=true){keys[key]=on;}
static void frame(int n){for(int i=0;i<n;i++){inputSample06(1.f/60);tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}}
static void shot(const char* name){snap(name,getCamera());if(pictures){render(getCamera(),true,0,0);char p[80];sprintf(p,"bell-arms-%s-hud.tga",name);capture(p);SwapBuffers(dc);}}
static void missileFlight(){
 fresh(Guided,16);frame(2);snap("guide");const V home=user.eye;
 fire();test(guiding(0),"firing takes the player to the missile");run(1);shot("guide-away");
 const float yaw=user.yaw;(void)yaw;int e=numEdits;frame(12);shot("guide-fly");
 V n;const V aim=norm(townP-guides[0].p);guides[0].yaw=atan2f(aim.x,-aim.z);guides[0].pitch=tilt(aim);
 int in=0,most=0;double worst=0;for(int i=0;i<150&&guiding(0)&&!guides[0].over;i++){double t=now();frame(1);t=1000*(now()-t);worst=mx(float(worst),float(t));if(numEdits>e&&!in){in=i+1;shot("guide-in");}if(in&&i==in+10)shot("guide-through");if(in&&i==in+26)shot("guide-out");most=mx(most,int(len(guides[0].p-home)));}
 (void)n;logline("HEAVY missile entered at %d, edits=%d, got %d m, speed %.0f, stuck %d, worst %.2f ms",in,numEdits-e,most,guides[0].speed,guides[0].stuck,worst);
 test(numEdits-e>=2&&guiding(0)&&!guides[0].over,"it goes through a house and is still flying");
 {const V was=guides[0].dir;for(int i=0;i<30;i++){dragX=30;frame(1);}test(dot(was,guides[0].dir)<.8f,"the mouse turns it");}
 {const V at=guides[0].p;hitClick=true;frame(1);test(guides[0].over,"fire sets it off");frame(5);shot("guide-bang");frame(30);shot("guide-bang2");(void)at;}
 frame(70);test(!guiding(0)&&user.mode==1&&len(user.eye-home)<1.f,"and the player is back where they stood");
 // Straight at the ground: it skims along and never goes under.
 seats[0].fired=-1000;fire();float low=1e9f,street=0;int over=0;for(int i=0;i<200&&guiding(0)&&!guides[0].over;i++){guides[0].pitch=-.6f;frame(1);if(!over)street=Flight::bed(guides[0].p,60.f);++over;low=mn(low,guides[0].p.y-street);}
 logline("HEAVY missile held down: %.2f m over the street at the lowest of %d places, alive %d",low,over,int(guiding(0)&&!guides[0].over));test(over>150&&low>.05f&&low<3,"it cannot be flown under the ground");
 if(guiding(0)){guideBang(0);frame(100);}
 // Left alone it runs out.
 seats[0].fired=-1000;fire();guides[0].fuel=.02f;guides[0].pitch=.8f;frame(70);test(!guiding(0)||guides[0].over,"it goes off by itself when the fuel is gone");frame(100);test(!guiding(0)&&user.mode==1,"and gives the player back");
 Menu::act(Menu::NIGHT);fresh(Guided,16);fire();frame(16);shot("guide-night");guideBang(0);frame(8);shot("guide-night2");Menu::act(Menu::DAY);
}
static void shootDown(){
 int hit=0,down=0;
 for(int k=0;k<3;k++){
  fresh(Flak,17);user.mode=1;const int which=k;Flight::State* a=nullptr;int slot=-1;
  for(int i=2;i<Flight::totalPlanes();i++){auto& q=Flight::at(i);if(q.exists&&!q.crashed&&q.p.y>40&&!q.grounded){if(which&&i<2+which)continue;a=&q;slot=i;break;}}
  if(!a){logline("HEAVY no aircraft in the air");break;}
  // Stand beside its path, and keep the sight on the lead mark.
  const V v=norm(V{a->v.x,0,a->v.z}),side{-v.z,0,v.x};V at=a->p+v*(len(a->v)*3.f)+side*(150.f);user.eye=at;user.eye.y=1.7f;user.mode=0;const float tall=a->p.y;
  const int before=a->impacts;int t=0;V lead,mark;bool seen=false;
  for(;t<420&&!a->crashed;t++){
   const V d=a->p-user.eye;float s=len(d)/430;for(int q=0;q<3;q++)s=len(a->p+a->v*s-user.eye)/430;const V to=norm(a->p+a->v*s-user.eye);user.yaw=atan2f(to.x,-to.z);user.pitch=tilt(to);
   if(flakLead(0,getCamera(),lead,mark))seen=true;if(ready(0))fire();run(1);if(t==70&&!k)shot("flak-air");if(a->impacts>before&&!hit){++hit;run(2);shot("flak-hit");}
  }
  hit+=a->impacts>before;down+=a->crashed;logline("HEAVY aircraft %d: height %.0f, hits %d in %d ticks, crashed %d, mark %d",slot,tall,a->impacts-before,t,int(a->crashed),int(seen));
  if(!k){run(60);user.eye=a->p+V{40,10,40};const V d=norm(a->p-user.eye);user.yaw=atan2f(d.x,-d.z);user.pitch=tilt(d);shot("flak-down");}
 }
 test(hit>0,"shells burst beside an aircraft and hurt it");(void)down;
}
static void heavy(){BellQA::mapStart();pictures=!opt("--quick");
 fresh(Flak,17);frame(3);test(Toy::selected==Flak,"the anti-aircraft gun can be picked");snap("flak");fire();run(1);snap("flak-fire");run(2);snap("flak-fire2");
 int e=numEdits;for(int i=0;i<90;i++){if(ready(0))fire();run(1);if(i==60)snap("flak-burst");}logline("HEAVY flak shots=%d edits=%d",seats[0].shots,numEdits-e);test(numEdits-e>=8,"its shells break a wall");run(50);snap("flak-wall");
 {double worst=0,sum=0;for(int i=0;i<180;i++){double t=now();if(ready(0))fire();tick();t=1000*(now()-t);eventCount=0;sum+=t;worst=mx(float(worst),float(t));}logline("HEAVY flak cost mean=%.2f worst=%.2f",sum/180,worst);test(sum/180<8,"it is cheap enough to hold down");}
 missileFlight();shootDown();
 logline("HEAVY %s passed=%d failed=%d",failed?"FAIL":"PASS",passed,failed);if(failed)fail("heavy weapon checks");}
}
