// The small lookup for one spot (Patches, city.inc) has to give what the long way
// gives, row for row and in the same order: --map-patches
namespace PatchQA {
static U seed_=1;static float some(){seed_=Phys::mix(seed_+0x9e3779b9u);return float(seed_&0xffffffu)/16777216.f;}
struct Ask {V p,h;};
static U sum(const Ask& a,int& n){U k=2166136261u;query(a.p,a.h,[&](int r){k=(k^U(r))*16777619u;++n;});return k;}
// The rails of a page are listed once (pageTrack, track.inc). Along the lines and away
// from them, before and after some have been torn up, the list gives what the page does.
static void rails(){
 int asked=0,found=0,wrong=0,torn=0,strips=0;
 auto both=[&](V p,float r){U a=1,b=1;int n=0;Terrain::eachStrip(p,r,[&](int row){if(const int k=Terrain::trackPart(row)){a=(a^U(row*4+k))*16777619u;++n;}});Terrain::eachTrack(p,r,[&](int row,int k){b=(b^U(row*4+k))*16777619u;});++asked;found+=n;wrong+=a!=b;};
 static V at[4000];int n=0;for(int row=0;row<nbox;row++)if(Terrain::trackKind(row)&&strips++%37==0&&n<4000)at[n++]=boxes[row].p;
 for(int turn=0;turn<2;turn++){for(int i=0;i<n;i++)both(at[i]+V{(some()-.5f)*8,(some()-.5f)*4,(some()-.5f)*8},1+some()*9);
  if(!turn)for(int i=0;i<n&&torn<40;i+=n/40+1)torn+=Terrain::tear(at[i],2.f,1.f)>0;}
 for(int i=0;i<2000;i++)both(boxes[1+int(some()*float(nbox-2))].p,6);
 logline("RAILS strips=%d asked=%d found=%d torn=%d wrong=%d",strips,asked,found,torn,wrong);
 if(wrong||!found||!torn)fail("FAIL The list of rails differs from the page");
}
static void run(){
 constexpr int many=60000;static Ask ask[many];static U was[many];
 for(int i=0;i<many;i++){
  // By something that stands somewhere, now and then just over the side of a square.
  const Box b=boxes[1+int(some()*float(nbox-2))];V p=b.p+V{(some()-.5f)*3,(some()-.2f)*3,(some()-.5f)*3};
  if(i%9==0)p.x=fl(p.x/12.f)*12.f+(some()-.5f)*.3f;if(i%11==0)p.z=fl(p.z/12.f)*12.f+(some()-.5f)*.3f;
  const float w=i%5==0?.5f:i%2?.2f:.001f;ask[i]={p,{w,i%7==0?26.f:i%3?.66f:1.f,w}};
 }
 int slow=0,fast=0,wrong=0;Patches::off=true;double t=now();for(int i=0;i<many;i++)was[i]=sum(ask[i],slow);const double a=now()-t;
 Patches::off=false;t=now();for(int i=0;i<many;i++)if(sum(ask[i],fast)!=was[i])++wrong;const double b=now()-t;
 t=now();for(int i=0;i<many;i++){int n=0;if(sum(ask[i],n)!=was[i])++wrong;}const double c=now()-t;
 t=now();for(int i=0;i<many;i++){int n=0;if(sum(ask[i],n)!=was[i])++wrong;}const double e=now()-t,mb=Patches::used*4/1048576.;
 // Many at once, from nothing, as the workers ask.
 Patches::full=true;Patches::tidy();static int bad[many];parallel(many,16,[](int from,int to){for(int i=from;i<to;i++){int n=0;bad[i]=sum(ask[i],n)!=was[i];}});for(int k:bad)wrong+=k;
 // And with no room left for more lists.
 Patches::full=true;Patches::tidy();Patches::used=Patches::room-4000;for(int i=0;i<many/4;i++){int n=0;if(sum(ask[i],n)!=was[i])++wrong;}const bool filled=Patches::full;Patches::used=0;
 logline("PATCHES asks=%d rows=%d and %d wrong=%d long %.2f us first %.2f us second %.2f us after %.2f us MB=%.1f filled=%d",many,slow,fast,wrong,1e6*a/many,1e6*b/many,1e6*c/many,1e6*e/many,mb,int(filled));
 if(wrong||slow!=fast||!filled)fail("FAIL The small lookup differs from the long way");
 rails();
}
}
