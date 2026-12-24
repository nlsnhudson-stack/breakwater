// Doors in a Studio street. Run with --bell-doors --studio-pack.
namespace BellQA {
static void doorsCheck(){
 start();using namespace Live::Doors;
 check(n>0,"This street has no doors");
 auto toggle=[&](int i){Command c={};c.tick=simTick;c.id=-14;c.p=all[i].mid;c.energy=!all[i].now;c.mode=i;return execute(c,true);};
 auto sound=[&](int i){const Door& d=all[i];for(int k=0;k<d.count;k++)if(removed[row(d,k,d.now)]||!removed[row(d,k,!d.now)])return false;return true;};
 int shutFirst=0;double worst=0,total=0;
 for(int i=0;i<n;i++){check(sound(i),"One position to a door");shutFirst+=all[i].now;}
 // Every door works both ways and ends where it began.
 for(int pass=0;pass<2;pass++){
  numEdits=0;
  for(int i=0;i<n;i++){
   bool was=all[i].now;double t=now();int done=toggle(i);t=1000*(now()-t);worst=mx(float(worst),float(t));total+=t;
   if(!done)logline("BELL DOOR stuck=%d owner=%d at %.2f %.2f %.2f",i,all[i].owner,all[i].mid.x,all[i].mid.y,all[i].mid.z);
   check(done&&all[i].now!=was&&sound(i),"Every door turns");
   if(i%24==23)nightSteps(1);
  }
  nightSteps(40);check(!nBusy,"Doors come to rest");
  for(int i=0;i<veilN;i++)if(veil[i]&1)check(false,"A door stays hidden");
 }
 for(int i=0;i<n;i++)check(all[i].now==bool(all[i].shut),"Doors are back");
 logline("BELL DOORS count=%d shut=%d worst=%.3fms mean=%.4fms",n,shutFirst,worst,total/(2*n));
 // What a swing costs to draw, and how it looks part of the way round.
 {
  double calm=0,peak=0;int shots=0;
  double other=0,step=0,first=0;
  for(int i=0;i<n&&shots<3;i++){
   const Door& d=all[i];bool flat=ab(d.swing)>1.5f;
   if(shots==0?!flat||d.mid.y<6:shots==1?flat||d.mid.y<6||!d.shut:d.owner>=63034)continue;
   if(!d.now){toggle(i);nightSteps(40);}
   V across=d.half.x<d.half.z?V{1,0,0}:V{0,0,1},along=norm(V{d.mid.x-d.hinge.x,0,d.mid.z-d.hinge.z});
   float side=dot(across,turned(d,d.mid,d.swing*.8f)-d.mid)>0?-1.f:1.f;
   V aim=d.mid+V{0,.1f,0},eye=aim+across*(side*(shots==2?3.2f:1.5f))+along*.25f+V{0,.35f,0};
   if(overlap(eye,{.15f,.15f,.15f})){toggle(i);nightSteps(40);continue;}
   V dir=norm(d.mid-eye),nn;float reach=len(d.mid-eye);ray(eye,dir,reach,nn);if(reach<len(d.mid-eye)-.2f){toggle(i);nightSteps(40);continue;}
   Camera c=look(eye,aim);c.tanHalfY=.72f;user.mode=0;
   auto frame=[&](){double t=now();B px[4];render(c,false,0,0);glReadPixels(0,0,1,1,0x1908,0x1401,px);t=1000*(now()-t);SwapBuffers(dc);return t;};
   for(int k=0;k<6;k++)frame();for(int k=0;k<20;k++)calm+=frame()/60;
   char name[40];sprintf(name,"bell-door%d-shut.tga",shots);render(c,false,0,0);capture(name);SwapBuffers(dc);
   toggle(i);for(int k=0;k<44;k++){
    double s=now();nightSteps(1);s=1000*(now()-s);if(s>step)step=s;double t=frame();if(k==0)first=mx(float(first),float(t));if(t>peak){other=peak;peak=t;}else if(t>other)other=t;
    if(k==duration(d)/2){sprintf(name,"bell-door%d-half.tga",shots);render(c,false,0,0);capture(name);SwapBuffers(dc);}
   }
   sprintf(name,"bell-door%d-open.tga",shots);render(c,false,0,0);capture(name);SwapBuffers(dc);
   ++shots;
  }
  logline("BELL DOOR FRAME calm=%.2fms worst=%.2fms next=%.2fms first=%.2fms step=%.2fms",calm,peak,other,first,step);
  for(int i=0;i<n;i++)if(all[i].now!=bool(all[i].shut)){toggle(i);if(nBusy>20)nightSteps(40);}
  nightSteps(40);
 }
 // Walk at doors. Shut ones stop a player and open ones let them by.
 numEdits=0;int walked=0,stopped=0,passed=0,seen=0;
 for(int i=0;i<n&&walked<60;i+=1+n/90){
  Door& d=all[i];if(ab(d.swing)<.5f)continue;
  if(!d.now){toggle(i);nightSteps(40);}
  if(!d.now)continue;
  V along=norm(V{d.mid.x-d.hinge.x,0,d.mid.z-d.hinge.z}),across=d.half.x<d.half.z?V{1,0,0}:V{0,0,1};
  float side=dot(across,leaf(d)-turned(d,d.mid,d.swing*.8f))>0?1.f:-1.f;(void)along;
  // Start on the side it opens away from, so the leaf is never in the way.
  V from=d.mid+across*(side*1.05f),to=d.mid-across*(side*.95f);
  float foot=d.mid.y-d.half.y+.05f;
  auto stand=[&](V p,V at){user={};user.mode=1;user.eye={p.x,foot+1.68f,p.z};V v=at-p;user.yaw=atan2f(v.x,-v.z);user.grounded=true;};
  auto room=[&](V p){return !overlap({p.x,foot+.95f,p.z},{.255f,.8f,.255f});};
  if(!room(from)||!room(to))continue;
  auto go=[&](){for(int k=0;k<40;k++){travel(1.f/60,1,0,false,false);if(dot(user.eye-d.mid,across)*side<-.6f)return true;}return false;};
  ++walked;
  stand(from,to);seen+=facing(user)==i;stopped+=!go();
  stand(from,to);if(facing(user)==i)use(user);else toggle(i);nightSteps(40);
  bool through=go();passed+=through;
  if(!through)logline("BELL DOOR blocked=%d swing=%.0f at %.2f %.2f %.2f",i,d.swing,d.mid.x,d.mid.y-1,d.mid.z);
 }
 logline("BELL DOOR WALK tried=%d stopped=%d passed=%d aimed=%d",walked,stopped,passed,seen);
 check(walked>0&&stopped==walked&&passed==walked,"Shut doors stop people and open ones do not");
 check(seen*10>=walked*9,"Doors can be aimed at");
 // Standing in the doorway keeps it open.
 {
  Door& d=all[0];if(d.now){toggle(0);nightSteps(40);}
  user={};user.mode=1;user.eye={d.mid.x,d.mid.y-d.half.y+1.73f,d.mid.z};
  check(blocked(d,true),"A door shuts on someone");user.mode=0;check(!blocked(d,true),"An empty doorway is clear");
 }
 // A smashed door stops working, and a saved game remembers every door.
 int hit=n/2;if(!all[hit].now){toggle(hit);nightSteps(40);}
 execute({simTick,0,all[hit].mid,{0,0,1},.7f},true);nightSteps(30);
 check(broken(all[hit])&&!toggle(hit),"A smashed door still turns");
 for(int i=1;i<n&&i<40;i+=3)toggle(i);nightSteps(50);
 bool states[64]={};for(int i=0;i<n&&i<64;i++)states[i]=all[i].now;int made=numEdits;
 save();check(Save06::verify("native-check.bin",false),"Door save");
 replayStart(true,true);check(replay,"Door save read");
 for(int i=0;i<20000&&replay;i++)nightSteps(1);
 check(!replay&&made==numEdits,"Door save replays");
 for(int i=0;i<n&&i<64;i++)check(all[i].now==states[i]&&(broken(all[i])||sound(i)),"Saved doors");
 check(broken(all[hit]),"Saved broken door");
 numEdits=0;replay=false;clearWorld();
 for(int i=0;i<n;i++)check(all[i].now==bool(all[i].shut)&&sound(i),"Reset doors");
 logline("BELL DOORS PASS");
}
}
