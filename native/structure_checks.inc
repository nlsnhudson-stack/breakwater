// Exercise a real London tower through the same impact path as player edits.
// No whole-owner test command participates in any of these checks.
int checkStructure(){
 namespace S=Phys::Structure;
 int passed=0,failed=0;
 auto check=[&](bool good,const char* label){
  if(good)++passed;else ++failed;
  logline("STRUCTURE %s %s",good?"PASS":"FAIL",label);
 };
 auto fresh=[](){numEdits=0;replay=false;clearWorld();triggerCost=0;};
 auto advance=[](int n){
  for(int i=0;i<n;i++){eventCount=0;Phys::tick(1.f/60);++simTick;}
 };
 fresh();
 constexpr int id=10749;
 V near[16],far[16];int a=0,b=0,highest=0;
 for(int k=ownerStart[id];k<ownerStart[id+1];k++){
  const Box& x=boxes[ownerRows[k]];
  if((x.flags&S::fixedFlags)||!(x.flags&256))continue;
  if(int(x.group%100)>highest)highest=x.group%100;
  if(x.group%100)continue;
  if(x.p.z<1332&&a<16)near[a++]=x.p;
  if(x.p.z>=1332&&b<16)far[b++]=x.p;
 }
 check(a==4&&b==4&&highest>=10,"loaded eight attributed ground posts and upper storeys");
 if(!a||!b){fresh();return failed+1;}
 auto strike=[](V p){return execute({simTick,0,p,{0,0,1},.83f},true);};
 int hits=strike(near[0]);advance(8);
 S::Floor* f=S::find(id,0);
 int weak=0;float left=0,minStrength=1;
 if(f)for(int j=f->first;j>=0;j=S::posts[j].next){
  const auto& post=S::posts[j];
  if(post.strength<.44f){
   ++weak;minStrength=mn(minStrength,post.strength);
   left=Phys::anchored[post.row]/Phys::volume(boxes[post.row].s);
  }
 }
 logline("STRUCTURE single hits=%d weak=%d remaining=%.4f strength=%.5f inspections=%d",hits,weak,left,minStrength,S::inspections);
 check(hits>0&&weak==1&&left>.40f&&minStrength<.1f,"narrow severance leaves two stumps, no load through their air gap");
 check(f&&f->shed==0&&!Phys::towers&&S::inspections,"one missing support is bridged");
 for(int j=1;j<a;j++)hits+=strike(near[j]);
 advance(7);
 check(Phys::queuedStructure()&&!Phys::towers,"linked blows coalesce before the deferred inspection");
 advance(1);
 f=S::find(id,0);auto* top=S::find(id,highest);
 V lean=Phys::fronts.n?Phys::fronts[0].lean:V{};
 int pinned=0,moving=0;double source=0,active=0;
 for(int j=ownerStart[id];j<ownerStart[id+1];j++){
  int row=ownerRows[j];if(removed[row])source+=Phys::volume(boxes[row].s);
 }
 for(int i=0;i<Phys::bodies.n;i++){
  auto& body=Phys::bodies[i];
  if(body.owner!=id)continue;
  for(int k=body.first;k>=0;k=Phys::parts[k].next)active+=Phys::volume(Phys::parts[k].h)*8;
  if(body.story==highest&&body.core&&body.p.y<body.center.y)++moving;
  if(body.pinned)++pinned;
 }
 logline("STRUCTURE partial hits=%d mask=%d/%d upper=%d lean=(%.4f %.4f) movingTop=%d pinned=%d source=%.5f accounted=%.5f strips=%d teeth=%d lanes=%d pieces=%d",
  hits,f?f->shed:0,f?f->all:0,top?top->shed:0,lean.x,lean.z,moving,pinned,source,active,S::plates,S::teeth,S::lanes,S::shards);
 check(f&&f->shed==73&&top&&top->shed==73&&Phys::towers==1,"failed row propagates, supported side remains standing");
 check(moving&&lean.z<-.85f&&ab(lean.x)<.3f,"upper sections begin moving toward the missing row");
 check(S::plates&&S::lanes>highest&&S::shards>500&&pinned,"fracture follows the bay and cladding seams while retaining ledges");
 check(source>0&&ab(float(source-active))<.00015f*source,"moving and pinned parts conserve the source volume");
 advance(9);
 int holds=0;
 for(int j=0;j<b;j++){
  bool found=false;
  query(far[j],{.025f,.025f,.025f},[&](int r){if((boxes[r].flags&256)&&boxes[r].group==id*100)found=true;});
  holds+=found;
 }
 check(holds==b,"all far-side posts remain original static collision");
 for(int j=0;j<b;j++)hits+=strike(far[j]);
 advance(8);f=S::find(id,0);top=S::find(id,highest);
 check(f&&top&&f->shed==f->all&&top->shed==top->all&&S::waves>=2,"loss of the remaining supports releases the rest");
 logline("STRUCTURE final hits=%d waves=%d parts=%d moving=%d queued=%d",hits,S::waves,Phys::pieces,Phys::moving,Phys::queuedStructure());
 U expectedHash=Phys::digest();int duration=simTick;
 replayStart(false,true);
 for(int i=0;i<duration;i++){replayCommands();advance(1);}
 replayCommands();f=S::find(id,0);
 check(!replay&&f&&f->shed==f->all&&Phys::digest()==expectedHash,"edit replay reproduces progressive support failure and motion");
 fresh();
 logline("STRUCTURE CHECKS passed=%d failed=%d",passed,failed);
 return failed;
}

