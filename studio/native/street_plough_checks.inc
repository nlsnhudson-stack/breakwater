// Compare two controlled masses on the same line. The crumble and replay
// check then uses a journalled public-house collapse and no placed debris.
static void ploughChecks(){
 start();check(isTest&&opt("--test"),"rubble checks require test save");
 int row=-1;
 for(int n=ownerStart[63000];n<ownerStart[63001]&&row<0;n++){
  int r=ownerRows[n];if((boxes[r].flags&255)==3)row=r;
 }
 check(row>=streetFirst,"pub brick sample");
 auto fresh=[](){
  numEdits=0;replay=false;clearWorld();visitStreet();consume();streetSelectCar(0);
  check(user.mode==2&&motorChoice==0,"plough test driver");
 };
 auto step=[](){
  tick();Phys::blend=1;
  Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
 };
 auto show=[](const char* path,float side,float up,float back){
  Camera c=look(user.eye+V{side,up,back},user.eye+V{0,-.23f,-1.32f});
  c.tanHalfY=.437f;frame(c,path);
 };
 float distance[3]={};bool ok=true;
 for(int test=0;test<3;test++){
  fresh();
  bool street=test==2,dense=test==1;
  V origin=local({street?-8.53f:.42f,1.132f,3.27f});
  user.eye=origin;user.yaw=0;user.v=street?22.f:18.f;
  step();
  int count=0;float farFace=0;
  if(street){
   check(bellFrontage(63000)>0,"public house frontage");
   for(int j=0;j<480;j++)step();
   count=Phys::bodies.n;
  }else{
   int width=dense?9:5,depth=dense?15:1,high=dense?7:1;
   for(int y=0;y<high;y++)for(int z=0;z<depth;z++)for(int x=0;x<width;x++){
    // A strewn leading edge rises into a deep heap. Neighbouring columns
    // have different heights, and every block is an independent free body.
    U seed=HighStreet::hash(727*(z+1)+x-4);
    int rise=int(mn(mn(z+1,depth-z),mn(2+x,width+1-x)))+int(seed%3);
    if(dense&&y>=rise)continue;
    V h={.161f,.113f,.128f};
    V p=local({.42f+float(x-width/2)*(dense?.33f:.50f),.114f+.228f*y,-.84f-.261f*z});
    farFace=mx(farFace,origin.z-p.z+h.z);
    int i=Phys::Patch::insertSingle(row,p,h,false,-1);
    auto& body=Phys::bodies[i];body.chip=true;body.asleep=true;
    if(!dense&&x==1){body.asleep=false;body.v={.03f,.52f,.26f};}
    ++count;
   }
   Phys::updateCounts();
  }
  Road::ploughStats={};
  int first=-1,push=0;float minSpeed=100,peak=0,back=0,peakY=0,shift=0;
  const int ticks=street?98:dense?80:39;
  if(street)show("plough-approach",6.15f,3.29f,2.68f);
  for(int j=0;j<ticks;j++){
   travel(1.f/60,0,0,false,false);step();
   float d=origin.z-user.eye.z;
   peak=mx(peak,d);back=mx(back,peak-d);minSpeed=mn(minSpeed,user.v);
   if(!street){
    for(int i=0;i<count;i++){
     auto& b=Phys::bodies[i];peakY=mx(peakY,b.p.y);
     shift=mx(shift,len(b.p-b.center));
    }
   }
   if(first<0&&Road::ploughStats.hits)first=j;
   if(first>=0){
    if(!test&&j==first+7)show("plough-lift",4.21f,1.03f,-3.5f);
    if(!test&&j==first+21)show("plough-bonnet",-5.5f,1.71f,-2.18f);
    if(dense&&j==first+9)show("plough-dense",5.1f,1.7f,2.26f);
    if(street&&j==first+10)show("plough-contact",5.82f,2.26f,2.28f);
   }
  }
  // World-fixed camera for a direct comparison after backing out.
  auto pileCamera=look(user.eye+V{7.1f,2.22f,3.56f},user.eye+V{0,-.25f,.76f});
  pileCamera.tanHalfY=.423f;
  if(dense)frame(pileCamera,"plough-stop");
  if(street)show("plough-pub",5.72f,2.01f,3.18f);
  auto s=Road::ploughStats;
  for(int i=0;i<numEdits;i++)push+=edits[i].id==-8;
  distance[test]=origin.z-user.eye.z;
  bool pass=first>=0&&s.hits&&push&&minSpeed>=-.01f&&back<.025f;
  if(!test)pass&=s.sleepers&&s.moving&&s.lifts&&s.carried&&peakY>.72f&&shift>1.f&&user.v>10.f;
  if(dense){
   // A deep pile can absorb the approach over many sweeps. 'buried'
   // only counts a single packed or near-total hit. Require actual
   // rubble resistance and keep even the nose inside the far face.
   U mesh=Road::spec(motorChoice).mesh;
   float nose=peak+Coach::Street::plan(mesh).l+.22f;
   bool loaded=s.mass>2*Road::mass(mesh)&&s.loss>9.f;
   pass&=s.sleepers&&s.moving&&loaded&&shift>.15f&&user.v<.5f&&
         distance[test]<distance[0]*.7f&&nose<farFace;
   logline("BELL PLOUGH LOAD loss=%.3f nose=%.3f far=%.3f",s.loss,nose,farFace);
  }
  if(street)pass&=s.sleepers>0&&count>100;
  logline("BELL PLOUGH %s %s first=%d count=%d calls=%d hits=%d sleepers=%d moving=%d lifts=%d carried=%d buried=%d mass=%.3f peakY=%.3f shift=%.3f speed=%.3f min=%.3f dist=%.3f back=%.4f commands=%d",
   street?"pub":dense?"dense":"light",pass?"PASS":"FAIL",first,count,s.calls,s.hits,s.sleepers,s.moving,s.lifts,s.carried,s.buried,s.mass,peakY,shift,user.v,minSpeed,distance[test],back,push);
  ok&=pass;
  if(dense){
   float stop=user.eye.z,drift=0;
   int guard=0;
   for(int j=0;j<600;j++){
    if(j==480)guard=numEdits;
    travel(1.f/60,0,0,false,false);step();
    drift=mx(drift,ab(user.eye.z-stop));
   }
   int extra=numEdits-guard;
   logline("BELL PLOUGH IDLE commands=%d total=%d moving=%d drift=%.4f",extra,numEdits,Phys::moving,drift);
   ok&=extra==0&&drift<.025f&&ab(user.v)<.01f;
   float startZ=user.eye.z;
   for(int j=0;j<58;j++){travel(1.f/60,-1,0,false,false);step();}
   float reverse=user.eye.z-startZ;
   logline("BELL PLOUGH REVERSE dist=%.3f speed=%.3f disabled=%d",reverse,user.v,int(wheelState.panel.disabled));
   ok&=reverse>3.f&&user.v<-.5f;
   frame(pileCamera,"plough-reverse");
  }
  if(street){
   // Back out of a real collapse and include the powered reverse sweeps in the replay.
   float z=user.eye.z;int before=numEdits;
   for(int j=0;j<90;j++){travel(1.f/60,-1,0,false,false);step();}
   int reversing=0,filtered=0;
   for(int i=before;i<numEdits;i++)if(edits[i].id==-8&&Road::ploughMode(edits[i].mode)==3&&edits[i].d.z>0){
    ++reversing;filtered+=edits[i].mode==7;
   }
   ok&=reversing>0&&user.eye.z-z>5.f&&!wheelState.panel.disabled;
   logline("BELL PUB REVERSE dist=%.3f speed=%.3f health=%.3f disabled=%d sweeps=%d filtered=%d",
    user.eye.z-z,user.v,1-wheelState.panel.wear,int(wheelState.panel.disabled),reversing,filtered);
   U digest=stateHash();int editsBefore=numEdits,frameCount=simTick,parts=Phys::parts.n;
   V eye=user.eye;save();
   check(Save06::verify("native-check.bin",false),"rubble drive save");
   replayStart(true,true);bool began=replay;
   for(int n=0;n<=frameCount+1&&replay;n++){tick();eventCount=0;}
   bool restored=began&&!replay&&simTick==frameCount&&editsBefore==numEdits&&parts==Phys::parts.n&&digest==stateHash()&&len(eye-user.eye)<.001f;
   logline("BELL PLOUGH RESTORE %s before=%08x after=%08x tick=%d/%d commands=%d/%d parts=%d/%d",restored?"PASS":"FAIL",digest,stateHash(),frameCount,simTick,editsBefore,numEdits,parts,Phys::parts.n);
   ok&=restored;
  }
 }
 check(ok,"rubble contacts, lift, stop and restore");
 logline("BELL PLOUGH PASS");
}
