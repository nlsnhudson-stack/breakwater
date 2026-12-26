// Nothing in view may go missing: --map --map-sight. Moves through the town as
// a player would and compares pictures with hidden streets passed over and
// with everything drawn. A third picture shows what differs anyway.
namespace SightQA {
using namespace Live;
static int failed,shots,skipped;static B *with,*without;static double worstShare;
static void grab(B* to){glReadPixels(0,0,W,Ht,0x1908,0x1401,to);}
static int unlike(const B* a,const B* b){int n=0;for(int i=0;i<W*Ht*4;i+=4){int d=0;for(int k=0;k<3;k++){int e=a[i+k]-b[i+k];if(e<0)e=-e;if(e>d)d=e;}n+=d>28;}return n;}
static void plain(Camera c){Sight::enabled=false;render(c,false,0,0);Sight::enabled=true;}
static void keepPicture(const char* name,const B* px){
 B head[18]={0,0,2,0,0,0,0,0,0,0,0,0,B(W),B(W>>8),B(Ht),B(Ht>>8),24,0};B* out=make<B>(W*Ht*3);
 for(int i=0;i<W*Ht;i++){out[i*3]=px[i*4+2];out[i*3+1]=px[i*4+1];out[i*3+2]=px[i*4];}
 H f=openf(name,true);put(f,head,18);put(f,out,W*Ht*3);closef(f);dealloc(out);
}
struct Result {int worst,where,hidden;};
template<class F>static Result pass(const char* name,int frames,bool hiding,F at){
 Result r={};Sight::reset();for(int k=0;k<6;k++){Camera c=at(0);c.tanHalfY=.6f;user.eye=c.eye;plain(c);SwapBuffers(dc);}
 for(int f=0;f<frames;f++){
  Camera c=at(f);c.tanHalfY=.6f;user.eye=c.eye;
  if(hiding){render(c,false,0,0);r.hidden+=Sight::passed;}else plain(c);
  if(f%7!=6){SwapBuffers(dc);continue;}
  grab(with);SwapBuffers(dc);plain(c);grab(without);SwapBuffers(dc);if(hiding)++shots;
  const int d=unlike(with,without);
  if(d>r.worst){r.worst=d;r.where=f;if(hiding&&d>W*Ht/2000){char n[64];sprintf(n,"sight-%s-with.tga",name);keepPicture(n,with);sprintf(n,"sight-%s-without.tga",name);keepPicture(n,without);}}
 }
 return r;
}
// The same way twice: hiding, then not. Anything beyond the second is missing.
template<class F>static void path(const char* name,int frames,F at){
 const Result b=pass(name,frames,false,at),a=pass(name,frames,true,at);
 skipped+=a.hidden;const double share=100.*mx(0,a.worst-b.worst)/(W*Ht);if(share>worstShare)worstShare=share;
 logline("SIGHT %s hidden_a_frame=%d worst=%d pixels at %d, without hiding %d at %d, missing %.3f%%",name,a.hidden/frames,a.worst,a.where,b.worst,b.where,share);
 if(share>.05){logline("SIGHT FAIL %s",name);++failed;}
}
static void run(){
 with=make<B>(W*Ht*4);without=make<B>(W*Ht*4);Sight::late=3;
 user.mode=0;clearWorld();visitStreet();consume();U list[6];const int n=CityQA::buildings(list,opt("--quick")?1:4);
 for(int i=0;i<n;i++){
  V out,p=CityQA::outside(list[i],&out),along{out.z,0,-out.x};char name[32];
  auto turn=[&](float a){return along*cosf(a)+out*sinf(a);};
  sprintf(name,"walk-%d",i);path(name,105,[&](int f){V e=p+along*(f*.09f);return look(e,e+along*10.f+out*2.f);});
  // Sidestepping past corners uncovers the most.
  sprintf(name,"sidestep-%d",i);path(name,105,[&](int f){V e=p+along*(f*.09f);return look(e,e-out*4.f+along*6.f);});
  sprintf(name,"spin-%d",i);path(name,105,[&](int f){return look(p,p+turn(f*.055f)*10.f);});
  sprintf(name,"drive-%d",i);path(name,105,[&](int f){V e=p+out*4.f+along*(f*.36f);return look(e,e+along*10.f);});
  // Up from the pavement over the roofs, as the wings do.
  if(opt("--quick"))continue;
  sprintf(name,"rise-%d",i);path(name,105,[&](int f){V e=p+out*3.f+V{0,f*.28f,0};return look(e,e+along*10.f-out*3.f-V{0,1.5f,0});});
 }
 // Through a hole blown in a house, by day and then by night.
 {
  V out,p=CityQA::outside(list[0],&out),along{out.z,0,-out.x};user.eye=p;execute({simTick,0,p-out*3.2f,-out,3.f},true);
  for(int k=0;k<200;k++){tick();eventCount=0;}
  auto by=[&](int f){V e=p+out*2.f+along*(f*.09f-4.f);return look(e,p-out*6.f);};path("hole",105,by);
  Menu::act(Menu::NIGHT);for(int k=0;k<6;k++){tick();eventCount=0;}path("hole-night",105,by);
  path("walk-night",105,[&](int f){V e=p+along*(f*.09f);return look(e,e+along*10.f+out*2.f);});
 }
 Sight::late=0;
 // What is kept on the graphics card of the country far off must be what stands.
 {
  namespace F=Visibility06::FarBlocks;const V o=streetOrigin,tower=o+V{263,40,60};
  auto wrong=[&](const char* when){int bad=0,seen=0,rows=0;static int upTo[256],roofsTo[256];for(int k=0;k<F::n;k++){auto& b=F::all[k];if(b.dirty)continue;++seen;Draw* out=make<Draw>(b.room+1);Draw* roofs=nullptr;const int n=F::write(b,out,upTo,roofs,roofsTo);bad+=memcmp(upTo,b.upTo,sizeof upTo)||memcmp(roofsTo,b.roofsTo,sizeof roofsTo);rows+=n;dealloc(out);if(roofs)dealloc(roofs);}
   logline("SIGHT far blocks %s: %d of %d looked at, %d rows, %d wrong",when,seen,F::n,rows,bad);failed+=bad;return rows;};
  auto watch=[&](int n){const V e=tower+V{0,160,1100};user.mode=0;user.eye=e;for(int k=0;k<n;k++){tick();eventCount=0;render(look(e,tower),false,0,0);SwapBuffers(dc);}};
  clearWorld();watch(130);const int before=wrong("whole");
  for(int k=0;k<5;k++)execute({simTick,0,tower+V{0,k*14.f-20,0},{0,0,-1},9.f},true);watch(60);const int after=wrong("with a tower blown open");
  clearWorld();watch(130);const int again=wrong("put right");if(after>=before||again!=before){logline("SIGHT far blocks do not follow what is broken");++failed;}
 }
 logline("SIGHT shots=%d worst=%.3f%% %s",shots,worstShare,failed||!skipped?"FAIL":"PASS");
}
}
