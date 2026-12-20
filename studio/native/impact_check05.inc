// Fixed-step recording of a steep descent and a near-vertical impact.
void diveStart(int model,float slope,float velocity,float bank){
 using namespace Flight;
 numEdits=0;replay=false;clearWorld();Menu::open(Menu::NONE);consume();parkTest(0);
 int old=startMode;startMode=0;spawn(model);startMode=old;
 auto& a=plane;a.park=1;a.bank=bank;a.pitch=slope;
 a.p={-606,43,-1432};a.v=forward(0,slope)*velocity;user.eye=a.p;
}
#include "flight_section_checks.inc"
void impactTrial(){
 if(opt("--air-sections")){airSectionTrial();return;}
 int bad=0;
 for(int id=0;id<10;id++){
  int model=id==0?2:id==1?3:id==2?2:id-3;
  float slope=id==2?-.67f:id==1?-1.44f:-1.57065f;
  diveStart(model,slope,model==0?62.f:109.f,id==2?.52f:0);
  auto& a=Flight::plane;
  if(id==5){a.park=0;a.pitch=-1.415f;a.v=forward(0,a.pitch)*109.f;a.pitchStick=-.14f;}
  auto& m=Flight::fleet[model];float angle=0;int impact=-1;
  for(int k=0;k<=940;k++){
   tick();
   if(eventCount&&opt("--shots"))Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
   if(impact<0&&a.crashed)impact=k;
   if(impact<0)continue;
   int t=k-impact;angle=ab(a.orient().z.y);
   if(t==0||t==10||t==34||t==90||t==205||t==585||t==885){
    float low=1e6f;
    for(int j=0;j<m.n;j++){
     auto& p=m.samples[j];
     if(a.piece[Flight::fragment(a,p)].away||Flight::cutOut(a,p))continue;
     V local=p.p;
     #ifdef IMPACT05
     if(!p.part)local=Flight::deformed(a,local);
     #endif
     low=mn(low,(a.p+a.orient().rotate(local)).y-p.r);
    }
    int moving=0;for(auto& b:a.piece)moving+=b.away==1;
    logline("NOSE test=%d m=%d k=%d dt=%d y=%.3f pitch=%.3f vert=%.4f low=%.3f speed=%.3f spin=%.3f affected=%d cuts=%d tears=%d split=%d parts=%d flying=%d seats=%d ground=%d dig=%d",id,model,k,t,a.p.y,a.pitch,angle,low,len(a.v),len(a.omega),a.impacts,a.perforations,a.tears,a.snapped,a.breaks,moving,a.looseCount,a.grounded,Terrain::strikes);
    if(t==585&&(!a.crashed||angle>.42f||len(a.v)>2||a.breaks<2))bad++;
    if(t==585)for(int k=1;k<Flight::fragmentCount;k++){auto& b=a.piece[k];if(b.away==1)logline("AWAKE case=%d part=%d speed=%.4f turn=%.4f quiet=%d p=%.1f %.1f %.1f",id,k,len(b.v),len(b.omega),b.quiet,b.p.x,b.p.y,b.p.z);}
    if(t!=885&&id<3&&opt("--shots")){
     V aim=a.p+V{0,mx(0,7-a.p.y),0};float range=Flight::length(model)*1.42f;
     auto c=look(aim+V{range*.81f,range*.4f,range*.58f},aim);render(c,false,0,0);
     char name[80];sprintf(name,"dive%d-%d.tga",id,t);targets();capture(name);SwapBuffers(dc);
    }
   }
  }
  if(!a.crashed||angle>.42f||len(a.v)>2||a.breaks<2)bad++;
 }
 logline("DIVE SUMMARY bad=%d",bad);
 #ifdef IMPACT05
 if(bad)fail("impact stability");
 #endif
}
