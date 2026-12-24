// Night lighting under damage. Run with --bell-lights.
namespace BellQA {
static float lightLevel(){
 int stride=(3*W+3)&~3;B* q=make<B>(stride*Ht);glReadPixels(0,0,W,Ht,0x80e0,0x1401,q);
 double sum=0;int n=0;
 for(int y=3;y<Ht;y+=5)for(int x=3;x<W;x+=5){B* p=q+y*stride+x*3;sum+=54*p[2]+183*p[1]+19*p[0];++n;}
 dealloc(q);return float(sum/n/256);
}
static float lightView(V eye,V aim,float lens){
 Camera c=look(eye,aim);c.tanHalfY=lens;
 User prev=user;user.mode=0;render(c,false,0,0);targets();user=prev;
 float v=lightLevel();SwapBuffers(dc);return v;
}
static int lampsNear(V p){
 int n=0;for(int j=0;j<Render::GPU::nearLamps;j++)if(len(Render::GPU::lighting.lamps[2*j].xyz-p)<.7f)++n;
 return n;
}
static void nightSteps(int n){for(int i=0;i<n;i++){tick();eventCount=0;}}
static void lights(){
 start();Menu::act(Menu::NIGHT);Render::weather=0;Render::rain=0;nightSteps(3);
 // Break an indoor lamp the way a tool does. Its light and its glow go.
 int rooms=0;V used[3]={},lastEye{},lastAim{};
 for(int i=streetFirst;i<havenFirstRow&&rooms<3;i++){
  const Box b=boxes[i];
  if(removed[i]||(b.flags&49152u)!=32768u||(b.flags&1024)||b.p.y<2||b.p.y>3.6f||b.s.x*b.s.y*b.s.z<.004f)continue;
  bool close=false;for(int k=0;k<rooms;k++)close|=len(used[k]-b.p)<9;if(close)continue;
  V eye{};float best=0;
  for(int a=0;a<16;a++)for(float d=2;d<3.3f;d+=.6f){
   V e=b.p+V{cosf(a*.3927f)*d,0,sinf(a*.3927f)*d};e.y=1.72f;bool blocked=false;
   query(e,{.12f,.3f,.12f},[&](int r){if(!removed[r])blocked=true;});
   V to=b.p-e,n;float reach=len(to)+.2f;int hit=blocked?-1:ray(e,norm(to),reach,n);
   if(!blocked&&(hit==i||reach>len(to)-.12f)&&d>best){best=d;eye=e;}
  }
  if(!best)continue;
  V aim=b.p;aim.y=1.45f;
  float before=lightView(eye,aim,.72f);int lit=lampsNear(b.p);
  Command c={};c.p=b.p;c.d={0,1,0};c.strength=.42f;execute(c,true);nightSteps(50);
  float after=lightView(eye,aim,.72f);int left=lampsNear(b.p);
  logline("BELL LAMP row=%d lit=%d left=%d before=%.2f after=%.2f",i,lit,left,before,after);
  check(lit>0,"Lamp should light its room");check(!left&&removed[i],"Broken lamp still lights the room");
  check(after<before*.97f,"Room no darker without its lamp");
  used[rooms++]=b.p;lastEye=eye;lastAim=aim;
 }
 check(rooms==3,"Three rooms with lamps");
 check(Render::LampShadow::active>0,"Lamp shadows");
 // Saving and loading keeps the lamps broken and the same windows dark.
 {
  float seen=lightView(lastEye,lastAim,.72f);
  int dark=RoomPower::dims,cutsMade=numEdits;
  save();check(Save06::verify("native-check.bin",false),"Lamp save");
  replayStart(true,true);check(replay,"Lamp save read");
  for(int i=0;i<6000&&replay;i++)nightSteps(1);
  nightSteps(2);Menu::act(Menu::NIGHT);Render::weather=0;Render::rain=0;nightSteps(2);
  float loaded=lightView(lastEye,lastAim,.72f);
  logline("BELL LAMP SAVE hits=%d/%d windows=%d/%d view=%.2f/%.2f",cutsMade,numEdits,dark,RoomPower::dims,seen,loaded);
  for(V p:used)check(!lampsNear(p),"Loaded save relights a broken lamp");
  check(!replay&&cutsMade==numEdits&&dark==RoomPower::dims,"Loaded save lights up broken rooms");
 }
 // Switch off one house. Its windows go dark and its neighbours' do not.
 auto extent=[&](int owner,V& lo,V& hi){
  lo={1e9f,1e9f,1e9f};hi=lo*-1.f;
  for(int k=ownerStart[owner];k<ownerStart[owner+1];k++){
   const Box& b=boxes[ownerRows[k]];V h=b.s*.5f;
   lo={mn(lo.x,b.p.x-h.x),mn(lo.y,b.p.y-h.y),mn(lo.z,b.p.z-h.z)};
   hi={mx(hi.x,b.p.x+h.x),mx(hi.y,b.p.y+h.y),mx(hi.z,b.p.z+h.z)};
  }
 };
 auto front=[&](int owner){
  V lo,hi;extent(owner,lo,hi);V aim=(lo+hi)*.5f,eye=aim;aim.y=3.4f;eye.y=2;
  eye.z=aim.z>streetOrigin.z?lo.z-9:hi.z+9;return lightView(eye,aim,.45f);
 };
 constexpr int house=63003,other=63017;V lo,hi;extent(house,lo,hi);
 float mine=front(house),theirs=front(other);int off=0;
 for(int i=streetFirst;i<havenFirstRow;i++){
  const Box& b=boxes[i];U kind=b.flags&255;V h=b.s*.5f;
  bool lamp=(b.flags&49152u)==32768u||(kind==7&&h.y<.225f&&mx(h.x,h.z)>.605f&&b.p.y>2);
  if(!lamp||removed[i]||(b.flags&1024)||b.p.x<lo.x||b.p.x>hi.x||b.p.z<lo.z-.9f||b.p.z>hi.z+.9f)continue;
  removed[i]=1;RoomPower::lost(i);++off;
 }
 Phys::carvings++;nightSteps(20);
 float mineOff=front(house),theirsOff=front(other);
 logline("BELL HOUSE lamps=%d before=%.2f after=%.2f neighbour=%.2f/%.2f",off,mine,mineOff,theirs,theirsOff);
 check(off>3&&mineOff<mine*.95f,"House windows stay lit without power");
 check(ab(theirsOff-theirs)<theirs*.03f,"Another house lost its lights");
 // Finishes travel in the paint of the blocks. Grass keeps to open ground.
 int kinds[8]={};
 for(int i=streetFirst;i<havenFirstRow;i++){U m=boxes[i].flags&255;if(m==0||m==6||m==7)++kinds[(boxes[i].rgb>>28)&7];}
 logline("BELL FINISH fabric=%d carpet=%d plaster=%d leather=%d enamel=%d",kinds[1],kinds[2],kinds[4],kinds[6],kinds[7]);
 check(kinds[1]>1000&&kinds[2]>300&&kinds[4]>300&&kinds[7]>300,"Street finishes");
 lightView(streetOrigin+V{0,1.2f,-70},streetOrigin+V{0,.3f,-80},.6f);int field=Terrain::visibleGrasses;
 lightView(streetOrigin+V{0,9,-14},streetOrigin+V{0,0,-60},.6f);int road=0;
 for(auto& tier:Terrain::roots)for(int i=0;i<tier.n;i++){
  V p=tier[i].p-streetOrigin;bool carriageway=ab(p.x)<4&&p.z<4&&p.z>-68;
  if(!carriageway)continue;
  if(++road<4)logline("BELL GRASS ON ROAD x=%.2f y=%.2f z=%.2f",p.x,p.y,p.z);
 }
 logline("BELL GRASS field=%d road=%d",field,road);
 check(field>400&&road==0,"Grass on open ground only");
 // A fresh street has all its lights again.
 numEdits=0;replay=false;clearWorld();visitStreet();consume();
 Menu::act(Menu::NIGHT);Render::weather=0;Render::rain=0;nightSteps(3);float again=front(house);
 logline("BELL HOUSE restored=%.2f",again);
 check(!RoomPower::dims&&ab(again-mine)<mine*.03f,"Reset leaves windows dark");
 logline("BELL LIGHTS PASS");
}
}
