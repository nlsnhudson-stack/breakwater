// Extend only the 23 farmhouse plots. Resolve the offset of the open door
// from the same plan as the furnished house. The stonework, joinery and
// upper quoins belong to the building and its respective storeys.
static void bootPorch(F lot,int owner,int seed){
 auto a=MerseyKit::plot(MerseyKit::Farmhouse,owner,true);
 float r=a.half();
 F house=lot.owner(owner).sub(0,0,a.setback());
 U stonework=seed%3==1?0xb5a483:seed%3?0x9b9383:0x877f72;
 U gloss=seed%3==1?0x3a5044:seed%3?0x39485b:0x633439;
 for(int side=-1;side<=1;side+=2){
  F upper=house.owner(owner,1).sub(side*r,storey,0);
  for(int k=0;k<6;k++){
   float w=k%2?.31f:.46f;
   upper.b(-side*w*.5f,.032f+.455f*k,-.044f,w,.411f,.108f,tint(stonework,18+k),brick);
   upper.b(.041f*side,.032f+.455f*k,w*.5f,.109f,.411f,w,tint(stonework,15+k),brick);
  }
 }
 F p=house.sub(r-1.256f,0,0);
 p.b(0,-.146f,-1.038f,2.207f,.161f,2.084f,0x918773);
 for(int side=-1;side<=1;side+=2){
  float x=side*.959f;
  for(int i=0;i<4;i++){
   float split=.72f+.38f*(i%2);
   p.b(x,.213f*i,-split*.5f,.267f,.214f,split,tint(stonework,i*5),brick);
   p.b(x,.213f*i,-.5f*(split+1.99f),.262f,.214f,1.99f-split,tint(stonework,17-i*7),brick);
  }
  p.b(x,.847f,-.997f,.318f,.109f,2.063f,stone);
  for(int j=0;j<3;j++)p.b(x,.951f,-.15f-.854f*j,.139f,1.512f,.14f,gloss,wood);
  if(seed%3)for(int j=0;j<2;j++){
   p.b(x,.955f,-.577f-.854f*j,.038f,1.429f,.72f,glass,pane);
   p.b(x,1.82f,-.577f-.854f*j,.069f,.059f,.763f,gloss,wood);
  }
  p.b(x,2.384f,-.99f,.196f,.133f,2.161f,gloss,wood);
  p.b(side*1.173f,2.441f,-1.108f,.113f,.103f,2.312f,iron,metal);
 }
 p.b(0,2.387f,-1.906f,2.083f,.128f,.191f,gloss,wood);
 slope(p,0,2.495f,-1.114f,2.375f,.649f,2.361f,.11f,2.361f,slate);
 slope(p,0,2.497f,-2.306f,2.201f,.59f,.088f,.061f,.088f,stonework,brick);
 p.b(0,3.122f,-1.122f,.181f,.106f,2.444f,0x915639,brick);
 p.b(0,2.497f,-2.361f,2.241f,.082f,.095f,gloss,wood);
 p.b(0,2.572f,-2.379f,.115f,.523f,.111f,gloss,wood);
 // Coir mat, boot scraper and a pair of wellies clear of the central path.
 p.b(0,.018f,-1.203f,.91f,.021f,.554f,0x956c3f,wood);
 for(int j=0;j<2;j++){
  float z=-1.31f-.229f*j;
  p.b(.679f,.015f,z,.295f,.129f,.14f,iron,metal);
  p.b(.727f,.142f,z,.159f,.247f,.141f,0x47533b,wood);
  p.b(.727f,.382f,z,.168f,.055f,.157f,ink,wood);
  p.b(-.704f,-.041f,-2.119f-j*.343f,.047f,.224f,.048f,iron,metal);
 }
 p.b(-.704f,.165f,-2.29f,.055f,.054f,.429f,iron,metal);
}

// A low three-bay shippon facing into the fold. Clear centre bay, open
// stock pen and dairy or fodder store. These IDs are beyond the landmark
// group and below the first fixture, so plot and fixture order don't move.
static void shippon(F base,int seed){
 int id=94600+seed;
 F f=base.owner(id);
 U wall=seed%4==1?0x96593f:seed%4==2?0xb4a389:seed%4==3?0x8b877b:0x968672;
 U paint=seed%3==0?0x45533f:seed%3==1?0x51433b:0x46565d;
 float eaves=2.74f+.094f*(seed%4);
 // Foundation, flags and drainage channel across the apron.
 f.b(0,-.18f,2.47f,10.51f,.254f,5.421f,0x857d71);
 for(int k=-4;k<=4;k++)f.b(k*1.15f,-.087f,-1.36f,1.147f,.143f,2.29f,tint(0x988f7d,int(hash(k+43*seed)%15)-8));
 f.b(0,.054f,-.432f,9.93f,.012f,.218f,iron,metal);
 for(int i=-34;i<=34;i++)f.b(.143f*i,.066f,-.432f,.049f,.009f,.211f,steel,metal);
 f.b(0,.07f,4.925f,10.37f,eaves-.07f,.367f,wall,brick);
 for(int s=-1;s<=1;s+=2){
  f.b(s*5,.07f,2.424f,.354f,eaves-.07f,4.978f,wall,brick|post);
  // Alternating quoins on the door jambs and open ventilators.
  for(int j=0;j<8;j++)for(int i=0;i<2;i++){
   float x=i?5:1.696f;
   f.b(s*x,.07f+j*(eaves-.07f)/8,.121f,j%2?.491f:.392f,(eaves-.07f)/8+.001f,
       j%2?.396f:.535f,tint(wall,int(hash(seed+i*11+j*29)%33)-10),brick|post);
  }
  for(int j=0;j<4;j++)f.b(s*5.18f,eaves-.584f,.973f+.89f*j,.071f,.347f,.112f,0x302f2c,metal);
  f.b(1.696f*s,.07f,3.107f,.156f,eaves-.07f,.17f,walnut,wood|post);
  for(int k=0;k<3;k++)f.b(1.696f*s,.349f+.363f*k,2.429f,.099f,.117f,4.536f,oak,wood);
  f.b(s*1.696f,eaves-.194f,2.522f,.224f,.215f,5.243f,walnut,wood);
 }
 f.b(0,eaves-.211f,.128f,10.47f,.217f,.417f,walnut,wood);
 // The name is picked out in cream on the fold-facing lintel.
 constexpr const char* fellNames[]={"CROFT END","GREY GILL","MOSS SIDE","HAW BANK","BECK FOLD","TOR VIEW"};
 const char* name=seed<17?farms[seed].name:fellNames[seed-17];
 F board=f.sub(0,eaves-.338f,-.126f);
 board.b(0,0,0,2.89f,.342f,.098f,paint,wood);
 board.text(name,0,.071f,-.059f,.184f,cream,.854f,wood);
 for(int s=-1;s<=1;s+=2)board.b(1.35f*s,.146f,-.056f,.033f,.034f,.023f,brass,metal);
 // Hollow gable under the ridge. Lay overlapping courses of Welsh slate.
 F roof=base.owner(id,1).sub(0,eaves,2.5f);
 for(int i=0;i<8;i++){
  float d=5.79f-.693f*i;
  for(int s=-1;s<=1;s+=2){
   slope(roof,0,.184f*i,s*(d-.861f)*.5f,10.83f,.186f,.861f,10.83f,.175f,tint(slate,(i+seed)%4*4));
   slope(roof,s*5,.184f*i,0,.357f,.185f,d-.45f,.357f,mx(.137f,d-1.143f),wall,brick);
  }
 }
 roof.b(0,1.467f,0,10.904f,.117f,.307f,seed%2?0x795340:0x615a52,brick);
 roof.b(0,-.083f,-.387f,10.84f,.134f,.134f,iron,metal);
 f.b(5.135f,1.06f,-.38f,.118f,eaves-1.031f,.125f,iron,metal);
 F butt=f.sub(5.155f,0,-.791f);
 butt.b(0,.055f,0,.762f,1.024f,.766f,paint,metal);
 for(int j=0;j<3;j++)butt.b(0,.168f+.409f*j,0,.798f,.067f,.795f,iron,metal);
 butt.b(0,1.076f,0,.718f,.019f,.722f,0x61797e,pane);
 int hand=seed%2?1:-1;
 F pen=f.sub(3.338f*hand,.074f,0);
 for(int i=-1;i<=1;i++)pen.b(i*1.46f,0,.082f,.121f,1.31f,.128f,paint,wood);
 for(int i=0;i<4;i++)pen.b(0,.142f+.319f*i,.039f,2.96f,.127f,.101f,paint,wood);
 for(int k=0;k<5;k++)pen.b(0,0,.754f+.624f*k,2.937f,.085f,.609f,tint(0xb89b58,int(hash(seed+k)%27)-9),wood);
 pen.b(0,.081f,4.181f,2.84f,.82f,.95f,oak,wood);
 pen.b(0,.891f,4.181f,2.77f,.339f,.892f,0xb9a057,wood);
 for(int i=-6;i<=6;i++)pen.b(i*.215f,.72f,3.741f,.062f,.728f,.062f,steel,metal);
 F store=f.sub(-3.338f*hand,.074f,0);
 if(seed%3==1){
  for(int j=0;j<3;j++)straw(store.sub(0,0,1.592f+1.093f*j),1+(j+seed)%3,j);
 }else{
  // Glazed stoneware sink with a slatted draining board and brass tap.
  for(int j=-1;j<=1;j+=2)for(int k=-1;k<=1;k+=2)
   store.b(j*1.136f,0,4.163f+k*.327f,.115f,.716f,.137f,walnut,wood);
  store.b(0,.695f,4.163f,2.548f,.092f,.948f,oak,wood);
  store.b(-.57f,.784f,4.163f,1.114f,.093f,.858f,cream);
  for(int j=-1;j<=1;j+=2){
   store.b(-.57f+j*.523f,.876f,4.163f,.076f,.213f,.864f,cream);
   store.b(-.57f,.876f,4.163f+j*.397f,1.083f,.213f,.074f,cream);
  }
  for(int k=0;k<8;k++)store.b(.134f+.142f*k,.786f,4.163f,.107f,.051f,.875f,steel,metal);
  store.b(-.57f,1.08f,4.57f,.065f,.271f,.069f,brass,metal);
  store.b(-.57f,1.306f,4.447f,.07f,.068f,.312f,brass,metal);
  store.b(0,1.815f,4.532f,2.99f,.084f,.48f,oak,wood);
  for(int j=-2;j<=2;j++){
   store.b(j*.5f,1.898f,4.471f,.314f,.269f,.318f,steel,metal);
   store.b(j*.5f,2.165f,4.471f,.347f,.037f,.348f,iron,metal);
  }
 }
 // A loft over the pen is open to the ridge. Overlapping timber joists
 // seat on the inner and outer walls, leaving the full central bay open.
 if(seed%3!=2){
  pen.b(-1.624f*hand,1.906f,2.429f,.154f,.134f,4.826f,walnut,wood);
  for(int i=0;i<4;i++)pen.b(0,2.035f,.531f+1.27f*i,3.358f,.149f,.158f,walnut,wood);
  for(int i=-6;i<=6;i++)pen.b(.246f*i,2.181f,2.543f,.244f,.076f,4.404f,tint(oak,i*2),wood);
  for(int i=0;i<2;i++){
   F hay=pen.sub(0,2.252f,1.587f+1.461f*i);
   straw(hay,1,seed+i);
  }
 }
 // Harness pegs and long-handled yard tools sit beside the opening.
 F tools=f.sub(1.257f*hand,.074f,3.192f);
 tools.b(.186f*hand,1.122f,0,.469f,.137f,1.388f,oak,wood);
 for(int i=-1;i<=1;i++){
  F spade=tools.sub(0,0,.384f*i);
  spade.b(0,0,0,.063f,.312f,.221f,steel,metal);
  spade.b(0,.293f,0,.047f,1.139f+.071f*i,.047f,oak,wood);
  spade.b(0,1.403f+.071f*i,0,.059f,.061f,.205f,paint,wood);
  spade.b(.016f*hand,1.148f,0,.176f,.039f,.073f,iron,metal);
 }
 // Slatted half-door parked back against the return wall.
 for(int k=0;k<10;k++)store.b(-1.391f*hand,0,.254f+.153f*k,.068f,1.372f,.15f,paint,wood);
 for(int j=0;j<2;j++)store.b(-1.344f*hand,.19f+.912f*j,.943f,.046f,.093f,1.596f,iron,metal);
 f.b(0,eaves-.108f,2.418f,3.49f,.177f,.207f,walnut,wood);
 f.b(0,eaves-.252f,2.418f,.873f,.146f,.231f,cream,lamp);
}
