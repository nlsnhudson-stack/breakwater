// Inside Junctions. Keep each source row and all ownership intact.
namespace SiteDetails {
static bool bench(){
 const Box& foot=boxes.plain[5558717];
 if(foot.rgb!=0x21282b||boxes.plain[5558726].rgb!=0x98633d||boxes.plain[5558764].rgb!=0x535753||
    ab(foot.p.x-2645.757f)>.01f||ab(foot.p.z+2648.113f)>.01f)return false;
 // The seat slats and all four supports share one rotation in detail.bin.
 // Follow the leg spacing along the pavement and tuck back from the kerb.
 V along=norm(boxes.plain[5558719].p-foot.p);
 V slide=along*2.14f+V{along.z,0,-along.x}*.32f;
 if(ab(along.y)>.001f||along.x<.98f)return false;
 for(int r=5558717;r<=5558726;r++)boxes.plain[r].p+=slide;
 return true;
}
static bool sill(){
 Box& s=boxes.plain[3571028];const Box& wall=boxes.plain[1959121];
 if(s.group!=1193300||wall.group!=1232200||ab(s.s.x-.54f)>.001f||
    ab(s.p.z-wall.p.z)>.4f||s.flags||wall.flags!=3)return false;
 float left=wall.p.x+wall.s.x*.5f+.002f,right=s.p.x+s.s.x*.5f;
 if(right-left<.35f||right-left>.39f)return false;
 s.p.x=.5f*(left+right);s.s.x=right-left;
 return true;
}
static bool grove(int n){
 if(!Outskirts::prior||length+600>=londonCapacity)return false;
 // Identify the existing clock by its dial housing and cap. Earlier
 // houses and street fixtures can vary in count between releases.
 constexpr int faces=17,cap=faces+4*32;
 for(int r=Outskirts::prior;r+cap+14<n;r++){
  const Box& housing=boxes.plain[r+16];
  if(housing.rgb!=0x455478||ab(housing.p.x-2747.5f)>.01f||
     ab(housing.p.z-1838.5f)>.01f||ab(housing.s.y-1.94f)>.001f)continue;
  if(boxes.plain[r].group!=housing.group||boxes.plain[r+cap+14].group!=housing.group||
     boxes.plain[r+cap].rgb!=slate||boxes.plain[r+cap+14].rgb!=brass)return false;
  F f={{housing.p.x,housing.p.y-5.378f,housing.p.z},1,0,housing.group,street};
  constexpr U copper=0x44796e,gold=0xe1b961,green=0x204543;
  for(int j=0;j<12;j++)boxes.plain[r+3+j].rgb=tint(0xb89c72,j%3*5);
  boxes.plain[r+16].rgb=0xe7d6b6;
  for(int side=0;side<4;side++){
   Box* face=boxes+r+faces+side*32;
   for(int j=0;j<32;j++){
    face[j].rgb=j<17?0x183839:j<29?0xeedbb1:gold;
    face[j].flags=street|(j<17?metal:lit);
   }
   // The shorter hand points to three on each face.
   V centre=face[31].p;
   if(side&1)face[29].p.z=2*centre.z-face[29].p.z;
   else face[29].p.x=2*centre.x-face[29].p.x;
   F a=f.sub(0,0,0,side);
   a.b(.65f,.453f,-.771f,.11f,3.72f,.082f,cream);
   a.b(-.65f,.453f,-.771f,.11f,3.72f,.082f,cream);
   a.b(0,2.326f,-.789f,.96f,.58f,.084f,green,metal);
   a.text("GROVE",0,2.654f,-.846f,.157f,gold,.88f,lit);
   a.text("GREEN",0,2.421f,-.846f,.157f,gold,.88f,lit);
  }
  // Reuse the original stepped roof and vane rows for an open lantern.
  // Its posts, corner finials and bell never exceed the plinth footprint.
  int row=r+cap;
  auto part=[&](float x,float y,float z,float w,float h,float d,U c){
   boxes.plain[row++]={f.at(x,y+.5f*h,z),{w,h,d},c,f.group,street|metal};
  };
  part(0,6.348f,0,2.42f,.143f,2.42f,green);
  part(0,6.491f,0,2.18f,.086f,2.18f,gold);
  for(int x=-1;x<=1;x+=2)for(int z=-1;z<=1;z+=2){
   part(.861f*x,6.577f,.861f*z,.132f,1.273f,.132f,green);
   part(.861f*x,6.577f,.861f*z,.208f,.181f,.208f,copper);
   part(.861f*x,7.694f,.861f*z,.231f,.156f,.231f,gold);
  }
  part(0,7.85f,0,2.32f,.151f,2.32f,green);
  part(0,7.619f,0,.19f,.231f,.19f,iron);
  part(0,7.198f,0,.594f,.421f,.594f,brass);
  part(0,7.035f,0,.82f,.163f,.82f,gold);
  part(0,6.881f,0,.15f,.154f,.15f,iron);
  for(int k=0;k<7;k++){
   float w=2.19f-.036f*k*k;
   f.b(0,8.001f+.103f*k,0,w,.103f,w,tint(copper,k*3),metal);
  }
  f.b(0,8.722f,0,.28f,.114f,.28f,green,metal);
  f.b(0,8.836f,0,.172f,.203f,.172f,gold,metal);
  return true;
 }
 return false;
}
static void build(int n){
 if(sourceCount<=5558767)return;
 bool seat=bench(),trim=sill(),bell=grove(n);
 logline("LONDON SITE DETAILS bench=%d sill=%d grove=%d",seat,trim,bell);
}
}
