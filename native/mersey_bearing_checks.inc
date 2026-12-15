// Private --test --haven-partial probe. The left end of the parade is
// exposed. Make the edits through the normal journal, never by toggling
// source rows. The right corner and the next shop are the controls.
namespace HavenBearingQA {
using HighStreet::Haven::sample;
using BellQA::check;
struct Upper {
 int intact,partial,gone,posts,postsIntact,farPosts,farIntact;
 int loose,moving,resting;
 float largest;
 double original,left;
};
static Upper upper(int id,HighStreet::F front){
 Upper s{};
 for(int k=ownerStart[id];k<ownerStart[id+1];k++){
  int row=ownerRows[k];const auto& b=boxes[row];
  if(!(b.group%100)||(b.flags&Phys::Structure::fixedFlags))continue;
  float volume=Phys::volume(b.s);
  s.original+=volume;
  s.left+=removed[row]?Phys::anchored[row]:volume;
  if(!removed[row])++s.intact;else if(removed[row]==2)++s.partial;else ++s.gone;
  if(!(b.flags&HighStreet::post))continue;
  ++s.posts;s.postsIntact+=!removed[row];
  V p=b.p-front.o;
  if(p.x*front.dx+p.z*front.dz>2.f){
   ++s.farPosts;s.farIntact+=!removed[row];
  }
 }
 for(int i=0;i<Phys::bodies.n;i++){
  const auto& b=Phys::bodies[i];
  if(b.owner!=id||!b.story||b.pinned)continue;
  ++s.loose;if(b.asleep)++s.resting;else ++s.moving;
  s.largest=mx(s.largest,2*Phys::longest(b.half));
 }
 return s;
}
static int changed(int id,U required=0,U mask=0){
 int n=0;
 for(int i=ownerStart[id];i<ownerStart[id+1];i++){
  int row=ownerRows[i];
  n+=removed[row]&&((boxes[row].flags&(required|mask))==required);
 }
 return n;
}
// Log the actual offline mixer's acceptance times, including its cooldowns.
struct Mix {
 int tickCount,peak,counts[4],first[4],last[4];
 void advance(Camera view,int n){
  for(int i=0;i<n;i++){
   tick();
   if(eventCount>peak)peak=eventCount;
   Audio::reelTick(view,events,eventCount);
   for(int k=0;k<4;k++){
    int count=Audio::Mixer::accepted[Audio::BearingCrack+k];
    if(count==counts[k])continue;
    last[k]=tickCount*1000/60;
    if(!counts[k])first[k]=last[k];
    counts[k]=count;
   }
   ++tickCount;
   Render::GPU::impacts(events,eventCount,drawTime());
   eventCount=0;
  }
 }
};
static void verify(){
 check(isTest&&opt("--test"),"Kingshaven partial test only");
 if(split)toggleSplit();
 Menu::act(Menu::HAVEN);Menu::act(Menu::DAY);
 const auto site=sample[HighStreet::MerseyKit::Local];
 int id=site.owner,next=sample[HighStreet::MerseyKit::Greggs].owner;
 check(id>=70000&&id<94000&&next==id+1,"pub and neighbouring bakery");
 const auto plan=HighStreet::MerseyKit::plot(HighStreet::MerseyKit::Local,id,true);
 const float r=plan.half();
 auto f=site.f.sub(0,0,plan.setback());
 numEdits=0;replay=false;clearWorld();havenTravel(HighStreet::MerseyKit::Local);
 tick();eventCount=0;Phys::blend=1;
 check(merseyMode&&streetMode&&!changed(id)&&!changed(next),"undamaged parade");
 auto view=look(f.at(-r-4.18f,3.718f,-11.424f),f.at(-.846f,3.52f,1.321f));
 view.tanHalfY=.548f;
 BellQA::frame(view,"partial-before");
 Mix mix{};
 check(Audio::beginReel(22+42+438),"offline bearing cue reel");
 const auto initial=upper(id,f);
 auto& damage=Phys::StreetBreak::owners[id-Phys::StreetBreak::firstOwner];
 check(initial.posts&&initial.farPosts&&initial.intact&&!initial.loose&&!damage.waves,
       "standing upper pub and opposing corner");
 // A direct strike in the centre of a real pane does not cut the stone
 // piers. Hold longer than the eight-tick bearing delay before checking.
 float glassX=-(1.335f+(r-1.895f)*.5f);
 int pane=execute({simTick,0,f.at(glassX,1.43f,.126f),f.at(0,.1f,5.8f)-f.o,.495f,.5f,0},true);
 mix.advance(view,22);
 auto stable=upper(id,f);
 int touched=changed(id),posts=changed(id,HighStreet::post),glass=changed(id,HighStreet::pane,255);
 logline("HAVEN CONTROL owner=%d hits=%d panes_changed=%d changed=%d lost_posts=%d upper_intact=%d upper_loose=%d checks=%d waves=%d",
         id,pane,glass,touched,posts,stable.intact,stable.loose,damage.checks,damage.waves);
 check(pane&&glass&&!posts&&!damage.waves&&!stable.loose&&stable.intact==initial.intact&&!changed(next),
       "window damage leaves both buildings supported");
 BellQA::frame(view,"partial-control");
 // Cut across the outside pier, then the adjacent length of the return.
 // Upper damage must follow the support inspection, not the edit radius.
 int face=execute({simTick,0,f.at(-r+.728f,1.347f,.563f),f.at(.12f,.3f,8)-f.o,1.94f,.7f,0},true);
 int side=execute({simTick,0,f.at(-r+.187f,1.421f,2.932f),f.at(7,.08f,0)-f.o,1.62f,.64f,0},true);
 int cutPosts=changed(id,HighStreet::post);
 auto pending=upper(id,f);
 check(face&&side&&cutPosts&&damage.due&&!damage.waves&&pending.intact==initial.intact&&!pending.loose,
       "bearing damage precedes upper release");
 mix.advance(view,42);
 auto falling=upper(id,f);
 BellQA::frame(view,"partial-during");
 logline("HAVEN LOCAL owner=%d face_hits=%d side_hits=%d cut_posts=%d checks=%d waves=%d standing=%d failed=%d upper_intact=%d upper_moving=%d upper_resting=%d max_m=%.4f",
         id,face,side,cutPosts,damage.checks,damage.waves,damage.standing,damage.broken,
         falling.intact,falling.moving,falling.resting,falling.largest);
 check(damage.checks&&damage.waves&&damage.standing&&damage.broken&&falling.moving&&falling.intact,
       "local upper failure and surviving spans");
 mix.advance(view,438);
 using namespace Phys::StreetBreak;
 const char* file=plainTransition?"Bell-partial-plain.wav":"Bell-partial.wav";
 check(Audio::endReel(file),"bearing audio recording and levels");
 logline("HAVEN TRANSITION file=%s plain=%d extra_dust=%d extra_shear=%d peak_events=%d capacity=%d crack_ms=%d shear_ms=%d last_shear_ms=%d rush_ms=%d last_settle_ms=%d mixed_shear=%d mixed_gravel=%d",
         file,int(plainTransition),seamDust,seamSounds,mix.peak,MAX_EVENTS,mix.first[0],mix.first[1],mix.last[1],
         mix.first[2],mix.last[3],mix.counts[1],mix.counts[3]);
 check(mix.peak<MAX_EVENTS&&mix.counts[0]&&mix.first[0]<mix.first[1]&&mix.first[1]<mix.first[2]&&
       mix.last[3]>mix.last[1]&&mix.counts[1]>seamSounds,"ordered support, fall and settlement cues");
 check(plainTransition?(!seamDust&&!seamSounds):(seamDust==3&&seamSounds==1),"localised pressure and joint release");
 auto result=upper(id,f);
 BellQA::frame(view,"partial-after");
 auto rubble=look(f.at(-r-2.917f,1.631f,-4.627f),f.at(-r+.934f,1.326f,1.204f));
 rubble.tanHalfY=.578f;
 BellQA::frame(rubble,"partial-rubble");
 int neighbour=changed(next);
 double retained=result.original?result.left/result.original:0;
 logline("HAVEN PARTIAL owner=%d upper_rows=%d intact=%d split=%d gone=%d upper_posts=%d posts_intact=%d far_posts=%d far_intact=%d intact_pct=%.3f released_upper=%d settled_upper=%d moving_upper=%d next=%d next_changed=%d highest=%d max_release_m=%.4f max_upper_m=%.4f detail=%d raw=%d digest=%08x",
         id,initial.intact,result.intact,result.partial,result.gone,result.posts,result.postsIntact,
         result.farPosts,result.farIntact,retained*100,result.loose,result.resting,result.moving,
         next,neighbour,damage.highest,damage.largest,result.largest,Phys::StreetBreak::detailed,
         int(Phys::StreetBreak::rawRubble),Phys::digest());
 check(result.intact+result.partial+result.gone==initial.intact&&result.intact&&result.gone&&result.resting&&
       result.postsIntact<initial.posts&&result.resting>result.moving,
       "mixed surviving and settled upper rows");
 check(retained>.2&&retained<.999&&result.farIntact==initial.farPosts&&!neighbour,
       "opposite corner and adjacent shop preserved");
 check(damage.highest>0&&damage.largest<=2.13f&&mx(falling.largest,result.largest)<=2.13f,
       "bounded upper fragments");
 check(Phys::StreetBreak::report(id),"Kingshaven load-bearing report");
 logline("HAVEN PARTIAL PASS");
}
}
static void havenBearingChecks(){HavenBearingQA::verify();}
