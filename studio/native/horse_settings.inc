// What can be changed about the horse in Studio's Horse panel (library/horse.json).
namespace HorseSettings {
struct Values {U magic;float walk,trot,gallop,jump,strength;U coat,tack;};static_assert(sizeof(Values)==32);
static Values v={0x31535248u,1.7f,3.9f,12.5f,1.35f,1,0,1};static bool tried;
static const Values& get_(){
 if(!tried){tried=true;H f=openf("horse-set.bin");if(valid(f)){Values q;if(get(f,&q,sizeof q)&&q.magic==0x31535248u&&q.walk>=1&&q.walk<=2.4f&&q.trot>=3&&q.trot<=5.5f&&q.gallop>=8&&q.gallop<=20&&q.jump>=.5f&&q.jump<=3&&q.strength>=.8f&&q.strength<=1.6f&&q.coat<7)v=q;closef(f);}}
 return v;
}
}
