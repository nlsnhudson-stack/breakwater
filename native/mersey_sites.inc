// Landside and dockside plots. +X runs along each frontage and +Z is
// depth from the arterial road. Keep the two-way entrances clear through
// the pavement and use the same physical owners as the rest of Kingshaven.
namespace Sites {
using namespace Grounds;
namespace K=MerseyKit;
static void apron(F f,float w,float d,U colour,float top=.012f){
 // Keep cuts local and avoid building-sized hardstanding in the page grid.
 int nx=1+int(w/23),nz=1+int(d/23);
 for(int i=0;i<nx;i++)for(int j=0;j<nz;j++)
  f.b(w*((i+.5f)/nx-.5f),-.16f,d*((j+.5f)/nz-.5f),w/nx,.16f+top,d/nz,colour,2);
}
static void walk(F f){
 Parish::walkway(f.o,V{float(f.dx),0,float(f.dz)});
}
static void loop(F a,float x,float back,float road,float width){
 // Two driveways, a connecting service road and an open pavement cut.
 for(int s=-1;s<=1;s+=2)way(a.sub(s*x,0,road,3),back-road,width,true);
 way(a.sub(-x-width*.5f,.003f,back),2*x+width,width,true);
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<5;j++)a.b(s*x+width*(j-2)*.18f,.011f,road+1,.13f,.014f,1.74f,chalk,2);
  for(int k=-1;k<=1;k+=2)bollard(a.sub(s*x+k*(width*.5f+1),.012f,road+1).item());
 }
}
static void carRow(F f,int n,int seed){
 for(int i=0;i<n;i++){
  F space=f.sub((i-(n-1)*.5f)*3.11f,0,0);
  space.b(-1.545f,0,0,.097f,.014f,5.84f,chalk,2);
  if(i==n-1)space.b(1.565f,0,0,.097f,.014f,5.84f,chalk,2);
  if(hash(seed+47*i)%10<4)continue;
  parked(space.sub(0,0,.13f*(int(hash(i+seed)%3)-1),hash(seed+i)%2?2:0).item(),i+seed);
 }
}
static void avenue(F a,float span,float start,int trees){
 for(int side=-1;side<=1;side+=2){
  F line=a.sub(side*span,0,start,1);
  for(int k=0;k<trees;k++){
   F q=line.sub(k*12,0,0);
   tree(q.sub(0,-.05f,0).item(),605+31*k+side,1.22f+.04f*(k%5));
   if(k+1<trees)q.item().b(6,-.05f,0,10,.89f,.9f,tint(0x435733,int(hash(k+side)%12)),leaf);
  }
 }
}
// Stand-alone weigh office with a working-width scale road, ticket window,
// open entrance, enamelled codes, brick piers and a pantile roof.
static void weighbridge(F f,const char* label){
 F h=f.sub(0,0,0).item();
 h.b(0,-.059f,0,7,.14f,5.1f,stone);
 h.b(0,.08f,2.42f,7,3.21f,.24f,0xa65639,brick);
 for(int s=-1;s<=1;s+=2){
  h.b(3.36f*s,.08f,0,.26f,1.04f,4.74f,0x924533,brick);
  h.b(3.36f*s,1.12f,0,.39f,.1f,4.74f,cream,brick);
  h.b(3.36f*s,1.22f,0,.11f,1.4f,4.74f,glass,pane);
  h.b(3.36f*s,2.62f,0,.24f,.67f,4.74f,0xa85836,brick);
  for(int j=-2;j<=2;j++)h.b(3.36f*s,1.2f,j*1.13f,.18f,1.45f,.085f,cream,wood);
  F bay=h.sub(2.095f*s,0,-2.43f);
  bay.b(0,.08f,0,2.64f,.93f,.22f,0x9e4a2e,brick);
  bay.b(0,1.01f,0,2.68f,.11f,.43f,cream,brick);
  bay.b(0,1.12f,0,2.62f,1.54f,.08f,glass,pane);
  for(int i=-1;i<=1;i++)bay.b(1.24f*i,1.12f,0,.102f,1.54f,.19f,cream,wood);
  for(int j=0;j<9;j++)h.b(0,3.29f+j*.14f,s*(2.63f-j*.31f),7.43f,.164f,.329f,
                            tint(0x893d27,j*2),brick);
  h.b(3.32f*s,0,-2.38f,.35f,3.29f,.35f,0x984833,brick|post);
  for(int j=0;j<8;j++)h.b(3.36f*s,3.29f+j*.14f,0,.23f,.14f,4.72f-.6f*j,0x9d5231,brick);
 }
 h.b(0,2.66f,-2.43f,7,.63f,.24f,0x9e4a2e,brick);
 h.b(0,4.55f,0,7.45f,.152f,.33f,0x5c302a,brick);
 h.b(0,3.2f,0,6.71f,.11f,4.95f,cream,wood);
 Marks::panel(h.sub(0,2.51f,-2.62f),label,6.28f,.76f,teal);
 desk(h.sub(-1.81f,.081f,.77f,3),1);
 till(h.sub(2.44f,.081f,.13f,1),2.53f,teal);
 mount(h,3.2f,cream,true);
 F deck=f.sub(8.48f,0,0).item();
 deck.b(0,0,0,4.45f,.061f,17.2f,0x565d5e,metal);
 for(int j=-7;j<=7;j++)deck.b(0,.057f,1.12f*j,4.33f,.02f,.038f,iron,metal);
 for(int s=-1;s<=1;s+=2){
  deck.b(s*2.31f,0,0,.14f,.17f,17.51f,ochre,metal);
  Marks::rail(deck.sub(s*2.49f,0,0,1),10.9f,teal,6);
  F end=deck.sub(-2.64f,0,s*7.99f,s>0?2:0);
  end.b(0,0,0,.14f,2.61f,.14f,iron,metal);
  Marks::panel(end.sub(0,1.65f,-.15f),"5 MPH",1.56f,.65f,red);
 }
}
static void arrivals(){
 // Frontages are entirely south of the airport access road, over 240 m
 // from the runway centre. No alterations to gates or taxi clearances.
 F a=site(-2640,-2620,1);
 loop(a,120,118,4.5f,9);
 apron(a.sub(0,0,9),228,8.9f,0xb6ac99,.11f);
 apron(a.sub(0,0,24.5f),228,22,0x99938a,.046f);
 constexpr int type[]={K::Practice,K::Corner,K::Greggs,K::Hotel,K::Bistro,K::TeaRoom,K::Agent};
 for(int j=-3;j<=3;j++){
  float x=j*14.f;
  plot(a.sub(x,.11f,13.45f),type[j+3]);
  F p=a.sub(x-6.7f,.11f,11.86f);
  if(j&1)lantern(p.item());else pot(p.item(),.87f,teal,27+j);
 }
 for(int s=-1;s<=1;s+=2){
  F q=a.sub(s*73,.11f,11.91f);
  Grounds::shelter(q.item(),s<0?"TERMINAL":"LONG STAY",navy);
  bench(q.sub(6,0,0).item());
  postBox(q.sub(-6,0,0).item());
  tree(q.sub(12,0,0).item(),118+s,1.41f);
  walk(a.sub(69*s,.11f,8.1f));walk(a.sub(20*s,.11f,8.1f));
  F forecourt=a.sub(81*s,0,31);
  apron(forecourt,59,29,0x545b60);
  carRow(forecourt.sub(0,.012f,-7),14,138+s);
  carRow(forecourt.sub(0,.012f,7),14,89+s);
  apron(a.sub(s*113,0,31),5,8,0x555960);
 }
 F canopy=a.sub(0,.11f,11.65f).item();
 for(int s=-1;s<=1;s+=2)canopy.b(s*4.12f,0,0,.21f,3.26f,.21f,brass,metal);
 canopy.b(0,3.25f,.44f,9.48f,.23f,3.93f,teal,metal);
 for(int i=-7;i<=7;i++)canopy.b(i*.614f,3.472f,.44f,.072f,.069f,3.93f,brass,metal);
 Marks::panel(canopy.sub(0,3.18f,-1.56f),"HOTEL RECEPTION",8.74f,.65f,teal);
 for(int j=0;j<4;j++)Marks::luggage(canopy.sub(2.5f+j*.34f,0,-.62f),accent(j*3));
 // Three independently accessible long-stay rows with open aisles.
 apron(a.sub(0,0,82),231,62,0x555e63);
 for(int j=-2;j<=2;j++)for(int i=-1;i<=1;i++){
  F bays=a.sub(j*43,.012f,82+i*18);
  carRow(bays,10,j*321+i*35+64);
 }
 for(int j=-2;j<=2;j++){
  F island=a.sub(j*43-18,0,82);
  flood(island.sub(0,.012f,0).item(),10);
  for(int s=-1;s<=1;s+=2)bollard(island.sub(0,.012f,1.23f*s).item());
 }
 meadow(a.sub(-114,-.05f,126),39,450);
 for(int j=-2;j<=2;j++)boards(a.sub(j*43,0,110.54f,2),j&1?"CAR HIRE":"LONG STAY",navy);
}
static void airMail(){
 F a=site(-2640,-2620,3);
 loop(a,115,111,4.5f,10);
 apron(a.sub(0,0,57),220,105,0x767a7b,-.014f);
 way(a.sub(-110,0,23),220,9,true);
 way(a.sub(-110,0,93),220,9,true);
 for(int i=-1;i<=1;i++){
  float x=i*67.f;
  F h=a.sub(x,-.014f,66);
  store(h.item(),i<0?"AIR PARCELS":i?"CATERING":"FLIGHT STORES",i<0?ox:i?navy:teal);
  for(int s=-1;s<=1;s+=2){
   F bay=h.sub(s*16,0,-23.1f);
   wagon(bay.item(),accent(i+4+s),i?cream:orange);
   for(int k=-1;k<=1;k+=2)bay.b(k*2.06f,0,0,.103f,.015f,12,ochre,2);
   flood(h.sub(s*26.5f,0,-16).item(),11);
   for(int j=-2;j<=2;j++)Props::cargo(h.sub(!i&&s>0?22.f:s*8,0,-20+j*1.51f).item(),j&1);
  }
  tug(h.sub(-6,0,20,3).item(),2);
 }
 weighbridge(a.sub(0,-.014f,36.9f),"AIR FREIGHT");
 for(int s=-1;s<=1;s+=2){
  meadow(a.sub(s<0?-102:12,-.05f,14.2f),16,37+s);
  Marks::panel(a.sub(s*101,2.25f,11).item(),"FREIGHT",6.15f,.83f,navy);
  for(int k=-1;k<=1;k+=2)a.sub(s*101+k*2.74f,-.014f,11).item().b(0,0,0,.12f,2.34f,.12f,steel,metal);
 }
 fence(a.sub(-108,-.05f,120),36);
}
// Former tram sheds reused by the airport coach company. The two
// end arches lead straight through to the fuel and wash road behind.
static void coaches(){
 F a=site(-2240,-2800,2);
 loop(a,83,91,4,9);
 apron(a.sub(0,0,45),157,82,0x717778,-.017f);
 way(a.sub(-78.5f,0,22),157,9,true);
 way(a.sub(-78.5f,0,69),157,8,true);
 F sheds=a.sub(31,-.017f,45);
 for(int i=-1;i<=1;i++){
  F hall=sheds.sub(i*19,0,0).item();
  hall.b(0,-.13f,0,19,.14f,31.4f,0x8d9695);
  Marks::vault(hall.sub(0,6.14f,0),19,3.37f,32.13f,0x425465);
  for(int s=-1;s<=1;s+=2){
   F end=hall.sub(0,0,s*15.61f,s>0?2:0);
   end.b(0,5.03f,0,19,1.11f,.35f,0x963d2a,brick);
   for(int k=-1;k<=1;k+=2){
    end.b(k*8.44f,0,0,2.08f,5.03f,.35f,0x984730,brick|post);
    end.b(k*7.45f,0,-.23f,.4f,5.08f,.34f,stone,brick);
    for(int l=1;l<=6;l++)end.b(k*7.45f,.45f*l,-.41f,.39f,.201f,.03f,ox,metal);
   }
   Marks::panel(end.sub(0,5.049f,-.23f),i<0?"ARRIVALS":i?"AIRPORT EXPRESS":"AVEN COACHES",12,.973f,teal);
  }
  for(int k=-3;k<=3;k++){
   hall.b(0,5.86f,k*4.89f,19,.28f,.25f,iron,metal);
   mount(hall.sub(0,0,k*4.89f),5.86f,cream);
   for(int s=-1;s<=1;s+=2){
    float x=s*9.24f;
    hall.b(x,0,k*4.89f,.52f,6.1f,.47f,0x944731,brick|post);
    if(k==3||i*s<1)continue;
    hall.b(x,0,k*4.89f+2.445f,.28f,3.71f,4.49f,0xa9593d,brick);
    hall.b(x,3.71f,k*4.89f+2.445f,.116f,2.43f,4.49f,glass,pane);
    for(int j=1;j<=5;j++)hall.b(x,3.71f,k*4.89f+j*.815f,.19f,2.43f,.082f,cream,metal);
   }
  }
  for(int s=-1;s<=1;s+=2){
   hall.b(s*5,.011f,0,.14f,.014f,28,ochre,2);
   if(!i||s<0)shuttle(hall.sub(s*5,.011f,0,i<0?2:0).item(),i>=0);
  }
 }
 for(int i=-3;i<=3;i++){
  F q=a.sub(31+i*10,-.017f,78.9f);
  shuttle(q.item(),i%3!=0);
  for(int s=-1;s<=1;s+=2)q.b(s*2,0,0,.127f,.023f,12.7f,chalk,2);
 }
 F station=a.sub(-39,.097f,37);
 station.b(0,-.22f,6,68,.22f,31,0xb1aca6);
 plot(station.sub(-20,0,0),K::Fire);
 plot(station,K::Garage);
 plot(station.sub(20,0,0),K::Practice);
 carRow(a.sub(-39,-.017f,58),14,1476);
 for(int i=-2;i<=2;i++){
  F q=a.sub(30*i,-.017f,8.65f);
  Grounds::shelter(q.item(),i%2?"PARK AND RIDE":"AIRPORT EXPRESS",i%2?teal:navy);
  q.b(0,-.071f,3.6f,30,.141f,3.2f,0xb5ada0);
  walk(q.sub(0,.07f,3.6f));
  tree(q.sub(11,0,0).item(),74+i,1.03f);
 }
 meadow(a.sub(-72,-.05f,101),25,121);
}
// Workers' cottages on one side of the approach and old coach houses on
// the other. The rear courts connect to the main road at both ends.
static void approach(){
 avenue(site(-2640,-2474,0),10,0,15);
 avenue(site(-2640,-2076,0),10,0,11);
 for(int s=-1;s<=1;s+=2){
  F a=site(-2640,-2197,s>0?1:3);
  loop(a,88,54,4.5f,7.5f);
  apron(a.sub(0,0,8.44f),166,7.7f,0xb6ac9f,.089f);
  for(int j=-7;j<=7;j++){
   float x=j*10.27f+(j<0?-1.15f:j>0?1.15f:0.f);
   int t=!j?(s>0?K::Corner:K::Local):j%4==0?K::Cottage:
        (j+s)%3?K::ThreeBed:K::TwoBed;
   F plotAt=a.sub(x,.089f,12.16f);
   plot(plotAt,t);
   if(j){
    plotAt.b(0,-.16f,10.6f,10.25f,.147f,21,0x7d8a4c,1);
    F wall=plotAt.sub(5,-.014f,18).item();
    wall.b(0,0,0,.178f,1.18f,6,0x995940,brick);
    wall.b(0,1.18f,0,.243f,.126f,6.05f,stone,brick);
   }
   if(j%3==1)tree(plotAt.sub(-4.09f,0,-1.27f).item(),hash(j+s)%153,1.16f);
   if(j%3==-1)lantern(plotAt.sub(-4,0,-1.39f).item());
   if(j%3==0)refuse(plotAt.sub(4.28f,0,-1.44f).item(),true,teal);
  }
  for(int j=-2;j<=2;j++)walk(a.sub(31*j,.089f,7.19f));
  apron(a.sub(0,0,43),168,14,0x727171);
  for(int j=-2;j<=2;j++){
   carRow(a.sub(33*j,.012f,40),6,143+j+s);
   lantern(a.sub(33*j+11,.012f,39).item());
  }
  for(int j=-3;j<=3;j++){
   if(j==-2||j==2)continue;
   F f=a.sub(j*20,.063f,64);
   f.b(0,-.17f,6,17,.17f,21,0xb8b1a4);
   plot(f,s<0?(j?K::Warehouse:K::Garage):(j?K::Paired:K::Practice));
  }
  meadow(a.sub(-78,-.05f,88),27,s+81);
 }
}
static void laybys(){
 // Keep junctions and the main customs gate clear. Recessed parking
 // leaves the carriageway full width, including both roads at each end.
 for(int i=0;i<6;i++){
  constexpr int stops[]={-1061,-916,-686,-523,-377,-234};
  F f=site(stops[i],3376);
  apron(f,111,13,0x62686a);
  for(int s=-1;s<=1;s+=2)apron(f.sub(49*s,0,-8),13,3.1f,0x62686a);
  for(int j=-2;j<=2;j++){
   float x=j*17.6f;
   f.b(x,.013f,1.1f,16.51f,.011f,.122f,chalk,2);
   for(int s=-1;s<=1;s+=2)f.b(x+s*8.57f,.013f,3.42f,.118f,.011f,4.53f,ochre,2);
   if(hash(191*i+34*j)%3)wagon(f.sub(x,.012f,3.42f,j<0?1:3).item(),accent(47+i-j),accent(i+7*j));
  }
  F edge=f.sub(0,.102f,9.71f);
  edge.b(0,-.194f,0,109,.194f,6.3f,0xb6aca0);
  Grounds::shelter(edge.sub(0,0,.94f).item(),i%2?"FERRY BUS":"DRIVERS",teal);
  for(int j=-1;j<=1;j+=2){
   bench(edge.sub(6*j,0,1.83f).item());walk(edge.sub(28*j,0,-.95f));
   for(int k=1;k<=3;k++)lantern(edge.sub(j*16*k,0,1.73f).item());
   if(i%2==0)tree(edge.sub(24*j,0,.63f).item(),41*i+j,1.04f);
  }
 }
}
static void quay(F f,int lengths){
 for(int j=0;j<lengths;j++){
  F segment=f.sub(6+j*12,0,0);
  segment.b(0,-4.1f,0,12,4.18f,1.28f,0x77624d,brick);
  F rail=segment.sub(0,.08f,0).item();
  rail.b(0,0,0,12,.142f,1.31f,stone,brick);
  Marks::rail(rail.sub(0,.142f,.19f),11.83f,teal,5);
  for(int s=-1;s<=1;s+=2){
   F fender=rail.sub(s*4.41f,-1.48f,-.816f);
   fender.b(0,0,0,.47f,1.387f,.41f,rubber,metal);
   fender.b(0,1.387f,0,.48f,.107f,.42f,ochre,metal);
  }
  if(j%3==1)lantern(segment.sub(0,.036f,1.65f).item());
 }
}
static void fishQuay(){
 // Turn south off the existing coast road. A back road serves open doors
 // on the seaward side of the sheds and a five-metre quayside pavement.
 F a=site(-387,3390,2);
 loop(a,174,72,4.5f,9);
 way(a.sub(-169.5f,0,19),339,8,true);
 apron(a.sub(0,0,45),339,44,0x898684,-.013f);
 apron(a.sub(0,0,9.76f),339,10.5f,0xb9b09d,.09f);
 for(int j=-2;j<=2;j++){
  float x=j*65.f;
  if(j==1||j==-2){
   F h=a.sub(x,-.013f,45);
   store(h.item(),j==1?"NET MAKERS":"COAST PACKING",j==1?teal:ox);
   for(int s=-1;s<=1;s+=2){
    for(int i=-2;i<=2;i++)Props::cargo(h.sub(8*s,0,-18.53f+i*1.23f).item(),i&1);
    flood(h.sub(25.5f*s,0,-18).item(),10);
    wagon(h.sub(16*s,0,18.9f,1).item(),j==1?ochre:blue,cream);
   }
  }else if(!j){
   F row=a.sub(0,.112f,34);
   row.b(0,-.207f,5,53,.207f,24,0xc1b7a6);
   plot(row.sub(-16,0,0),K::Bistro);
   plot(row,K::Chips);
   plot(row.sub(16,0,0),K::Local);
   for(int i=-3;i<=3;i++)if(i%2){
    table(row.sub(i*5.34f,0,-3.11f).item(),oak,1);
    Props::parasol(row.sub(i*5.34f+1.37f,0,-3.18f).item(),i>0?teal:ox);
   }
   carRow(a.sub(0,-.013f,56),11,923);
  }else{
   weighbridge(a.sub(x-5,-.013f,44),j<0?"PILOT OFFICE":"QUAY SCALES");
   for(int s=-1;s<=1;s+=2)for(int k=-2;k<=2;k++){
    F berth=a.sub(x+19*s,-.013f,45+k*4.27f);
    Marks::container(berth.item(),accent(53*k+21*j+s),k==2);
    if(hash(331*j+31*k+s)%3==1&&k!=2)Marks::container(berth.sub(0,2.6f,0).item(),teal,false);
   }
  }
  for(int s=-1;s<=1;s+=2){
   F q=a.sub(x+14*s,.09f,11.81f);
   if(j==0)Props::stall(q.item(),s+8);else tree(q.item(),63+j+s,1.14f);
   lantern(q.sub(9,0,.35f).item());
  }
  walk(a.sub(x,.09f,7.01f));
 }
 apron(a.sub(0,0,82),358,10.8f,0xb6aba0,.036f);
 quay(site(-567,3478),30);
 for(int j=-5;j<=5;j++)walk(a.sub(30*j,.036f,82));
 for(int j=-7;j<=7;j++)if(j%2)bench(a.sub(j*21,.036f,79,2).item());
}
static void boatyard(){
 F a=site(-1061,3390,2);
 loop(a,57,71,4.5f,8);
 apron(a.sub(0,0,38),105,65,0x827d74,-.016f);
 way(a.sub(-53,0,16),106,8,true);
 store(a.sub(22,-.016f,43).item(),"SHIP REPAIRS",0x416479);
 for(int j=-1;j<=1;j++){
  // A boatbuilder's half-finished hull on blocks. Each station carries
  // oak ribs, gunwales and temporary staging on either side.
  F cradle=a.sub(-29+j*13,-.016f,43).item();
  for(int i=-9;i<=9;i++){
   float width=2.61f-.019f*i*i;
   F rib=cradle.sub(0,0,i*1.83f);
   if(i%3==0)rib.b(0,0,0,1.87f,.67f,.96f,walnut,wood);
   rib.b(0,.66f,0,.61f,.48f,1.838f,oak,wood);
   for(int s=-1;s<=1;s+=2){
    for(int k=0;k<5;k++){
     float reach=width*(.21f+k*.182f);
     rib.b(s*reach,1.09f+.38f*k,0,width*.21f,.42f,.147f,oak,wood);
     if(k<=j+2)rib.b(s*(reach+.09f*width),1.07f+.38f*k,0,.097f,.39f,1.84f,k?teal:ox,wood);
    }
    rib.b(s*width*.94f,2.98f,0,.25f,.15f,1.861f,walnut,wood);
    if(i%3==0)rib.b(s*1.92f,0,0,.21f,2.66f,.242f,iron,metal);
   }
  }
 }
 apron(a.sub(0,0,81.32f),120,11.8f,0xb5ab9d,.036f);
 quay(site(-1121,3478),10);
 for(int j=-1;j<=1;j++)walk(a.sub(32*j,.036f,81.3f));
}
// Short-stay car hire to the west and a crew court east of the terminal
// crossing. Their service lanes feed the two entrances on the north loop.
static void terminalCourt(){
 for(int side=-1;side<=1;side+=2){
  F court=site(-2640+side*64,-2780,2);
  apron(court.sub(0,0,14),104,31,0x71797b,.022f);
  way(court.sub(-52,.024f,23),104,8,true);
  for(int s=-1;s<=1;s+=2){
   way(court.sub(s*48,.023f,19,3),21,8,true);
   flood(court.sub(42*s,.022f,17).item(),8.65f);
   meadow(court.sub(s*22-18,-.05f,30.6f),7,875+side*17+s);
  }
  if(side<0){
   for(int j=-1;j<=1;j++){
    carRow(court.sub(22*j,.022f,3),6,857+j*25);
    carRow(court.sub(22*j,.022f,16),6,462+j*29);
   }
   for(int i=-1;i<=1;i+=2){
    F island=court.sub(i*38,.022f,8);
    Grounds::shelter(island.item(),i<0?"RETURNS":"HIRE CARS",i<0?ox:teal);
    for(int j=0;j<3;j++)Props::buggy(island.sub(1.21f*j,0,3,1).item(),true);
   }
  }else{
   F hall=court.sub(0,.12f,3);
   apron(court.sub(0,0,8.38f),87,19,0xb4ae9d,.12f);
   int units[]={K::Practice,K::TeaRoom,K::Corner,K::Lofts,K::Chips,K::Bistro,K::Practice};
   for(int i=-3;i<=3;i++){
    plot(hall.sub(12.41f*i,0,0),units[3+i]);
    if(i%2)tree(hall.sub(12.41f*i-4,0,-3.1f).item(),301+i,1.14f);
    else bench(hall.sub(12.41f*i,0,-3.1f).item());
   }
   walk(hall.sub(17,0,-1.41f));walk(hall.sub(-17,0,-1.41f));
  }
 }
}
static void generate(){
 int start=length,plots=buildingN,people=Parish::peopleWays;
 arrivals();airMail();coaches();approach();terminalCourt();
 int port=length;
 laybys();fishQuay();boatyard();
 // Bonded transit cargo on the last strip between the tank farm
 // boundary fence and the quay loop. Leave a 10 m road for hauliers.
 F transit=site(-582,3390,2);
 apron(transit.sub(0,0,43),25,83,0x6f757a,.014f);
 way(transit.sub(3,.018f,4.5f,3),79,9,true);
 for(int j=0;j<12;j++){
  F bay=transit.sub(0,.014f,10+j*6.2f);
  bay.b(-6.2f,.01f,2.72f,10.13f,.013f,.13f,ochre,2);
  if(j==6||j==0)flood(bay.sub(-7,0,0).item(),13);
  else for(int k=0;k<=int(hash(j*71)%4);k++)
   Marks::container(bay.sub(-6.56f,k*2.6f,0).item(),k==1?ox:accent(71+j+k),!k&&j==11);
 }
 if(out)logline("HAVEN approach=%d waterfront=%d buildings=%d walks=%d",port-start,length-port,buildingN-plots,Parish::peopleWays-people);
}
} // namespace Sites
