// Built once, using a separate set of excitation times and mirror pairs
// for each take. Modal noise on the thinner panels follows their bending
// frequency down as the sheet wrinkles. No sustained pure-tone sweep.
void panel(float at,float hz,float attack,float tail,float amount,float drop){
 float x=0,v=0,excitation=1.f,loss=decay(tail),bend=1.f;
 float slew=decay(tail*.41f),c=TAU*hz/RATE;
 int start=int(at*RATE),end=start+int(5.f*tail*RATE);if(end>size)end=size;
 float drive=1.f,relax=decay(attack);
 for(int i=start;i<end;i++){
  float k=c*(1.f-drop*(1.f-bend));
  v+=k*(white()*drive-x-.063f*v);x+=k*v;
  data[i]+=amount*x*excitation;
  excitation*=loss;bend*=slew;drive*=relax;
 }
}
void coach(Sound type){
 float pitch=range(.92f,1.08f);
 if(type==Fender){
  // Rubber bumper followed closely by the hard plastic hiding behind it.
  packet(0,.00028f,.0054f,490,4200,1.37f,.1f);
  packet(.001f,.0008f,.021f,111,920,1.32f,.12f);
  panel(.002f,218*pitch,.017f,.054f,3.43f,.17f);
  panel(.003f,410*pitch,.013f,.032f,1.53f,.06f);
  packet(.004f,.0015f,.035f,46,241,1.55f,.27f);
  float second=range(.031f,.075f);
  packet(second,.0006f,.012f,141,782,.61f);
  panel(second,322*pitch,.009f,.027f,1.47f,.12f);
 }else if(type==Chassis){
  // First the crossmember, then the lower shell and suspension mounts.
  packet(0,.00029f,.012f,147,1260,1.75f,.13f);
  packet(.001f,.0011f,.042f,68,384,1.73f,.19f);
  packet(.004f,.003f,.093f,24,117,2.18f,.19f);
  panel(.001f,144*pitch,.022f,.068f,5.18f,.29f);
  panel(.007f,91*pitch,.04f,.109f,4.25f,.31f);
  panel(.011f,268*pitch,.024f,.085f,1.46f,.15f);
  float t=range(.052f,.108f);
  packet(t,.0015f,.028f,87,382,.86f);
  packet(t+.019f,.003f,.093f,36,163,.71f);
  panel(t,173*pitch,.016f,.056f,2.11f,.23f);
 }else if(type==Pleat){
  // A few unequal folds travel through the body, each a torn fastening,
  // a short sheet flex, and progressively smaller catches on loose trim.
  float at=0;
  for(int i=0;i<7;i++){
   float u=float(i)/7.f,level=(1-.76f*u)*range(.72f,1.18f);
   packet(at,.00027f,.008f,633,range(2900,6200),1.05f*level);
   packet(at+.001f,.0009f,.028f,143,range(887,1393),1.41f*level,.59f);
   panel(at,range(213,416),.015f,.066f,2.37f*level,.33f);
   panel(at+.002f,range(689,1440),.012f,.047f,1.14f*level,.14f);
   at+=range(.008f,.033f)*(1.f+u);
  }
  packet(.038f,.034f,.082f,157,1350,.55f,.85f);
  bits(Metal,7,.119f,.36f,.32f,1.54f);
 }else if(type==Glazing){
  // An aperture opens in a millisecond. The fragmented sheet then lands
  // in loose clusters at the sill, on the bonnet and on the road.
  packet(0,.00021f,.0044f,1100,11100,1.59f,.09f);
  packet(.0015f,.00046f,.015f,440,5671,1.08f,.25f);
  packet(.005f,.0022f,.053f,1230,8060,.73f,.37f);
  resonances(.001f,1091*pitch,.68f,.021f,6,1.83f);
  for(int i=0;i<84;i++){
   float u=(i+random01())/84.f,t=.012f+.88f*u*u;
   float f=range(1410,5470),level=(1-.7f*u)*range(.16f,.52f);
   packet(t,.00017f,.0032f,f*.44f,f*1.79f,level);
   resonances(t,f,level,.011f+.009f*u,4,1.81f);
   if(i%4==0)resonances(t+range(.018f,.096f),f,.41f*level,.009f,3);
  }
 }else if(type==Bonnet){
  // Two thin skins flex against each other in opposite directions, then
  // the second car's bonnet rattles over the buckled frame.
  for(int j=0;j<3;j++){
   float at=j==0?0:j==1?.072f:.19f;
   float level=1.f-.19f*j;
   panel(at,range(643,872),.052f,.13f,2.51f*level,.41f);
   panel(at+.009f,range(1247,1536),.034f,.087f,1.68f*level,-.17f);
   resonances(at+.006f,187*pitch,1.31f*level,.061f,7);
   packet(at+.004f,.002f,.061f,517,3840,.81f*level,.78f);
  }
  bits(Metal,12,.148f,.58f,.61f,1.18f);
 }else if(type==Rail){
  packet(0,.00028f,.009f,490,6400,1.22f,.14f);
  resonances(.001f,481*pitch,1.11f,.126f,6,1.9f);
  resonances(.004f,857*pitch,.88f,.225f,5,1.83f);
  resonances(.003f,1412*pitch,.74f,.18f,4,1.95f);
  panel(.002f,1121*pitch,.009f,.091f,1.41f,.055f);
  bits(Metal,6,.139f,.47f,.39f,1.32f);
 }else if(type==Splinter){
  // Successive dry snaps, then longer fibres tearing and clattering.
  for(int j=0;j<14;j++){
   float u=j/14.f,at=.008f*j+.14f*u*u+range(0,.004f);
   float level=range(.55f,1.13f)*(1.f-.57f*u);
   packet(at,.00015f,.0052f,688,7350,1.51f*level,.13f);
   packet(at+.001f,.00034f,.013f,190,1650,1.02f*level);
   resonances(at,range(259,527),1.09f*level,.011f,6,1.72f);
  }
  bits(Wood,21,.10f,.48f,.59f,.92f);
 }else{
  packet(0,.0002f,.0067f,347,3350,1.35f,.13f);
  packet(.001f,.0018f,.032f,108,606,1.36f);
  packet(.011f,.003f,.071f,48,231,.98f);
  for(int k=0;k<13;k++){
   float t=range(.003f,.13f);
   packet(t,.00017f,.008f,521,5710,range(.17f,.61f),.44f);
  }
  bits(Brick,11,.025f,.27f,.31f,1.37f);
 }
}
