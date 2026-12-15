// The lofts, dormers, parapets and crowns stay on the roof storey. Build
// shells around the empty volumes so released ridges break into real courses.
static void dormer(F f,float x,U edge,bool flatTop){
 F b=f.sub(x,.331f,.326f);
 b.b(0,0,0,1.571f,.276f,.27f,edge,wood);
 for(int j=-1;j<=1;j+=2)b.b(j*.728f,.113f,1.26f,.126f,1.15f,2.731f,edge,wood);
 b.b(0,.252f,-.034f,1.331f,.929f,.079f,0x658397,pane);
 b.b(0,.237f,-.094f,.057f,.945f,.077f,chalk,wood);
 b.b(0,.823f,-.105f,1.344f,.059f,.078f,chalk,wood);
 b.b(0,.201f,-.118f,1.65f,.089f,.217f,stone);
 b.b(0,1.176f,1.255f,1.724f,.142f,3.193f,slate,metal);
 if(!flatTop){
  slope(b,0,1.313f,1.238f,1.848f,.763f,3.23f,.132f,3.23f,slate);
  slope(b,0,1.308f,-.396f,1.492f,.585f,.096f,.097f,.096f,edge,wood);
 }
}
static void stackPots(F f,float x,U c,float h){
 F b=f.sub(x,h-.21f,5.193f);
 b.b(0,0,0,.907f,1.176f,.65f,c,brick);
 b.b(0,.833f,0,1.047f,.072f,.745f,tint(c,-21),brick);
 b.b(0,1.159f,0,1.095f,.122f,.809f,stone);
 for(int j=-1;j<=1;j+=2){
  b.b(j*.24f,1.27f,0,.271f,.573f,.268f,0xa75839,brick);
  b.b(j*.24f,1.804f,0,.317f,.087f,.303f,0x803e31,brick);
 }
}
static void crossGable(F f,float x,float w,U c,U trim,bool timber){
 F g=f.sub(x,0,-.402f);
 float h=.535f*w;
 g.b(0,-.156f,0,w,.181f,.945f,trim,wood);
 slope(g,0,.013f,1.889f,w,h,4.752f,.112f,4.752f,slate);
 slope(g,0,.011f,-.498f,w-.238f,h-.173f,.14f,.151f,.14f,c,brick);
 g.b(0,.012f,-.593f,w-.136f,.102f,.129f,trim,wood);
 if(timber){
  for(int j=-2;j<=2;j++)g.b(j*w*.129f,.092f,-.582f,.098f,(1.f-.256f*ab(float(j)))*h-.294f,.093f,trim,wood);
  g.b(0,h*.377f,-.582f,w*.49f,.103f,.103f,trim,wood);
 }else{
  g.b(0,.233f,-.604f,.817f,.683f,.113f,iron,metal);
  for(int i=0;i<4;i++)g.b(0,.296f+.147f*i,-.688f,.73f,.071f,.123f,trim,metal);
 }
}
static void steppedFront(F f,float width,U c,U cap,int steps){
 for(int i=0;i<steps;i++){
  float w=width*(1-.69f*i/steps);
  f.b(0,i*.404f,-.058f,w,.346f,.379f,c,brick);
  f.b(0,i*.404f+.333f,-.084f,w+.123f,.081f,.459f,cap);
 }
}
static void periodRoof(F f,const Plot& a){
 int firstPart=length;
 float r=a.half();int t=a.t,n=a.n;
 bool hip=t==Villa||t==Paired||t==Local||t==Bungalow||t==Manor||
          t==Police||t==Hotel||t==Bistro||t==Agent||t==Council||(t==Practice&&n%3==2);
 bool slateOnly=t==TownHouse||t==Practice||t==Hotel||t==Local||t==Greggs||t==Chips||t==Rail||t==Church;
 int seed=slateOnly&&n%3==0?n+2:n;
 U c=a.p.clay;
 roof(f,r,c,seed,hip,a.works());
 float h=2.23f+.127f*(seed%5);
 if(!a.house()){
  f.b(0,-.161f,-.04f,2*r,.167f,.331f,pointing(a));
  f.b(0,-.033f,-.183f,2*r,.093f,.259f,iron,metal);
 }
 bool stack=t==Manor||t==Farmhouse||t==Local||t==School||t==Hotel||t==Fire||
   (seed%6==1&&t!=Barn&&t!=Church&&t!=Rail);
 if(stack)stackPots(f,(seed%2?-1:1)*(r-(hip?2.53f:.752f)),t==Farmhouse?c:0x994636,h);
 if(t==Paired||t==Villa){
  if(n%4!=0&&!a.works())crossGable(f,-2*r/3,2*r*.316f,0xe8dcbe,n%3?walnut:iron,true);
  else if(n%5==1)dormer(f,1.807f,a.trim,true);
 }else if(t==Manor||t==Hotel||t==Council||t==TownHouse||t==Practice){
  if(t!=Council||n%2)for(int j=-1;j<=1;j+=2)dormer(f,j*r*.485f,t==Practice?stone:a.trim,t==Council||n%3==1);
  if(t==Manor||t==Hotel||t==Practice&&n%3==0){
   float w=mn(4.687f,r*.756f);
   slope(f,0,0,-.164f,w,1.224f,.458f,.18f,.458f,stone);
   slope(f,0,.064f,-.399f,w-.498f,.913f,.094f,.14f,.094f,tint(c,-11),brick);
   f.b(0,.207f,-.464f,.493f,.41f,.096f,stone);
  }
 }else if(t==Farmhouse||t==Cottage||t==Bungalow||t==TwoBed||t==ThreeBed){
  if(!a.works()&&(t==Farmhouse||t==Bungalow&&n%3==0||t==Cottage&&n%2||n%6==1))
   dormer(f,n%2?.913f:-1.149f,a.trim,t==Bungalow||n%5==0);
 }else if(t==Local||t==Bistro||t==Greggs||t==TeaRoom){
  if(t==Bistro||t==Local)for(int j=-1;j<=1;j+=2)dormer(f,j*2.913f,stone,false);
  else dormer(f,0,t==Greggs?chalk:stone,t!=Greggs);
 }else if(t==Lofts||t==School){
  crossGable(f,0,t==Lofts?3.391f:4.202f,c,t==Lofts?iron:stone,false);
  if(t==Lofts){
   f.b(0,.168f,-1.124f,.148f,.162f,1.199f,iron,metal);
   f.b(0,-.376f,-1.593f,.043f,.566f,.046f,iron,metal);
   f.b(0,-.437f,-1.593f,.099f,.082f,.09f,iron,metal);
  }
 }else if(t==Fire||t==Police||t==Charity||t==Corner||t==Chips){
  steppedFront(f,t==Fire?5.37f:t==Chips?4.528f:3.536f,c,pointing(a),t==Fire?4:3);
  if(t!=Chips){
   f.b(0,.192f,-.287f,1.184f,.685f,.118f,stone);
   f.text(t==Police?"1927":t==Fire?"1931":t==Corner?"1894":"1901",0,.391f,-.369f,.272f,iron,1.025f,metal);
  }
  if(t==Fire){
   F tower=f.sub(-r+1.361f,0,7.461f);
   tower.b(0,0,0,2.419f,4.297f,2.467f,c,brick);
   tower.b(0,4.297f,0,2.582f,.246f,2.655f,stone);
   for(int k=0;k<4;k++)tower.sub(0,0,0,k).b(0,2.647f,-1.245f,.679f,1.227f,.078f,iron,metal);
   slope(tower,0,4.543f,0,2.637f,1.206f,2.723f,.38f,.37f,slate,metal);
  }
 }else if(t==Agent)dormer(f,0,stone,false);
 if(t==School||t==Police||t==Fire||t==Practice||t==Hotel){
  U cap=pointing(a);
  for(int j=-1;j<=1;j+=2)for(int i=0;i<3;i++)
   f.b(j*(r-.296f),-.061f+.371f*i,-.069f,.535f,.362f,.395f,i==2?cap:c,brick);
 }
 // All parts share the eaves datum. Stretch the assembly together before
 // indexing, preserving contacts between the slopes, dormers and pots.
 #ifdef LONDON_BOROUGHS
 if(out&&londonBase&&out==boxes+londonBase&&a.house()){
  float pitch=.855f+.01f*(hash(f.group/100^1667u)%31);
  for(int i=firstPart;i<length;i++){
   Box& b=out[i];b.p.y=f.o.y+(b.p.y-f.o.y)*pitch;b.s.y*=pitch;
  }
 }
 #endif
}
// A cast-iron ridge with a working roof volume below. Break up large sheds
// into narrower halls, with clerestory vents in the gable heads.
static void ridgeHall(F f,const Plot& a){
 int t=a.t;float r=a.half();
 int bays=t==Warehouse?1:t==Factory||t==Terminal?3:2;
 float w=2*r/bays,h=t==Warehouse?2.761f:t==Terminal?1.141f:bays==3?1.45f:1.736f;
 U c=t==Terminal?0x5c808e:a.p.clay;
 for(int i=0;i<bays;i++){
  F bay=f.sub((i+.5f)*w-r,0,0);
  for(int j=-1;j<=1;j+=2){
   slope(bay,0,0,5.25f+5.137f*j,w+.018f,h,.214f,.165f,.214f,t==Terminal?steel:slate,metal);
   slope(bay,0,0,5.25f+5.264f*j,w-.474f,h-.154f,.083f,.127f,.083f,c,t==Terminal?metal:brick);
   for(int k=0;k<6;k++){
    float run=w/6;
    if(k!=5||j<0)slope(bay,j*(w*.5f-(k+1)*run*.5f),h*k/6.f,5.25f,run+.067f,h/6.f,10.38f,.077f,10.38f,t==Terminal?steel:slate,metal);
   }
  }
  bay.b(0,h,5.25f,.301f,.113f,10.854f,t==Terminal?cream:0x8d4f39,metal);
  bay.b(0,.171f,-.087f,w*.396f,h*.417f,.124f,iron,metal);
  for(int j=-1;j<=1;j++)bay.b(j*w*.121f,.233f,-.164f,w*.097f,h*.417f-.114f,.067f,t==Garage?steel:glass,pane);
 }
 f.b(0,-.114f,-.167f,r*2,.196f,.409f,stone);
}
static void pinnacle(F f,const Plot& a){
 // Each blade has its own height and direction of taper. Thin faces around
 // a hollow core leave a distinct stepped skyline from all four directions.
 float r=a.half();int n=a.n;bool tall=a.t==Sky;
 float height=tall?8.8f+.736f*(n%7):3.316f+.624f*(n%4);
 U frame=tall?0x527687:a.p.band;
 int bays=tall?2+n%3:2+(n%4==0);
 for(int k=0;k<bays;k++){
  int order=n%2?k:bays-k-1;
  if(bays>2&&n%5<2)order=(order+bays-1)%bays;
  float w=(2*r-.28f)/bays,x=(k-(bays-1)*.5f)*w;
  float h=height*(1.f-.67f*order/(bays-1));
  float d=9.784f-.859f*k;
  F bay=f.sub(x,0,5.25f);
  for(int j=-1;j<=1;j+=2){
   slope(bay,0,0,j*d*.5f,w-.046f,h,.194f,w*.268f,.194f,tint(frame,11*order),metal);
   float run=w*.732f/6;
   for(int i=0;i<6;i++){
    float x=.5f*(w-run*(i+1));
    slope(bay,j*x,i*h/6,0,run+.118f,h/6,d,.118f,d,tint(frame,-7*order),metal);
   }
   bay.b(0,h*.699f,j*(d*.5f+.092f),w*.414f,.137f,.079f,0xa2c7d4,lit);
  }
  bay.b(0,h,0,w*.316f,.188f,d+.166f,steel,metal);
  if(!order){
   bay.b(0,h+.188f,0,.166f,tall?3.572f:1.711f,.166f,steel,metal);
   bay.b(0,h+(tall?3.76f:1.899f),0,.221f,.179f,.221f,red,lamp);
  }
 }
}
