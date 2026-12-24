// Small enamel and brass wayfinding plates. Each horizontal stroke is
// a destructible part. Read left to right when facing the bulkhead.
void lettering(float x,float y,float z,int s,bool end,const char* text,float unit,U colour){
 static constexpr char glyphs[][6]={
  "75557","26227","71747","71717","55711","74717","74757","71111","75757","75717",
  "25755","65656","74447","65556","74647","74644","74557","55755","72227","11157",
  "55655","44447","57755","57775","75557","75744","75573","65655","74717","72222",
  "55557","55552","55775","55255","55222","71247"
 };
 int n=int(strlen(text));
 for(int j=0;j<n;j++){
  char c=text[j];if(c==' ')continue;
  auto rows=glyphs[c>='A'?10+c-'A':c-'0'];
  for(int row=0;row<5;row++){
   int bits=rows[row]-'0';
   for(int i=0;i<3;){
    if(!(bits&(4>>i))){++i;continue;}
    int start=i;
    while(i<3&&(bits&(4>>i)))++i;
    float u=(4*j+(i+start)*.5f+.5f-2*n)*unit*s;
    float length=(i-start)*unit;
    box(x-(end?0:u),y+(4-row)*unit,z+(end?u:0),end?.018f:length,unit,end?length:.018f,colour,4);
   }
  }
 }
}
void directory(float x,float y,int s,const char* label){
 box(x-s*.12f,y+2.42f,0,.085f,.641f,3.17f,brass);
 box(x-s*.169f,y+2.46f,0,.035f,.56f,3.06f,petrol,6);
 lettering(x-s*.199f,y+2.563f,0,s,true,label,.071f,ivory);
 for(int t=-1;t<=1;t+=2){
  float z=t*2.11f;
  box(x-s*.15f,y+.11f,z,.097f,2.91f,.96f,oak,6);
  box(x-s*.21f,y+1.35f,z,.11f,.89f,.27f,brass);
  box(x-s*.28f,y+1.42f,z,.14f,.75f,.19f,warm,lamp);
 }
}
void rescue(float x,float y,int s,float z){
 // A glazed fire hose locker with wheel, emergency phone and extinguisher.
 box(x,y+.58f,s*z,1.14f,1.49f,.28f,ivory);
 box(x,y+.66f,s*(z-.166f),.98f,1.33f,.085f,oxblood);
 portHole(x,y+1.02f,s*(z-.24f),s,red);
 box(x,y+.84f,s*(z-.28f),.54f,.054f,.066f,white);
 float a=x+.92f;
 box(a,y+.32f,s*z,.35f,.74f,.29f,red);
 box(a,y+1.06f,s*z,.15f,.17f,.14f,iron);
 box(a+.09f,y+1.23f,s*z,.37f,.072f,.087f,ink);
 box(a,y+.58f,s*(z-.154f),.26f,.26f,.038f,white,7);
 box(a,y+1.55f,s*z,.34f,.55f,.17f,ochre);
 box(a-.06f,y+1.61f,s*(z-.13f),.094f,.42f,.11f,ink);
}
void heads(float y,int s){
 auto h=[&](float x,float z,float o,float l,float w,float tall,U c,U m=4){
  box(x,y+o,z*s,l,tall,w,c,m);
 };
 h(-50.89f,6.78f,0,5.86f,5.96f,.029f,0xa5b7ad,7);
 h(-47.94f,6.78f,0,.16f,5.96f,3.19f,ivory);
 h(-52.48f,3.84f,0,2.88f,.16f,3.19f,ivory);
 h(-48.85f,3.84f,0,1.89f,.16f,3.19f,ivory);
 h(-50.43f,3.84f,2.32f,1.38f,.16f,.87f,ivory);
 h(-50.43f,3.72f,2.46f,1.41f,.1f,.54f,petrol);
 lettering(-50.43f,y+2.55f,s*3.65f,s,false,"WC",.073f,white);
 h(-50.9f,9.59f,0,5.76f,.22f,3.19f,ivory);
 for(int j=0;j<3;j++){
  float x=-52.82f+j*1.85f;
  h(x+.88f,8.28f,.03f,.1f,2.42f,2.24f,seafoam,6);
  h(x,8.86f,.03f,.64f,.93f,.45f,white,7);
  h(x,9.27f,.48f,.61f,.29f,.57f,porcelain,7);
  h(x,8.67f,.48f,.42f,.49f,.026f,slate);
  h(x+.52f,7.06f,.03f,.69f,.12f,2.27f,petrol,6);
  h(x+.32f,6.97f,1,.13f,.07f,.07f,brass);
  h(-53.34f,4.66f+.67f*j,.03f,.86f,.65f,.84f,oak,6);
  h(-53.29f,4.66f+.67f*j,.87f,.96f,.65f,.12f,white,7);
  h(-53.21f,4.66f+.67f*j,.99f,.48f,.47f,.033f,seafoam,7);
  h(-53.56f,4.66f+.67f*j,.99f,.13f,.094f,.24f,chrome);
 }
 h(-53.75f,5.33f,1.31f,.079f,1.92f,1.12f,glass,5);
 lampStrip(-51,y+3.19f,6*s,4,chrome);
}
// Compass rose in the lower reception floor. Thin brass rings and radial
// parquet pieces stay well below the height of a single walkable riser.
void compassRose(float x,float y){
 for(int i=-12;i<=12;i++){
  float u=i/12.51f,w=3.7f*__builtin_sqrtf(1-u*u);
  box(x+i*.148f,y,0,.149f,.014f,w,brass);
  if(w>.64f&&ab(i)<12)box(x+i*.148f,y+.014f,0,.149f,.009f,w-.28f,petrol,6);
 }
 for(int t=-1;t<=1;t+=2)for(int j=0;j<11;j++){
  float w=.46f-.04f*j,u=t*(.12f+j*.138f);
  box(x+u,y+.023f,0,.139f,.012f,w,t>0?brass:ivory);
  box(x,y+.036f,u,w,.009f,.139f,t>0?ivory:brass);
  if(j<7)for(int s=-1;s<=1;s+=2)
   box(x+u,y+.046f,s*u,.142f,.008f,w*.72f,teak,6);
 }
}
void shipboardArt(float x,float y,int s,float w,int seed){
 float z=s*(w-.145f);
 box(x,y+1.12f,z,2.25f,1.29f,.084f,walnut,6);
 box(x,y+1.19f,z-s*.055f,2.11f,1.15f,.032f,ivory,7);
 box(x,y+1.26f,z-s*.084f,1.97f,1.01f,.035f,seed%2?seafoam:0xdb996b,7);
 box(x,y+1.26f,z-s*.118f,1.97f,.387f,.037f,sea,7);
 for(int j=-4;j<=4;j++)
  box(x+.146f*j,y+1.64f,z-s*.118f,.148f,.026f+.074f*(4-ab(j)),.03f,0x314e4a,7);
 box(x+.53f,y+1.99f,z-s*.139f,.17f,.17f,.042f,cream,7);
}
void cabinTouches(float x,float y,int s,float r,int id,U hue){
 float a=x-r+.153f,z=s*7.98f;
 picture(a,y+1.51f,z,1,oak,id);
 // Sewn folds in the dressing gown, a kettle and two loose paper sachets.
 float u=x+r-.49f;
 box(u,y+.891f,s*8.44f,.43f,.034f,.69f,walnut,6);
 box(u,y+.925f,s*8.53f,.209f,.316f,.227f,ivory,7);
 box(u,y+1.241f,s*8.53f,.197f,.046f,.211f,ink);
 box(u-.102f,y+1.086f,s*8.53f,.12f,.098f,.51f,chrome);
 box(u,y+.925f,s*8.23f,.16f,.043f,.124f,apricot,7);
 // Wall-mounted towel rail facing the shower, robe hooks on the screen.
 float f=x+1.49f;
 box(f,y+1.41f,s*4.62f,.12f,.058f,.96f,chrome);
 for(int j=-1;j<=1;j+=2){
  box(f-.076f,y+.73f,s*(4.62f+j*.218f),.096f,.72f,.377f,white,6);
  box(f-.131f,y+.84f,s*(4.62f+j*.218f),.02f,.052f,.378f,hue,6);
 }
 box(x-1.08f,y+1.08f,s*2.881f,.231f,.28f,.068f,white);
 box(x-1.08f,y+1.11f,s*2.934f,.174f,.14f,.05f,ink);
 // A differing set of belongings in each cabin.
 if(id%3==0){
  box(x-r+1.12f,y+.58f,z,.38f,.18f,.89f,hue,6);
  box(x-r+1.16f,y+.76f,z,.36f,.14f,.77f,ivory,6);
 }else if(id%3==1){
  journal(x-r+1.29f,y+.58f,z,apricot);
 }else{
  box(x-r+1.14f,y+.58f,z,.39f,.43f,.62f,walnut,6);
  box(x-r+1.14f,y+1.01f,z,.061f,.132f,.23f,brass);
 }
}
void diningCart(float x,float y,int s){
 for(int k=-1;k<=1;k+=2)for(int t=-1;t<=1;t+=2){
  box(x+k*.55f,y,s*8.89f+t*.31f,.15f,.16f,.12f,iron);
  box(x+k*.55f,y+.16f,s*8.89f+t*.31f,.052f,.92f,.052f,brass);
 }
 for(int row=0;row<3;row++){
  float h=y+.19f+.381f*row;
  box(x,h,s*8.89f,1.17f,.062f,.72f,walnut,6);
  for(int i=-1;i<=1;i++)for(int k=0;k<4;k++)
   box(x+i*.336f,h+.062f+.055f*k,s*8.89f,.29f,.047f,.287f,porcelain,7);
 }
}
void crewMess(){
 const float y=-3.059f;
 // Between the cold stores and the forward bulkhead. Protect the entire
 // longitudinal companionway at z=1.56 and the stair headroom.
 box(38.84f,y,5.52f,16.82f,.029f,4.55f,sea,7);
 box(38.84f,y+3.06f,5.52f,16.82f,.11f,4.55f,ivory);
 for(int j=0;j<4;j++){
  float x=31.07f+j*4.82f;
  box(x,y,7.61f,.18f,3.06f,.18f,iron);
  lampStrip(x,y+3.06f,5.22f,2.2f,slate);
 }
 for(int j=0;j<3;j++){
  float x=34.3f+j*4.17f;
  mess(x,y+.029f,5.63f,j%2?seafoam:navy);
  box(x,y+.03f,7.47f,3.92f,2.91f,.122f,cream);
  shipboardArt(x,y,1,7.48f,j);
 }
 for(int i=0;i<5;i++){
  float z=4.14f+.65f*i;
  box(46.43f,y+.03f,z,.82f,2.21f,.63f,grey);
  box(45.99f,y+.11f,z,.06f,2.03f,.581f,petrol);
  box(45.94f,y+1.02f,z-.19f,.045f,.22f,.05f,brass);
  for(int t=0;t<3;t++)box(45.94f,y+1.78f+.079f*t,z,.05f,.033f,.41f,ink);
 }
}

