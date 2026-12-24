// Shipping code paths on a private desktop. Each representative starts
// intact, including the support graph and every moving agent.
namespace HavenQA {
using namespace HighStreet::Haven;
using BellQA::check;
static double probe(Camera c){
 glFinish();double start=now();
 for(int j=0;j<18;j++){tick();render(c,false,0,1.f/60);SwapBuffers(dc);}
 glFinish();check(!overflowCount&&!glGetError(),"scene probe");return 18/(now()-start);
}
static void clutter(){
 Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);int passed=0;
 for(int i=0;i<39;i++){
  clearWorld();numEdits=0;tick();eventCount=0;
  auto interval=HighStreet::propRows[i];int target=-1,changed=0,count=0;
  float size=0;double fps=0;
  for(int k=interval.begin;k<interval.end;k++){
   V d=boxes[k].s;float v=d.x*d.y*d.z;
   if(v>size){target=k;size=v;}
  }
  if(target>=0){
   V at=boxes[target].p;
   char file[48];sprintf(file,"prop-%02d",i);
   V low=at,high=at;
   for(int k=interval.begin;k<interval.end;k++){
    const auto& part=boxes[k];
    V lo=part.p-part.s*.5f,hi=part.p+part.s*.5f;
    low={mn(low.x,lo.x),mn(low.y,lo.y),mn(low.z,lo.z)};
    high={mx(high.x,hi.x),mx(high.y,hi.y),mx(high.z,hi.z)};
   }
   V centre=(low+high)*.5f;
   float h=high.y-low.y,span=mx(high.x-low.x,high.z-low.z);
   float distance=mx(1.54f,mx(h*1.32f,span*.895f));
   V from=centre+V{distance*.35f,.66f+distance*.14f,distance};
   if(i==1)from=centre+V{1.27f,1.27f,-2.19f};
   if(i==3)from=centre+V{2.72f,1.43f,-1.52f};
   if(i==4)from=centre+V{-2.54f,1.29f,4.26f};
   if(i==8)from=centre+V{1.6f,.87f,5.5f};
   if(i==9)from=centre+V{5.31f,.67f,1.46f};
   if(i==11){centre.x-=.87f;from=centre+V{3.63f,1.67f,4.41f};}
   if(i==14)from=centre+V{2.66f,2.15f,-2.64f};
   if(i==16){centre=at;from=centre+V{2.5f,1.16f,3.7f};}
   if(i==17)from=centre+V{1.15f,.64f,-.67f};
   if(i==22)from=centre+V{1.99f,1.65f,3.02f};
   if(i==25)from=centre+V{1.21f,.73f,-.84f};
   if(i==20)from=centre+V{.6f,.75f,1.7f};
   if(i==21)from=centre+V{4.5f,1.3f,11.1f};
   if(i==28){centre.y+=1.3f;from=centre+V{2,1.1f,11.76f};}
   if(i==31||i==32)from=centre+V{1.66f,distance*.82f,distance*.65f};
   if(i==33)from=centre+V{.38f,1.52f,.75f};
   if(i==34)from=centre+V{.36f,2.76f,1.51f};
   if(i==37||i==38)from=centre+V{-2,1.85f,5.2f};
   auto cam=look(from,centre);cam.tanHalfY=.505f;
   if(i==33||i==34)for(int j=0;j<(i==33?193:22);j++){tick();eventCount=0;}
   BellQA::frame(cam,file);fps=probe(cam);
   count=execute({simTick,0,at,{0,-1,-4},1.06f,.81f,0},true);
   tick();eventCount=0;
   for(int k=interval.begin;k<interval.end;k++)changed+=removed[k]!=0;
  }
  bool ok=changed>0&&count>0&&!overflowCount;passed+=ok;
  logline("HAVEN PROP item=%d rows=%d hits=%d changed=%d fps=%.2f ok=%d",i,interval.end-interval.begin,count,changed,fps,ok);
 }
 logline("HAVEN PROPS passed=%d attempted=39",passed);check(passed==39,"clutter damage");
}
static void menuShot(const char* label){
 Menu::renderMenu();char path[96];sprintf(path,"bell-%s.tga",label);capture(path);
 check(!glGetError()&&SwapBuffers(dc),"catalogue graphics");
}
// Click the rendered centre of the actual button through the game's menu
// handler. These are local input fields in --test, never OS mouse events.
static void clickMenu(int id){
 Menu::paint();
 for(int i=0;i<Menu::count;i++){
  auto b=Menu::list[i];if(b.id!=id)continue;
  mouseX=int((b.x+.5f*b.w)*W/Menu::widthUI);mouseY=int((b.y+.5f*b.h)*Ht/Menu::heightUI);
  hitClick=true;Menu::handle();consume();return;
 }
 fail("missing menu button");
}
static void homeStarts(){
 auto advance=[](int n){for(int t=0;t<n;t++){tick();eventCount=0;}};
 auto fresh=[](){
  if(split)toggleSplit();
  numEdits=0;replay=false;clearWorld();spot(3);Menu::open(Menu::HOME);
 };
 constexpr const char* views[]={"approach","takeoff","flyby","landing","foot","drive"};
 for(int mode=0;mode<6;++mode){
  for(int haven=1;haven>=0;--haven){
   if(haven)fresh();else Menu::open(Menu::HOME);
   clickMenu(Menu::START+mode);check(Menu::start==mode&&Menu::page==Menu::HOME,"select shared position");
   if(haven&&mode==0){
    Menu::paint();auto b=Menu::list[1];
    mouseX=int((b.x+.5f*b.w)*W/Menu::widthUI);mouseY=int((b.y+.5f*b.h)*Ht/Menu::heightUI);
    Menu::handle();menuShot("home-kingshaven");
   }
   clickMenu(haven?Menu::START_HAVEN:Menu::GO);
   auto& b=Flight::book;
   check(!Menu::page&&!Menu::depth&&!Menu::titleMode&&merseyMode==haven&&streetMode==haven,"one press enters selected region");
   advance(5);
   logline("START map=%d mode=%d at=%.1f,%.1f,%.1f origin=%d aircraft=%d user=%d",haven,mode,user.eye.x,user.eye.y,user.eye.z,b.start[0].mode,Flight::active(),user.mode);
   check(b.start[0].valid&&b.start[0].mode==mode,"matching home origin");
   if(mode<4){
    auto& a=Flight::plane;
    check(Flight::active()&&a.model==Menu::choice&&a.pilot==1&&!a.crashed&&a.grounded==(mode==1)&&a.assist==(mode==3),"home aircraft and flight phase");
    if(haven){
     V p=a.p-merseyOrigin;
     check(mode==0?p.z>1600&&a.v.z<0:mode==2?p.x>800&&a.v.x<0:Flight::Apron::inLane(a.p),"regional heading and strip");
    }
   }else check(!Flight::active()&&!b.approach[0].valid&&user.grounded&&user.mode==mode-3,"ground mode and recovery");
   if(haven){
    char label[48];sprintf(label,"direct-%s",views[mode]);BellQA::frame(getCamera(),label);
    if(mode==5){
     V here=user.eye;
     for(int j=0;j<35;++j)travel(1.f/60,1,0,false,false);
     check(user.v>1&&len(user.eye-here)>.2f,"drive off from High Street");
    }
    if(mode<4)check(recover06(0,2)&&Flight::active()&&Flight::plane.model==Menu::choice&&(mode!=3||Flight::Apron::inLane(Flight::plane.p)),"repeat regional flight");
   }
  }
 }
 // A focused Play Kingshaven also owns controller Start and spare-pad join.
 for(int method=0;method<3;method++){
  fresh();clickMenu(Menu::START+2);Menu::paint();pad.buttons=8;Menu::handle();pad={};
  check(Menu::list[Menu::focus].id==Menu::START_HAVEN,"right selects Kingshaven");
  if(method==0)pressed[13]=true;else if(method==1)pad.buttons=16;else joinBySpare06=true;
  Menu::handle();pad={};joinBySpare06=false;consume();
  check(!Menu::page&&merseyMode&&Flight::active()&&split==(method==2),"keyboard and controller quick play");
  if(split){
   check(Flight::aboard(1)==&Flight::plane&&Flight::book.start[1].mode==2,"split flight and recovery");
   Menu::open(Menu::HOME);clickMenu(Menu::START+5);clickMenu(Menu::START_HAVEN);
   check(passengerCar&&user.mode==2&&!Flight::aboard(1)&&Flight::book.start[0].mode==5,"split drive after flight");
   Menu::open(Menu::HOME);clickMenu(Menu::START+4);clickMenu(Menu::START_HAVEN);
   check(!passengerCar&&user.mode==1&&guest.mode==1&&!Flight::book.approach[1].valid,"split walk after drive");
  }
 }
 fresh();clickMenu(Menu::START+3);Menu::paint();pad.buttons=8;inputSample06(1.f/60);
 pad.buttons=4096;inputSample06(1.f/60);prior=pad;inputSample06(1.f/60);
 bool held=merseyMode&&Flight::active()&&Flight::plane.assist;
 logline("HAVEN HOLD assisted=%d",held);pad=prior={};inputSample06(1.f/60);
 pad.buttons=4096;inputSample06(1.f/60);check(!Flight::plane.assist,"new brake press overrides assist");
 pad=prior={};inputSample06(1.f/60);
 for(int model=0;model<Flight::count;model++){
  for(int mode=1;mode<=3;mode+=2){
   fresh();
   for(int j=0;j<Flight::count&&Menu::choice!=model;j++)clickMenu(Menu::NEXT);
   clickMenu(Menu::START+mode);clickMenu(Menu::START_HAVEN);advance(4);
   auto& a=Flight::plane;
   check(Flight::active()&&a.model==model&&Flight::Apron::inLane(a.p),"selected aircraft on centreline");
   if(mode==1){
    check(a.grounded,"wheels on strip");a.thrust=1;a.pitchStick=1;
    for(int j=0;j<790&&a.grounded&&!a.crashed;j++)advance(1);
    a.thrust=a.pitchStick=0;advance(24);
   }else advance(1400);
   logline("HAVEN FLIGHT model=%d mode=%d p=%.1f,%.1f,%.1f speed=%.2f ground=%d crash=%d",model,mode,a.p.x,a.p.y,a.p.z,len(a.v),a.grounded,a.crashed);
   check(!a.crashed&&Flight::active()&&(mode==1?!a.grounded&&a.p.y>Flight::fleet[model].spec.height+.3f:
     a.grounded&&!a.assist&&len(a.v)<.05f&&Flight::Apron::inLane(a.p)),"regional takeoff or full assisted stop");
   if(mode==3&&model==2){
    // Landing assist follows the glide path. A stopped aircraft remains
    // a physical obstruction on the next pass, even after a respawn.
    int previous=Flight::book.count;
    check(!Flight::contacts.incidents&&recover06(0,2)&&Flight::book.count==previous+1,"retain stopped aircraft");
    advance(1400);
    logline("HAVEN OCCUPIED model=%d incidents=%d",model,Flight::contacts.incidents);
    check(Flight::contacts.incidents>0&&Flight::book.retired[previous].impacts>0&&a.impacts>0,"occupied runway collision");
   }
  }
 }
 check(held,"holding menu confirm keeps assisted landing");
 logline("DIRECT STARTS PASS maps=2 modes=6 keyboard=1 controller=1 join=1");
 logline("HAVEN STARTS PASS departures=%d landings=%d occupied=1",Flight::count,Flight::count);
}
static void menu(){
 Menu::open(Menu::HOME);menuShot("home");clickMenu(Menu::ATLAS);clickMenu(Menu::CHOOSE_HAVEN);
 check(Menu::page==Menu::ARRIVALS,"Kingshaven selector");menuShot("choose-kingshaven");
 Menu::back();check(Menu::page==Menu::MAP,"selector back");
 clickMenu(Menu::CHOOSE_LONDON);check(Menu::page==Menu::LONDON_STARTS,"London selector");Menu::back();
 for(int k=0;k<Menu::nArrivals;k++){
  Menu::open(Menu::MAP);clickMenu(Menu::CHOOSE_HAVEN);clickMenu(Menu::ARRIVE+k);tick();
  bool jet=Menu::arrivals[k].id==83;
  check(merseyMode&&!Menu::page&&(jet?Flight::active()&&Flight::plane.grounded:user.grounded&&user.mode==1),"start selection");
  if(jet)BellQA::frame(getCamera(),"start-runway");
 }
 Menu::act(Menu::HAVEN);
 check(merseyMode&&user.mode==1&&user.grounded,"Kingshaven menu spawn");tick();
 Menu::open(Menu::MAP);menuShot("travel");Menu::act(Menu::CATALOGUE);
 menuShot("directory");Menu::act(Menu::MOREPAGE);Menu::act(Menu::MOREPAGE);
 menuShot("directory-three");Menu::act(Menu::TABGROUP+1);menuShot("landmarks");
 Menu::act(Menu::TABGROUP+2);menuShot("vehicles");Menu::act(Menu::TABGROUP+3);menuShot("districts");Menu::act(Menu::DEST+55);
 check(user.mode==2&&motorChoice==9,"vehicle catalogue entry");
 Menu::act(Menu::BELL);check(!merseyMode&&streetMode,"leave Kingshaven");
 Menu::act(Menu::HAVEN);check(merseyMode&&Actors::streetCars>28,"return from Bell");
 for(int i=0;i<107;i++){
  Menu::act(Menu::DEST+i);tick();eventCount=0;
  bool car=i>=55&&i<83;
  logline("HAVEN DEST index=%d mode=%d grounded=%d place=%d x=%.2f y=%.2f z=%.2f",i,user.mode,user.grounded,activeDistrict(),user.eye.x,user.eye.y,user.eye.z);
  check((i>=101?skiptonMode:merseyMode)&&(car?user.mode==2:user.mode==1)&&user.grounded,"travel mode and footing");
  check(car||!overlap(user.eye-V{0,.77f,0},{.213f,.723f,.213f}),"clear walking arrival");
  if(i==84||i==47||i==40||i==88||i==26||i==14||i==0||(i>=91&&i<101)){char f[32];sprintf(f,"arrival-%02d",i);BellQA::frame(getCamera(),f);}
 }
 Menu::act(Menu::HAVEN);tick();check(merseyMode,"return from Skipton");
 logline("HAVEN MENU PASS");
}
static Camera vista(int n){
 auto a=sample[n];auto f=a.f;
 float height=0;
 for(int i=ownerStart[a.owner];i<ownerStart[a.owner+1];++i){
  const auto& b=boxes[ownerRows[i]];height=mx(height,b.p.y+.5f*b.s.y-f.o.y);
 }
 float d=mn(19.f,mx(12.f,height*1.06f)),up=height*.38f;
 if(n>=40){d=mx(36.f,height);up=height*.55f;}
 // Frame the actual structure, including its parapets. Stay inside the
 // street. Backing up further can put the camera in the opposite terrace.
 if(n==10||n==11||n==25||n==26||n==27||n==28||n==42||n==51||n==53){
  V eye=f.at(n>=40?2.8f:1.55f,n>=40?8.f:4.6f,n>=40?-16.f:-13.f);
  V forward=f.at(0,0,1)-f.o;
  float lo=1.55f,hi=-1.55f;
  for(int i=ownerStart[a.owner];i<ownerStart[a.owner+1];i++){
   const auto& b=boxes[ownerRows[i]];V q=b.p-eye,k=ext(b);
   float z=dot(q,forward)-ab(forward.x)*k.x-ab(forward.z)*k.z;
   if(z<.01f)continue;
   lo=mn(lo,atan2f(q.y-k.y,z));hi=mx(hi,atan2f(q.y+k.y,z));
  }
  float pitch=(lo+hi)*.5f;
  auto view=look(eye,eye+forward*(20*cosf(pitch))+V{0,20*sinf(pitch),0});
  float fit=.37f;
  for(int i=ownerStart[a.owner];i<ownerStart[a.owner+1];i++){
   const auto& b=boxes[ownerRows[i]];V q=b.p-eye,k=ext(b);
   for(int c=0;c<8;c++){
    V v=q+V{c&1?k.x:-k.x,c&2?k.y:-k.y,c&4?k.z:-k.z};
    float z=dot(v,view.dir);if(z<.01f)continue;
    fit=mx(fit,mx(ab(dot(v,view.up)),ab(dot(v,view.right))/view.aspect)/z);
   }
  }
  view.tanHalfY=fit*1.10f;return view;
 }
 if(n==52||n==48){
  auto view=look(f.at(8,5,-15),f.at(0,n==48?13:7,9));
  view.tanHalfY=.74f;return view;
 }
 if(n==37||n==17||n==0)return look(f.at(-2.53f,3.61f,-10.1f),f.at(0,2.69f,3.5f));
 if(n==41)return look(f.at(46,14,-19),f.at(0,7,54));
 if(n==43)return look(f.at(-68,28,-92),f.at(0,6,32));
 if(n==44||n==45)return look(f.at(69,27,-26),f.at(0,4,47));
 if(n==49)return look(f.at(57,49,-62),f.at(0,3,42));
 if(height>23&&n<40)return look(f.at(5,5.1f,-13),f.at(0,11,4));
 auto c=look(f.at(n>=40?d*.44f:3.8f,mx(2.65f,up*1.17f),-d),f.at(0,up,5));
 c.tanHalfY=n>=40?.65f:.54f;return c;
}
static void catalogue(){
 Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);
 int begin=option("--first=",0),end=option("--last=",55);
 int passed=0;
 for(int n=begin;n<end&&n<55;n++){
  if(n<0)fail("catalogue index");
  numEdits=0;replay=false;user.mode=0;clearWorld();Menu::act(Menu::DEST+n);tick();eventCount=0;Phys::blend=1;
  auto a=sample[n];int id=a.owner;
  check(a.rows>0&&id>0&&ownerStart[id]<ownerStart[id+1],"catalogue owner");
  char label[48];sprintf(label,"place-%02d",n);Camera c=vista(n);BellQA::frame(c,label);
  // Short wall-time probe includes both presentation and GPU completion.
  glFinish();double start=now();
  for(int j=0;j<18;j++){tick();render(c,false,0,1.f/60);SwapBuffers(dc);}
  glFinish();double fps=18/(now()-start);
  if(n<40){
   auto f=a.f;float setback=HighStreet::MerseyKit::plot(n,id,true).setback();
   sprintf(label,"inside-%02d",n);BellQA::frame(look(f.at(0,1.64f,setback+.5f),f.at(.75f,1.33f,setback+6)),label);
  }else {
   static constexpr V eye[]={{0,1.73f,23},{6.32f,1.79f,6},{0,1.77f,6},{0,1.73f,24},{-42,1.77f,8},{0,1.71f,52},{0,1.76f,18.08f},{0,1.78f,5},{.25f,1.78f,18.65f},{1,1.78f,7},{-3,1.77f,16},{0,1.75f,7},{0,1.77f,14},{0,1.77f,13},{0,1.83f,23}};
   static constexpr V goal[]={{-4,1.4f,31},{6,5,35},{0,5.79f,22},{-9,2.3f,35},{-47,2,17},{6,1.2f,57},{-2,1.3f,25},{9,2.3f,16},{-2,1.5f,24},{21,3,23},{0,5,27},{-4,1.2f,12},{0,3,35},{1,3,24},{0,1.58f,28}};
   auto p=eye[n-40],q=goal[n-40];auto room=look(a.f.at(p.x,p.y,p.z),a.f.at(q.x,q.y,q.z));
   room.tanHalfY=.667f;sprintf(label,"inside-%02d",n);BellQA::frame(room,label);
  }
  int hits=bringDown(id),peak=0,changes=0;
  for(int j=0;j<87;j++){
   tick();if(Phys::moving>peak)peak=Phys::moving;
   if(j==35){sprintf(label,"break-%02d",n);BellQA::frame(c,label);}
   else {Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
  }
  for(int i=ownerStart[id];i<ownerStart[id+1];i++)changes+=removed[ownerRows[i]]!=0;
  auto& result=Phys::StreetBreak::owners[id-Phys::StreetBreak::firstOwner];
  bool ok=hits>0&&peak>0&&changes>0&&!overflowCount&&result.checks&&result.waves;
  if(ok)++passed;
  logline("HAVEN CASE item=%d owner=%d rows=%d hits=%d peak=%d changed=%d checks=%d waves=%d releases=%d standing=%d largest=%.2f fps=%.2f ok=%d",n,id,a.rows,hits,peak,changes,result.checks,result.waves,result.releases,result.standing,result.largest,fps,ok);
 }
 logline("HAVEN COVERAGE passed=%d attempted=%d",passed,end-begin);
}
static void airService(){
 Menu::act(Menu::HAVEN);tick();
 namespace A=Flight::Airline;
 // Sweep the complete service clock including touchdown and taxi, using the
 // live queue, then set up one landing and one departure for the gallery.
 int departures=0,landings=0;
 for(int j=0;j<402*60;j++)A::advance(1.f/60,Flight::plane,Flight::second);
 for(auto& r:A::live.route){departures+=r.departures;landings+=r.landings;}
 logline("HAVEN SCHEDULE seconds=402 takeoffs=%d landings=%d",departures,landings);
 check(departures>0&&landings>0,"airport traffic");
 for(int i=0;i<2;i++){
  A::seek(1,110);A::seek(2,160);A::seek(3,310);
  A::seek(0,i?230:23);auto& jet=A::live.jets[0];V p=jet.p;
  auto c=look(p+V{38,10,56},p);c.tanHalfY=.34f;BellQA::frame(c,i?"landing":"takeoff");
 }
 A::reset();Menu::act(Menu::DEST+83);tick();
 logline("HAVEN VECTOR range=%.2f grounded=%d",len(user.eye-Flight::plane.p),user.grounded);
 streetVehicleToggle();check(Flight::active(),"board on runway");
 for(int i=0;i<480;i++){
  auto& a=Flight::plane;a.thrust=1;
  a.pitchStick=a.grounded?1.f:clamp(2.7f*(.314f-a.pitch)-.49f*a.pitchRate,.046f,.52f);
  tick();eventCount=0;
 }
 auto& jet=Flight::plane;
 logline("HAVEN FLIGHT speed=%.2f y=%.2f x=%.2f z=%.2f crashed=%d grounded=%d",len(jet.v),jet.p.y,jet.p.x,jet.p.z,jet.crashed,jet.grounded);
 check(!jet.crashed&&!jet.grounded&&jet.p.y>5&&jet.p.z>7500,"actual Kingshaven flight");
 BellQA::frame(look(jet.p+V{21,9,26},jet.p),"vector-flight");
}
static void fireSave(){
 Menu::act(Menu::HAVEN);Menu::act(Menu::SUNSET);tick();
 using namespace Fire06;
 auto range=HighStreet::propRows[13];check(range.end>range.begin,"hedge example");
 int row=range.begin;V p=boxes[row].p;
 check(ignite(row,.86f,false),"combustible hedge");
 for(int k=0;k<28;k++){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
 check(nCells>0,"live thermal cell");
 int count=nCells;auto first=cells[0];auto c=look(p+V{1.21f,1.08f,4.36f},p);
 BellQA::frame(c,"fire-haven");save();replayStart(true,true);
 check(replay,"read burning scene");
 for(int j=0;j<90&&replay;j++){tick();eventCount=0;}
 check(!replay&&nCells==count&&first.row==cells[0].row&&first.fuel==cells[0].fuel&&
       first.age==cells[0].age&&first.heat==cells[0].heat,"exact burning material");
 for(int j=0;j<8;j++){tick();Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
 BellQA::frame(c,"fire-reload");logline("HAVEN FIRE SAVE PASS row=%d cells=%d heat=%.4f fuel=%.4f",first.row,count,first.heat,first.fuel);
}
static void slots(){
 const char* names[]={"skipton.bin","london.bin","weather.bin","planes.bin","life.bin","actors.bin","coach.bin","terrain.bin","detail.bin","streets.bin",""};
 auto distinct=[](const char* a,const char* b){
  while(*a&&*b&&(*a|32)==(*b|32)){++a;++b;}
  return *a!=*b;
 };
 for(int j=0;j<4;j++){
  for(auto path:names)check(distinct(path,districtSaves[j].bin),"save vs asset alias");
  for(int k=0;k<j;k++)check(distinct(districtSaves[j].bin,districtSaves[k].bin),"cross-map alias");
  logline("HAVEN SLOT district=%d player=%s",j,districtSaves[j].bin);
 }
 Menu::act(Menu::YORK);tick();eventCount=0;U digest=stateHash();save();replayStart(true,true);
 check(replay,"Skipton player read");
 for(int j=0;j<80&&replay;j++){tick();eventCount=0;}
 check(skiptonMode&&!replay&&digest==stateHash(),"Skipton player round trip");
 logline("HAVEN SLOTS PASS assets=10 maps=4 Skipton=%08x",digest);
}
static void persistence(){
 Menu::act(Menu::HAVEN);tick();
 auto p=sample[14].f.at(0,1.5f,2);
 check(bringDown(sample[14].owner)>0,"tear bakery");
 for(int i=0;i<95;i++){tick();eventCount=0;}
 U hash=stateHash();save();replayStart(true,true);
 check(replay,"Kingshaven save read");
 for(int i=0;i<140&&replay;i++){tick();eventCount=0;}
 check(!replay&&hash==stateHash(),"restore geometry");
 logline("HAVEN SAVE PASS hash=%08x y=%.3f",hash,p.y);
}
}
