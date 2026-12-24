// Fit private space to the four real edges of a property. All dimensions in
// metres. A candidate is oriented with -Z pointing away from the building.
// Existing paving, kerbs, doors and route tables win over every new fixture.
namespace Yards {
namespace C=ClutterHouses;
using Infill::mark;
using Infill::scan;
enum Use {Rear,Front,Drive,Works,Parking,Store,Delivery,Coffee,Uses};
struct Lot{float w,d;};
constexpr Lot size[Uses]={{5.92f,4.84f},{3.4f,1.42f},{3.39f,5.65f},{4.34f,1.54f},
 {8.6f,6.4f},{3.38f,1.67f},{3.46f,1.83f},{3.34f,2.34f}};
static F sample[Uses];
static int totals[Uses],tried,addresses,businesses,served;
static void survey(int n){
 // Only full cells on level estate paving or garden ground. Never build
 // over public footways, grassland outside a plot, tracks, paths or water.
 Infill::plan=make<B>(Infill::width*Infill::width);
 for(int r=0;r<n;r++){
  const auto& b=boxes[r];V p=b.p,h=ext(b);float top=p.y+h.y;
  if(p.y-h.y>6.9f||top<-.001f||ab(p.x)-h.x>3988||ab(p.z)-h.z>3598)continue;
  if(b.flags&16384)continue;
  if(!b.group&&b.flags==1&&top<.097f){
   if(h.x>1&&h.z>1)mark(p.x,p.z,h.x-1,h.z-1,B(1+fl(top*1000+.5f)));
   continue;
  }
  if(!b.group&&!b.flags&&top>.101f&&top<.15f&&
     (b.rgb==0xbab0a3||b.rgb==0xb9b1a6||b.rgb==0xb3aea2||b.rgb==0xb8b4ab)){
   if(h.x>1&&h.z>1)mark(p.x,p.z,h.x-1,h.z-1,B(1+fl(top*1000+.5f)));
   continue;
  }
  float gap=(b.flags&255)==2?1.44f:b.group?.19f:.36f;
  mark(p.x,p.z,h.x+gap,h.z+gap,255);
  // Reserve both sides of every ground-floor door, including secondary
  // exits and doors facing the rear passage, not just the first per plot.
  if(b.group&&(b.flags&255)==wood&&b.s.y>1.87f&&p.y<3&&
     mx(b.s.x,b.s.z)>.65f&&mn(b.s.x,b.s.z)<.22f){
   bool x=b.s.x<b.s.z;
   mark(p.x,p.z,x?5.2f:1.07f,x?1.07f:5.2f,255);
  }
 }
 for(auto& s:C::shops)mark(s.x,s.z,ab(s.fx)*4.3f+1.8f,ab(s.fz)*4.3f+1.8f,255);
 for(auto& l:C::landmarks)mark(l.x,l.z,l.radius,l.radius,255);
 Courts::paths();Courts::reserveParking();
 // Keep previously generated parking manoeuvring areas clear.
 for(int i=0;i<Courts::total[Courts::Bays];i++){
  F f=Courts::aprons[i];V p=f.at(0,0,-5.56f);
  mark(p.x,p.z,f.dx?4.1f:2.33f,f.dx?2.33f:4.1f,255);
 }
}
static int surface(F f,float w,float d){
 V p=f.o;float x=f.dx?w:d,z=f.dx?d:w;
 if(ab(p.x)+x>3984||ab(p.z)+z>3590)return 0;
 int l=scan(p.x-x),r=scan(p.x+x),a=scan(p.z-z),b=scan(p.z+z);
 int y=Infill::plan[a*Infill::width+l];
 if(!y||y==255)return 0;
 for(int j=a;j<=b;j++)for(int i=l;i<=r;i++)if(Infill::plan[j*Infill::width+i]!=y)return 0;
 return y;
}
static void wall(F f,float run,U salt,bool high){
 U col=(salt&1)?0x8e4e38:(salt&2)?0xae7459:0xab8862;
 int n=1+fl(run/1.83f);float step=run/n;
 bool woodwork=high&&(salt%4!=0);
 float h=high?1.64f:.636f;
 for(int j=0;j<=n;j++){
  float x=step*j-.5f*run;
  if(woodwork){
   f.b(x,0,0,.104f,h+.092f,.12f,0xbab6aa);
   if(j<n){
    U fence=tint(salt&4?0x97734e:0x76583e,(j%3)*6);
    f.b(x+step*.5f,0,0,step-.104f,.166f,.084f,0xa19f96);
    f.b(x+step*.5f,.166f,0,step-.104f,h-.166f,.067f,fence,wood);
    for(int i=0;i<2;i++)f.b(x+step*.5f,.33f+i*1.038f,-.056f,step-.1f,.082f,.053f,tint(fence,-14),wood);
   }
  }else{
   f.b(x,0,0,.254f,h+.215f,.255f,col,brick);
   f.b(x,h+.215f,0,.304f,.071f,.31f,stone);
   if(j<n){
    f.b(x+step*.5f,0,0,step-.254f,h,.16f,col,brick);
    f.b(x+step*.5f,h,0,step-.254f,.078f,.202f,stone);
    if(!high&&(salt&8)){
     f.b(x+step*.5f,h+.389f,0,step-.19f,.036f,.047f,iron,metal);
     for(int k=1;k<=7;k++)f.b(x+.126f+(step-.252f)*k/8,h+.078f,0,.031f,.39f,.031f,iron,metal);
    }
   }
  }
 }
}
static void shed(F f,U h){
 U c=h&2?0x5b7059:0x966646;
 f.b(0,0,0,1.938f,.104f,1.522f,stone);
 for(int s=-1;s<=1;s+=2)f.b(s*.891f,.104f,0,.106f,1.868f,1.442f,c,wood);
 f.b(0,.104f,.682f,1.72f,1.868f,.091f,c,wood);
 f.b(-.45f,.104f,-.69f,.746f,1.868f,.083f,tint(c,-13),wood);
 f.b(-.214f,.942f,-.752f,.08f,.099f,.085f,iron,metal);
 f.b(.39f,.104f,-.69f,.923f,.91f,.087f,c,wood);
 f.b(.39f,1.014f,-.692f,.93f,.632f,.067f,glass,pane);
 f.b(.39f,1.646f,-.69f,.923f,.326f,.087f,c,wood);
 f.b(.39f,1.014f,-.734f,.056f,.632f,.05f,cream,wood);
 f.b(0,1.972f,0,2.065f,.134f,1.633f,slate,wood);
 for(int i=0;i<3;i++)f.b(-.703f,.32f+.67f*i,-.74f,.178f,.049f,.031f,iron,metal);
}
static void bins(F f,U h){
 U cladding=h&1?0x73604a:0x46584c;
 for(int s=-1;s<=1;s+=2){
  f.b(s*1.468f,0,0,.104f,1.668f,1.36f,cladding,wood);
  f.b(s*1.42f,0,-.651f,.092f,1.71f,.092f,steel,metal);
 }
 f.b(0,0,.617f,2.84f,1.66f,.096f,cladding,wood);
 f.b(0,1.65f,0,3.125f,.102f,1.478f,slate,metal);
 constexpr U lids[]={0x315e4b,0x395889,0x323e40};
 for(int i=-1;i<=1;i++){
  F a=f.sub(.887f*i,0,-.054f);
  for(int j=-1;j<=1;j+=2)a.b(j*.31f,0,.277f,.092f,.187f,.18f,iron,metal);
  a.b(0,.083f,0,.741f,1.039f,.843f,0x364441,lit);
  a.b(0,1.122f,0,.799f,.08f,.906f,lids[(i+1+h%3)%3],lit);
  a.b(0,.745f,-.427f,.361f,.17f,.021f,chalk,lit);
  a.b(0,.783f,-.442f,.292f,.062f,.019f,lids[(i+1+h%3)%3],lit);
 }
}
static void scaffold(F f,U h){
 // Two lifts of tube and board, with kick boards, double guard rails
 // and alternating red and white protective sleeves along the footway.
 for(int i=-1;i<=1;i++)for(int s=-1;s<=1;s+=2){
  F p=f.sub(i*1.912f,0,.538f*s);
  p.b(0,0,0,.312f,.087f,.24f,walnut,wood);
  p.b(0,.087f,0,.065f,5.411f,.064f,steel,metal);
  for(int j=0;j<4;j++)p.b(0,.1f+.324f*j,0,.105f,.319f,.105f,j&1?cream:red,lit);
 }
 for(int i=0;i<2;i++){
  float y=2.11f*(i+1);
  for(int k=-2;k<=2;k++)f.b(0,y,k*.24f,4.127f,.073f,.222f,tint(oak,(k+2)*4),wood);
  for(int s=-1;s<=1;s+=2){
   f.b(0,y+.074f,s*.568f,4.131f,.154f,.061f,0x993831,wood);
   for(int k=1;k<=2;k++)f.b(0,y+.526f*k,s*.54f,4.131f,.053f,.053f,steel,metal);
   f.b(s*1.907f,y-.061f,0,.073f,.061f,1.363f,steel,metal);
  }
 }
 f.b(.84f,2.735f,-.605f,1.68f,.674f,.049f,h&1?navy:teal,metal);
 f.text("WORKS",.84f,2.892f,-.644f,.338f,chalk);
}
static void furnish(F f,Use use,U h,float half){
 if(use==Rear){
  f.b(0,0,0,5.76f,.041f,4.76f,tint(0x668543,int(h%22)-11),1);
  F g=f.sub(0,.041f,0);
  wall(g.sub(0,0,-2.19f),5.33f,h,true);
  for(int s=-1;s<=1;s+=2)wall(g.sub(2.665f*s,0,0,s),4.1f,h,true);
  // The open end faces the house. The stepping stones lead from the
  // house to the shed or bench, never into a closed fence.
  for(int j=0;j<4;j++)g.b(-1.21f,.002f,2.03f-.56f*j,.737f,.035f,.478f,stone);
  if(h%4) shed(g.sub(-1.184f,0,-1.081f,2),h);
  else {Courts::bench(g.sub(-1.05f,0,-1.56f,2),oak);pot(g.sub(-2.15f,0,-1.38f),.36f,0xb96748,h);}
  if(h&4){
   for(int s=-1;s<=1;s+=2)Courts::bed(g.sub(1.08f,0,.915f*s,1),h+s);
  }else{
   // A family washing line on galvanised poles.
   for(int s=-1;s<=1;s+=2)g.b(1.855f,0,1.754f*s,.062f,1.927f,.062f,steel,metal);
   g.b(1.855f,1.855f,0,.018f,.019f,3.51f,iron,metal);
   for(int i=-2;i<=2;i++){
    float drop=.72f+.091f*(hash(h+i)%4);
    g.b(1.855f,1.86f-drop,.636f*i,.038f,drop,.541f,i&1?cream:i?0x81afb5:0xbf7771,lit);
   }
   pot(g.sub(.657f,0,1.603f),.442f,0x956243,h);
  }
 }else if(use==Drive){
  f.b(0,0,-4.163f,3.318f,.041f,2.836f,0x8f8270,brick);
  for(int j=-1;j<=1;j+=2)f.b(j*.82f,.041f,-4.163f,.54f,.016f,2.836f,0xb8afa1);
  f.b(0,0,0,3.318f,.054f,5.5f,h&1?0x9b7660:0x898478,brick);
  for(int j=-1;j<=1;j+=2){
   f.b(j*.82f,.054f,0,.54f,.02f,5.48f,0xb8afa1);
   wall(f.sub(1.515f*j,.054f,-.5f,j),4.1f,h,false);
  }
  f.b(0,.054f,2.232f,2.02f,.107f,.184f,stone);
  for(int j=-1;j<=1;j+=2)pot(f.sub(1.29f*j,.054f,2.226f),.434f,0xb6674c,h+j);
 }else if(use==Front){
  // Return both ends towards the building, leaving the actual door and
  // its footpath clear. Stretch to the surveyed frontage, not past it.
  float edge=half-.197f;
  wall(f.sub(0,0,-.481f),2*edge,h,false);
  for(int s=-1;s<=1;s+=2){
   F p=f.sub(s*edge,0,.073f,1);
   p.b(0,0,0,.968f,.624f,.163f,(h&1)?0x8e4e38:(h&2)?0xae7459:0xab8862,brick);
   p.b(0,.624f,0,.974f,.072f,.204f,stone);
   if(edge>=2.302f)pot(f.sub(s*(edge-.479f),0,.135f),.502f,h&1?0x92624b:teal,h+s);
  }
  if(h&4)Courts::bed(f.sub(.225f,0,.189f),h);
  else for(int j=-1;j<=1;j++){
   f.b(j*.908f,0,.179f,.941f,.752f+.06f*j,.708f,tint(0x466236,j*8),leaf);
   f.b(j*.908f,.706f+.06f*j,.183f,.868f,.18f,.636f,tint(0x63783d,j*6),leaf);
  }
 }else if(use==Works) scaffold(f,h);
 else if(use==Parking){
  f.b(0,0,-5.659f,8.473f,.041f,5.121f,0x5b6160,2);
  f.b(0,.041f,-3.162f,8.155f,.014f,.091f,0x767b73,lit);
  for(int s=-1;s<=1;s+=2){
   f.b(s*4.145f,.04f,-5.628f,.149f,.089f,4.942f,stone);
   f.b(s*4.145f,.129f,-3.444f,.156f,.781f,.154f,iron,metal);
   f.b(s*4.145f,.91f,-3.444f,.171f,.079f,.169f,brass,metal);
  }
  Courts::parking(f);
  // Charging post, pair of sockets and a painted end bay.
  f.b(-3.631f,.045f,2.69f,.341f,1.206f,.202f,teal,metal);
  f.b(-3.631f,1.251f,2.69f,.364f,.282f,.235f,cream,metal);
  for(int i=-1;i<=1;i+=2)f.b(-3.631f+i*.081f,1.32f,2.557f,.093f,.089f,.037f,iron,metal);
  for(int i=-3;i<=3;i++)f.b(-2.747f+i*.32f,.046f,-2.48f,.142f,.017f,.581f,brass,lit);
 }else if(use==Store)bins(f,h);
 else if(use==Coffee){
  for(int s=-1;s<=1;s+=2)Courts::bench(f.sub(1.115f*s,0,0,s),oak);
  f.b(0,0,0,.131f,.744f,.131f,iron,metal);
  f.b(0,.744f,0,.841f,.08f,1.488f,oak,wood);
  pot(f.sub(0,.824f,0),.17f,0xa85539,h);
  for(int i=-1;i<=1;i+=2){
   f.b(i*.17f,.824f,i*.421f,.132f,.187f,.132f,cream,lit);
   f.b(i*.17f,1.011f,i*.421f,.146f,.023f,.146f,iron,lit);
  }
 }else{
  for(int i=-1;i<=1;i++){
   F a=f.sub(i*1.035f,0,0);
   for(int j=-1;j<=1;j++)a.b(.363f*j,0,0,.139f,.114f,1.174f,walnut,wood);
   for(int j=-2;j<=2;j++)a.b(0,.114f,j*.23f,.964f,.053f,.184f,oak,wood);
   for(int j=0;j<1+int(hash(h+i)%3);j++){
    a.b(0,.167f+.339f*j,0,.869f,.335f,1.026f,j&1?0xa37c4d:0xc79462,wood);
    for(int s=-1;s<=1;s+=2)a.b(s*.287f,.17f+.339f*j,0,.026f,.32f,1.043f,0x40514a,lit);
    a.b(0,.284f+.339f*j,-.517f,.24f,.108f,.019f,chalk,lit);
   }
  }
 }
}
static bool fit(F side,float half,Use use,U h){
 float w=size[use].w*.5f,d=size[use].d*.5f;
 if(half<w-.26f)return false;
 float slide=mx(0,half-w);
 for(int ring=0;ring<(use==Works?1:3);ring++)for(int lane=0;lane<7;lane++){
  float u=lane?((lane&1)?1:-1)*((lane+1)/2)*.321f:0;
  F f=side.sub(u*slide,0,-d-.53f-1.04f*ring);
  int y=surface(f,w,d);if(!y)continue;
  if(use==Parking||use==Drive){
   // A clear, level reversing aisle facing outwards. Preserve the full
   // apron against future gardens or deliveries in a neighbouring bay.
   float span=use==Parking?2.56f:1.44f;
   F exit=f.sub(0,0,-d-span);
   if(surface(exit,w,span)!=y)continue;
   mark(exit.o.x,exit.o.z,exit.dx?w:span,exit.dx?span:w,254);
  }
  if(use==Front){
   float limit=mn(5.8f,half-ab(u*slide));
   while(w+.38f<limit&&surface(f,w+.38f,d)==y)w+=.38f;
  }
  mark(f.o.x,f.o.z,f.dx?w:d,f.dx?d:w,254);
  f.o.y=.001f*(y-1);
  if(!totals[use]++)sample[use]=f;
  furnish(f.item(),use,h,w);
  return true;
 }
 return false;
}
static void address(int id){
 auto& a=C::ownerStats[id];
 if(!a.rows||a.hi.y<3||a.hi.y-a.lo.y<3||a.hi.x<=a.lo.x)return;
 tried++;
 auto style=C::styleOf(id);bool office=style==C::StyleOfficeBlock,shop=style==C::StyleShopParade;
 bool home=C::isHouseStyle(style)&&a.hi.y<18;
 if(office)businesses++;
 int row=a.doorRow<0?(a.shopRow<0?a.windowRow:a.shopRow):a.doorRow;
 if(row<0||boxes[row].flags>>16)return;
 auto door=boxes[row];V c=(a.lo+a.hi)*.5f;c.y=0;
 bool x=door.s.x<door.s.z;
 float d=x?a.hi.x-a.lo.x:a.hi.z-a.lo.z,w=x?a.hi.z-c.z:a.hi.x-c.x;
 if(w<2||w>66||d>110||d<4)return;
 int turn=x?(door.p.x<c.x?1:3):(door.p.z<c.z?2:0);
 F root=F{c,1,0,0,street}.sub(0,0,0,turn);
 U h=hash(193U+id);
 int start=length;
 auto place=[&](Use use,int first,int count){
  for(int i=0;i<count;i++){
   int k=(first+((h&32)?-i:i))&3;
   F side=root.sub(0,0,0,k).sub(0,0,-((k&1)?w:d*.5f));
   if(fit(side,(k&1)?d*.5f:w,use,h))return true;
  }
  return false;
 };
 if(office){
  bool car=place(Parking,1,4);
  if(!place(Store,2,4)&&!car)place(Front,0,4);
  if(length>start)served++;
 }else if(shop){
  if(h%4==1)place(Coffee,0,1);
  if(!place(h&1?Delivery:Store,2,3))place(Store,1,4);
 }else if(home){
  place(Rear,2,1);
  if(h%3||!place(Drive,0,1))place(Front,0,1);
  if(length==start)place(Front,1,3);
 }else{
  if(!place(Store,2,4))place(Front,0,4);
 }
 if(h%27==0&&a.hi.y>6.45f)place(Works,0,4);
 if(length>start)addresses++;
}
static void generate(int n){
 int start=length;survey(n);
 // Allocate scarce large bays first. The permutation avoids giving
 // priority to an entire district or to one side of every terrace.
 for(int pass=0;pass<2;pass++)for(int i=0;i<19000;i++){
  int id=1+(i*4513)%19000;
  if(!C::ownerStats[id].rows||id<480)continue;
  if((C::styleOf(id)==C::StyleOfficeBlock)!=(pass==0))continue;
  if(fixture>=169995||length+520>=londonCapacity)fail("London yard reservation");
  address(id);
 }
 for(int r=0;r<sourceCount;r++)if(boxes[r].flags&16384){
  V p=boxes[r].p;
  if(Infill::plan[scan(p.z)*Infill::width+scan(p.x)]==254)londonBuried[r/8]|=1<<(r%8);
 }
 dealloc(Infill::plan);Infill::plan=nullptr;
 logline("LONDON GROUNDS rows=%d addresses=%d/%d office=%d/%d rear=%d walls=%d drive=%d scaffolds=%d parking=%d stores=%d deliveries=%d tables=%d fixture=%d",
  length-start,addresses,tried,served,businesses,totals[Rear],totals[Front],totals[Drive],totals[Works],totals[Parking],totals[Store],totals[Delivery],totals[Coffee],fixture);
}
}
