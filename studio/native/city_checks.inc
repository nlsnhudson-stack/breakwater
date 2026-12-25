// A whole city on one map: --map --map-city. How fast it draws on foot, at the
// wheel and in the air, and whether damage at both ends of it is kept.
namespace CityQA {
using namespace Live;
static int failed;static double chose,drew,last;
struct Times {float ms[4096];int n;void add(double t){if(n<4096)ms[n++]=float(t*1000);}};
static void report(const char* name,Times& t,float least){
 glFinish();last=0;
 double sum=0;for(int i=0;i<t.n;i++)sum+=t.ms[i];
 logline("CITY   processor %.1f of %.1f ms",1000*chose/mx(1.f,float(t.n)),1000*drew/mx(1.f,float(t.n)));chose=drew=0;
 qsort(t.ms,t.n,4,[](const void* a,const void* b){float x=*(const float*)a,y=*(const float*)b;return x<y?-1:x>y;});
 float slow=t.ms[t.n*99/100],worst=t.ms[t.n-1];
 logline("CITY %s fps=%.0f slowest_1_in_100=%.1fms worst=%.1fms drawn=%d missed=%d frames=%d",name,1000*t.n/sum,slow,worst,submitted,overflowCount,t.n);
 if(1000*t.n/sum<least){logline("CITY FAIL %s is under %.0f frames a second",name,least);++failed;}
 t.n=0;
 auto& s=Visibility06::spent;const double k=1000/mx(1.f,float(s[4]));logline("CITY   sections tested %d hidden %d",Sight::tested,Sight::passed);logline("CITY   choose pages %.2f rows %.2f merge %.2f copy %.2f ms",s[0]*k,s[1]*k,s[2]*k,s[3]*k);
{auto& o=Visibility06::other;logline("CITY   extras %.2f light grid %.2f window scan %.2f sending %.2f shadows %.2f ms",o[0]*k,o[1]*k,o[2]*k,o[3]*k,o[4]*k);for(auto& v:o)v=0;}
 for(auto& v:s)v=0;
}
static Times times;
 
// As in play: the processor prepares one frame while the last is drawn.
static Camera seenFrom;static void passes(const char* name){if(!opt("--passes"))return;for(int k=0;k<4;k++)render(seenFrom,false,0,0),SwapBuffers(dc);Render::Passes::on=true;for(int f=0;f<16;f++){render(seenFrom,false,0,0);SwapBuffers(dc);}Render::Passes::on=false;Render::Passes::report(name);}
static void shown(Camera c){seenFrom=c;double t=now();render(c,false,0,0);chose+=now()-t;SwapBuffers(dc);double n=now();times.add(n-(last?last:t));drew+=n-(last?last:t);last=n;}
static void warm(Camera c){last=0;for(int k=0;k<4;k++)render(c,false,0,0),SwapBuffers(dc);glFinish();}
// Standing on the pavement outside a building.
static V outside(U i,V* facing=nullptr){
 auto& a=World::places[i];V out=World::turned({0,0,1},a.owner>>30);if(facing)*facing=out;
 return streetOrigin+a.p+out*3.2f+V{0,1.7f-a.p.y+.14f,0};
}
static int buildings(U* list,int most){
 int n=0,all=0;for(U i=0;i<World::head.places;i++)all+=Phys::StreetBreak::building(World::ownerAt(i));
 int step=all/most+1,k=0;for(U i=0;i<World::head.places&&n<most;i++)if(Phys::StreetBreak::building(World::ownerAt(i))&&!(k++%step))list[n++]=i;
 return n;
}
static void run(){
 failed=0;const bool pictures=!opt("--quick");U list[24];
 logline("CITY map=%s rows=%d reach=%.0f",worldName,nbox,World::reach);
 user.mode=0;clearWorld();visitStreet();consume();const int n=buildings(list,24);
 if(n<2){logline("CITY FAIL no buildings");return;}
 if(opt("--passes-only")){
  const V m=streetOrigin+World::middle;V out,p=outside(list[n/2],&out);seenFrom=look(p,p+V{out.z,0,-out.x}*10.f);seenFrom.tanHalfY=.6f;passes("on foot");
  for(float high=60;high<1000;high*=3.9f){char name[32];sprintf(name,"flying at %.0f m",high);seenFrom=look(m+V{-10,high,20},m+V{0,high-2.6f-high*.003f,18});seenFrom.tanHalfY=.6f;passes(name);}
  return;
 }
 // On foot, looking both ways along the street and at the house.
 for(int i=0;i<n;i++){
  V out,p=outside(list[i],&out),along{out.z,0,-out.x};
  const V to[]={along,-along,-out};
  for(int k=0;k<3;k++){Camera c=look(p,p+to[k]*10.f);c.tanHalfY=.6f;warm(c);for(int f=0;f<12;f++)shown(c);if(pictures&&i==n/2&&k<2)BellQA::frame(c,k?"city-street-b":"city-street");}
 }
 report("on foot",times,60);passes("on foot");
 // At the wheel, 25 m/s down a street, with the town running.
 for(int i=0;i<3;i++){
  V out,p=outside(list[n/6+i*n/3],&out),along{out.z,0,-out.x};p+=out*4.f;p.y=2.4f;
  for(int f=0;f<150;f++){V at=p+along*(f*25.f/60);user.eye=at;if(!f)for(int w=0;w<6;w++)warm(look(at,at+along*10.f));double t=now();tick();Camera c=look(at,at+along*10.f);c.tanHalfY=.6f;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;render(c,false,0,0);chose+=now()-t;SwapBuffers(dc);double n=now();times.add(n-(last?last:t));drew+=n-(last?last:t);last=n;}
 }
 report("driving",times,60);
 // Over the town at three heights, 90 m/s.
 const float heights[]={60.f,250.f,900.f};for(float high:heights){
  char name[32];sprintf(name,"flying at %.0f m",high);
  for(int f=0;f<200;f++){V at=streetOrigin+World::middle+V{-160+f*1.5f,high,60-f*.4f};if(!f)warm(look(at,at+V{10,-3,-2}));user.eye=at;Camera c=look(at,at+V{10,-2.6f-high*.003f,-2});c.tanHalfY=.6f;shown(c);if(pictures&&f==100)BellQA::frame(c,high<100?"city-low":high<500?"city-air":"city-high");}
  report(name,times,60);seenFrom=look(streetOrigin+World::middle+V{-10,high,20},streetOrigin+World::middle+V{0,high-2.6f-high*.003f,18});seenFrom.tanHalfY=.6f;passes(name);
 }
 // Break a building at each end of the town. The first must still be broken
 // after a visit to the second, and both after a save.
 auto broken=[&](U i){int o=World::ownerAt(i),c=0;for(int k=ownerStart[o];k<ownerStart[o+1];k++)c+=removed[ownerRows[k]]!=0;return c;};
 U a=list[0],b=a;float far=0;for(int i=0;i<n;i++){float d=len(World::places[list[i]].p-World::places[a].p);if(d>far){far=d;b=list[i];}}
 user.mode=0;clearWorld();visitStreet();consume();const int began=broken(a)+broken(b);
 auto smash=[&](U i){V out,p=outside(i,&out);user.eye=p;execute({simTick,0,p-out*3.2f,-out,2.2f},true);for(int k=0;k<120;k++){tick();eventCount=0;}return broken(i);};
 int one=smash(a),two=smash(b),still=broken(a);U hash=stateHash();
 logline("CITY damage apart=%.0fm began=%d first=%d second=%d first_later=%d",far,began,one,two,still);
 if(one<=0||two<=0||still<one||one+two<=began){logline("CITY FAIL damage was not kept");++failed;}
 using namespace Menu;act(SAVE);clearWorld();numEdits=0;visitStreet();double t=now();act(LOAD);
 for(int k=0;k<20000&&replay;k++){tick();eventCount=0;}
 logline("CITY save back=%.0fms first=%d second=%d same=%d",1000*(now()-t),broken(a),broken(b),int(stateHash()==hash));
 if(stateHash()!=hash){logline("CITY FAIL the save came back different");++failed;}
 double slow=0,sum=0;for(int k=0;k<600;k++){double s=now();tick();s=now()-s;sum+=s;if(s>slow)slow=s;eventCount=0;}
 logline("CITY tick mean=%.2fms worst=%.2fms",sum/.6,slow*1000);
 logline("CITY %s",failed?"FAIL":"PASS");
}
}
// The same measurements on the old maps, for comparison: --old-speed
namespace CityQA {
static void view(const char* name,V eye,V to){
 user.eye=eye;Camera c=look(eye,to);c.tanHalfY=.6f;for(int k=0;k<8;k++)warm(c);
 double cpu=0,all=0;int n=60;for(int f=0;f<n;f++){double t=now();render(c,false,0,0);cpu+=now()-t;SwapBuffers(dc);glFinish();all+=now()-t;}
 int drawn=submitted,rows=0;query(eye,{100,60,100},[&](int){++rows;});
 double t=now();for(int f=0;f<120;f++){render(c,false,0,0);SwapBuffers(dc);}glFinish();
 Render::Passes::on=true;for(int f=0;f<10;f++){render(c,false,0,0);SwapBuffers(dc);}Render::Passes::on=false;Render::Passes::report(name);
 logline("SPEED %s size=%dx%d in_play_fps=%.0f one_at_a_time=%.1fms processor=%.1fms drawn=%d blocks_within_100m=%d",name,W,Ht,120/(now()-t),1000*all/n,1000*cpu/n,drawn,rows);
}
static void old(){
 user.mode=0;clearWorld();
 if(mapMode){
  visitStreet();consume();U list[24];int n=buildings(list,24);
  for(int i=0;i<n;i+=n/4+1){V out,p=outside(list[i],&out);char name[24];sprintf(name,"new-town-%d",i);view(name,p,p+V{out.z,0,-out.x}*10.f);}
  return;
 }
 const V at[]={{-340,1.73f,-243},{904,1.78f,3458},{2650,1.7f,302},{-305,1.8f,44}};
 for(int i=0;i<4;i++){char name[24];sprintf(name,"old-london-%d",i);float y=floorY(at[i]+V{0,2,0},8);V p=at[i];if(y>-900)p.y=y+1.7f;view(name,p,p+V{0,0,-10});sprintf(name,"old-london-%db",i);view(name,p,p+V{10,0,0});}
 visitStreet();consume();V p=user.eye;view("bell-street",p,p+V{10,0,0});view("bell-street-b",p,p+V{-10,0,0});
}
}
