// Fast restore skips idle world ticks. Keep the transport clocks and live
// poses explicitly, including people outside either current camera.
namespace Transit06 {
using namespace Actors;
struct Rail {int current,closed;float elapsed,opening,probe;};
struct Snapshot {float time,day;int weather;Rail rails[23];B stop[9];int cursor;Incident incident[24];} saved;
static State* population;
static void buffer(){if(!population)population=make<State>(nAgents);}
static void remember(){
 buffer();memcpy(population,states,nAgents*sizeof(State));
 saved.time=clockTime;saved.day=Render::daylight;saved.weather=Render::weather;
 for(int i=0;i<23;i++){auto& t=trains[i];saved.rails[i]={t.current,t.closed,t.elapsed,t.opening,t.nextProbe};}
 for(int i=0;i<9;i++)saved.stop[i]=suspended[i];
 saved.cursor=incidentCursor;memcpy(saved.incident,danger,sizeof danger);
}
static void restore(){
 if(!population)return;
 memcpy(states,population,nAgents*sizeof(State));clockTime=saved.time;
 Render::daylight=saved.day;Render::weather=saved.weather;
 for(int i=0;i<23;i++){
  auto& t=trains[i];auto& r=saved.rails[i];
  t.current=r.current;t.closed=r.closed;t.elapsed=r.elapsed;t.opening=r.opening;t.nextProbe=r.probe;
 }
 for(int i=0;i<9;i++)suspended[i]=saved.stop[i]!=0;
 incidentCursor=saved.cursor;memcpy(danger,saved.incident,sizeof danger);
 nNear=0;
}
static bool write(H f){return put(f,&saved,sizeof saved)&&put(f,population,nAgents*sizeof(State));}
static bool read(H f){
 buffer();if(!get(f,&saved,sizeof saved)||!get(f,population,nAgents*sizeof(State)))return false;
 if(!(saved.time>=0&&saved.time<111000&&saved.day>=0&&saved.day<=1&&U(saved.weather)<4&&U(saved.cursor)<1000000000))return false;
 for(auto& d:saved.incident)if(!(sq(d.p)<1.e9f&&ab(d.until)<111000&&ab(d.r)<1000))return false;
 for(int i=0;i<23;i++){
  auto& t=saved.rails[i];if(!(U(t.current)<U(trains[i].visits)&&U(t.closed)<64&&t.elapsed>=0&&t.elapsed<1.e5f&&ab(t.opening)<=1&&ab(t.probe)<111000))return false;
 }
 for(int i=0;i<nAgents;i++){
  auto& s=population[i];U route=seeds[i].route;
  if(!(sq(s.p)<1.e9f&&sq(s.dir)<2&&ab(s.t)<1.e6f&&ab(s.speed)<500&&ab(s.cruise)<500&&ab(s.dwell)<111000&&ab(s.stamp)<111000&&ab(s.check)<111000&&ab(s.hold)<111000&&ab(s.panic)<111000&&ab(s.stride)<1.e8f&&s.sign>=-1&&s.sign<=1))return false;
  if(i>=nFleet&&!Casualties::valid(s))return false;
  if(i<nRoad){
   auto& l=lanes[route];if((s.light&&s.light>=l.nLights)||(s.bay&&s.bay>=l.nBays))return false;
  }
 }
 return true;
}
}
