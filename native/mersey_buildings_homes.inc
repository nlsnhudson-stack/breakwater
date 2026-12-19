// Ground-floor rooms back onto the same 10.5 m party wall as Bell Street.
// Keep the 1.28 m flight and both landings clear, even on the narrow terraces.
static void showerRoom(F f,float x){
 F b=f.sub(x,0,9.065f);
 for(int i=-1;i<=1;i+=2)b.b(i*1.085f,0,0,.106f,2.92f,2.21f,stone,wood);
 partition(b.sub(0,0,-1.09f),-1.1f,1.1f,0,1.09f);
 bathroom(b);
 b.b(1.017f,1.32f,-.401f,.046f,.055f,.556f,steel,metal);
 b.b(.977f,.761f,-.398f,.044f,.562f,.463f,0x52888b,wood);
}
static void chambers(F f,float r,int n,bool three){
 // The two-bed has a full-width front bedroom. In the three-bed the
 // landing branches to two separate children's rooms and a rear double.
 float l=.32f-r,b=r-1.73f,m=(l+b)*.5f;
 for(int j=0;j<(three?2:1);j++){
  float a=j?m:l,e=three&&!j?m:b,x=a+(three?.747f:1.52f);
  partition(f.sub(0,0,4.28f),a,e,e-.735f,1.141f);
  if(j)f.b(m,0,2.3f,.111f,2.92f,3.96f,cream,wood);
  bed(f.sub(x,0,1.494f,2),three?.984f:1.59f,accent(n+j));
  F k=f.sub(x+(three?.837f:1.157f),0,.821f,2);
  cabinet(k,.531f,oak,1);
  k.b(0,.904f,0,.096f,.284f,.096f,brass,metal);
  k.b(0,1.178f,0,.225f,.122f,.237f,ember,lamp);
  k.b(0,1.29f,0,.271f,.077f,.259f,ox,wood);
  print(f.sub(a+.065f,1.39f,1.744f,3),1.192f,.877f,n+j);
  if(three){
   cabinet(f.sub(a+.651f,0,3.83f),.982f,accent(n+j+8),2);
   books(f.sub(a+.62f,.904f,3.841f),8,.082f,n+j);
  }else{
   desk(f.sub(b-.557f,0,1.571f,1),n);
   carpet(f.sub(m,0,3.417f),2.36f,1.14f,teal);
   cabinet(f.sub(l+.843f,0,3.779f),1.449f,oak,2);
  }
 }
 bookcase(f.sub(l+.227f,0,5.671f,3),1.488f,n,3);
 carpet(f.sub(m,0,5.872f),2.28f,1.342f,accent(n+4));
 float split=r-3.058f;
 partition(f.sub(0,0,7.365f),l,split,split-.814f,1.16f);
 f.b(split,0,8.761f,.126f,2.92f,2.846f,cream,wood);
 bed(f.sub(l+1.433f,0,9.037f),1.573f,accent(n+13));
 cabinet(f.sub(l+.357f,0,9.723f),.588f,walnut,1);
 radio(f.sub(l+.366f,.904f,9.722f));
 print(f.sub(l+.063f,1.266f,8.927f,3),1.44f,.954f,n+9);
 if(r>4.45f)cabinet(f.sub(split-.597f,0,9.693f),.94f,oak,2);
 showerRoom(f,r-1.925f);
}
// Antique twin-pedestal desk with writing pad, envelopes and piled ledgers.
static void writing(F f,int n){
 for(int j=-1;j<=1;j+=2){
  f.b(j*.719f,0,0,.412f,.742f,.74f,walnut,wood);
  for(int i=0;i<3;i++){
   f.b(j*.719f,.061f+.219f*i,-.379f,.35f,.187f,.038f,oak,wood);
   f.b(j*.719f,.153f+.219f*i,-.409f,.097f,.035f,.031f,brass,metal);
  }
 }
 f.b(0,.742f,0,1.991f,.084f,.813f,walnut,wood);
 f.b(0,.826f,-.086f,.913f,.014f,.461f,teal,wood);
 for(int i=0;i<4;i++){
  f.b(.654f,.826f+i*.048f,0,.304f,.048f,.396f,accent(n+i),wood);
  f.b(-.117f+.04f*i,.84f+i*.01f,-.109f,.25f,.011f,.143f,chalk);
 }
 mug(f.sub(-.71f,.826f,.062f),cream);
 seat(f.sub(0,0,-.737f),ox);
}
static void apartment(F f,const Plot& a,int level){
 float r=a.half();int t=a.t,n=a.n+level*41;
 U doors=t==Lofts?iron:t==DelBoy?0x99653b:accent(n);
 // A galley on the left, bay-side sitting room and separated sleeping
 // and washing rooms. Postal boxes open onto the ground-floor vestibule.
 F kitchenWall=f.sub(-r+.706f,0,2.412f,3);
 cabinet(kitchenWall,3.841f,doors,6);
 for(int i=-1;i<=1;i++){
  kitchenWall.b(i*1.103f,1.485f,.121f,1.072f,.734f,.316f,doors,wood);
  kitchenWall.b(i*1.103f,1.543f,-.053f,.193f,.037f,.044f,steel,metal);
 }
 kitchenWall.b(.632f,.906f,0,.793f,.034f,.512f,steel,metal);
 kitchenWall.b(.632f,.94f,.162f,.046f,.216f,.041f,steel,metal);
 kitchenWall.b(.632f,1.136f,.092f,.046f,.044f,.181f,steel,metal);
 kitchenWall.b(-.847f,.904f,0,.811f,.046f,.512f,ink,metal);
 for(int j=-1;j<=1;j+=2)kitchenWall.b(-.847f+j*.194f,.95f,0,.176f,.014f,.176f,steel,metal);
 mug(kitchenWall.sub(1.51f,.904f,0),ox);
 f.b(-r+.733f,0,4.825f,.726f,1.93f,.748f,porcelain,metal);
 f.b(-r+.346f+.77f,.787f,4.594f,.088f,.658f,.045f,steel,metal);
 table(f.sub(-r+2.611f,0,2.327f),t==Lofts?walnut:oak);
 sofa(f.sub(2.167f,0,1.017f),2,t==DelBoy?0xb37739:accent(n+4));
 carpet(f.sub(1.878f,0,2.863f),2.31f,1.992f,t==DelBoy?ox:accent(n+6));
 F tv=f.sub(1.831f,0,4.239f);
 cabinet(tv,1.803f,walnut,3);
 bool retro=t==DelBoy||t==Council;
 tv.b(0,.904f,0,retro?.876f:1.317f,.708f,retro?.537f:.09f,retro?walnut:iron,wood);
 tv.b(0,.967f,retro?-.279f:-.058f,retro?.69f:1.225f,.563f,.034f,glass,23);
 if(retro)for(int j=0;j<3;j++)tv.b(.391f,1.06f+j*.112f,-.273f,.059f,.055f,.048f,brass,metal);
 if(t==DelBoy){
  F bar=f.sub(-r+1.564f,0,6.081f);
  cabinet(bar,2.176f,walnut,4);
  bar.b(0,.181f,-.386f,2.142f,.056f,.061f,brass,metal);
  bottles(bar.sub(0,.904f,.112f),12,n);
  for(int j=-1;j<=1;j+=2)seat(bar.sub(j*.537f,0,-.661f),ox,false,.682f);
 }else if(t==Lofts){
  writing(f.sub(-r+1.789f,0,6.435f),n);
  for(int j=-1;j<=1;j+=2){
   f.b(j*2.911f,0,5.365f,.162f,2.92f,.163f,iron,metal);
   f.b(j*2.911f,2.71f,5.365f,.331f,.21f,.362f,iron,metal);
  }
  f.b(0,2.69f,5.365f,2*r-.635f,.199f,.145f,iron,metal);
 }else if(t==Apartments){
  desk(f.sub(-r+1.816f,0,6.463f),n);
  pot(f.sub(-r+.78f,0,6.147f),.516f,stone,n);
 }else{
  cabinet(f.sub(-r+1.448f,0,6.412f),1.89f,walnut,3);
  radio(f.sub(-r+1.337f,.904f,6.388f));
  books(f.sub(-r+2.066f,.904f,6.38f),5,.087f,n);
 }
 float split=.244f;
 partition(f.sub(0,0,7.333f),.32f-r,split,-.684f,1.2f);
 f.b(split,0,8.762f,.121f,2.92f,2.838f,stone,wood);
 bed(f.sub(-r+1.997f,0,9.033f),1.578f,accent(n));
 cabinet(f.sub(-r+.805f,0,9.676f),.692f,oak,1);
 showerRoom(f,1.541f);
 if(!level)for(int i=0;i<6;i++){
  f.b(r-.386f,.896f+(i/3)*.31f,.758f+(i%3)*.454f,.146f,.284f,.441f,steel,metal);
  f.b(r-.465f,1.063f+(i/3)*.31f,.758f+(i%3)*.454f,.019f,.045f,.346f,ink,metal);
 }
}
static void homeRooms(F f,const Plot& a,int level){
 float r=a.half();int t=a.t,n=a.n+level*13;
 if(t==Cottage||t==Bungalow){
  // One-storey homes put the kitchen on the return and leave the back
  // wall free for the bedrooms. The bungalow has a second single room.
  living(f,r,n);
  F k=f.sub(-r+.71f,0,5.724f,3);
  cabinet(k,2.327f,a.trim,4);
  k.b(0,.904f,0,.657f,.039f,.475f,ink,metal);
  for(int j=-1;j<=1;j+=2){
   k.b(j*.162f,.943f,0,.141f,.01f,.159f,steel,metal);
   k.b(j*.461f,1.556f,.135f,.885f,.764f,.357f,oak,wood);
  }
  k.b(.798f,.907f,0,.569f,.04f,.393f,steel,metal);
  k.b(.83f,.947f,.143f,.045f,.244f,.043f,steel,metal);
  mug(k.sub(-.845f,.904f,0),teal);
  table(f.sub(-r+2.438f,0,5.779f),oak);
  f.b(r-.777f,0,5.45f,.733f,1.86f,.727f,porcelain,metal);
  f.b(r-1.166f,.718f,5.231f,.066f,.661f,.055f,steel,metal);
  if(t==Bungalow){
   partition(f.sub(0,0,7.294f),-r+.32f,-1.171f,-2.01f,1.165f);
   f.b(-1.171f,0,8.731f,.116f,2.92f,2.86f,cream,wood);
   bed(f.sub(-r+1.727f,0,9.021f),1.603f,accent(n));
   cabinet(f.sub(-r+.569f,0,9.614f),.453f,oak,1);
   partition(f.sub(0,0,7.294f),-1.171f,1.763f,.968f,1.16f);
   bed(f.sub(-.441f,0,9.021f),1.003f,accent(n+8));
   f.b(1.763f,0,8.731f,.116f,2.92f,2.86f,cream,wood);
   showerRoom(f,3.264f);
   writing(f.sub(1.33f,0,6.524f),n);
  }else{
   mantel(f.sub(r-.463f,0,3.513f,1),0xb5a988);
   partition(f.sub(0,0,7.294f),-r+.32f,.026f,-.826f,1.154f);
   f.b(.026f,0,8.734f,.116f,2.92f,2.854f,cream,wood);
   bed(f.sub(-r+1.823f,0,9.029f),1.48f,accent(n));
   standardLamp(f.sub(-r+.656f,0,9.63f),cream);
   showerRoom(f,1.754f);
  }
  return;
 }
 if(level==a.p.floors-1){
  chambers(f,r,n,t!=TwoBed);
  return;
 }
 if(level){
  if(t==TownHouse){domestic(f,Townhouse,level,r,n);return;}
  readingRoom(f,r,n);
  partition(f.sub(0,0,4.801f),-r+.32f,r-1.713f,2.995f,1.336f);
  writing(f.sub(-r+2.194f,0,9.242f),n);
  bookcase(f.sub(-r+.584f,0,6.872f,3),2.45f,n,6);
  carpet(f.sub(-.318f,0,7.937f),3.145f,3.76f,ox);
  for(int j=-1;j<=1;j+=2)sofa(f.sub(j*1.428f,0,7.868f,j<0?1:3),2,teal);
  return;
 }
 if(t==TwoBed||t==ThreeBed){
  if(t==TwoBed)terraceSitting(f,r,n);else family(f,r,n);
  partition(f.sub(0,0,t==TwoBed?4.802f:5.29f),-r+.32f,r-1.728f,r-2.626f,1.185f);
  kitchen(f,r,accent(n+8),false);
  cabinet(f.sub(r-.74f,0,9.704f),.69f,oak,1);
  radio(f.sub(r-.74f,.904f,9.704f));return;
 }
 if(t==Paired){domestic(f,Semi,0,r,n);return;}
 if(t==TownHouse){domestic(f,Townhouse,0,r,n);return;}
 if(t==Villa){domestic(f,Detached,0,r,n);return;}
 dinner(f,r,n);
 partition(f.sub(0,0,4.929f),-r+.33f,r-1.708f,r-2.66f,1.386f);
 kitchen(f,r,t==Manor?navy:0x7d886a,true);
 if(t==Farmhouse){
  mantel(f.sub(-r+.48f,0,6.39f,3),0x866653);
  F pantry=f.sub(r-1.729f,0,9.86f);
  cabinet(pantry,2.532f,teal,4);
  for(int j=0;j<2;j++){
   pantry.b(0,1.326f+j*.438f,0,2.45f,.046f,.305f,oak,wood);
   bottles(pantry.sub(0,1.372f+j*.438f,0),14,n+j);
  }
 }else{
  mantel(f.sub(2.715f,0,3.221f,1),0xd6c4a6);
  sofa(f.sub(1.87f,0,9.456f,2),3,ox);
  standardLamp(f.sub(3.477f,0,9.494f),brass);
  print(f.sub(-r+.379f,1.471f,6.537f,3),1.734f,.877f,n);
 }
}
