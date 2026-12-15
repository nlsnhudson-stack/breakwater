struct Address {F f;int owner,rows;};
static Address sample[55];
static F walks[1024];
static int walkCount,buildingN,landmarkN,detailRows,forestN;
static constexpr int parade[]={18,14,22,19,23,20,13,21,15,24,16,17,25,28};
static constexpr int civic[]={29,30,31,32,25,26,28,9,10,11,12,37,36,33};
static constexpr int home[]={0,1,2,3,4,5,6,7,8,1,2,3,4,5};
struct Elevation {
 Q key;int id;
};
static Elevation frontages[8192];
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
 int key=h%8192;
 while(frontages[key].id&&frontages[key].key!=h)key=(key+1)%8192;
 if(frontages[key].id){identical++;logline("HAVEN repeated elevation owners=%d,%d",id,frontages[key].id);}
 frontages[key]={h,id};houses++;repairs+=MerseyKit::plot(t,id,true).works();
}
static void plot(F f,int t,bool canonical=false){
 int id=70000+buildingN++;
 if(id>=94000)fail("housing allocation");
 f.group=id*100;int first=length;
 merseyBuilding(f,t,id,true);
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
    style==4?((j==3||j==7)?27:j%4==2?26:choice%3==0?11:25):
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
static void countryside();
static void city(){
 buildingN=walkCount=landmarkN=forestN=detailRows=0;
 houses=repairs=identical=0;for(auto& key:frontages)key={};
 for(auto& p:sample)p={};
 strip(site(-300,0),0,1);strip(site(-300,0,2),0,11);
 strip(site(-1020,720),6,2);strip(site(-1020,720,2),1,12);
 strip(site(540,-480),2,3);strip(site(540,-480,2),3,13);
 // The two retail parades and residential quarters branch off both banks.
 for(int a=-5;a<=5;a++){
  if(!a)continue;
  int side=a<0?-1:1,idx=a*side;
  float x=side*(60+idx*240);
  for(int j=-6;j<=6;j++){
   if((a==-1&&!j)||(a==-4&&j==3)||(a==2&&j==-2))continue;
   if(a==-3&&j<3)continue; // Central station approach
   if((idx>3||ab(j)>3)&&((a*3+j+14)%3))continue;
   int z=240*j;
   int style=idx<=2&&ab(j)<2?4:idx<=3&&ab(j)<4?1:3;
   if(a==3&&j==3)style=7;
   if(j==2&&a==1)style=0;
   if(a==-4&&j==0)style=2;
   if(a==-5&&j==-3)style=5;
   if(a==5&&j==0)style=7;
   for(int k=0;k<2;k++){
    if((a==1&&j==0&&k==0)||(a==1&&j==-1&&k==1)||(a==2&&j==0&&k==1)||
       (a==-2&&j==1&&k==0)||(a==-1&&j==2&&k==1)||(a==4&&j==4&&k==0)||(a==2&&j==1&&k==0))continue;
    strip(site(x,z,k*2),style==4&&k&&idx==1?0:style,1000+a*71+j*2+k);
   }
  }
 }
 // Town centres have side streets; offset plots stop before the corner shops.
 for(int i=-2;i<=2;i++)for(int j=-2;j<=1;j++){
  if(i==-1||i==0||(!j&&i==1)||(i==1&&j==-1))continue;
  float x=i<0?-420:i==1?420:660;
  for(int k=0;k<2;k++){
   F f=site(x,j*240+120,1+2*k);
   f.b(0,-.069f,8,177,.207f,6,0xa8a7a4);
   for(int n=-5;n<=5;n++)plot(f.sub(n*14.3f,.138f,9.6f),n==1?26:n==3?10:(n+j)%2?11:25);
  }
 }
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
 mark(0,1740,-1344,0,32);mark(1,-60,0,1);mark(2,300,-228,2);
 mark(3,-2640,-2806);mark(4,-790,3424,2);mark(5,780,3476,2);
 mark(6,112,3463);mark(7,-780,468);mark(8,300,-12);
 mark(9,1020,948);mark(10,-1740,1536,0,26);mark(11,-540,228);
 mark(12,540,12,2);mark(13,-252,492,2);mark(14,965,3468);
 countryside();
 for(int t=0;t<40;t++)if(!sample[t].owner)fail("Missing Kingshaven type");
 if(out)logline("HAVEN developments=%d homes_and_shops_rows=%d landmarks=%d walks=%d",buildingN,detailRows,landmarkN,walkCount);
}
