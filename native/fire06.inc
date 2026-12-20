// Vehicle flames and fuel flashes transfer heat to nearby combustibles.
// Repeated exposure accumulates before ignition. Cold strikes cannot ignite.
// One visual-only thermal parcel drives the smoke, flame, embers and
// local radiance, with no feedback into impact audio. Fire state is
// written into the save (see game.inc) and restored after replay.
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
struct Exposure {int id,last;float heat;};
static Exposure warm[1024];
static float hash01(U a,U b){
 U h=a*2654435761u^b*2246822519u;h^=h>>15;h*=3266489917u;h^=h>>13;
 return float(h>>8)*(1.f/16777216.f);
}
// Object roles adjust exposure after the material supplies its fuel.
static float flammability(const Box& b){
 U f=b.flags,mat=f&255;
 if((f&4096)||(f&16384)||mat==5)return 0.f;
 float base=Materials::get(mat).ignition;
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
 c.fuel=(2.f+clamp(volume*3.f,.2f,60.f))*flam;   // burn time scale, seconds-ish
 c.phase=hash01(U(row),77u);
 ++ignitions;if(spread)++spreadIgnitions;
 return true;
}
static void reset(){
 memset(warm,0,sizeof warm);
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
// Cool idle surfaces lazily. At most one heat dose per target per tick.
static bool expose(int row,float dose,int tick,bool spread){
 if(removed[row]||isCharred(row))return false;
 auto& e=warm[U(row)*2654435761u>>22];
 if(e.id!=row+1)e={row+1,tick-1,0};
 if(e.last==tick)return false;
 e.heat=mx(0,e.heat-.0018f*(tick-e.last))+dose*flammability(boxes[row]);
 e.last=tick;
 if(e.heat<1.f)return false;
 e.heat=0;
 return ignite(row,.48f,spread);
}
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
  // 3 = fuel flash, 4 = hot engine. Reject smoke and the fire
  // system's own plume (7), which already spreads below.
  if(!(e.mat&524288u)||(mat!=3&&mat!=4)||e.strength<.36f)continue;
  ++queries;
  float reach=mat==3?1.6f:.85f;
  int best=-1;float closest=reach*reach;
  query(e.p,{reach,reach,reach},[&](int row){
   if(removed[row]||flammability(boxes[row])<.25f||isCharred(row))return;
   float d=Phys::dist2(e.p,boxes[row].p,boxes[row].s*.5f);
   if(d>=closest)return;
   for(int k=0;k<nCells;k++)if(cells[k].row==row)return;
   best=row;closest=d;
  });
  float dose=(mat==3?1.35f:.085f)*e.strength*(1-.6f*closest/(reach*reach));
  if(best>=0&&expose(best,dose,tick,false)){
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
 if(!enabled){if(nCells)reset();scannedEvents=totalEvents;return;}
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
   float reach=.18f+.52f*mn(intensity,1.f);
   query(b.p,b.s*.5f+V{reach,reach,reach},[&](int row){
    if(spreadBudget<=0||row==c.row||removed[row])return;
    float nf=flammability(boxes[row]);
    if(nf<.3f)return;
    float d=__builtin_sqrtf(Phys::dist2(b.p,boxes[row].p,(b.s+boxes[row].s)*.5f));
    if(d>reach)return;
    float climb=boxes[row].p.y>b.p.y+.4f?1.35f:1.f;
    float dose=.21f*intensity*climb*damp*(1-.8f*d/reach);
    if(expose(row,dose,tick,true))--spreadBudget;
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
