// The clock, the weather and every vehicle's place, as they were when the game
// was saved or the crash began.
namespace Transit06 {
using namespace Actors;
struct Snapshot {float time,day;int weather,cursor;Incident incident[24];} saved;
static State population[nCars];
static bool kept;
static void remember(){
 kept=true;memcpy(population,states,sizeof population);
 saved.time=clockTime;saved.day=Render::daylight;saved.weather=Render::weather;
 saved.cursor=incidentCursor;memcpy(saved.incident,danger,sizeof danger);
}
static void restore(){
 if(!kept)return;
 memcpy(states,population,sizeof population);clockTime=saved.time;
 Render::daylight=saved.day;Render::weather=saved.weather;
 incidentCursor=saved.cursor;memcpy(danger,saved.incident,sizeof danger);
 nNear=0;
}
static bool write(H f){return put(f,&saved,sizeof saved)&&put(f,population,sizeof population);}
static bool read(H f){
 kept=true;if(!get(f,&saved,sizeof saved)||!get(f,population,sizeof population))return false;
 if(!(saved.time>=0&&saved.time<111000&&saved.day>=0&&saved.day<=1&&U(saved.weather)<4&&U(saved.cursor)<1000000000))return false;
 for(auto& d:saved.incident)if(!(sq(d.p)<1.e9f&&ab(d.until)<111000&&ab(d.r)<1000))return false;
 for(auto& s:population)
  if(!(sq(s.p)<1.e9f&&sq(s.dir)<2&&ab(s.t)<1.e6f&&ab(s.speed)<500&&ab(s.cruise)<500&&ab(s.dwell)<111000&&ab(s.stamp)<111000&&ab(s.check)<111000&&ab(s.hold)<111000&&ab(s.panic)<111000&&ab(s.stride)<1.e7f))return false;
 return true;
}
}
