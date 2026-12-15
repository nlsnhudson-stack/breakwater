// Secondary fittings face the occupied room. Keep a clear route from the
// vestibule to the stairs and leave the full landing available upstairs.
static void noticeCase(F f,float w,int n,U trim){
 f.b(0,0,0,w,1.15f,.084f,trim,wood);
 f.b(0,.068f,-.042f,w-.132f,1.014f,.046f,0xaa7953,wood);
 for(int i=0;i<6;i++){
  F page=f.sub((i-2.5f)*w*.142f,.191f+.042f*(hash(n+i)%7),-.084f);
  page.b(0,0,0,w*.122f,.477f,.031f,i%3?chalk:0xf5d983,wood);
  page.b(0,.375f,-.023f,w*.101f,.054f,.016f,accent(n+i),wood);
  for(int k=0;k<3;k++)page.b(-.013f,.106f+.083f*k,-.023f,w*(.071f+.011f*(k%2)),.017f,.017f,iron,wood);
  page.b(0,.449f,-.034f,.03f,.03f,.028f,red,metal);
 }
}
static void wallClock(F f,float size,U c){
 f.b(0,0,0,size,size,.097f,c,wood);
 f.b(0,size*.068f,-.064f,size*.874f,size*.874f,.046f,cream,wood);
 for(int j=0;j<12;j++){
  float a=j*.523599f;
  f.b(size*.378f*sinf(a),size*(.476f+.378f*cosf(a)),-.096f,.039f,.042f,.029f,iron,metal);
 }
 f.b(0,size*.243f,-.114f,.036f,size*.269f,.028f,iron,metal);
 f.b(size*.112f,size*.478f,-.117f,size*.252f,.047f,.028f,ox,metal);
}
static void panelling(F f,float w,U c){
 int count=int(w/.769f);
 f.b(0,0,0,w,1.114f,.074f,c,wood);
 for(int j=0;j<count;j++){
  float x=w*((j+.5f)/count-.5f);
  f.b(x,.082f,-.048f,w/count-.102f,.962f,.041f,tint(c,23),wood);
  f.b(x,.148f,-.071f,w/count-.215f,.831f,.02f,c,wood);
 }
 f.b(0,1.114f,-.014f,w,.069f,.144f,tint(c,19),wood);
}
static void domesticWalls(F f,const Plot& a){
 int t=a.t,n=a.n;float r=a.half();
 F stairs=f.sub(r-1.748f,0,4.809f,1);
 if(t==ThreeBed){
  F end=f.sub(-1.518f,0,5.192f);
  // A child's drawing ledge over an oak toy chest.
  end.b(0,.055f,0,3.358f,2.796f,.085f,0x497781,wood);
  end.b(0,1.19f,-.099f,3.299f,.081f,.239f,oak,wood);
  for(int i=-1;i<=1;i++){
   F picture=end.sub(i*1.004f,1.292f,-.053f);
   print(picture,.872f,1.071f,n+i);
   picture.b(.017f,1.043f,-.039f,.093f,.084f,.034f,brass,metal);
  }
  end.b(0,0,-.264f,2.256f,.56f,.442f,oak,wood);
  end.b(0,.56f,-.275f,2.314f,.071f,.477f,walnut,wood);
  for(int j=0;j<7;j++)end.b((j-3)*.143f,.63f,-.311f,.128f,.136f+.054f*(j%3),.152f,accent(n+j),wood);
  wallClock(stairs.sub(-.99f,1.623f,0),.572f,navy);
 }else if(t==Villa){
  panelling(stairs,4.483f,0x365a54);
  for(int j=-1;j<=1;j++)print(stairs.sub(j*1.314f,1.448f,0),1.134f,1.216f,n+j);
  F credenza=stairs.sub(-.436f,0,-.443f);
  cabinet(credenza,2.581f,0x665341,4);
  radio(credenza.sub(-.55f,.904f,0));
  pot(credenza.sub(.793f,.904f,0),.304f,brass,n|1);
 }else if(t==Bungalow){
  F wall=f.sub(-.531f,0,7.193f);
  wallClock(wall.sub(0,1.656f,0),.681f,walnut);
  print(f.sub(-3.887f,1.394f,7.203f),1.733f,.922f,n+1);
  F end=f.sub(r-.369f,0,3.322f,1);
  panelling(end,3.533f,0x4b7561);
  noticeCase(end.sub(.2f,1.381f,0),2.684f,n,oak);
  standardLamp(f.sub(r-1.152f,0,1.667f),0xefb75a);
 }else if(t==Farmhouse){
  // A country dresser carries a row of blue-rimmed plates and preserve jars.
  F dresser=f.sub(-1.103f,0,4.48f);
  cabinet(dresser,3.577f,0x577267,6);
  dresser.b(0,.904f,.264f,3.549f,1.663f,.116f,0x324e44,wood);
  for(int j=-1;j<=1;j+=2)dresser.b(j*1.738f,.904f,.159f,.085f,1.68f,.352f,0x587065,wood);
  for(int j=0;j<3;j++)dresser.b(0,1.406f+j*.564f,.152f,3.524f,.071f,.365f,oak,wood);
  for(int j=-3;j<=3;j++){
   F plate=dresser.sub(j*.443f,1.477f,.113f);
   plate.b(0,0,0,.372f,.373f,.043f,porcelain);
   plate.b(0,.037f,-.023f,.303f,.304f,.024f,navy);
   plate.b(0,.067f,-.042f,.241f,.241f,.019f,chalk);
   dresser.b(.391f*j,2.041f,.079f,.186f,.228f,.183f,j%2?ox:0xcb923e,wood);
   dresser.b(.391f*j,2.269f,.079f,.192f,.06f,.193f,chalk,wood);
  }
  radio(dresser.sub(-.855f,.904f,.023f));
  mug(dresser.sub(.937f,.904f,-.072f),cream);
  wallClock(stairs.sub(-1.041f,1.586f,0),.758f,walnut);
 }else if(t==Manor){
  F wall=f.sub(-.536f,0,4.839f);
  panelling(wall,5.218f,walnut);
  wall.b(0,1.181f,0,5.218f,1.716f,.083f,0x563747,wood);
  wall.b(0,1.292f,-.082f,2.824f,1.406f,.119f,brass,metal);
  print(wall.sub(0,1.357f,-.155f),2.675f,1.254f,n);
  for(int j=-1;j<=1;j+=2){
   F sconce=wall.sub(j*1.972f,1.392f,-.114f);
   sconce.b(0,0,0,.174f,.701f,.139f,brass,metal);
   sconce.b(0,.289f,-.141f,.089f,.089f,.276f,brass,metal);
   sconce.b(0,.361f,-.241f,.253f,.34f,.214f,ember,lamp);
   sconce.b(0,.701f,-.24f,.312f,.082f,.279f,brass,metal);
  }
  panelling(stairs,4.452f,walnut);
 }else if(t==Paired||t==TwoBed){
  for(int j=-1;j<=1;j+=2)print(stairs.sub(j*.883f,1.631f,0),1.097f,.844f,n+j);
 }else if(t==TownHouse){
  wallClock(stairs.sub(-1.086f,1.641f,0),.606f,walnut);
  print(stairs.sub(.776f,1.431f,0),1.521f,1.031f,n);
 }
}
static void residentialLobby(F f,const Plot& a){
 int t=a.t,n=a.n;float r=a.half();
 F wall=f.sub(r-1.749f,0,4.813f,1);
 if(t==Council){
  // Shared wash house and caretaker's noticeboard below the tenancies.
  panelling(wall,4.439f,teal);noticeCase(wall.sub(0,1.451f,0),3.216f,n,teal);
  F back=f.sub(-1.204f,0,9.586f);
  back.b(0,0,.459f,8.398f,2.997f,.164f,0x517272,wood);
  back.b(0,1.55f,.357f,8.418f,.051f,.401f,porcelain);
  for(int j=-2;j<=2;j++){
   F machine=back.sub(j*1.357f,0,-.119f);
   machine.b(0,0,0,1.236f,1.24f,1.052f,porcelain,metal);
   machine.b(0,.132f,-.528f,.84f,.758f,.097f,steel,metal);
   machine.b(0,.221f,-.593f,.682f,.592f,.065f,slate,pane);
   machine.b(.264f,.976f,-.55f,.453f,.153f,.048f,ink,metal);
   machine.b(-.383f,.972f,-.568f,.157f,.163f,.072f,steel,metal);
   for(int i=0;i<3;i++){
    machine.b(.218f*i,1.601f,.391f,.186f,.304f,.177f,accent(n+j+3*i),wood);
    machine.b(.218f*i,1.905f,.391f,.092f,.066f,.098f,cream,wood);
   }
  }
  back.text("WASH HOUSE",0,2.312f,.353f,.362f,cream,1.236f);
  seats(f.sub(2.427f,0,4.973f,3),4,teal);
  F table=f.sub(-2.639f,0,5.374f,3);
  cabinet(table,3.316f,stone,4);
  for(int i=0;i<5;i++)table.b(-.614f,.904f+i*.061f,0,.786f,.061f,.498f,accent(n+i),wood);
  table.b(.725f,.904f,0,.713f,.409f,.569f,0x44637c,wood);
  table.b(.725f,1.311f,0,.763f,.041f,.614f,glass,wood);
  f.b(0,.002f,3.607f,1.517f,.021f,5.825f,0x56746e,wood);
 }else if(t==Apartments){
  // Concierge, timber fins, indoor planting and a pair of visitor sofas.
  F reception=f.sub(-.749f,0,6.348f);
  till(reception,4.896f,0x43494c);
  for(int i=-11;i<=11;i++)reception.b(i*.201f,.148f,-.417f,.083f,.817f,.056f,oak,wood);
  F screen=f.sub(-.763f,0,9.779f);
  screen.b(0,0,0,7.832f,3.563f,.144f,0x28564b,wood);
  for(int i=-16;i<=16;i++)screen.b(i*.231f,0,-.117f,.089f,3.559f,.121f,0x98704b,wood);
  screen.b(0,1.359f,-.212f,5.093f,1.148f,.137f,0x213d39,metal);
  screen.text("THE QUAYS",0,1.746f,-.308f,.421f,brass,1.368f);
  for(int j=-1;j<=1;j+=2){
   sofa(f.sub(j*2.827f,0,3.232f,j<0?1:3),3,0x796858);
   pot(reception.sub(j*3.026f,0,-.136f),.758f,brass,n+j);
   print(wall.sub(j*.898f,1.286f,0),1.407f,1.448f,n+j);
  }
  carpet(f.sub(0,0,3.572f),2.666f,3.648f,0x346f6c);
  for(int j=0;j<3;j++)mount(f.sub(-2.236f+j*1.483f,0,6.354f),3.57f,brass,true);
 }
 // Brass-rimmed communal pigeonholes by the entrance.
 F postbox=f.sub(-r+.462f,0,2.265f,3);
 for(int i=0;i<12;i++){
  float u=(i%4-1.5f)*.597f,y=.763f+(i/4)*.414f;
  postbox.b(u,y,0,.558f,.381f,.271f,a.p.band,metal);
  postbox.b(u,y+.249f,-.149f,.418f,.048f,.041f,brass,metal);
 }
}
static void flatWalls(F f,const Plot& a){
 float r=a.half();int n=a.n;
 F wall=f.sub(r-1.746f,0,4.79f,1);
 if(a.t==DelBoy){
  // Patterned wall covering, gilt family frames and a drinks trolley.
  wall.b(0,0,0,4.43f,3.567f,.084f,0x864836,wood);
  for(int i=-9;i<=9;i++)wall.b(i*.221f,.118f,-.046f,.039f,3.448f,.032f,0xbc8958,wood);
  panelling(wall.sub(0,0,-.085f),4.391f,walnut);
  for(int i=-1;i<=1;i++){
   F frame=wall.sub(i*1.311f,1.443f,-.116f);
   frame.b(0,0,0,1.164f,1.399f,.107f,brass,metal);
   print(frame.sub(0,.059f,-.081f),1.041f,1.282f,n+i);
  }
  F back=f.sub(-2.656f,0,7.239f);
  back.b(0,0,0,3.538f,2.913f,.094f,0x7e302b,wood);
  for(int j=0;j<2;j++){
   back.b(0,1.417f+j*.514f,-.138f,3.374f,.062f,.239f,oak,wood);
   bottles(back.sub(0,1.479f+j*.514f,-.136f),18,n+j*17);
  }
  back.text("COCKTAILS",0,2.531f,-.074f,.247f,brass,1.291f);
  F tea=f.sub(1.913f,0,6.143f);
  for(int j=-1;j<=1;j+=2)tea.b(j*.528f,0,0,.056f,.864f,.541f,brass,metal);
  for(int j=0;j<2;j++)tea.b(0,.212f+j*.546f,0,1.188f,.075f,.611f,walnut,wood);
  mug(tea.sub(.303f,.833f,0),cream);mug(tea.sub(-.24f,.833f,0),ox);
  standardLamp(f.sub(3.137f,0,5.98f),0xe8bc78);
 }else if(a.t==Lofts){
  wall.b(0,0,0,4.426f,3.562f,.058f,0x8e4534,brick);
  for(int j=-1;j<=1;j+=2)print(wall.sub(j*.907f,1.275f,-.064f),1.514f,1.46f,n+j);
  F back=f.sub(-3.184f,1.34f,7.212f);
  print(back,2.96f,1.258f,n);
 }
}
static void commercialWall(F f,const Plot& a){
 int t=a.t,n=a.n;float r=a.half();
 bool hasStairs=a.p.floors>1;
 F wall=f.sub(r-(hasStairs?1.753f:.365f),0,4.825f,1);
 if(t==Corner||t==Greggs||t==TeaRoom||t==Bistro||t==Chips||t==Charity||t==Agent){
  U colour=a.p.band;
  if(t!=Corner)panelling(wall,4.423f,colour);
  if(t==Agent){
   board(wall.sub(-.973f,1.539f,-.053f),"SOLD",1.872f,colour,cream);
   print(wall.sub(.992f,1.443f,-.053f),1.532f,1.096f,n);
   print(f.sub(-2.133f,1.443f,7.119f),2.772f,1.268f,n+5);
  }else if(t==Charity){
   noticeCase(wall.sub(0,1.435f,-.043f),3.576f,n,colour);
  }else{
   const char* line=t==Greggs?"SAVOURY":t==TeaRoom?"LATTE":t==Bistro?"CATCH OF DAY":t==Chips?"SUPPERS":"OFFERS";
   board(wall.sub(-.937f,1.557f,-.043f),line,2.238f,colour,cream);
   print(wall.sub(1.164f,1.415f,-.043f),1.426f,1.217f,n);
  }
 }else if(t==Shell){
  for(int j=-1;j<=1;j+=2)provisions(wall.sub(j*1.219f,0,-.262f),n+j,false,10,3);
  board(wall.sub(0,1.939f,-.054f),"CAR CARE",2.917f,red,cream);
 }else if(t==School){
  noticeCase(wall.sub(-.613f,1.269f,-.047f),2.795f,n,navy);
  wallClock(wall.sub(1.369f,1.692f,-.004f),.721f,navy);
 }else if(t==Police){
  noticeCase(wall.sub(0,1.46f,-.038f),3.621f,n,navy);
  F notice=f.sub(1.113f,1.352f,7.104f);
  board(notice,"ENQUIRIES",2.874f,navy,chalk);
  wallClock(f.sub(-3.724f,1.533f,7.112f),.676f,navy);
 }else if(t==Hospital){
  board(wall.sub(-.973f,1.549f,-.028f),"A AND E",1.882f,a.p.band,chalk);
  board(wall.sub(1.013f,1.549f,-.028f),"X RAY",1.882f,a.p.band,chalk);
 }else if(t==Hotel){
  panelling(wall,4.432f,walnut);
  for(int j=-1;j<=1;j+=2)print(wall.sub(j*.963f,1.353f,-.041f),1.498f,1.326f,n+j);
 }else if(t==Practice){
  noticeCase(wall.sub(-.612f,1.294f,-.05f),2.767f,n,oak);
  wallClock(wall.sub(1.247f,1.515f,-.051f),.671f,navy);
 }
}
static void towerLobby(F f,const Plot& a){
 int t=a.t,n=a.n;float r=a.half();
 F end=f.sub(-.629f,0,9.861f);
 F wall=f.sub(r-1.746f,0,4.812f,1);
 if(t==Tower){
  // Shipping exchange. Arrival slots, cargo marks, distributed radio desks
  // and a glass case containing a profile of the company's mail steamer.
  end.b(0,0,0,8.126f,3.56f,.184f,0x24404a,metal);
  end.text("ATLANTIC",0,2.582f,-.128f,.506f,cream,1.608f);
  for(int i=-1;i<=1;i++){
   F place=end.sub(i*2.422f,.023f,-.114f);
   place.b(0,.829f,0,2.261f,1.511f,.086f,ink,metal);
   wallClock(place.sub(0,1.489f,-.078f),.733f,brass);
   place.text(i<0?"LONDON":i?"BOSTON":"LISBON",0,1.076f,-.077f,.225f,0xffc65a,1.232f);
  }
  for(int j=-1;j<=1;j+=2){
   F radioDesk=f.sub(j<0?-3.442f:2.416f,0,7.449f);
   cabinet(radioDesk,3.202f,teal,4);
   monitor(radioDesk.sub(.658f,.904f,.061f,2),.661f,n);
   radio(radioDesk.sub(-.574f,.904f,.047f));
   seat(radioDesk.sub(0,0,.714f,2),teal);
   seats(f.sub(j<0?-3.549f:2.667f,0,3.351f,j<0?1:3),4,0x476375);
  }
  cabinet(wall.sub(0,0,-.339f),3.854f,walnut,5);
  F ship=wall.sub(0,.904f,-.348f);
  ship.b(0,0,0,3.748f,.079f,.632f,brass,metal);
  ship.b(0,.079f,0,3.688f,1.244f,.591f,glass,pane);
  ship.b(0,.168f,0,2.426f,.177f,.307f,ox,metal);
  ship.b(0,.345f,0,2.867f,.183f,.369f,ink,metal);
  ship.b(0,.528f,0,1.862f,.233f,.293f,chalk,metal);
  for(int j=-1;j<=1;j++){
   ship.b(j*.46f,.761f,0,.219f,.253f,.21f,red,metal);
   ship.b(j*.46f,1.014f,0,.219f,.055f,.21f,iron,metal);
  }
  for(int j=-6;j<=6;j++)ship.b(.197f*j,.412f,-.193f,.063f,.063f,.026f,ember,lit);
  ship.b(0,1.321f,0,3.746f,.06f,.634f,brass,metal);
 }else{
  // The high-rise lobby is approached past three brushed-steel gates.
  // A brass skyline relief and low island desk replace the office desks.
  end.b(0,0,0,9.687f,3.542f,.212f,0x1b2b35,metal);
  for(int j=-17;j<=17;j++){
   float h=.848f+.12f*(hash(n+j)%15);
   end.b(j*.263f,0,-.147f,.213f,h,.107f,tint(brass,(j%4)*12),metal);
   end.b(j*.263f,h,-.147f,.214f,.033f,.113f,0xf3d58a,lit);
  }
  end.b(0,1.561f,-.253f,6.969f,.974f,.184f,0x1b2b35,metal);
  end.text("ONE KINGSWAY",0,1.822f,-.369f,.446f,cream,1.275f);
  F desk=f.sub(-.834f,0,6.91f);
  till(desk,5.134f,0x414d53);
  desk.b(0,.102f,-.396f,4.987f,.043f,.034f,ember,lamp);
  monitor(desk.sub(1.633f,1.07f,.041f,2),.629f,n);
  for(int i=-1;i<=1;i++){
   F gate=f.sub(-.877f+i*1.503f,0,4.073f);
   gate.b(0,0,0,.369f,1.052f,1.443f,steel,metal);
   gate.b(0,1.052f,0,.387f,.091f,1.453f,iron,metal);
   gate.b(0,1.143f,-.412f,.224f,.031f,.256f,0x7ee9ce,lit);
  }
  for(int j=-1;j<=1;j+=2){
   F tree=f.sub(j<0?-4.325f:3.24f,0,5.342f);
   pot(tree,.972f,brass,n+j);
   wall.b(j*1.694f,0,0,.096f,3.569f,.135f,0xf7dca3,lit);
  }
  wall.b(0,0,0,3.15f,3.55f,.079f,slate,metal);
  board(wall.sub(0,1.45f,-.074f),"DIRECTORY",2.852f,iron,cream);
  f.b(0,0,3.578f,3.42f,.012f,5.893f,0x314550,metal);
 }
}
static void groundDetails(F f,const Plot& a){
 if(a.house())domesticWalls(f,a);
 else if(a.t==Lofts||a.t==DelBoy)flatWalls(f,a);
 else if(a.t>=Corner&&a.t<=Police)commercialWall(f,a);
}
