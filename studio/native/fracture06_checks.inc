// Isolated --test --fracture06. Synthetic coupons use real material IDs
// high over London. The final case cuts and replays a real estate member.
int fractureChecks06(){
 using namespace Phys;
 int failed=0,passed=0;
 auto check=[&](bool ok,const char* label){
  if(ok)++passed;else ++failed;
  logline("FRACTURE06 %s %s",ok?"PASS":"FAIL",label);
 };
 auto fresh=[](){numEdits=0;replay=false;clearWorld();triggerCost=0;};
 auto advance=[](int ticks){
  while(ticks--){eventCount=0;Phys::tick(1.f/60);++simTick;}
 };
 auto solid=[](int row,V point){
  for(int i=0;i<bodies.n;i++){
   auto& b=bodies[i];
   if(b.pinned&&b.base==row&&dist2(point,b.p,b.half)<1.e-7f)return true;
  }
  return false;
 };
 fresh();
 int sample[9]={},need=6;
 for(int row=1;row<nbox&&need;row++){
  int m=materialOf(row);
  if(m!=0&&(m<3||m>7))continue;
  if(sample[m]||boxes[row].flags&(256|512|2048|4096|16384)||Patch::immune(row))continue;
  sample[m]=row;--need;
 }
 check(!need,"found concrete, brick, steel, glass, timber and fittings");
 if(need)return failed;
 float resistance[9]={},amount[9]={};
 for(int m=0;m<8;m++){
  int row=sample[m];if(!row)continue;
  fresh();
  V u=m&1?V{0,0,-1}:V{1,0,0},d=m&1?V{1,0,0}:V{0,0,1};
  V c{2086.83f,610.015f,-1745.1f},h=mag(u)*3.f+d*.27f+V{0,1.6f,0};
  Patch::insertSingle(row,c,h,true,-1);removed[row]=2;anchored[row]=8*volume(h);updateCounts();
  V p=c+d*.269f;
  int miss=Phys::impact(p+d*.36f,.23f,u*162,.8f,4);
  check(!miss&&!lastDamage.work&&bodies.n==1,"parallel near miss leaves surface intact");
  int first=Phys::impact(p,.23f,u*162,.8f,4);
  float work=lastDamage.work;
  amount[m]=lastDamage.lostVolume;resistance[m]=work/mx(.00001f,amount[m]);
  int opened=0,back=0;
  for(int j=-12;j<=12;j++){
   V station=c+u*(.11f*j);
   opened+=!solid(row,station+d*.24f);
   back+=solid(row,station-d*.24f);
  }
  double fixed=0,free=0;int ejected=0;
  for(int i=0;i<bodies.n;i++){
   const auto& b=bodies[i];
   for(int k=b.first;k>=0;k=parts[k].next)if(parts[k].src==row){
    (b.pinned?fixed:free)+=8*volume(parts[k].h);
    ejected+=!b.pinned&&dot(b.v,u)>0;
   }
  }
  check(first>0&&work>0&&opened==25&&back==25&&ejected>0,"continuous surface gouge with material behind and directional ejecta");
  check(ab(float(fixed+free)-8*volume(h))<.002f&&ab(float(fixed)-anchored[row])<.002f,"all source volume remains in standing or physical pieces");
  Phys::impact(p,.23f,-u*162,.8f,4);
  float repeat=lastDamage.work;
  check(repeat<.002f*work,"no double charge on reverse pass along the same groove");
  Phys::impact(p+u*1.98f-d*.02f,.20f,u*78,.67f,4);
  check(lastDamage.work>.0005f&&!solid(row,p+u*2.39f-d*.025f),"next step extends the gouge through surviving material");
  logline("FRACTURE06 material=%d volume=%.6f work=%.6f rate=%.4f reverse=%.6f open=%d back=%d ejected=%d pieces=%d",
   m,amount[m],work,resistance[m],repeat,opened,back,ejected,parts.n);
 }
 check(amount[5]>amount[3]&&amount[3]>amount[4]&&resistance[5]<resistance[3]&&resistance[3]<resistance[4]&&
       hardnessForFlags(256|4)>3*resistance[4],"glass opens wider while steel and carrying members resist");
 fresh();
 // A rotated assembly can be torn again in its own rest coordinates.
 int row=sample[0],id=Patch::insertSingle(row,{},{2,2,.19f},false,-1);
 auto& panel=bodies[id];panel.p=panel.prev={-870,605,1418};
 panel.yaw=.63f;panel.pitch=.47f;panel.tilt=-.75f;
 auto orient=panel.r=rotation(panel.yaw,panel.tilt,panel.pitch);
 panel.ext=orient.extent(panel.half);panel.asleep=true;
 updateCounts();V start=panel.p;
 Phys::impact(start,.24f,orient.turn({114,85,0}),.5f,4);
 int through=0;
 for(int j=-8;j<=8;++j){
  bool retained=false;V at=V{114,85,0}*(j/1080.f);
  for(int k=bodies[id].first;k>=0;k=parts[k].next)
   retained|=dist2(at,parts[k].at,parts[k].h)<.0001f;
  through+=!retained;
 }
 check(lastDamage.work>.02f&&through==17&&bodies.n>1,"diagonal sweep removes the full track in a falling rotated plate");
 fresh();
 constexpr int owner=10749;
 int post=-1;
 for(int k=ownerStart[owner];k<ownerStart[owner+1];++k){
  int r=ownerRows[k];const auto& b=boxes[r];
  if(b.group==owner*100&&(b.flags&256)&&!Patch::immune(r)){post=r;break;}
 }
 check(post>=0,"real London support selected");
 if(post<0)return failed;
 V at=boxes[post].p;
 int slices=execute({simTick,0,at,{157,0,0},.285f,.71f,4},true);
 check(slices>0&&removed[post]&&lastDamage.posts&&lastDamage.work>0,"command transfers load into real support");
 advance(18);
 U expectedHash=Phys::digest();
 auto* floor0=Structure::find(owner,0);
 check(floor0&&floor0->wear>0&&!floor0->shed,"isolated support wound leaves bridged areas standing");
 replayStart(false,true);
 for(int j=0;j<18;j++){replayCommands();advance(1);}
 replayCommands();
 check(!replay&&expectedHash==Phys::digest(),"replay reproduces an estate gouge and moving chips");
 fresh();
 logline("FRACTURE06 SUMMARY passed=%d failed=%d",passed,failed);
 return failed;
}
