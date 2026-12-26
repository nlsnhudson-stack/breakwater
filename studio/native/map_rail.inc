// Trains on a map drawn in Studio. A line is a string of evenly spaced points
// with the places its trains stop at. A line that closes on itself is gone
// round for ever; on any other the train goes to the end and back. Carriages
// are vehicles like the rest, so they can be cut, burnt and knocked about.
//
// The leading slot of a train holds its state: t metres along the line, light
// the train, bay which way it runs (bit 0) and the stop it is making for,
// cruise the seconds it still stands there. Each carriage keeps in dwell the
// door panels that are slid away, so that a door shot off stays off.
namespace Rail {
using namespace Cars06;
constexpr int most=24,longest=8;
static int slots[most][longest],count;
static float halted[most];
static bool mine(int role){return role<=Role;}
static const World::RailLine& lineOf(int k){return World::railLines[World::trains[k].line];}
static const World::Stop& stopOf(int k,int i){return World::stops[lineOf(k).stop+U(i)];}
// Carriages are taken from the far end of the list, before any are parked.
static void assign(int (&role)[merseySlots]){
 count=int(World::rails.trains);
 for(int k=0;k<count;k++)for(U i=0;i<World::trains[k].cars;i++){
  auto& t=World::trains[k];const int design=railModel+int(t.kind)*2+(i&&i+1<t.cars?1:0);
  for(int s=merseySlots-1;s>=merseyModels+maxMade;s--)if(role[s]==-1&&slotModel[s]!=s){role[s]=Role-k*longest-int(i);slotModel[s]=design;slots[k][i]=s;break;}
 }
}
static float reach(int k){return Coach::Street::plan(merseyFirst+slots[k][0]).l;}
static float pitch(int k){return 2*reach(k)+.55f;}
static float span(int k){return pitch(k)*float(World::trains[k].cars-1);}
static V at(const World::RailLine& l,float s){
 const V* p=World::railPoints+l.first;if(l.closed){s=s-l.length*float(int(s/l.length));if(s<0)s+=l.length;}else s=clamp(s,0,l.length);
 const float step=l.length/(l.count-1);const int i=int(mn(s/step,float(l.count-2)));const float u=s/step-i;
 return streetOrigin+p[i]+(p[i+1]-p[i])*u;
}
// Where its middle stands when it has stopped, as the place of its first car.
static float mark(int k,int i){return stopOf(k,i).s+span(k)*.5f;}
static float away(int k,float from,float to,int dir){auto& l=lineOf(k);float d=(to-from)*dir;if(l.closed){d=d-l.length*float(int(d/l.length));if(d<-.6f)d+=l.length;}return d;}
static int target(U bay){return int(bay>>1);}
static int dirOf(U bay){return bay&1?-1:1;}
static U aim(int k,float t,int dir){
 auto& l=lineOf(k);int best=-1;float near=1e9f;
 for(U i=0;i<l.stops;i++){float d=away(k,t,mark(k,int(i)),dir);if(l.closed&&d<2)d+=l.length;if(d>1&&d<near){near=d;best=int(i);}}
 if(best<0)return dir>0?aim(k,t,-1):l.stops>1?aim(k,t,1):0;
 return U(best)*2+(dir<0);
}
static int doorsOf(int k,int car,int stop){
 const int face=car+1==int(World::trains[k].cars)&&car?-1:1,side=stopOf(k,stop).side*face;return side>0?(1<<3|1<<5):(1<<2|1<<4);
}
static bool open(int k){auto& a=Actors::states[Actors::nRoad+slots[k][0]];return a.committed&&a.cruise>1.2f&&a.speed==0&&a.stride>1.1f;}
static void pose(int k){
 using namespace Actors;auto& t=World::trains[k];auto& l=lineOf(k);auto& lead=states[nRoad+slots[k][0]];
 for(U i=0;i<t.cars;i++){
  auto& a=states[nRoad+slots[k][i]];if(!a.committed)continue;
  auto& car=Coach::Street::plan(merseyFirst+slots[k][i]);const float c=lead.t-pitch(k)*float(i);
  const V p=at(l,c+car.front),q=at(l,c-car.rear);a.p=(p+q)*.5f;V f=norm(p-q);const bool back=i&&i+1==t.cars;a.dir=back?-f:f;
 }
}
static void place(int k){
 using namespace Actors;auto& t=World::trains[k];
 for(U i=0;i<t.cars;i++){auto& a=states[nRoad+slots[k][i]];a={};a.sign=1;a.parked=true;a.committed=true;a.moving=true;a.dir={1,0,0};a.light=U(k);}
 auto& a=states[nRoad+slots[k][0]];auto& l=lineOf(k);a.t=l.closed?t.start:clamp(t.start,span(k)+reach(k),l.length-reach(k));a.bay=aim(k,a.t,1);halted[k]=0;pose(k);
}
static void hush(int slot){auto& a=Actors::states[Actors::nRoad+slot];Actors::dents[Actors::nRoad+slot].missing&=~U(a.dwell);a.dwell=0;}
static bool broken(int slot){auto& a=Actors::states[Actors::nRoad+slot];auto& d=Actors::dents[Actors::nRoad+slot];return !a.committed||d.disabled||d.drop>0||d.fire>0||d.exploded;}
// Something on the rails within stopping distance, or no rails.
static bool blocked(int k,float ahead,int dir){
 auto& l=lineOf(k);auto& a=Actors::states[Actors::nRoad+slots[k][0]];const float nose=dir>0?a.t+reach(k):a.t-span(k)-reach(k);
 for(float d=1.2f;d<ahead;d+=2.4f){
  const float s=nose+dir*d;if(!l.closed&&(s<.5f||s>l.length-.5f))break;const V p=at(l,s);
  if(groundY(p+V{0,.5f,0},1.7f)<p.y-1.1f)return true;
  if(overlap(p+V{0,1.55f,0},{.8f,.8f,.8f}))return true;
 }
 return false;
}
static void struck(V side,V f,float speed);
static void step(float dt){
 using namespace Actors;
 for(int k=0;k<count;k++){
  auto& t=World::trains[k];auto& l=lineOf(k);auto& lead=states[nRoad+slots[k][0]];auto& run=halted[k];
  bool hurt=false;for(U i=0;i<t.cars;i++){const int s=slots[k][i];auto& a=states[nRoad+s];if(!a.committed&&a.dwell>=4){hush(s);a.dwell=0;}hurt|=broken(s);}
  float speed=lead.committed?ab(lead.speed):mx(0,run-dt*7);
  const V here=lead.p-user.eye;const bool close=here.x*here.x+here.z*here.z<900*900;
  if(hurt){
   // A wreck in the train stops all of it. What stands on nothing then falls.
   speed=mx(0,speed-dt*7);lead.t+=dirOf(lead.bay)*speed*dt;run=speed;lead.cruise=0;
   for(U i=0;i<t.cars;i++){auto& a=states[nRoad+slots[k][i]];if(!a.committed)continue;a.speed=speed;a.moving=speed>.03f;a.brake=true;
    if(broken(slots[k][i])||(close&&(simTick+i)%20==0&&groundY(a.p+V{0,.5f,0},1.9f)<a.p.y-1.3f)){a.committed=false;a.speed=speed*(a.dir.x*(at(l,lead.t+1)-at(l,lead.t)).x+a.dir.z*(at(l,lead.t+1)-at(l,lead.t)).z>0?1.f:-1.f)*dirOf(lead.bay);a.cruise=0;a.dwell=0;dents[nRoad+slots[k][i]].check=true;}}
   pose(k);continue;
  }
  int dir=dirOf(lead.bay);const int stop=target(lead.bay);
  if(lead.cruise>0){
   // Standing at a platform: doors out of the way, then shut before it goes.
   lead.cruise-=dt;lead.stride+=dt;speed=0;const bool wide=lead.cruise>1.2f&&lead.stride>1.1f;
   for(U i=0;i<t.cars;i++){const int s=slots[k][i];auto& a=states[nRoad+s];auto& d=dents[nRoad+s];
    if(wide&&!U(a.dwell)){const U m=U(doorsOf(k,int(i),stop))&~d.missing;d.missing|=m;a.dwell=float(m);}else if(!wide&&U(a.dwell))hush(s);}
   if(lead.cruise<=0){lead.cruise=0;lead.stride=0;lead.bay=aim(k,lead.t,dir);dir=dirOf(lead.bay);}
  }else{
   const float left=away(k,lead.t,mark(k,stop),dir),pull=t.kind?1.15f:.8f;
   float want=mn(t.speed,__builtin_sqrtf(2*pull*mx(0,left)));
   if(close&&(simTick+U(k)*3)%6==0&&blocked(k,mn(60.f,3+speed*speed*.13f),dir))lead.hold=clockTime+1.2f;
   // Whoever stands on the line is seen from the cab.
   const float nose=dir>0?lead.t+reach(k):lead.t-span(k)-reach(k);const V tip=at(l,nose),f=norm(at(l,nose+dir)-tip),d=user.eye-tip;
   if(user.mode==1){const float ahead=dot(d,f),across=d.z*f.x-d.x*f.z;
    if(ab(across)<1.75f&&ab(d.y-1.7f)<2.2f){if(ahead>0&&ahead<7+speed*speed*.12f)lead.hold=clockTime+.6f;if(ahead>-1.5f&&ahead<.55f&&speed>1.5f)struck(V{-f.z,0,f.x}*(across<0?-1.f:1.f),f,speed);}}
   if(lead.hold>clockTime)want=0;
   speed=speed<want?mn(want,speed+dt*pull):mx(want,speed-dt*(lead.hold>clockTime?4.2f:pull*1.5f));
   if(left<.07f&&speed<.5f){lead.t=mark(k,stop);if(l.closed&&lead.t>=l.length)lead.t-=l.length;speed=0;lead.stride=0;const bool end=!l.closed&&(aim(k,lead.t,dir)&1)!=(lead.bay&1);lead.cruise=t.kind?13.f:end?24.f:18.f;}
   else if(lead.hold<=clockTime&&speed<.22f&&left>=.07f)speed=.22f;
   lead.t+=dir*mn(speed*dt,mx(0,left));if(l.closed){if(lead.t>=l.length)lead.t-=l.length;if(lead.t<0)lead.t+=l.length;}
  }
  const bool brake=speed<ab(lead.speed)-.002f||speed<.05f;
  for(U i=0;i<t.cars;i++){auto& a=states[nRoad+slots[k][i]];a.speed=speed;a.moving=speed>.03f;a.brake=brake;a.light=U(k);if(i)a.stride+=speed*dt;}
  run=speed;pose(k);
 }
}
// Seconds until a train stands at this stop, about.
static float due(int k,int stop){
 auto& a=Actors::states[Actors::nRoad+slots[k][0]];auto& l=lineOf(k);auto& t=World::trains[k];if(broken(slots[k][0]))return 1e9f;
 float s=a.t,sum=a.cruise;U bay=sum>0?aim(k,s,dirOf(a.bay)):a.bay;
 for(U n=0;n<2*l.stops+2;n++){const int to=target(bay);const float d=ab(away(k,s,mark(k,to),dirOf(bay)));sum+=d/t.speed+(n?t.speed/1.f:ab(t.speed-a.speed));if(to==stop)return sum;sum+=t.kind?13.f:18.f;s=mark(k,to);bay=aim(k,s,dirOf(bay));}
 return 1e9f;
}
}
