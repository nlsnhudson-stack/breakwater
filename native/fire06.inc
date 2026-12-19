// Smoke/fire spread with material flammability (item 4).
// Persistent burning cells keyed to city rows: ignited by high-energy /
// metal-spark impact puffs landing on flammable material, spreading to
// neighbouring rows by flammability and distance, consuming fuel by
// volume, then leaving the row charred (no re-ignition this session).
// One visual-only thermal parcel drives the smoke, flame, embers and
// local radiance, with no feedback into impact audio. Fire state is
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
  if((e.mat&524288u)&&mat==4u&&cueCooldown<=0){
   Audio::cue(Audio::Fire,e.p,.24f+.55f*e.strength);
   cueCooldown=.55f;
  }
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
// Source volume, the heat curve and the amount of fuel left determine
// the visible flame. Neither the row count nor its fuel timer is visual.
static float fireSize(const Box& b){
 float area=b.s.x*b.s.z+.17f*(b.s.x+b.s.z)*b.s.y;
 return clamp(.33f+.69f*__builtin_sqrtf(area),.33f,1.12f);
}
static void plume(const Box& b,const Cell& c,int tick,float intensity){
 float size=fireSize(b);
 float decay=clamp(c.fuel/(.13f+.27f*size),0,1);
 float heat=clamp(intensity,0,1);
 float flicker=.96f+.16f*sinf(c.age*16.f+c.row%23);
 float power=size*(.27f+.78f*heat)*flicker*(.49f+.51f*decay);
 // On long fuel beds, grow outward from the first hot spot. On upright
 // timber, start lower on the face and let the burning edge climb.
 float width=.12f+.28f*clamp(c.age*1.5f,0,1);
 V base=b.p;
 float phase=hash01(U(c.row),91)*6.283185f+c.age*3.2f;
 base.x+=width*b.s.x*(.87f*sinf(phase)+.22f*(hash01(c.row,tick)-.5f));
 base.z+=width*b.s.z*(.87f*cosf(phase)+.22f*(hash01(c.row,tick+113)-.5f));
 bool upright=b.s.y>mx(b.s.x,b.s.z);
 base.y+=b.s.y*(upright?-.22f+.67f*clamp(c.age*1.43f,0,1):.28f);
 if(upright){
  float side=hash01(c.row,tick+37)<.5f?-1.f:1.f;
  if(b.s.x<b.s.z)base.x=b.p.x+.52f*b.s.x*side;
  else base.z=b.p.z+.52f*b.s.z*side;
 }
 U mode=decay<.13f||heat<.19f?257u:7u;
 puff({base,clamp(power,.12f,1.f),0xff8318,PuffVisualOnly|524288u|mode,{}});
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
  // Even a thin wooden slat sheds one real flame before it burns out.
  // Later pulses are staggered per source, avoiding a whole row flashing.
  c.phase+=dt*(5.f+10.f*intensity);
  if(c.phase>=1.f||c.age<=dt){
   if(c.phase>=1.f)c.phase-=1.f;
   plume(b,c,tick,intensity);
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
