struct Address {F f;int owner,rows;};
#ifdef HAVEN_CARTOGRAPHY
static int cartographicTypes[24000];
#endif
static Address sample[55];
static F walks[1024];
static int walkCount,buildingN,landmarkN,detailRows,forestN;
static constexpr int parade[]={18,14,22,19,23,20,13,21,15,24,16,17,25,28};
static constexpr int civic[]={29,30,31,32,25,26,28,9,10,11,12,37,36,33};
static constexpr int home[]={0,1,2,3,4,5,6,7,8,1,2,3,4,5};
struct Elevation {
 Q key;int id;
};
static Elevation frontages[32768];
static int houses,identical,repairs;
static void auditFront(F f,int first,int id,int t){
 Q h=1469598103934665603ULL;
 auto mix=[&](U value){h^=value;h*=1099511628211ULL;};
 // Compare finishes and dimensions in local coordinates, excluding the
 // plot owner, world position and the contents of the rooms behind it.
 for(int j=first;j<length;j++){
  const Box& b=out[j];V p=b.p-f.o;
  float x=p.x*f.dx+p.z*f.dz,z=p.x*f.dz-p.z*f.dx;
  float w=f.dx?b.s.x:b.s.z,d=f.dx?b.s.z:b.s.x;
  if(z-.5f*d>3.01f)continue;
  auto cm=[](float u){return U(fl(u*100+.5f));};
  mix(b.rgb);mix(b.flags);mix(cm(w));mix(cm(d));mix(cm(b.s.y));mix(cm(x));mix(cm(p.y));mix(cm(z));
 }
 int key=h%32768;
 while(frontages[key].id&&frontages[key].key!=h)key=(key+1)%32768;
 if(frontages[key].id){identical++;logline("HAVEN repeated elevation owners=%d,%d",id,frontages[key].id);}
 frontages[key]={h,id};houses++;repairs+=MerseyKit::plot(t,id,true).works();
}
// The metre-grid reservation rounds in by 25 cm along the two market
// towns' curved frontages. Fit the wall to the remaining width, keeping
// the original street, owner order and the opposite side of the road.
struct TownWall {V centre;float x,z;int type;};
static TownWall townWalls[4096];
static int townCount;
static MerseyKit::Plot marketPlot(F& f,int type,int id){
 namespace K=MerseyKit;
 auto lot=K::plot(type,id,true);
 V p=f.o-merseyOrigin;
 // Surveyed rights of way at Barford, Dunley and Langsett. Test the
 // rear garden envelope in local axes so a change of plot order is safe.
 if(lot.house()){
  constexpr Bend passage[]={{3944,-1980},{1806,-3654},{1478,-3158},{-2966,-3830}};
  for(auto q:passage){
   float x=q.x-p.x,z=q.z-p.z;
   if(ab(x*f.dx+z*f.dz)<lot.half()+.39f&&ab(x*f.dz-z*f.dx-15.01f)<2.23f)
    lot.shortYard=true;
  }
 }
 if(!(ab(p.x-1660)<710&&ab(p.z+3450)<480)&&
    !(ab(p.x+3110)<540&&ab(p.z+4060)<390))return lot;
 // A pair of back-to-back petrol stations needs more depth than two
 // standard shop lots. Retain the first forecourt and a corner shop.
 if(type==K::Shell)for(int i=0;i<townCount;i++){
  auto& b=townWalls[i];
  if(b.type==K::Shell&&chord(b.centre-p)<26){
   lot=K::plot(K::Corner,id,true);break;
  }
 }
 V c=f.at(0,0,lot.setback()+5.25f)-merseyOrigin;
 for(int i=0;i<townCount;i++){
  auto& b=townWalls[i];
  float x=ab(c.x-b.centre.x)-b.x,z=ab(c.z-b.centre.z)-b.z;
  float across=f.dx?x:z,along=f.dx?z:x;
  if(along<5.25f&&across<lot.half()&&across>lot.half()-.55f){
   // A narrow terrace needs its full stair landing and door reveal.
   float shift=lot.house()?mx(0,3.59f-(across-.04f)):0;
   if(shift>0){
    V direction={float(f.dx),0,float(f.dz)};
    V move=direction*(dot(c-b.centre,direction)>0?shift:-shift);
    f.o+=move;c+=move;
   }
   lot.p.half=across-.04f+shift;
  }
 }
 if(townCount>=int(sizeof(townWalls)/sizeof(*townWalls)))fail("market town capacity");
 townWalls[townCount++]={c,f.dx?lot.half():5.25f,f.dx?5.25f:lot.half(),lot.t};
 return lot;
}
static void plot(F f,int t,bool canonical=false){
 int id=70000+buildingN++;
 if(id>=92000)fail("housing allocation");
 auto lot=marketPlot(f,t,id);t=lot.t;
#ifdef HAVEN_CARTOGRAPHY
 cartographicTypes[id-70000]=t;
#endif
 f.group=id*100;int first=length;
 MerseyKit::construct(f,lot);
 if(t<=MerseyKit::Manor&&out)auditFront(f,first,id,t);
 if(canonical||!sample[t].owner)sample[t]={f,id,length-first};
 detailRows+=length-first;
}
static void footway(F f,int count,int style,U seed){
 // Local -Z is towards the kerb, with a continuous 1.5m walking strip.
 U paving=style==1?0xa19e99:0xbab4a8;
 f.b(0,-.07f,.76f,2*count,.208f,4.44f,paving);
 f.b(0,-.07f,-2.22f,2*count-8,.208f,1.52f,paving);
 // Dropped kerbs align with both ends of a crossing. Six shallow
 // courses fall to road level, with a band of red tactile pavers.
 for(int k=-1;k<=1;k+=2){
  PropTag ramp(32);F g=f.sub((count-2)*k,0,0).item();
  for(int j=0;j<6;j++){
   float h=.013f+j*.021f;
   g.b(0,-.07f,-2.853f+.25333f*j,4,h+.07f,.254f,j>2?0xbb745e:paving);
   if(j==4)for(int q=-10;q<=10;q++)g.b(q*.18f,h,-1.844f,.086f,.009f,.088f,0xd69878);
  }
 }
 for(int j=4-count;j<count-4;j+=2)
  f.b(j+1,.03f,-2.956f,1.99f,.121f,.155f,tint(0xbcb8b0,int(hash(seed+j)%13)),0);
 for(int i=-3;i<=3;i++){
  float x=29*i+4;
  {PropTag prop(7);lantern(f.sub(x,.138f,-2.46f).item());}
  if(i%2==0)tree(f.sub(x+11,.138f,-2.26f).item(),i+seed,.92f);
 }
 for(int j=-1;j<=1;j+=2){
  {PropTag prop(2);bench(f.sub(51*j,.138f,-2.39f).item());}
  {PropTag prop(style==1?1:0);refuse(f.sub(51*j+1.7f,.138f,-2.28f).item(),style==1,teal);}
  if(!style){PropTag prop(12);pot(f.sub(44*j,.138f,-2.4f).item(),.72f,walnut,seed+j);}
 }
 if(!style){
  {PropTag prop(4);shelter(f.sub(19,.138f,-2.38f).item());}
  {PropTag prop(5);phone(f.sub(-22,.138f,-2.21f).item());}
  {PropTag prop(6);postBox(f.sub(9,.138f,-2.31f).item());}
  {PropTag prop(3);cycles(f.sub(78,.138f,-2.24f));}
 }
 Props::streetscape(f,seed,style);
 if(walkCount<1024)walks[walkCount++]=f.sub(0,.14f,-.68f);
}
static void strip(F f,int style,int key){
 U seed=hash(key);footway(f.sub(0,0,8),109,style,seed);
 int n=style==1?19:style==3?13:15;
 int types[19];float half[19],w=0;
 for(int j=0;j<n;j++){
  U choice=hash(seed+j*2753);
  int t=style==0?parade[(j+(key==1?0:seed%14))%14]:style==1?1+choice%4:
    style==2?civic[(j+seed%14)%14]:style==3?4+choice%3:
    // Put the handful of tall buildings together at the Exchange.
    // Step down through converted mills, brick chambers and hotels by the river.
    style==4?(((key==197&&j==11)||(key==199&&j==12))?27:
      ((key==197&&j==9)||(key==199&&j==14)||(key==195&&j==4))?26:
      choice%8==0?28:choice%3==0?12:choice%5==0?11:25):
    style==5?(j%3==0?34:33):style==6?home[j%14]:style==7?(j%3==0?17:j%3==1?16:15):j==6?39:18+choice%5;
  types[j]=t;half[j]=MerseyKit::plot(t,70000+buildingN+j,true).half();w+=2*half[j];
 }
 float gap=mn(style==1?.14f:.29f,(214-w)/(n-1));
 float x=-(w+gap*(n-1))*.5f;
 for(int j=0;j<n;j++){
  x+=half[j];int t=types[j];
  F a=f.sub(x,.138f,9.28f);
  bool canonical=(key==1&&j<12)||(key==2&&j<9)||(key==3&&j<14);
  plot(a,t,canonical);
  if(t==18||t==19||t==20){
   for(int k=-1;k<=1;k+=2)table(a.sub(k*2.28f,0,.39f,1).item(),oak,t==18);
  }
  if(t>=13&&t<24&&t!=17&&j%2==1){PropTag prop(10);signboard(a.sub(-1.82f,0,-.55f).item(),t==14?"BAKE":t==21?"COD":"OPEN");}

  x+=half[j]+gap;
 }
}
static void mark(int index,float x,float z,int direction=0,float y=0){
 F f=site(x,z,direction,y).owner(94000+index);
 int first=length;
 if(index!=3&&index!=1&&index!=5&&index!=4&&index!=0&&index!=10)f.b(0,-.12f,23,64,.163f,64,0xb3a99c);
 merseyMark(f,index);
 sample[40+index]={f,94000+index,length-first};landmarkN++;
}
#include "mersey_parcels.inc"
static void countryside();
static void city(){
 townCount=0;
 buildingN=walkCount=landmarkN=forestN=detailRows=0;
 houses=repairs=identical=0;for(auto& key:frontages)key={};
 for(auto& p:sample)p={};
 strip(site(-300,0),0,1);strip(site(-300,0,2),0,11);
 strip(site(-1020,720),6,2);strip(site(-1020,720,2),1,12);
 strip(site(540,-480),2,3);strip(site(540,-480,2),3,13);

 Parish::protect();
 // Keep the crowded shopping spine facing onto the old coaching road.
 Parish::chapelRow(-300,-240,0,192);
 Parish::chapelRow(-540,-240,1,191);
 Parish::chapelRow(-540,-240,2,190,true);
 Parish::chapelRow(-300,-240,0,193,true);
 Parish::chapelRow(300,0,0,194,true);
 Parish::chapelRow(540,0,4,195);
 Parish::chapelRow(-540,0,0,196);
 Parish::chapelRow(300,-240,4,197);
 Parish::chapelRow(540,-240,1,198);
 Parish::chapelRow(540,-240,4,199,true);
 // Docks on the west bank, leisure and hotels on the east.
 for(int j=0;j<4;j++)for(int side=-1;side<=1;side+=2){
  float x=side*(300+240*j);
  strip(site(x,3360),side<0?5:8,630+j+side*29);
  if(j!=2)strip(site(x,3120),side<0?5:3,730+j+side*29);
 }
 plot(site(-2420,-2806),38,true);plot(site(-2340,-2806),17);
 plot(site(-2450,-2806),33);plot(site(-2480,-2806),34,true);
 for(int side=-1;side<=1;side+=2){
  strip(site(2700*side,1920),7,1500+side);
  strip(site(1260*side,-1920,2),3,1510+side);
 }
 mark(0,3520,-3244,0,86);mark(1,-60,0,1);mark(2,300,-228,2);
 mark(3,-2640,-2806);mark(4,-790,3424,2);mark(5,780,3476,2);
 mark(6,112,3463);mark(7,-780,468);mark(8,300,-12);
 mark(9,1020,948);mark(10,-1740,1536,0,26);mark(11,-540,228);
 mark(12,540,12,2);mark(13,-252,492,2);mark(14,965,3468);
 countryside();
 Parish::lotsAlongWays();
 for(int t=0;t<40;t++)if(!sample[t].owner)fail("Missing Kingshaven type");
 if(out)logline("HAVEN developments=%d homes_and_shops_rows=%d landmarks=%d walks=%d",buildingN,detailRows,landmarkN,walkCount);
}
