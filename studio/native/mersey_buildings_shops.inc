// The brand determines the shop floor. Stock has individual cuttable rows
// for the packaging, labels and trays. Seed changes ranges and end displays.
static void chiller(F f,int n,int bays){
 FurnitureTag item(f.group);
 for(int i=0;i<bays;i++){
  F a=f.sub((i-.5f*(bays-1))*.936f,0,0);
  a.b(0,0,.253f,.936f,2.075f,.123f,slate,metal);
  a.b(0,0,0,.936f,.274f,.661f,iron,metal);
  a.b(0,1.893f,0,.936f,.201f,.661f,iron,metal);
  a.b(0,1.909f,-.334f,.806f,.107f,.026f,glass,lamp);
  for(int k=-1;k<=1;k+=2)a.b(.444f*k,.274f,0,.044f,1.619f,.625f,steel,metal);
  for(int j=0;j<4;j++){
   F rack=a.sub(0,.274f+j*.397f,0);
   rack.b(0,0,0,.881f,.048f,.592f,steel,metal);
   bottles(rack.sub(0,.048f,-.105f),6,n+j*31+i);
   rack.b(-.294f,.01f,-.306f,.181f,.072f,.021f,chalk,wood);
  }
  a.b(0,.274f,-.327f,.863f,1.606f,.025f,glass,pane);
  a.b(.356f,1.013f,-.362f,.035f,.416f,.048f,steel,metal);
 }
}
static void grocerBranch(F f,const Plot& a){
 int n=a.n;float r=a.half();
 if(a.t==Tesco){
  grocer(f,r,false);stocked(f,Market);
  chiller(f.sub(r-.691f,0,6.371f,1),n,4);
  F lane=f.sub(r-1.204f,0,2.824f,1);
  till(lane,1.765f,navy);
  lane.b(0,.82f,.443f,2.194f,.089f,.18f,ink,metal);
  lane.b(-.66f,1.074f,.146f,.302f,.196f,.262f,accent(n),wood);
  lane.b(-.66f,1.269f,.146f,.151f,.089f,.188f,cream,wood);
 }else{
  for(int j=0;j<3;j++)provisions(f.sub(-r+.612f,0,1.734f+j*2.649f,3),n+9*j,false,12,4);
  for(int j=0;j<2;j++){
   F shelf=f.sub(-1.861f,0,3.406f+j*2.069f,3);
   provisions(shelf,n+j,false,10,3);
   provisions(shelf.sub(0,0,.466f,2),n+21+j,false,10,3);
  }
  chiller(f.sub(-1.446f,0,9.767f),n,5);
  till(f.sub(1.941f,0,2.236f),2.176f,teal);
  board(f.sub(-1.417f,2.289f,10.082f),"COLD DRINKS",3.833f,a.p.band,cream);
  F rack=f.sub(1.956f,0,5.016f);
  cabinet(rack,2.092f,walnut,4);
  for(int j=0;j<4;j++){
   F p=rack.sub((j-1.5f)*.473f,.904f,0);
   for(int k=0;k<5;k++)p.b(0,k*.021f,0,.416f,.021f,.548f,chalk,wood);
   p.b(0,.109f,.058f,.361f,.015f,.224f,accent(n+j),wood);
  }
  rack.b(0,1.081f,.231f,2.081f,.478f,.086f,teal,wood);
  rack.text("PAPERS",0,1.204f,.166f,.24f,cream,1.135f);
 }
}
// Television wall, laptop island, white goods and stacked collection cartons.
static void electrics(F f,const Plot& a){
 int n=a.n;float r=a.half();
 F wall=f.sub(0,0,9.916f);
 wall.b(0,0,0,2*r-.77f,3.845f,.377f,iron,metal);
 for(int i=0;i<2;i++)for(int j=-2;j<=2;j++){
  F screen=wall.sub(j*2.188f,.522f+i*1.38f,-.219f);
  screen.b(0,0,0,1.972f,1.142f,.09f,ink,metal);
  screen.b(0,.034f,-.053f,1.904f,1.075f,.026f,accent(n+i+j*17),21+hash(n+i+j)%3);
  screen.b(.535f,-.114f,-.073f,.438f,.183f,.04f,porcelain,wood);
  screen.b(.535f,-.064f,-.111f,.236f,.063f,.044f,0x821737,wood);
 }
 wall.text("TELEVISION",0,3.228f,-.214f,.379f,cream,1.273f);
 for(int j=-1;j<=1;j+=2)for(int k=0;k<2;k++){
  F island=f.sub(2.491f*j,0,3.745f+2.663f*k);
  cabinet(island,2.917f,a.p.band,5);
  island.b(0,.904f,0,3.142f,.061f,.856f,porcelain,metal);
  for(int i=-1;i<=1;i++){
   F laptop=island.sub(i*.916f,.965f,-.048f);
   laptop.b(0,0,0,.621f,.041f,.371f,steel,metal);
   laptop.b(0,.042f,0,.518f,.009f,.198f,iron,24);
   laptop.b(0,.041f,.179f,.621f,.356f,.031f,iron,metal);
   laptop.b(0,.066f,.159f,.579f,.311f,.011f,glass,(i+k+n)%2?21:22);
   laptop.b(.337f,.002f,-.151f,.104f,.032f,.131f,chalk,wood);
  }
 }
 for(int i=0;i<6;i++){
  F w=f.sub(-r+.761f,0,1.513f+i*1.084f,3);
  w.b(0,0,0,.953f,1.071f,.838f,i%3?porcelain:steel,metal);
  w.b(0,.141f,-.432f,.667f,.607f,.084f,slate,metal);
  w.b(0,.225f,-.486f,.484f,.425f,.051f,0x394754,pane);
  w.b(.158f,.859f,-.428f,.381f,.134f,.026f,iron,metal);
  w.b(-.295f,.844f,-.443f,.156f,.147f,.071f,steel,metal);
 }
 till(f.sub(2.468f,0,1.32f),2.562f,a.p.band);
 for(int i=0;i<6;i++){
  F p=f.sub(r-.798f,(i%3)*.697f,5.944f+(i/3)*1.843f,1);
  p.b(0,0,0,1.672f,.697f,.688f,0xc19761,wood);
  p.b(0,.137f,-.353f,.567f,.326f,.027f,cream,wood);
  for(int j=-1;j<=1;j+=2)p.b(j*.531f,0,-.348f,.045f,.697f,.021f,navy,wood);
 }
}
static void forecourt(F f,const Plot& a){
 U yellow=0xffca1a;
 f.b(0,-.161f,3.077f,13.561f,.16f,6.152f,0xaca89f);
 f.b(0,3.573f,2.869f,13.631f,.351f,5.429f,chalk,metal);
 f.b(0,3.749f,2.869f,13.631f,.247f,5.429f,yellow,metal);
 f.b(0,3.574f,.15f,13.633f,.119f,.048f,red,metal);
 for(int j=-1;j<=1;j+=2){
  F p=f.sub(j*2.764f,0,2.843f);
  p.b(0,0,0,1.439f,.127f,4.154f,stone);
  p.b(0,.127f,0,.494f,3.452f,.64f,porcelain,metal|post);
  for(int i=-1;i<=1;i+=2){
   F pump=p.sub(0,.127f,i*1.026f,i<0?0:2);
   pump.b(0,0,0,1.169f,1.632f,.664f,chalk,metal);
   pump.b(0,.091f,-.343f,1.165f,.597f,.046f,yellow,metal);
   pump.b(0,.093f,-.374f,1.16f,.089f,.046f,red,metal);
   pump.b(0,1.016f,-.351f,.652f,.401f,.066f,ink,metal);
   pump.b(0,1.192f,-.391f,.498f,.129f,.018f,glass,lit);
   if(!a.rich)continue;
   for(int k=-1;k<=1;k+=2){
    pump.b(k*.602f,.316f,.076f,.079f,1.119f,.081f,ink,metal);
    pump.b(k*.602f,.321f,-.089f,.079f,.073f,.336f,ink,metal);
    pump.b(k*.601f,.32f,-.241f,.079f,.613f,.081f,ink,metal);
    pump.b(k*.564f,.886f,-.296f,.149f,.278f,.124f,k>0?teal:ink,metal);
    pump.b(k*.525f,1.149f,-.261f,.071f,.176f,.079f,steel,metal);
   }
   pump.b(0,3.353f,0,1.768f,.094f,.371f,cream,lamp);
  }
 }
 if(a.rich){
  // Red-edged scallop on the yellow forecourt valance.
  F logo=f.sub(0,3.465f,.11f);
  logo.b(0,0,0,1.621f,1.159f,.094f,chalk,metal);
  logo.b(0,.113f,-.046f,.756f,.247f,.037f,red,metal);
  for(int i=-3;i<=3;i++){
   float h=.779f-.041f*i*i;
   logo.b(i*.159f,.273f,-.053f,.164f,h,.034f,red,metal);
   logo.b(i*.159f,.355f,-.073f,.116f,h-.134f,.03f,yellow,lit);
  }
  F sign=f.sub(-5.883f,0,.697f);
  sign.b(0,0,0,1.344f,2.811f,.267f,chalk,metal);
  sign.b(0,2.277f,-.137f,1.348f,.533f,.054f,yellow,metal);
  sign.text("SHELL",0,2.402f,-.184f,.257f,red,1.039f);
  for(int j=0;j<2;j++){
   sign.b(0,1.063f+j*.555f,-.132f,1.242f,.479f,.091f,ink,metal);
   sign.text(j?"1499":"1579",0,1.154f+j*.555f,-.201f,.273f,j?0x8dcc56:cream,1.173f);
  }
 }
}
static void petrolShop(F f,const Plot& a){
 till(f.sub(2.472f,0,2.647f),2.656f,0xa42a26);
 chiller(f.sub(-1.84f,0,9.741f),a.n,5);
 for(int j=0;j<3;j++)provisions(f.sub(-a.half()+.65f,0,1.948f+j*2.433f,3),a.n+j,false,10,4);
 for(int j=0;j<2;j++)provisions(f.sub(-1.651f,0,3.031f+2.172f*j,3),a.n+j+14,false,10,3);
 F coffeeBar=f.sub(2.239f,0,9.714f);
 cabinet(coffeeBar,3.188f,ox,5);
 for(int j=-1;j<=1;j+=2){
  F machine=coffeeBar.sub(j*.787f,.904f,0);
  machine.b(0,0,0,.858f,1.071f,.684f,slate,metal);
  machine.b(0,.173f,-.352f,.658f,.513f,.056f,ink,metal);
  machine.b(0,.803f,-.361f,.541f,.178f,.056f,glass,lit);
  machine.b(0,.55f,-.415f,.156f,.136f,.198f,steel,metal);
  machine.b(0,.133f,-.456f,.576f,.042f,.257f,steel,metal);
  mug(machine.sub(0,.175f,-.476f),cream);
 }
 board(coffeeBar.sub(0,2.173f,.241f),"COFFEE",2.946f,ox,cream);
}
static void charityShop(F f,const Plot& a){
 int n=a.n;float r=a.half();
 for(int j=0;j<2;j++){
  F rack=f.sub(-2.151f,0,2.583f+j*3.036f,1);
  for(int k=-1;k<=1;k+=2){
   rack.b(k*1.147f,0,0,.113f,.075f,1.001f,ink,metal);
   rack.b(k*1.147f,.075f,0,.052f,1.719f,.056f,steel,metal);
  }
  rack.b(0,1.788f,0,2.346f,.061f,.061f,steel,metal);
  for(int i=0;i<14;i++){
   F coat=rack.sub((i-6.5f)*.154f,0,0);
   U c=accent(n+i+17*j);
   coat.b(0,1.552f,0,.032f,.249f,.034f,steel,metal);
   coat.b(0,1.362f,0,.139f,.214f,.686f,c,wood);
   coat.b(0,.529f-.067f*(i%3),0,.125f,.866f+.067f*(i%3),.453f,c,wood);
   for(int k=-1;k<=1;k+=2)coat.b(0,.848f,k*.289f,.112f,.552f,.116f,c,wood);
  }
 }
 for(int j=0;j<3;j++)bookcase(f.sub(-r+.551f,0,1.864f+2.079f*j,3),1.831f,n+j,4);
 till(f.sub(2.183f,0,3.013f),2.171f,a.p.band);
 sofa(f.sub(-2.638f,0,9.371f,2),3,ox);
 standardLamp(f.sub(-1.062f,0,9.536f),brass);
 F dresser=f.sub(1.549f,0,9.715f);
 cabinet(dresser,3.314f,walnut,5);
 radio(dresser.sub(-.852f,.904f,0));
 for(int i=0;i<4;i++)mug(dresser.sub(.327f+i*.271f,.904f,-.095f),accent(i+n));
 board(dresser.sub(0,1.721f,.337f),"DONATIONS",2.987f,a.p.band,chalk);
}
static void estate(F f,const Plot& a){
 float r=a.half();
 for(int j=-1;j<=1;j+=2){
  for(int i=0;i<3;i++){
   F pair=f.sub(j*(1.969f+i*.944f),0,.551f);
   for(int k=-1;k<=1;k+=2)pair.b(k*.356f,.398f,0,.016f,2.214f,.017f,steel,metal);
   for(int k=0;k<2;k++){
    F card=pair.sub(0,.721f+.889f*k,0);
    card.b(0,0,0,.828f,.718f,.063f,chalk,wood);
    card.b(0,.231f,-.036f,.701f,.431f,.026f,glass,wood);
    card.b(0,.231f,-.057f,.508f,.293f,.027f,accent(a.n+i+j+7*k),brick);
    card.b(0,.507f,-.066f,.584f,.076f,.026f,slate,wood);
    for(int b=-1;b<=1;b+=2)card.b(.147f*b,.319f,-.081f,.113f,.127f,.019f,porcelain,pane);
    card.b(0,.046f,-.048f,.639f,.096f,.025f,i==k?red:navy,wood);
   }
  }
  for(int i=0;i<2;i++){
   F meeting=f.sub(j<0?-r+2.318f:r-3.239f,0,3.243f+i*3.066f,j<0?3:1);
   desk(meeting,a.n+i);
   seat(meeting.sub(0,0,.731f,2),teal);
  }
 }
 partition(f.sub(0,0,7.327f),.32f-r,r-1.736f,.113f,1.294f);
 writing(f.sub(-2.414f,0,9.214f),a.n);
 cabinet(f.sub(1.668f,0,9.722f),3.119f,navy,4);
 board(f.sub(1.622f,1.471f,10.074f),"LETTINGS",2.433f,navy,cream);
}
static void bistro(F f,const Plot& a){
 for(int j=-1;j<=1;j+=2)for(int i=0;i<3;i++){
  F b=f.sub(j<0?-a.half()+2.007f:2.603f,0,1.531f+i*2.118f);
  table(b,walnut,1);
  bottles(b.sub(-.254f,.772f,.023f),1,a.n+i);
  b.b(.109f,.772f,.003f,.075f,.193f,.074f,cream,wood);
  b.b(.109f,.966f,.003f,.035f,.063f,.032f,ember,lit);
 }
 till(f.sub(-1.704f,0,7.284f),3.703f,teal);
 F pass=f.sub(-.523f,0,9.715f);
 cabinet(pass,8.631f,steel,13);
 for(int j=-2;j<=2;j++){
  F hot=pass.sub(j*1.647f,.904f,0);
  hot.b(0,0,0,1.367f,.081f,.587f,ink,metal);
  for(int k=-1;k<=1;k+=2){
   hot.b(k*.321f,.081f,0,.485f,.213f,.416f,steel,metal);
   hot.b(k*.321f,.267f,-.377f,.065f,.049f,.469f,ink,metal);
   hot.b(k*.321f,.296f,0,.417f,.039f,.336f,accent(a.n+j+k),wood);
  }
  hot.b(0,1.307f,0,1.502f,.25f,.813f,steel,metal);
  hot.b(0,1.557f,0,.764f,1.109f,.562f,slate,metal);
 }
 board(f.sub(-a.half()+.383f,1.471f,3.769f,3),"SPECIALS",2.397f,iron,chalk);
}
static void tapRoom(F f,const Plot& a){
 int n=a.n;float r=a.half();
 // Leave the full entrance vestibule open beside the stair. On the return,
 // brass-capped panelling starts behind the first tread.
 F back=f.sub(-.932f,0,9.899f);
 back.b(0,0,0,8.621f,2.871f,.447f,walnut,wood);
 back.b(0,.935f,-.243f,8.174f,1.657f,.097f,0x839d94,metal);
 back.text("THE FOX",0,2.628f,-.252f,.181f,brass,1.38f);
 for(int j=-2;j<=2;j++){
  back.b(j*2.011f,0,-.351f,.163f,2.599f,.209f,oak,wood);
  back.b(j*2.011f,2.447f,-.369f,.247f,.151f,.255f,brass,metal);
 }
 for(int i=0;i<3;i++){
  back.b(0,.951f+i*.508f,-.373f,8.255f,.069f,.355f,oak,wood);
  for(int j=-2;j<2;j++)bottles(back.sub((j+.5f)*2.011f,1.02f+i*.508f,-.426f),11,n+j*19+i*7);
 }
 F bar=f.sub(-1.073f,0,7.818f);
 bar.b(0,0,0,7.914f,1.046f,.793f,walnut,wood);
 bar.b(0,1.046f,0,8.103f,.121f,.944f,oak,wood);
 bar.b(0,.191f,-.497f,7.909f,.046f,.053f,brass,metal);
 for(int i=-3;i<=3;i++){
  bar.b(1.09f*i,.156f,-.414f,.988f,.796f,.048f,oak,wood);
  bar.b(1.09f*i,.229f,-.446f,.866f,.664f,.049f,walnut,wood);
  if(i%2)seat(bar.sub(1.094f*i,0,-.931f),ox,false,.774f);
  F tap=bar.sub(i*.337f,1.167f,0);
  tap.b(0,0,0,.067f,.441f,.067f,brass,metal);
  tap.b(0,.361f,.087f,.081f,.067f,.227f,brass,metal);
  tap.b(0,.437f,-.041f,.139f,.163f,.065f,accent(n+i),wood);
  tap.b(0,.599f,0,.073f,.121f,.074f,walnut,wood);
 }
 monitor(bar.sub(2.974f,1.167f,.121f,2),.51f,n);
 for(int j=-1;j<=1;j+=2){
  for(int i=0;i<2;i++){
   F b=f.sub(j<0?-r+2.092f:r-3.077f,0,1.928f+2.689f*i);
   table(b,walnut,1);mount(b,3.57f,brass,true);
  }
  F wall=f.sub(j<0?-r+.365f:r-1.79f,0,4.764f,j<0?3:1);
  wall.b(0,0,0,4.41f,1.143f,.071f,teal,wood);
  wall.b(0,1.143f,0,4.41f,.091f,.122f,brass,metal);
  for(int i=-1;i<=1;i+=2)print(wall.sub(i*1.089f,1.426f,-.068f),1.459f,1.093f,n+j+i*7);
 }
 carpet(f.sub(-.426f,0,3.693f),2.29f,4.738f,ox);
 board(f.sub(-r+.377f,1.726f,8.357f,3),"ALES",2.175f,teal,chalk);
}
static void trading(F f,const Plot& a){
 float r=a.half();int n=a.n;
 switch(a.t){
  case Corner:case Tesco:grocerBranch(f,a);break;
  case Greggs:
   bakery(f,r);shopDetails(f,Bakery,0,r);
   chiller(f.sub(-r+.68f,0,7.334f,3),n,2);
   board(f.sub(r-.364f,1.441f,8.691f,1),"BAKED TODAY",2.447f,navy,cream);
   break;
  case Currys:electrics(f,a);break;
  case Shell:petrolShop(f,a);break;
  case Local:
   tapRoom(f,a);shopDetails(f,Pub,0,r);
   // Cribbage table and a half-finished game of dominoes in the snug.
   for(int i=0;i<9;i++){
    F tile=f.sub(-r+2.092f+(i%3-1)*.112f,.772f,1.928f+(i/3-1)*.048f);
    tile.b(0,0,0,.091f,.017f,.042f,ink,wood);
    for(int j=0;j<1+(i+n)%3;j++)tile.b((j-1)*.027f,.017f,0,.01f,.004f,.012f,cream);
   }
   break;
  case TeaRoom:
   coffee(f,r);
   for(int i=0;i<2;i++)table(f.sub(-.613f,0,3.907f+2.175f*i),walnut);
   f.b(.543f,1.87f,10.039f,3.72f,.962f,.181f,a.p.band,wood);
   f.text("COSTA",.543f,2.131f,9.931f,.417f,cream,1.339f);
   chiller(f.sub(-r+2.238f,0,6.093f,3),n,2);
   break;
  case Bistro:bistro(f,a);break;
  case Chips:
   fishShop(f,r);chiller(f.sub(-r+.71f,0,7.683f,3),n,2);
   for(int j=0;j<2;j++)seat(f.sub(r-.594f,0,1.631f+j*.667f,3),a.p.band);
   break;
  case Charity:charityShop(f,a);break;
  case Agent:estate(f,a);break;
 }
}
