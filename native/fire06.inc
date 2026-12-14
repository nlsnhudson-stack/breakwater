// Smoke/fire spread with material flammability (item 4).
// Persistent burning cells keyed to city rows: ignited by high-energy /
// metal-spark impact puffs landing on flammable material, spreading to
// neighbouring rows by flammability and distance, consuming fuel by
// volume, then leaving the row charred (no re-ignition this session).
// Smoke is the renderer's soot puff (mat 257); flame is a visual-only
// orange puff, so neither feeds back into impact audio. Fire state is
// written into the save (see game.inc) and restored after replay, and
// re-simulates deterministically during an in-memory replay because
// ignition/spread decisions hash (row, tick bucket), never wall time.
// Boxes are not removed by burning: structural failure stays with the
// physics/carve systems, so fire cannot silently break replay hashes.
// Menu toggle: Fire06::enabled (default on).
#pragma once
namespace Fire06 {
static bool enabled=true;
constexpr int MAX_CELLS=384,MAX_CHARRED=1024;
struct Cell {int row;float fuel,heat,age,phase;};
static Cell cells[MAX_CELLS];static int nCells;
static int charred[MAX_CHARRED];static int nCharred;
static Cell pending[MAX_CELLS];static int nPending=-1; // -1: none loaded
static U scannedEvents;static float reactCooldown,cueCooldown;
static int ignitions,spreadIgnitions,burnouts;
static float hash01(U a,U b){
 U h=a*2654435761u^b*2246822519u;h^=h>>15;h*=3266489917u;h^=h>>13;
 return float(h>>8)*(1.f/16777216.f);
}
// 0 = will not burn. Wood/fabric/vegetation carry fire; brick/stone/
// metal only smoulder at the margins; glass and permanent never burn.
static float flammability(const Box& b){
 U f=b.flags,mat=f&255;
 if((f&4096)||(f&16384)||mat==5)return 0.f;
 float base=mat==6?1.f:mat==7?1.25f:mat==8?.9f:mat==2?.14f:
            mat==4?.1f:mat==3?.05f:mat==1?.04f:.03f;
 if(f&2048)base=mx(base,.95f);          // vegetation dressing
 if(f&512)base*=1.35f;                  // room contents
 if(f&1024)base*=.8f;                   // street clutter, exposed
 if(f&256)base*=.35f;                   // structural post, dense timber
 return base;
}
static bool isCharred(int row){
 for(int i=0;i<nCharred;i++)if(charred[i]==row)return true;
 return false;
}
static bool ignite(int row,float heat,bool spread){
 if(row<0||row>=nbox||removed[row]||isCharred(row))return false;
 const Box& b=boxes[row];
 float flam=flammability(b);
 if(flam<.25f)return false;
 for(int i=0;i<nCells;i++)if(cells[i].row==row){
  cells[i].heat=mx(cells[i].heat,heat);return false;
 }
 if(nCells>=MAX_CELLS)return false;
 float volume=b.s.x*b.s.y*b.s.z;
 Cell& c=cells[nCells++];
 c.row=row;c.heat=clamp(heat,0.f,1.f);c.age=0;
 c.fuel=clamp(volume,.15f,26.f)*flam;   // burn time scale, seconds-ish
 c.phase=hash01(U(row),77u);
 ++ignitions;if(spread)++spreadIgnitions;
 return true;
}
static void reset(){
 nCells=nCharred=0;scannedEvents=0;reactCooldown=cueCooldown=0;
 ignitions=spreadIgnitions=burnouts=0;
}
static void clearPending(){nPending=-1;}
static void applyPending(){
 if(nPending<0)return;
 nCells=nPending;
 for(int i=0;i<nCells;i++)cells[i]=pending[i];
 nPending=-1;
}
// Ignition from fresh impact puffs only (watermark on totalEvents, so a
// puff is considered once however many ticks run before the next frame).
static void scanImpacts(int tick){
 U fresh=totalEvents-scannedEvents;
 scannedEvents=totalEvents;
 if(!fresh||!enabled)return;
 int start=eventCount-int(fresh<32768?fresh:32768);
 if(start<0)start=0;
 int queries=0;
 for(int i=start;i<eventCount&&queries<28;i++){
  const Puff& e=events[i];
  U mat=e.mat&255u;
  if(e.mat==257u||(e.mat&PuffVisualOnly))continue;   // smoke/flame/dust-only
  bool spark=mat==4&&e.strength>.34f;
  if(!spark&&e.strength<.62f)continue;
  ++queries;
  int best=-1;float bestScore=0;
  query(e.p,{2.3f,2.3f,2.3f},[&](int row){
   if(removed[row])return;
   float flam=flammability(boxes[row]);
   if(flam<.25f)return;
   float d=len(boxes[row].p-e.p);
   float score=flam/(1.f+d);
   if(score>bestScore){bestScore=score;best=row;}
  });
  if(best<0)continue;
  float chance=(spark?.5f:.34f)*flammability(boxes[best])*e.strength;
  if(hash01(U(best),U(tick>>2))<chance&&ignite(best,.45f+.5f*e.strength,false)){
   if(reactCooldown<=0){Actors::react(e.p,20.f);reactCooldown=1.f;}
  }
 }
}
static void step(float dt,int tick){
 if(!enabled){nCells=0;scannedEvents=totalEvents;return;}
 scanImpacts(tick);
 reactCooldown-=dt;cueCooldown-=dt;
 float rain=clamp(Render::rain,0.f,1.f);
 float damp=1.f-.55f*rain;
 int spreadBudget=10;
 for(int i=0;i<nCells;){
  Cell& c=cells[i];
  if(c.row<0||c.row>=nbox||removed[c.row]){cells[i]=cells[--nCells];continue;}
  const Box& b=boxes[c.row];
  float flam=flammability(b);
  c.age+=dt;
  c.heat=clamp(c.heat+dt*.24f*damp,0.f,1.f);
  float intensity=flam*c.heat*damp;
  c.fuel-=dt*(.35f+.85f*intensity);
  if(c.fuel<=0){
   if(nCharred<MAX_CHARRED)charred[nCharred++]=c.row;
   ++burnouts;cells[i]=cells[--nCells];continue;
  }
  // Smoke plume + flame licks, phase-staggered per cell so a street of
  // fires does not emit in lockstep. Rate scales with intensity.
  c.phase+=dt*(1.6f+3.2f*intensity);
  if(c.phase>=1.f){
   c.phase-=1.f;
   V top=b.p+V{0,b.s.y*.5f,0};
   float jitter=hash01(U(c.row),U(tick>>3))-.5f;
   puff({top+V{jitter*.6f,.25f,jitter*.4f},clamp(.3f+.55f*intensity,0.f,1.f),
         0x2a2724u,257u,{0,1.4f+intensity,0}});
   if(intensity>.22f)
    puff({b.p+V{jitter*b.s.x*.3f,b.s.y*.18f,-jitter*b.s.z*.3f},
          clamp(.35f+.5f*intensity,0.f,1.f),0xff7a1eu,
          7u|PuffVisualOnly,{0,2.2f,0}});
   if(cueCooldown<=0&&intensity>.3f){
    Audio::cue(Audio::Fire,b.p,clamp(.25f+.6f*intensity,0.f,1.f));
    cueCooldown=.45f;
   }
  }
  // Spread: staggered half-second probes of the immediate neighbourhood.
  // Upward neighbours catch easier (flames climb); rain suppresses.
  if(spreadBudget>0&&intensity>.3f&&((tick+i*7)%30)==0){
   float reach=1.5f+2.1f*intensity;
   query(b.p,{reach,reach,reach},[&](int row){
    if(spreadBudget<=0||row==c.row||removed[row])return;
    float nf=flammability(boxes[row]);
    if(nf<.3f)return;
    float d=len(boxes[row].p-b.p);
    if(d>reach+mx(boxes[row].s.x,boxes[row].s.z))return;
    float climb=boxes[row].p.y>b.p.y+.4f?1.5f:1.f;
    float chance=.16f*intensity*nf*climb*damp/(1.f+.55f*d);
    if(hash01(U(row),U(tick/30))<chance&&ignite(row,.35f,true))--spreadBudget;
   });
  }
  ++i;
 }
}
// Save section: magic, count, cells, crc32(cells). Read into `pending`;
// applied only when replay completes, so replay re-simulation and the
// saved end-state cannot double up.
struct SavedCell {int row;float fuel,heat,age;};
static bool write(H f){
 SavedCell out[MAX_CELLS];
 for(int i=0;i<nCells;i++)out[i]={cells[i].row,cells[i].fuel,cells[i].heat,cells[i].age};
 U head[3]={0x36524946u,U(nCells),Save06::crcFinish(
   Save06::crc32((const B*)out,U(nCells*sizeof(SavedCell))))};
 return put(f,head,sizeof head)&&put(f,out,U(nCells*sizeof(SavedCell)));
}
static bool readPending(H f){
 U head[3];
 if(!get(f,head,sizeof head)||head[0]!=0x36524946u||head[1]>MAX_CELLS)
  return false;
 SavedCell in[MAX_CELLS];
 if(!get(f,in,head[1]*U(sizeof(SavedCell))))return false;
 if(Save06::crcFinish(Save06::crc32((const B*)in,
      head[1]*U(sizeof(SavedCell))))!=head[2])return false;
 nPending=0;
 for(U i=0;i<head[1];i++){
  auto& s=in[i];
  if(s.row<0||s.row>=nbox||!(s.fuel>0&&s.fuel<1000)||
     !(s.heat>=0&&s.heat<=1)||!(s.age>=0&&s.age<1e7f))return false;
  pending[nPending++]={s.row,s.fuel,s.heat,s.age,hash01(U(s.row),77u)};
 }
 return true;
}
}
