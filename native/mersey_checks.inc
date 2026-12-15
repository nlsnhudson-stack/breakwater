// Shipping code paths on a private desktop. Each representative starts
// intact, including the support graph and every moving agent.
namespace HavenQA {
using namespace HighStreet::Haven;
using BellQA::check;
static void menuShot(const char* label){
 Menu::renderMenu();char path[96];sprintf(path,"bell-%s.tga",label);capture(path);
 check(!glGetError()&&SwapBuffers(dc),"catalogue graphics");
}
static void menu(){
 Menu::open(Menu::HOME);menuShot("home");Menu::act(Menu::HAVEN);
 check(merseyMode&&user.mode==1&&user.grounded,"Kingshaven menu spawn");tick();
 Menu::open(Menu::MAP);menuShot("travel");Menu::act(Menu::CATALOGUE);
 menuShot("directory");Menu::act(Menu::MOREPAGE);Menu::act(Menu::MOREPAGE);
 menuShot("directory-three");Menu::act(Menu::TABGROUP+1);menuShot("landmarks");
 Menu::act(Menu::TABGROUP+2);menuShot("vehicles");Menu::act(Menu::DEST+55);
 check(user.mode==2&&motorChoice==9,"vehicle catalogue entry");
 Menu::act(Menu::BELL);check(!merseyMode&&streetMode,"leave Kingshaven");
 Menu::act(Menu::HAVEN);check(merseyMode&&Actors::streetCars>28,"return from Bell");
 for(int i=0;i<97;i++){
  Menu::act(Menu::DEST+i);tick();eventCount=0;
  bool car=i>=55&&i<83;
  logline("HAVEN DEST index=%d mode=%d grounded=%d place=%d x=%.2f y=%.2f z=%.2f",i,user.mode,user.grounded,activeDistrict(),user.eye.x,user.eye.y,user.eye.z);
  check((i>=91?skiptonMode:merseyMode)&&(!car||user.mode==2),"travel mode");
 }
 Menu::act(Menu::HAVEN);tick();check(merseyMode,"return from Skipton");
 logline("HAVEN MENU PASS");
}
static Camera vista(int n){
 auto a=sample[n];auto f=a.f;
 float height=0;
 for(int i=ownerStart[a.owner];i<ownerStart[a.owner+1];++i){
  auto& b=boxes[ownerRows[i]];height=mx(height,b.p.y+.5f*b.s.y-f.o.y);
 }
 float d=mn(19.f,mx(12.f,height*1.06f)),up=height*.38f;
 if(n>=40){d=mx(36.f,height);up=height*.55f;}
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
