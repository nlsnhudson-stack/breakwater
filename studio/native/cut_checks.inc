// Native versions of the Godot material-tests.gd and breach-tests.gd
// fixtures. Geometry is temporary, with actual ungrouped source material
// IDs. Never alter London.bin or its in-memory Box records.
int checkCuts(){
 using namespace Phys;
 int failures=0,checks=0;
 auto check=[&](bool ok,const char* name,int code){
  ++checks;if(!ok){++failures;logline("CUT FAIL %s code=%d",name,code);}
 };
 auto fresh=[](){numEdits=0;replay=false;clearWorld();triggerCost=0;};
 fresh();
 int src[9],n=0;float first[9]={};for(int& j:src)j=-1;
 for(int j=0;j<nbox&&n<9;j++){
  const auto& q=boxes[j];int m=materialOf(j);
  if(U(m)>=9||src[m]>=0||q.group||q.flags&(256|512|2048|4096|16384))continue;
  src[m]=j;++n;
 }
 check(n==9,"all material sources",n);if(n<9)return failures;
 auto pinnedAt=[](V p,float rad){
  for(int i=0;i<bodies.n;i++){
   auto& b=bodies[i];if(b.pinned&&dist2(p,b.p,b.half)<rad*rad)return true;
  }
  return false;
 };
 for(int code=0;code<9;code++){
  fresh();int row=src[code];
  V c{370.f+9*code,1.7f,816},h{.6f,.6f,.6f},eye=c+V{.05f,.05f,1.31f};
  float radius=biteRadius(code),r=radius/biteReach(code);
  Patch::insertSingle(row,c,h,true,-1);removed[row]=2;anchored[row]=1.728f;
  B previous[1728],fill[1728];for(auto& f:previous)f=1;
  float surface=(c.z-h.z)+2*h.z,loss=0;int swings=0;
  for(;swings<9&&surface>c.z-.61f;){
   ++swings;
   V hit{eye.x,eye.y,surface-.31f*radius};
   auto a=Patch::event(hit,{0,0,-3.8f},r,.115f,1);
   Patch::jobs.n=0;
   for(int i=0;i<bodies.n;i++){
    auto& b=bodies[i];if(!b.pinned||dist2(hit,b.p,b.half)>=radius*radius)continue;
    Patch::jobs.add(Patch::request(row,b.p,b.half,hit,affectedRadius(row,r,1),1,false,i,b.first,false));
   }
   Patch::plan();lastDamage={};
   for(int j=0;j<Patch::jobs.n;j++){
    auto& w=Patch::jobs[j];Patch::commit(w,&Patch::leaves[w.first],w.n,a);
   }
   float amount=lastDamage.lostVolume;loss+=amount;
   check(amount>.0004f,"deeper on each blow",code);
   if(swings==1){
    first[code]=amount;
    check(amount<.20736f&&pinnedAt(c,.025f),"shallow first contact",code);
   }
   float next=-1e5f,volumeKept=0,volumeFree=0;
   bool unique=true,aligned=true,stable=true,source=true,small=true;
   for(auto& f:fill)f=0;
   for(int i=0;i<bodies.n;i++){
    auto& b=bodies[i];source&=b.base==row&&b.material==code;
    if(!b.pinned){volumeFree+=8*volume(b.half);small&=len(b.half)<.121f;continue;}
    volumeKept+=8*volume(b.half);
    if(ab(b.p.x-eye.x)<b.half.x&&ab(b.p.y-eye.y)<b.half.y)next=mx(next,b.p.z+b.half.z);
    V lo=(b.p-b.half-(c-h))*10,hi=(b.p+b.half-(c-h))*10;
    int x0=int(gridRound(lo.x)),y0=int(gridRound(lo.y)),z0=int(gridRound(lo.z));
    int x1=int(gridRound(hi.x)),y1=int(gridRound(hi.y)),z1=int(gridRound(hi.z));
    for(int k=0;k<3;k++){
     aligned&=ab(axis(lo,k)-gridRound(axis(lo,k)))<.004f&&ab(axis(hi,k)-gridRound(axis(hi,k)))<.004f;
    }
    for(int z=z0;z<z1;z++)for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
     if(U(x)>=12||U(y)>=12||U(z)>=12){aligned=false;continue;}
     int id=x+12*(y+12*z);unique&=!fill[id];stable&=previous[id]!=0;fill[id]=1;
    }
   }
   int cells=0;bool sides=true;
   for(int i=0;i<1728;i++){
    int x=i%12-6,y=i/12%12-6;if(x*x+y*y>=25&&!fill[i])sides=false;
    cells+=fill[i];previous[i]=fill[i];
   }
   check(unique&&aligned&&stable&&sides,"disjoint aligned monotonic occupancy and intact outer ring",code);
   check(source&&small&&a.pieces>0,"physical fragments retained source and size",code);
   check(ab(volumeKept-cells*.001f)<.00045f&&ab(volumeKept-anchored[row])<.00045f,"solid grid and bearing volume",code);
   check(ab(volumeKept+loss-1.728f)<.00045f&&ab(volumeFree-loss)<.00045f,"solid and detached volume balance",code);
   check(next<surface-.08f,"ray advances through dent",code);
   if(next>=surface-.001f)break;surface=next;
  }
  check(swings>=2&&surface<c.z-.61f,"repeated blows cut through",code);
  // checks04/materials.log, 1.9.3 headless, 14 December 2026.
  constexpr float expected[]={.030f,.080f,.027f,.061f,.014f,.120f,.065f,.051f,.088f};
  constexpr int expectedSwings[]={4,3,4,3,6,3,4,4,3};
  check(ab(first[code]-expected[code])<.0005f&&swings==expectedSwings[code],"1.9.3 first hit volume and swings",code);
  logline("CUT material=%d first_m3=%.5f swings=%d removed_m3=%.5f bodies=%d",code,first[code],swings,loss,bodies.n);
 }
 check(first[4]<first[0]&&first[0]<first[3]&&first[3]<first[5]&&first[6]<first[5],"material resistance",0);
 // Test both wall orientations at the original fixture coordinates. A real metal member
 // spanning the same cut must stop courses from dropping into the opening.
 for(int trial=0;trial<7;trial++){
  fresh();bool bridge=trial==1,cross=trial==2||trial==6,blast=trial<3||trial==4;
  constexpr float xs[]={390,410,430,450,370,713,733};
  float thickness=trial>=5?.74f:.28f;
  V p{xs[trial],2.2f,816},u=cross?V{0,0,1}:V{1,0,0},d=cross?V{1,0,0}:V{0,0,1};
  // The Godot map fixture loads empty space. Isolate the same patch from
  // unrelated London owners. clearWorld restores every row between cases.
  query(p,{6,6,6},[&](int j){removed[j]=1;});
  float radius=trial==4?.52f:blast?2.25f:trial<5?1.86f:1.84f;
  int row=src[3];V center=p+V{0,.8f,0},h=u*7+V{0,3,0}+d*(thickness*.5f);
  int id=Patch::insertSingle(row,center,h,true,-1);removed[row]=2;anchored[row]=8*volume(h);
  if(bridge)Patch::insertSingle(src[4],p+V{0,1.97f,0},u*3+V{0,.115f,0}+d*.19f,true,-1);
  V hit=p+d*(thickness*.5f);auto a=Patch::event(hit,-d*31,radius,1,blast?2:0);
  Patch::jobs.n=0;
  Patch::jobs.add(Patch::request(row,center,h,hit,affectedRadius(row,radius,a.mode),a.mode,a.punch,id,bodies[id].first));
  Patch::plan();auto w=Patch::jobs[0];
  check(Patch::commit(w,Patch::leaves.v,w.n,a),"wall contact",trial);Header::schedule(w,a);
  check(!pinnedAt(p,.089f)&&pinnedAt(p+u*3.91f,.09f)&&pinnedAt(p-u*3.91f,.09f)&&pinnedAt(p+V{0,3.12f,0},.05f),"aperture and jambs",trial);
  float before=anchored[row];Phys::frame=10;stepCuts();
  check(Header::shed==0&&hasCutJobs(),"header delayed",trial);
  Phys::frame=11;stepCuts();float shed=before-anchored[row];
  check(bridge||trial==4?Header::shed==0:(Header::shed>0&&shed>.03f),"beam or narrow span retains header",trial);
  check(pinnedAt(p+u*3.91f,.09f)&&!pinnedAt(p,.025f),"jamb and opening after shock",trial);
  // 1.9.3 breach-tests.gd with the shell and pavement counters logged
  // separately (checks05/Courses/oracle.log). The original total also
  // included craters below the wall on trials 3, 5 and 6.
  constexpr float direct[]={2.937f,2.883f,2.874f,3.583f,.157f,8.741f,8.741f};
  constexpr float masonry[]={.646487f,0,.706650f,.781999f,0,.693521f,.716423f};
  constexpr int courses[]={54,0,54,42,0,29,31};
  check(ab(8*volume(h)-before-direct[trial])<.00051f,"reference immediate breach volume",trial);
  check(ab(shed-masonry[trial])<.00020f&&Header::shed==courses[trial],"reference delayed masonry and strip count",trial);
  double attached=0,loose=0;
  for(int k=0;k<bodies.n;k++)for(int j=bodies[k].first;j>=0;j=parts[j].next){
   if(parts[j].src==row)(bodies[k].pinned?attached:loose)+=8*volume(parts[j].h);
  }
  check(ab(float(attached)-anchored[row])<.001f&&ab(float(attached+loose)-8*volume(h))<.001f,"cut and shed material conserved",trial);
  logline("CUT header trial=%d shed=%d direct_m3=%.5f additional_m3=%.5f",trial,Header::shed,8*volume(h)-before,shed);
 }
 // A breached lintel can fail without any direct cut in the brickwork.
 // These use the 1.9.3 beam_cut dimensions with a pre-existing 2.04 m gap.
 for(int code=0;code<=6;code+=2){
  if(code==2)continue;
  fresh();V p{600.f+code*4.f,2.2f,816.f};
  query(p,{6,6,6},[&](int j){removed[j]=1;});
  int row=src[code],brick=src[3];
  V h{3,.15f,.19f},wall{3,1.5f,.14f};
  removed[row]=removed[brick]=2;anchored[row]=8*volume(h);anchored[brick]=8*volume(wall);
  int beam=Patch::insertSingle(row,p,h,true,-1);
  Patch::insertSingle(brick,p+V{0,1.65f,0},wall,true,-1);
  auto job=Patch::request(row,p,h,p,1.25f,0,false,beam,bodies[beam].first);
  auto event=Patch::event(p,{0,0,-1},1.25f,.5f,0);
  Header::schedule(job,event);Phys::frame=11;stepCuts();
  check(!Header::shed&&pinnedAt(p+V{0,.43f,0},.02f),"unbroken beam holds courses",code);
  V stub{.99f,.15f,.19f};
  Patch::insertSingle(row,p-V{2.01f,0,0},stub,true,beam);
  Patch::insertSingle(row,p+V{2.01f,0,0},stub,true,-1);anchored[row]=16*volume(stub);
  Header::schedule(job,event);Phys::frame=22;stepCuts();
  check(Header::shed>0&&!pinnedAt(p+V{0,.43f,0},.02f),"courses above a missing support drop",code);
  check(pinnedAt(p+V{2,.43f,0},.02f)&&pinnedAt(p+V{-2,.43f,0},.02f)&&pinnedAt(p+V{0,2.5f,0},.02f),
    "both supported sides and high arch remain",code);
  logline("CUT lintel material=%d shed=%d additional_m3=%.5f",code,Header::shed,8*volume(wall)-anchored[brick]);
 }
 // Secondary contact, rotated assembled rubble with two members. The
 // untouched member must keep its exact transform under a local re-cut.
 fresh();
 int row=src[3];
 if(Patch::immune(row))for(int j=0;j<nbox;j++)if(materialOf(j)==3&&!Patch::immune(j)){row=j;break;}
 int id=body(row,false);
 attach(id,{0,0,0},{2,1,.17f},row);
 attach(id,{7,0,0},{.5f,.5f,.5f},row);
 seal(id);
 auto& b=bodies[id];b.p={470,10,816};b.asleep=true;b.yaw=.51f;b.tilt=1.27f;b.pitch=.12f;
 b.r=rotation(b.yaw,b.tilt,b.pitch);b.ext=b.r.extent(b.half);
 V far=world(b,parts[b.first]),hit=b.p+b.r.turn(V{0,0,.17f}-b.center),dir=-b.r.z;
 check(fractureBody(id,hit,dir*24,.68f),"rotated rubble recut",0);
 float total=0;bool untouched=false,open=true,valid=true;
 for(int i=0;i<bodies.n;i++){
  auto& item=bodies[i];
  for(int j=item.first;j>=0;j=parts[j].next){
   auto& q=parts[j];valid&=q.src==row;total+=8*volume(q.h);
   if(i==id){
    untouched|=len(world(item,q)-far)<.0005f;
    open&=dist2({},q.at,q.h)>.01f;
   }
  }
 }
 check(untouched&&open&&valid&&bodies.n>2&&ab(total-3.72f)<.001f,"rubble volume identity and remote member",0);
 fresh();
 logline("CUT CHECKS %d failures=%d",checks,failures);return failures;
}
