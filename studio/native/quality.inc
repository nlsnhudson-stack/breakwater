// How much the picture is asked to show. A preset sets all four parts at once.
// High is the look the game is made for: tests always use it.
namespace Quality {
enum Level {LOW,MEDIUM,HIGH,ULTRA,OFF};
constexpr const char* names[]={"Low","Medium","High","Ultra","Off"};
struct Picks {
 int shadows=HIGH,distance=HIGH,plants=HIGH,light=HIGH;
 bool clouds=true,mirrors=true,crease=true,glow=true; // each can be left out altogether
 int smoke=2;    // full, half, or only as much as is needed
 int lines=0;   // height of the picture; 0 is the same as the window
 int sound=9;    // of ten; 0 is silent
 int blood=2;    // none, some, full
 bool sync=true; // wait for the screen, so frames never tear
};
static Picks picks;
// Shadow maps for the street close by and for the town beyond it.
constexpr int closeEdge[]={1536,2304,3072,4096,64},wideEdge[]={1280,1920,2560,4096,64};
// How far away small things are still drawn, and how far shadows are cast from.
constexpr float reach[]={.62f,.8f,1.f,1.3f},casters[]={.6f,.8f,1.f,1.25f,.01f};
// Blades of grass, in metres. Beyond the second distance every other clump goes.
constexpr float turf[]={22.f,36.f,52.f,52.f,0.f},thin[]={9.f,18.f,30.f,44.f,0.f};
// Great clouds drawn at once, and the share of loose flecks.
constexpr int cloudsAtOnce[]={110,220,420};constexpr float flecks[]={.35f,.65f,1.f};
static void extras(Picks& p,int level){p.clouds=p.crease=true;p.mirrors=p.glow=level>LOW;p.smoke=level==LOW?0:level==MEDIUM?1:2;}
static int preset(){
 Picks p;extras(p,picks.light);
 return picks.shadows==picks.distance&&picks.distance==picks.plants&&picks.plants==picks.light&&p.clouds==picks.clouds&&p.crease==picks.crease&&p.mirrors==picks.mirrors&&p.glow==picks.glow&&p.smoke==picks.smoke?picks.shadows:-1;
}
static void choose(int level){picks.shadows=picks.distance=picks.plants=picks.light=level;extras(picks,level);}
// What is left out, for the shaders.
static float without(){return float(!picks.clouds)+2*float(!picks.mirrors)+4*float(!picks.crease)+8*float(!picks.glow)+16*float(2-picks.smoke);}
// Pictures larger than the window are drawn in full and scaled down, which
// smooths fine edges. Never more than one and a half times as many lines.
constexpr int heights[]={720,900,1080,1260,1440,1800,2160,2880,3240};
static int lines(){return picks.lines&&picks.lines<=Ht+Ht/2?picks.lines:Ht;}
static float scale(){return float(lines())/float(Ht>0?Ht:1);}
static void nextLines(){
 int next=0;
 for(int h:heights)if(h>picks.lines&&h!=Ht&&h<=Ht+Ht/2){next=h;break;}
 picks.lines=next;
}
static const char* file(bool temp=false){
 if(isTest)return temp?"Picture-check.cfg.tmp":"Picture-check.cfg";
 return temp?"Picture.cfg.tmp":"Picture.cfg";
}
// Five digits: shadows, distance, plants, light and sync; the lines; the volume;
// then clouds, reflections, corner shade, glow and smoke.
static bool write(){
 if(isTest&&!opt("--picture-settings"))return true;
 char s[48];const int n=sprintf(s,"picture=%d%d%d%d%d %04d %02d %d%d%d%d%d%d\r\n",picks.shadows,picks.distance,picks.plants,picks.light,int(picks.sync),picks.lines,picks.sound,int(picks.clouds),int(picks.mirrors),int(picks.crease),int(picks.glow),picks.smoke,picks.blood);
 H f=openf(file(true),true);if(!valid(f))return false;
 const bool ok=put(f,s,U(n))&&FlushFileBuffers(f);closef(f);
 return ok&&MoveFileExA(file(true),file(),1|8);
}
static void read(){
 const int level=option("--quality=",-1);if(level>=0&&level<4)choose(level);
 picks.lines=option("--picture=",0);
 if(isTest&&!opt("--picture-settings"))return;
 H f=openf(file());if(!valid(f))return;
 char s[36]={};const U size=GetFileSize(f,nullptr);const bool whole=(size==20||size==23||size==29||size==30)&&get(f,s,int(size))&&!memcmp(s,"picture=",8);closef(f);
 if(!whole)return;
 auto digit=[&](int i,int most){const int v=s[i]-'0';return v<0||v>most?-1:v;};
 Picks p;p.shadows=digit(8,4);p.distance=digit(9,3);p.plants=digit(10,4);p.light=digit(11,3);
 const int sync=digit(12,1);int high=0;for(int i=14;i<18;i++){const int d=digit(i,9);if(d<0)return;high=high*10+d;}
 if(p.shadows<0||p.distance<0||p.plants<0||p.light<0||sync<0||s[13]!=' ')return;
 extras(p,p.light);if(size>=29){const int a=digit(22,1),b=digit(23,1),c=digit(24,1),d=digit(25,1),e=digit(26,2);if(a>=0&&b>=0&&c>=0&&d>=0&&e>=0){p.clouds=a;p.mirrors=b;p.crease=c;p.glow=d;p.smoke=e;}}if(size==30){const int a=digit(27,2);if(a>=0)p.blood=a;}else p.blood=picks.blood;
 if(size>=23){const int a=digit(19,9),b=digit(20,9);if(a>=0&&b>=0&&a*10+b<=10)p.sound=a*10+b;}
 p.sync=sync;p.lines=high<360||high>4320?0:high;picks=p;
}
static void applySync(){if(swapInterval)swapInterval(isTest||opt("--uncapped")||!picks.sync?0:1);}
}
