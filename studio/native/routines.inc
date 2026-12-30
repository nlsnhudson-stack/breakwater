// Studio places are addresses. Home, work and a break share a single person key.
namespace Routine {
struct Shift {U look,where[3],start,end,lunch;};
static Shift shifts[128];
static int size,peak=68,head[25000],targets[128][3];
static bool missing[128];
static U cursor;
static int hour(){return Render::DayClock::hour();}
static int target(int i,int h){
 const auto& s=shifts[i];
 return h<int(s.start)||h>=int(s.end)?0:(h==int(s.lunch)&&s.where[2]?2:1);
}
static void load(){
 for(auto& h:head)h=-1;
 memset(targets,-1,sizeof targets);size=0;
 H f=openf("routines.bin");if(!valid(f))return;
 U a[5];
 if(get(f,a,sizeof a)&&a[0]==0x31544653u&&a[1]==World::head.rows&&a[2]==World::head.places&&a[3]>=10&&a[3]<=90&&a[4]<=128&&get(f,shifts,a[4]*sizeof(Shift))){
  peak=int(a[3]);size=int(a[4]);
 }
 closef(f);
}
static bool desk(const Place& a){return a.room&&a.pose==Type&&a.wear==F::Smartly;}
static bool active(const Place& a,int h){
 if(a.unsafe)return false;
 if(a.person)return !missing[a.person-1]&&shifts[a.person-1].where[target(a.person-1,h)]==a.address;
 if(!desk(a)||a.look)return true;
 const int fill=h<8||h>=20?3:h>=18?12:h==12||h==13?peak*2/3:peak;
 return int(Phys::mix(a.address)%100)<fill;
}
static void index(){
 for(int i=0;i<placeN;i++){
  auto& a=places[i];if(!a.address)continue;
  int& h=head[(a.address-1)>>16];a.next=h;h=i;
 }
 for(int j=0;j<size;j++){
  const auto& s=shifts[j];if(!s.look||s.look>2048)continue;
  bool ok=true;
  for(int k=0;k<3;k++){
   U addr=s.where[k];if(!addr&&k==2)continue;
   if(!addr||((addr-1)>>16)>=25000){ok=false;break;}
   int i=head[(addr-1)>>16];while(i>=0&&places[i].address!=addr)i=places[i].next;
   if(i<0||places[i].person||places[i].look||places[i].wear==F::Child||(k==1&&!desk(places[i]))){ok=false;break;}
   targets[j][k]=i;
  }
  if(ok)for(int i:targets[j])if(i>=0){auto& a=places[i];a.person=B(j+1);a.key=0xf0000000u+s.look;a.look=(unsigned short)s.look;a.wear=F::Smartly;}
 }
}
// Remember only exceptions for assigned residents. A restaffed desk must
// never inherit the previous occupant's injury after an edit in Studio.
static void remember(){
 memset(records,0,sizeof records);
 for(int i=0;i<size;i++){
  auto& a=records[i];a={shifts[i].look,U(missing[i])};
  for(int k=0;k<3;k++)if(targets[i][k]>=0&&places[targets[i][k]].unsafe)a.flags|=2u<<k;
  for(int j=0;j<count;j++){
   const auto& s=souls[j];if(s.resident==i+1&&(s.dead||s.bleed||s.hurt))a.flags|=1;
  }
 }
}
static void restore(){
 for(int i=0;i<size;i++)for(auto& a:records)if(a.look==shifts[i].look){
  missing[i]=(a.flags&1)!=0;
  for(int k=0;k<3;k++)if(targets[i][k]>=0&&(a.flags&(2u<<k)))places[targets[i][k]].unsafe=true;
  break;
 }
}
static void reset(){
 cursor=worldEdits;memset(missing,0,sizeof missing);
 for(int i=0;i<placeN;i++)places[i].unsafe=false;
}
}
