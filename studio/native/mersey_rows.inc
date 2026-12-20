// Short, surveyed frontages connecting the old centres to their outer
// closes. Coordinates start at the kerb, looking along the building line.
// All lots use the furnished, cuttable kit. Space them by the actual bay
// widths, including the variation belonging to the eventual owner.
enum StreetKind {Fold,Mill,Parade,Orchard,Marine,Bath,East};
static void terrace(F kerb,float run,StreetKind kind,const char* name=nullptr){
 constexpr int stock[][8]={
  {K::Cottage,K::TwoBed,K::Cottage,K::Paired,K::Farmhouse,K::Cottage,K::ThreeBed,K::TwoBed},
  {K::TwoBed,K::TwoBed,K::ThreeBed,K::TwoBed,K::TownHouse,K::ThreeBed,K::ThreeBed,K::Paired},
  {K::Corner,K::TownHouse,K::TownHouse,K::ThreeBed,K::Chips,K::TownHouse,K::TwoBed,K::TeaRoom},
  {K::Paired,K::Paired,K::Bungalow,K::Villa,K::Cottage,K::ThreeBed,K::Villa,K::Paired},
  {K::TownHouse,K::Villa,K::TownHouse,K::Bistro,K::Paired,K::ThreeBed,K::TownHouse,K::TeaRoom},
  {K::Villa,K::Paired,K::TownHouse,K::Practice,K::ThreeBed,K::TwoBed,K::TownHouse,K::Charity},
  {K::TownHouse,K::TownHouse,K::ThreeBed,K::Local,K::Villa,K::Paired,K::TownHouse,K::Agent}
 };
 bool town=kind==Parade||kind==Mill||kind>=Marine;
 float depth=town?3.4f:4.68f;
 // Granite kerb, two courses of flags and a continuous pedestrian route
 // behind the lamps. A short return links each offset gate to the flags.
 int flags=1+int(run/1.24f);
 float step=run/flags;
 kerb.b(run*.5f,-.081f,1.34f,run,.135f,2.68f,0x948e84);
 for(int i=0;i<flags;i++){
  F bay=kerb.sub((i+.5f)*step,0,0);
  bay.b(0,-.028f,.107f,step-.012f,.123f,.211f,0xc1b9aa);
  for(int j=0;j<2;j++)bay.b(0,.054f,.833f+j*1.23f,step-.016f,.029f,1.213f,
    tint(town?0xb6ada3:0xc5b696,int(hash(19*i+j)%13)-6));
 }
 if(name){
  V a=kerb.at(1,0,1.66f)-merseyOrigin,b=kerb.at(run-1,0,1.66f)-merseyOrigin;
  Villages::Parish{0,0}.walkers({{a.x,a.z},{b.x,b.z}});
 }
 float cursor=.43f;
 for(int j=0;j<24;j++){
  int t=stock[kind][j%8],id=70000+buildingN;
  // The second block has its own tenants, not a repeat of the first.
  if(j==11&&kind==Marine)t=K::Chips;
  if(j==15&&kind==Marine)t=K::Corner;
  if(j==11&&kind==Bath)t=K::Villa;
  if(j==15&&kind==Bath)t=K::Greggs;
  auto lot=K::plot(t,id,true);
  float r=lot.half();
  if(cursor+2*r+.28f>run)break;
  bool home=lot.house();
  float back=depth+(!town?.27f*(hash(id)%5):0);
  F f=kerb.sub(cursor+r,0,back);
  f.b(0,-.091f,8.5f,2*r,.145f,17,home?0x7c914e:0xb9aa93,home?1:0);
  float d=back-2.67f,gate=home?r-1.256f:0;
  f.b(0,-.093f,-d*.5f,2*r,.145f,d,home?0x778946:0xb9aa93,home?1:0);
  f.b(gate,.052f,-d*.5f,home?1.54f:3.58f,.023f,d+.04f,0xc5bcaa);
  plot(f.sub(0,.058f,0),t);
  if(j%3==1)lantern(kerb.sub(cursor+.36f,.083f,.496f).item());
  // Enamel street plate on a pair of iron posts. Keep the signs and
  // raised planting beds along the low wall, away from the door side.
  if(!j&&name){
   F plate=f.sub(home?-1.13f:-2.99f,.052f,-.51f).item();
   for(int s=-1;s<=1;s+=2)plate.b(1.47f*s,0,0,.069f,1.06f,.074f,iron,metal);
   plate.b(0,.703f,0,3.24f,.452f,.092f,ink,metal);
   plate.b(0,.739f,-.052f,3.166f,.38f,.022f,cream,metal);
   plate.text(name,0,.824f,-.072f,.193f,ink,.81f,metal);
  }else if(home&&!town){
   F bed=f.sub(-1.28f,.052f,-.83f).owner(id);
   float span=2*r-3.7f;
   bed.b(0,0,0,span,.288f,.896f,tint(lot.p.clay,-17),brick);
   bed.b(0,.288f,0,span-.17f,.052f,.736f,soil);
   for(int j=0;j<9;j++){
    F stem=bed.sub((j-4)*span/10,.34f,0);
    float h=.18f+.037f*(hash(id+j)%7);
    stem.b(0,0,0,span*.111f,h,.592f,0x466337,leaf);
    stem.b(0,h,-.083f,.168f,.129f,.201f,j%3?cream:id%2?ox:0xd58d52,leaf);
   }
  }else if(!home)Props::bicycle(f.sub(-r+1.23f,.052f,-.21f).item(),accent(id));
  cursor+=2*r+(town?(j%4==3?1.82f:.39f):kind==Orchard?2.71f:1.13f);
 }
}
static void rows(){
 int start=buildingN;
 // Ashbury: the orchard side stays low, opposite a short farm lane.
 Villages::Parish{-3726,1920}.close(79,-4,-1);
 terrace(site(-3783,1915),33,Fold);
 terrace(site(-3701,1915),31,Mill);
 terrace(site(-3670,1925,2),106,Orchard,"PIPPIN WAY");
 terrace(site(-3723.25f,1859,1),51,Fold);
 terrace(site(-3728.75f,1909,3),45,Orchard);
 // Barford: a short parade inside the bend, away from the rising bank.
 terrace(site(3711,-1916.45f,2),37,Parade,"CROSS ROW");
 // Wrenford: retain the cricket green and its stone perimeter.
 Villages::Parish{3707,0}.close(76,4,1);
 terrace(site(3663,-5),72,Mill,"PAVILION ROW");
 terrace(site(3709.75f,11,1),47,Orchard);
 terrace(site(3704.25f,58,3),46,Fold);
 terrace(site(3681,5,2),19,Fold);
 terrace(site(3750,5,2),20,Mill);
 // Marlbridge: shopfronts by the school, terraces opposite.
 terrace(site(-3721,-5),54,Parade,"SCHOOL ROW");
 terrace(site(-3677,5,2),45,Mill);
 // Elmwick: a cottage lane south of the old cart track.
 Villages::Parish{3710,1920}.close(71,-3,1);
 terrace(site(3707.25f,1973,3),41,Fold);
 terrace(site(3712.75f,1931,1),42,Orchard,"ELM CLOSE");
 terrace(site(3684,1925,2),17,Mill);
 terrace(site(3752,1925,2),19,Fold);
 terrace(site(3699,1915),40,Mill);
 // Crag Fell: leave the hill and mill path untouched.
 Villages::Parish{-3716,-1920}.close(83,4,-1);
 terrace(site(-3718.75f,-1930,3),52,Fold);
 terrace(site(-3713.25f,-1984,1),53,Mill);
 terrace(site(-3677,-1916.45f,2),80,Fold,"FELL VIEW");
 // The Strand has two return streets from the promenade and a cross
 // street to the existing crescent. Preserve the sand and changing huts.
 Villages::Parish s={0,0};
 s.road({{1451,3201},{1451,3245},{1451,3320},{1451,3371}},5.6f);
 s.road({{1743,3199},{1743,3263},{1743,3330},{1743,3397}},5.6f);
 s.road({{1451,3320},{1533,3320},{1619,3320},{1691,3320}},5.5f);
 s.road({{1478,3198},{1520,3209},{1622,3209},{1705,3209},{1743,3209}},5.5f);
 terrace(site(1453.8f,3254,1),42,Mill);
 terrace(site(1448.2f,3350,3),102,Orchard,"DUNE ROAD");
 terrace(site(1476,3317.25f),120,Mill,"NET ROW");
 terrace(site(1638,3322.75f,2),178,Marine);
 terrace(site(1517,3206.25f),178,Bath,"BATH STREET");
 terrace(site(1729,3211.75f,2),84,Orchard);
 terrace(site(1740.2f,3349,3),100,Mill);
 terrace(site(1745.8f,3251,1),99,East);
 if(out)logline("HAVEN village terraces and Strand plots=%d",buildingN-start);
}
