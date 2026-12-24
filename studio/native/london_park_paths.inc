// Inside HighStreet::Junctions. Tie the north park walk to the public
// pavement and give the west lake path a dry, accessible stopping place.
namespace ParkPaths {
struct Area {
 float x,z,w,d;
 bool meets(V p,V h,float margin)const{
  return ab(p.x-x)<w+h.x+margin&&ab(p.z-z)<d+h.z+margin;
 }
};
// Half extents. The long leg ends precisely on the old flush apron.
constexpr Area arms[]={
 {-1816,1071.46f,1.5f,25.34f},
 {-1825.50f,1098.3f,11.f,1.50f},
 {-1835,1100.65f,1.5f,.85f}
};
constexpr Area bay={-785.30f,-1282.f,1.70f,4.5f};
static bool walk(V p,V h,float margin){
 for(auto a:arms)if(a.meets(p,h,margin))return true;
 return false;
}
static void build(int n){
 if(n<4990384||sourceCount<4990384||length+40>=londonCapacity)return;
 const Box& park=boxes.plain[552252];const Box& apron=boxes.plain[2189930];
 Box& spur=boxes.plain[784961];const Box& lake=boxes.plain[210288];
 bool link=park.rgb==0xdbbd91&&ab(park.p.z-park.s.z*.5f-1101.5f)<.005f&&
           apron.rgb==0x646369&&ab(apron.p.z+apron.s.z*.5f-1046.12f)<.005f&&
           boxes.plain[4990383].rgb==0xbdb7a9;
 bool shore=spur.rgb==0xcebd99&&ab(spur.p.x+782)<.01f&&ab(spur.p.z+1283)<.01f&&
            ab(spur.s.x-38.13f)<.01f&&lake.rgb==0x437985&&lake.p.x+lake.s.x*.5f<bay.x-bay.w-.3f;
 int first=sourceCount,last=-1;
 for(int i=0;i<nbox+length&&(link||shore);i++){
  const Box& b=boxes.plain[i];
  if(b.flags&16384){
   if(i<sourceCount&&(walk(b.p,{},.3f)||bay.meets(b.p,{},.3f))){
    if(i<first)first=i;
    last=i;
   }
   continue;
  }
  float high=b.p.y+.5f*b.s.y;
  if(high<.085f||b.p.y-.5f*b.s.y>2.42f)continue;
  V h=ext(b);
  if(link&&i!=552252&&i!=2189930&&i!=552248&&i!=552246&&walk(b.p,h,.09f)){
   link=false;logline("LONDON PARK walk held row=%d",i);
  }
  if(shore&&i!=784961&&bay.meets(b.p,h,.17f)){
   shore=false;logline("LONDON PARK shore held row=%d",i);
  }
 }
 if(link){
  for(auto a:arms){
   F f={{a.x,0,a.z},1,0,0,street};
   f.b(0,-.014f,0,2*a.w,.184f,2*a.d,park.rgb);
  }
 }
 if(shore){
  // Move the cut end along its actual shear. The other end still meets
  // 784960, even on the oblique edge. The bay ends 54 cm inland.
  float cut=(bay.x+bay.w)-(spur.p.x-.5f*spur.s.x);
  spur.s.x-=cut;spur.p.x+=cut*.5f;
  spur.p.z+=cut*.5f*(float(int(spur.flags)>>16)/4096.f);
  F f={{bay.x,0,bay.z},0,1,0,street};
  f.b(0,.045f,0,2*bay.d,.084f,2*bay.w,spur.rgb,1);
  for(int s=-1;s<=1;s+=2){
   f.b(4.43f*s,.058f,0,.14f,.077f,3.4f,0xb4a48f);
   Courts::bench(f.sub(s*3.26f,.129f,.95f).item(),0x816042);
  }
 }
 // Keep the original root IDs for saves, suppress only buried blades.
 if(londonBuried)for(int i=first;i<=last;i++){
  const Box& b=boxes.plain[i];if(!(b.flags&16384))continue;
  if((link&&walk(b.p,{},.16f))||(shore&&bay.meets(b.p,{},.16f)))
   londonBuried[i/8]|=1<<(i&7);
 }
 logline("LONDON PARK link=%d shore=%d",link,shore);
}
} // namespace ParkPaths
