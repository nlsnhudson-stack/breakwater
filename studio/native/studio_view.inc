// Persistent, editor-only worker. The simulation is frozen after BellQA::start.
namespace StudioView {
struct Request {
 U code,width,height,light;
 V from,to;float lens;
 U solo,bytes,rig,rows;float floor;U materialBytes,shipBytes;
};
struct Change {U row,op;Box box;U taper;};
static_assert(sizeof(Request)==72 && sizeof(Change)==48);
static bool receive(H channel,void* dst,U bytes){
 auto data=(B*)dst;
 while(bytes){
  U n=0;if(!ReadFile(channel,data,bytes,&n,nullptr)||!n)return false;
  bytes-=n;data+=n;
 }
 return true;
}
#include "studio_rigs.inc"
constexpr int limit=900000;
static Change* overlay;
static U high;
static void rebuild(U owner,const B* base){
 changed=0;
 for(int j=0;j<HighStreet::built;j++){
  int i=streetFirst+j;
  removed[i]=base[j]||overlay[j].op==1||overlay[j].op==2||
             (owner&&boxes[i].group/100!=owner);
 }
 for(U j=0;j<high;j++){
  auto& e=overlay[j];auto& b=e.box;
  if(e.op!=1||(owner&&b.group/100!=owner))continue;
  if(changed>=MAX_DRAW)fail("Studio changes");
  changes[changed++]={b.p,b.s*.5f,facadeInk(b),b.flags|e.taper,0,0};
 }
 Render::StreetLight::reset();Render::LampShadow::reset();
}
static void patchStreet(const Request& cmd,const B* src,const Box* initial){
 if(cmd.bytes%sizeof(Change))fail("Street payload");
 bool paint=false;
 for(U offset=0;offset<cmd.bytes;offset+=sizeof(Change)){
  Change edit=*(const Change*)(src+offset);
  if(edit.row>=limit||edit.op>2)fail("Street row");
  if(high<=edit.row)high=edit.row+1;
  int row=streetFirst+edit.row;
  auto& b=edit.box;
  if(edit.op==1){
   U site=b.group/100-63000u;
   if(site<sizeof(HighStreet::lots)/sizeof(HighStreet::lots[0]))
    b.rgb=HighStreet::finishRow(b,row,HighStreet::lots[site],HighStreet::masonry[site]);
   if(edit.row<U(HighStreet::built)&&!memcmp(&b,initial+edit.row,24)&&
      b.group==initial[edit.row].group&&edit.taper==HighStreet::taper(row)){
    // Keep the original batching and facet order for paint-only changes.
    boxes[row]=b;edit.op=3;paint=true;
   }
  }else if(edit.op==0&&edit.row<U(HighStreet::built)){
   boxes[row]=initial[edit.row];paint=true;
  }
  overlay[edit.row]=edit;
 }
 if(paint){
  bool stream=Stream06::enabled;
  Stream06::enabled=false;Visibility06::StreetPages::trim();Stream06::enabled=stream;
 }
}
static void loop(){
 char pipe[120];
 sprintf(pipe,"\\\\.\\pipe\\bwstudio-%u-%u",U(option("--studio-live=",0)),U(option("--channel=",0)));
 H channel=CreateFileA(pipe,0xc0000000u,0,nullptr,3,128,nullptr);
 if(!valid(channel))fail("Viewport channel");
 BellQA::start();
 B* rgba=nullptr;U capacity=0,lastSolo=0;
 int n=HighStreet::built;
 auto base=make<B>(n);memcpy(base,removed+streetFirst,n);
 auto initial=make<Box>(n);memcpy(initial,boxes+streetFirst,n*sizeof(Box));
 overlay=make<Change>(limit);changes=make<Draw>(MAX_DRAW);
 Request cmd;
 while(receive(channel,&cmd,sizeof cmd)){
  if(!cmd.code)break;
  if(cmd.width<64||cmd.height<64||cmd.width>3840||cmd.height>3840||
    cmd.rig>20||cmd.light>2||cmd.bytes>64*1024*1024||!(cmd.lens>.01f&&cmd.lens<3.f))fail("Viewport parameters");
  if(cmd.shipBytes){
   StudioShip::Profile profile;
   if(cmd.shipBytes!=sizeof profile)fail("Ship profile");
   if(!receive(channel,&profile,sizeof profile))break;
   StudioShip::configure(profile);
  }
  if(cmd.materialBytes){
   using namespace StudioSurface;
   if(cmd.materialBytes>sizeof rows||cmd.materialBytes%sizeof(Entry))fail("Material payload");
   if(!receive(channel,rows,cmd.materialBytes))break;
   count=cmd.materialBytes/sizeof(Entry);
   Render::GPU::uploadSurfaces();
  }
  auto data=cmd.bytes?make<B>(cmd.bytes):nullptr;
  if(data&&!receive(channel,data,cmd.bytes)){dealloc(data);break;}
  if(cmd.rig)patchRig(cmd,data);
  else{
   if(data)patchStreet(cmd,data,initial);
   if(cmd.solo!=lastSolo||data)rebuild(cmd.solo,base);
   lastSolo=cmd.solo;
  }
  dealloc(data);
  pump();if(quitFlag)break;
  if(W!=int(cmd.width)||Ht!=int(cmd.height)){
   SetWindowPos(win,nullptr,0,0,cmd.width,cmd.height,0x16);pump();
   if(W!=int(cmd.width)||Ht!=int(cmd.height))fail("Viewport dimensions");
  }
  Menu::act(cmd.light==2?Menu::NIGHT:cmd.light?Menu::SUNSET:Menu::DAY);
  Camera c=cmd.rig?look(stage+cmd.from,stage+cmd.to):BellQA::view(cmd.from,cmd.to);
  c.tanHalfY=cmd.lens;
  User old=user;user.mode=0;
  if(cmd.solo||cmd.rig)isolated(c,cmd);else render(c,false,0,0);
  user=old;
  U size=4*W*Ht;
  if(size>capacity){dealloc(rgba);rgba=make<B>(size);capacity=size;}
  glReadPixels(0,0,W,Ht,0x1908,0x1401,rgba);
  if(overflowCount||glGetError()||!SwapBuffers(dc))fail("Viewport frame");
  U reply[4]={cmd.code,U(W),U(Ht),U(submitted)};
  if(!put(channel,reply,sizeof reply)||!put(channel,rgba,size))break;
 }
 dealloc(changes);dealloc(overlay);dealloc(initial);dealloc(base);dealloc(rgba);closef(channel);
}
}
