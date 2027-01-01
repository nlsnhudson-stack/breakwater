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
 if(opt("--district-views")){
  auto view=[&](const char* label,V eye,V target){
   Camera c=look(streetOrigin+eye,streetOrigin+target);c.tanHalfY=.58f;
   warm(c);BellQA::frame(c,label);
  };
  view("cable",{495,19,929},{501,0,922});
  view("allotments",{548,16,865},{549,0,852});
  view("forecourt",{1041,6,66},{1041,1,88});
  view("wharf",{-1035,4,2451},{-1049,3,2450});
  view("shops",{529,4,-985},{529,4,-1014});
  view("station-corner",{-950,6,-174},{-954,3,-190});
  return;
 }
 if(opt("--pavement-survey")){
  namespace P=Crowd::Paths;
  P::run();P::clearAll();
  int tested=0,review=0,points=0,blocked=0,detours=0,failedLinks=0,edges=0;
  for(U i=0;i<World::head.walks;i++){
   const auto& w=World::walks[i];
   V d=w.b-w.a;
   float l=len(d);if(l<6)continue;
   ++tested;
   V f=d/l,out={-f.z*.36f,0,f.x*.36f};
   int bad=0,longest=0,start=0;
   for(int j=0;j<=int(l/.3f);j++){
    ++points;bool open=false;
    for(int k=-1;k<=1;k++){
     V q=streetOrigin+w.a+f*(j*.3f)+out*float(k);
     float y=Crowd::under(q,.65f);
     if(ab(y-q.y)<=.36f&&!occupied({q.x,y+1.04f,q.z},{.21f,.66f,.21f},true)){open=true;break;}
    }
    if(open){bad=0;continue;}
    ++blocked;if(++bad>longest){longest=bad;start=j-bad+1;}
   }

   if(longest){
    // Test links between actual stroll routes. A one-sample opening
    // between shelter posts is not a route end or a suitable destination.
    auto checkLink=[&](V from,V to){
     Crowd::Soul test={};test.p=from;test.aim_=to;test.state=Crowd::Going;test.key=0xffffffffu;
     P::begin(test);
     for(int turn=0;turn<50&&P::job.on;turn++)P::search(1000);
     if(P::job.on||P::job.best>=.45f){
      ++failedLinks;
      logline("WALK disconnected %u x=%.2f z=%.2f length=%.2f left=%.2f",i,from.x-streetOrigin.x,from.z-streetOrigin.z,len(to-from),P::job.best);
     }else ++detours;
     P::job.on=false;
    };
    namespace S=StreetLife;
    for(int side=-1;side<=1;side+=2){
     bool have=false;V last={};
     for(int part=0;part*S::span*.3f<l-(side>0?14:0);part++){
      auto& stretch=S::fresh[0];
      stretch={int(i),side,part,0,0,{}};
      S::feel(0,S::span+1);S::survey(0,1);
      for(int r=0;r<stretch.n;r++){
       auto& route=stretch.r[r];
       if(have&&len(route.a-last)>1.25f){
        checkLink(last,route.a);
       }
       last=route.b;have=true;
      }
     }
     // The second staggered stream starts 14 metres in. Do not
     // expect a six metre stroll in the last few metres of a bend.
     if(!have&&l>=(side>0?20.f:6.f)){
      ++edges;
      V start=streetOrigin+w.a+out*float(side);
      checkLink(start+f*(side>0?14.6f:.6f),start+f*(l-.6f));
     }
    }
    ++review;V p=w.a+f*(start*.3f);
    logline("WALK review %u x=%.2f z=%.2f samples=%d",i,p.x,p.z,longest);
   }
  }
  logline("CITY pavements total=%u tested=%d review=%d points=%d blocked=%d",World::head.walks,tested,review,points,blocked);
  logline("CITY pavement gaps routed=%d disconnected=%d shortLinks=%d",detours,failedLinks,edges);
  if(!tested)logline("CITY FAIL no pavement candidates");
  return;
 }
 if(opt("--door-survey")){
  // Screen packed leaves on every floor. A straight approach can fail
  // beside furniture even where a person could turn and still get in.
  int tested=0,miss=0,threshold=0,turns=0;
  for(int i=0;i<::Doors::n;i++){
   const auto& d=::Doors::all[i];
   const float width=mx(d.half.x,d.half.z);
   if(d.half.y<.85f||width<.22f)continue;
   ++tested;
   V across=d.half.x>d.half.z?V{1,0,0}:V{0,0,1},normal={across.z,0,across.x};
   V foot=d.mid-V{0,d.half.y,0};
   bool through=false,centre=false;
   for(int side=0;side<3&&!through;side++){
    V p=foot+across*((side==1?1.f:side==2?-1.f:0.f)*mn(.28f,width-.22f));
    bool ok=true;
    for(int j=0;j<=8;j++){
     int k=(j&1)?(j+1)/2:-j/2;
     V q=p+normal*(.2f*k);
     float y=Crowd::under(q,.65f);
     if(ab(y-q.y)>.36f||occupied({q.x,y+1.04f,q.z},{.21f,.66f,.21f},true)){ok=false;break;}
     if(!j)centre=true;
    }
    through=ok;
   }
   // A landing or a desk can force a turn immediately inside a door.
   // Test both sides from the same clear sill before flagging the approach.
   if(!through&&centre){
    auto approach=[&](V p,V forward){
     for(int bend=0;bend<9;bend++){
      bool clear=true;
      for(int j=1;j<=4;j++){
       const float shift=(bend==1?.2f:bend==2?-.2f:bend==3?.1f:bend==4?-.1f:0.f)*(j-1);
       const int straight=bend<5?4:bend<7?2:3;
       V q=p+forward*(mn(j,straight)*.2f)+across*(bend<5?shift:mx(0,j-straight)*(bend%2?.2f:-.2f));
       float y=Crowd::under(q,.65f);
       if(ab(y-q.y)>.36f||occupied({q.x,y+1.04f,q.z},{.21f,.66f,.21f},true)){clear=false;break;}
      }
      if(clear)return true;
     }
     return false;
    };
    bool turned=false;
    for(int side=0;side<3&&!turned;side++){
     V p=foot+across*((side==1?1.f:side==2?-1.f:0.f)*mn(.28f,width-.22f));
     float y=Crowd::under(p,.65f);
     if(ab(y-p.y)<=.36f&&!occupied({p.x,y+1.04f,p.z},{.21f,.66f,.21f},true))
      turned=approach(p,normal)&&approach(p,-normal);
    }
    if(turned){++turns;continue;}
   }
   if(!through){
    ++miss;if(!centre)++threshold;
    V p=foot-streetOrigin;
    logline("DOOR review %d owner=%d x=%.2f y=%.2f z=%.2f centre=%d",i,d.owner,p.x,p.y,p.z,centre);
   }
  }
  logline("CITY doors total=%d tested=%d straight=%d turning=%d review=%d threshold=%d",::Doors::n,tested,tested-miss-turns,turns,miss,threshold);
  if(!tested)logline("CITY FAIL no walkable door candidates");
  return;
 }
 if(opt("--mall")){
  namespace P=Crowd::Paths;
  P::run();P::clearAll();P::doors=true;P::step_=.25f;
  auto route=[](V a,V b){
   user.eye=a+V{0,1.7f,0};warm(look(user.eye,b));
   bool up=Crowd::Paths::clear(a,b),down=Crowd::Paths::clear(b,a);
   logline("CITY mall %.1f %.1f up=%d down=%d %s",a.x-streetOrigin.x,a.z-streetOrigin.z,up,down,up&&down?"OK":"FAIL");
  };
  auto gallery=[&](float x,float z,int turn){
   V p=streetOrigin+V{x,.18f,z};
   for(int s=-1;s<=1;s+=2)for(int k=-1;k<=1;k+=2){
    float r=-33+1.2f*k;
    route(p+World::turned({14.f*s,0,r},turn),p+World::turned({1.6f*s,5.2f,r},turn));
   }
  };
  gallery(448,-1040,0);gallery(612,-1040,0);gallery(563,-1155,1);gallery(-271,170.1f,0);
  for(int s=-1;s<=1;s+=2)route(streetOrigin+V{530+s*8.5f,.18f,-1066},streetOrigin+V{530+s*8.5f,5.38f,-1054});
  P::doors=false;P::step_=.45f;P::clearAll();return;
 }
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
}
