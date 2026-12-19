namespace Parish {
struct Pavement {V p,d;};
static Pavement* pavements;
static int peopleWays,walkCapacity;
// Reuse the survey allocation when rebuilding a map. Later streets used
// to lose their walkers silently once the earlier ones had filled it.
static void walkway(V p,V d){
 if(peopleWays==walkCapacity){
  walkCapacity=walkCapacity?2*walkCapacity:8192;
  auto next=make<Pavement>(walkCapacity);
  if(pavements){
   memcpy(next,pavements,peopleWays*sizeof(Pavement));
   dealloc(pavements);
  }
  pavements=next;
 }
 pavements[peopleWays++]={p,d};
}
static void reserve(float x,float z,float halfX,float halfZ){area(x,z,halfX,halfZ,2);}
static void chapelRow(int x,int z,int style,int id,bool opposite=false){
 strip(site(x,z,opposite?2:0),style,id);
 reserve(x,z+(opposite?15:-15),111,16);
}
static void protect(){
 reserve(-300,0,119,35);reserve(-1020,720,119,35);reserve(540,-480,119,35);
 reserve(300,-185,71,48);reserve(300,-40,33,35);
 reserve(-780,459,84,61);reserve(-253,526,53,44);
 reserve(-540,189,76,46);reserve(540,51,76,48);reserve(1020,880,106,91);
 reserve(-420,-238,235,35);reserve(300,-240,118,5);
 reserve(0,0,660,5);reserve(0,-240,660,5);
 for(int s=-1;s<=1;s+=2){
  reserve(1310*s,-1920,176,32);
  reserve(630*s,3360,556,80);reserve(630*s,3120,556,34);
  reserve(2700*s,1920,121,35);
 }
 for(int j=-4;j<=4;j++)reserve(-307,480*j+41,17,24);
}
static int houseType(int recipe,int i,int side,float x,float z){
 U h=hash(i*17231+side*713);
 // Land use at the block scale. Commuter offices face the bridge, the
 // west end serves shoppers, and the yards follow the freight railway.
 bool centre=x>128&&x<683&&z> -488&&z<211;
 if(z>2220&&x<0)return z<2670?(h%4?34:12):h%10==3?24:33;
 if(z>2860&&x>0)return h%4==2?28:h%3==0?19:h%5==3?20:3;
 if(x< -117&&x> -620&&z>-226&&z<261)return h%7==1?11:parade[(i/2+side*3+14)%14];
 if(x< -610&&x> -880&&z> -184&&z<565)return h%8==1?28:h%4==1?25:h%3==2?12:h%5==2?20:3;
 if(x< -895&&x> -1440&&z< -290&&z> -783)return h%5==1?24:h%7==1?12:h%3==2?34:33;
 if(x>650&&x<960&&z> -690&&z<0)return h%9==2?10:h%4==1?11:h%5==2?12:h%3==2?25:9;
 if(centre&&recipe!=4)recipe=3;
 switch(recipe){
  case 1:return h%31==4?13:h%37==2?18:h%27==1?9:h%19==10?11:1+h%4;
  case 2:return h%36==0?30:h%29==3?13:h%25==5?24:h%15==12?0:4+h%3;
  case 3:return centre?(h%7==3?28:h%5==1?11:h%3==2?12:h%13==4?19:25):
      h%5==1?9:h%21==2?10:h%6==0?25:h%3==0?11:1+h%3;
  case 4:return parade[(i/2+side*3+14)%14];
  case 5:return h%5==2?12:h%4==2?24:h%6==1?34:33;
  default:return 0;
 }
}
#include "mersey_infill.inc"
static void lotsAlongWays(){
 int first=buildingN;
 peopleWays=0;
 for(int i=0;i<n;i++){
  Section e=lots[i];V m=(e.p+e.q)*.5f,d=norm(e.q-e.p);
  for(int k=-1;k<=1;k+=2){
   U h=hash(6391*i+751*k);
   V normal={k*d.z,0,-k*d.x};
   if(e.phase%6==3&&i>=2&&i+3<n&&lots[i+3].phase==e.phase+3){
    V p=m+normal*(.5f*e.w+1.35f)+V{0,.082f,0};
    // A level 24 m walk fits the bridge crown, but would pass through
    // the new ramp at either end. Keep separate lanes for the two banks.
    if(ab(ab(m.z)-960)<.01f&&ab(m.x-riverX(m.z))<82){
     p={riverX(m.z),Marks::bridgeGrade(0)+.145f,m.z+normal.z*(d.x<0?5.56f:6.23f)};
    }
    walkway(p+merseyOrigin,d);
   }
   if(ab(m.x)>1100&&m.z> -2000&&mx(ab(d.z),ab(d.x))>.98f){
    if(h%2&&e.style==2)continue;
   }
   int face=ab(normal.x)>ab(normal.z)?(normal.x>0?1:3):normal.z>0?2:0;
   int t=houseType(e.style,i,k,m.x,m.z);
   float half=MerseyKit::plot(t,70000+buildingN,true).half();
   float out=mx(ab(normal.x),ab(normal.z));
   float setback=(e.w*.5f+3.43f+half*mn(ab(d.x),ab(d.z)))/out;
   F f=site(m.x,m.z,face).sub(0,0,setback);V at=f.at(0,0,7)-merseyOrigin;
   if(ab(at.x-riverX(at.z))<80||ridge(at.x,at.z)>.02f||ab(at.z-3480)<70)continue;
   float w=face&1?7.8f:half-.25f,l=face&1?half-.25f:7.8f;
   if(area(at.x,at.z,w,l))continue;
   reserve(at.x,at.z,w,l);
   f.b(0,-.079f,4.3f,2*half,.16f,15.55f,t<9?0x829656:0xb8b2a6,t<9?1:0);
   f.b(0,.08f,0,1.2f,.017f,6.51f,0xbab4a8);
   plot(f.sub(0,.081f,0),t);
   // Local shops spill out onto the pavement. Garden fronts are set back.
   F p=f.sub(-half+.62f,.078f,-1.29f);
   if(h%4==1)lantern(p.item());
   else if(h%6==2)tree(p.item(),i,1.16f);
   else if(t<9&&h%3==0)refuse(p.item(),true,teal);
   else if(h%5==1)bench(p.item());
   if(t==18||t==19||t==20)table(f.sub(2.1f,.081f,.77f,1).item(),oak,t==18);
   if(t>=13&&t<=23&&t!=17&&h%3==1)signboard(f.sub(2.16f,.084f,-1.22f).item(),t==14?"BAKE":"OPEN");
   if(t<=8&&h%4==2)tree(f.sub(half-1,0,13.97f).item(),i,1.43f);
  }
 }
 grain();
 if(out)logline("HAVEN winding plots=%d waypoints=%d pavements=%d",buildingN-first,n,peopleWays);
}
}
