// Inside HighStreet::Junctions. Only use the footprints actually issued
// this run. A skipped street must leave the old road and its paint intact.
namespace Finish {
struct Bed {int row;float top;};
static bool bed(const Box& b){
 return b.group&&b.flags==(street|2u)&&b.rgb==0x454e57&&
        (ab(b.s.y-.134f)<.0001f||ab(b.s.y-.132f)<.0001f);
}
// A temporary two-metre stencil for the new main-road give ways and
// zebras. The wider Junctions::reserve includes unobstructed approaches.
static int cell(int x,int z){return (x+2000)+(z+2000)*4000;}
static bool stencil(B* cells,const Box& b,V h,bool write){
 int l=fl(.5f*(b.p.x-h.x)),r=fl(.5f*(b.p.x+h.x));
 int t=fl(.5f*(b.p.z-h.z)),d=fl(.5f*(b.p.z+h.z));
 if(l< -2000||r>=2000||t< -2000||d>=2000)return false;
 for(int z=t;z<=d;z++)for(int x=l;x<=r;x++){
  int k=cell(x,z);
  if(write)cells[k>>3]|=1u<<(k&7);
  else if(cells[k>>3]&(1u<<(k&7)))return true;
 }
 return false;
}
// Survey the full width of each proposed minor zebra before replacing
// any original paint. The coarse street grid alone misses sheared kerbs,
// stepping-stone islands, traffic posts and gaps between road panels.
static void fitMinor(int start){
 if(!minor)return;
 struct Site {
  int first,n;V p;bool along,blocked;
  B asphalt[181*27];
  int retired[32],count;
 };
 Site* sites=make<Site>(minor);
 memset(sites,0,sizeof(Site)*minor);
 B* nearby=make<B>(500*500);memset(nearby,0,500*500);
 int count=0;
 for(int i=start;i<length;i++){
  const Box& a=out[i];
  if(a.group||a.rgb!=chalk||a.flags!=lit||ab(mn(a.s.x,a.s.z)-.486f)>.001f)continue;
  int j=i;
  while(j<length&&out[j].rgb==chalk&&out[j].flags==lit)j++;
  if(j-i>18||j+36>length||out[j].rgb!=0xd8b780||count>=minor)fail("London minor row sequence");
  Site& s=sites[count++];s.first=i;s.n=j-i;s.along=a.s.x<a.s.z;
  s.p=(a.p+out[j-1].p)*.5f;
  int x=fl(s.p.x/16)+250,z=fl(s.p.z/16)+250;
  for(int k=-2;k<=2;k++)for(int d=-2;d<=2;d++)
   if(unsigned(x+d)<500&&unsigned(z+k)<500)nearby[x+d+500*(z+k)]=1;
  i=j+35;
 }
 if(count!=minor)fail("London minor crossing survey");
 for(int r=0;r<priorRows;r++){
  const Box& b=boxes.plain[r];
  if((b.flags&16384)||(b.flags&255)==8||b.p.y-.5f*b.s.y>2.06f)continue;
  float top=b.p.y+.5f*b.s.y;
  bool tar=(b.flags&255)==2&&b.rgb==0x454e57;
  if(top<(tar?.10f:.225f))continue;
  int x=fl(b.p.x/16)+250,z=fl(b.p.z/16)+250;
  V h=ext(b);
  if(h.x<=20&&h.z<=20&&(unsigned(x)>=500||unsigned(z)>=500||!nearby[x+500*z]))continue;
  for(int k=0;k<count;k++){
   Site& s=sites[k];if(s.blocked)continue;
   V d=s.p-b.p;
   if(ab(d.x)>h.x+(s.along?s.n*.5f:1.36f)||ab(d.z)>h.z+(s.along?1.36f:s.n*.5f))continue;
   bool line=(b.flags&255)==2&&!b.group&&b.s.y<.02f&&
    (b.rgb==0xedbd56||b.rgb==0xf5ebd4||b.rgb==0xe6b643||b.rgb==0xefece2);
   if(line){
    if(s.count<32)s.retired[s.count++]=r;else s.blocked=true;
    continue;
   }
   float shear=float(int(b.flags)>>16)/4096.f;
   for(int a=-5*s.n;a<=5*s.n&&!s.blocked;a++)for(int j=-13;j<=13;j++){
    float u=d.x+.1f*(s.along?a:j),v=d.z+.1f*(s.along?j:a);
    if(shear>=2)u-=(shear-4)*v;else v-=shear*u;
    if(ab(u)>.5f*b.s.x||ab(v)>.5f*b.s.z)continue;
    if(tar&&b.s.y>.03f)s.asphalt[(a+90)*27+j+13]=1;
    // A thin asphalt repair is still a road. Cover it with the zebra.
    if((!tar||top>.235f)&&ab(float(a))<=5*s.n-3){s.blocked=true;break;}
   }
  }
 }
 int write=sites[0].first,read=write,kept=0;
 for(int k=0;k<count;k++){
  Site& s=sites[k];
  for(int a=4-5*s.n;a<=5*s.n-4;a++)for(int j=-12;j<=12;j++)
   if(!s.asphalt[(a+90)*27+j+13])s.blocked=true;
  while(read<s.first)out[write++]=out[read++];
  if(s.blocked){read+=s.n+36;continue;}
  if(!kept++)for(int v=0;v<viewCount;v++)if(!strcmp(views[v].name,"minor")){
   V delta=s.p-sites[0].p;views[v].eye+=delta;views[v].aim+=delta;
  }
  for(int j=0;j<s.count;j++){
   Box& b=boxes.plain[s.retired[j]];if(b.p.y>.19f)b.p.y-=.068f;
  }
  for(int j=0;j<s.n;j++){
   Box& b=out[read+j];b.p.y+=.0065f;b.s.y+=.013f;
  }
  while(read<s.first+s.n+36)out[write++]=out[read++];
 }
 while(read<length)out[write++]=out[read++];
 length=write;minor=kept;
 logline("LONDON MINOR fitted=%d unsuitable=%d",kept,count-kept);
 dealloc(nearby);dealloc(sites);
}
static void apply(int start){
 fitMinor(start);
 Bed beds[junctionCount*3];int count=0;
 constexpr int bytes=4000*4000/8;
 B* cells=make<B>(bytes);memset(cells,0,bytes);
 for(int i=start;i<length;i++){
  const Box& b=out[i];
  if(bed(b)){
   if(count>=junctionCount*3)fail("London junction bed count");
   beds[count++]={i,.215f};
  }else if(!b.group&&b.rgb==chalk&&b.flags==lit&&ab(b.s.y-.025f)<.0001f)
   stencil(cells,b,ext(b),true);
 }
 int centres=0,edges=0,repaint=0;
 for(int r=0;r<sourceCount;r++){
  Box& b=boxes.plain[r];
  if(b.group||(b.flags&255)!=2||b.p.y<.08f||b.p.y>.245f)continue;
  float top=b.p.y+.5f*b.s.y;
  bool road=b.rgb==0x454e57&&b.s.y>.03f&&top<.24f;
  bool centre=b.rgb==0xf5ebd4&&ab(b.s.y-.015f)<.0001f;
  bool edge=(b.rgb==0xe6b643||b.rgb==0xefece2)&&ab(b.s.y-.013f)<.0001f;
  if(!road&&!centre&&!edge)continue;
  V h=ext(b);
  bool old=false;
  // Allow a turning car's width around a centre dash. Edge dashes
  // only expire where the new asphalt actually breaks the old kerb.
  float extra=centre?2.f:edge?.16f:.02f;
  for(int k=0;k<count;k++){
   Bed& s=beds[k];const Box& a=out[s.row];
   if(ab(b.p.x-a.p.x)>h.x+.5f*a.s.x+extra||ab(b.p.z-a.p.z)>h.z+.5f*a.s.z+extra)continue;
   if(road)s.top=mx(s.top,top+.0035f);
   else {old=true;break;}
  }
  if(road)continue;
  if(!old){
   if(!stencil(cells,b,h,false))continue;
   repaint++;
  }
  // Sink a complete short dash into the road. Keep source indices,
  // colour, flags and horizontal coordinates for replay and map identity.
  b.p.y-=.068f;
  if(centre)centres++;else edges++;
 }
 dealloc(cells);
 // Align each contiguous inlet and its paint together. Pieces on
 // opposite sides of a split throat share a fixture and a single grade.
 for(int k=0;k<count;k++){
  Box& a=out[beds[k].row];float target=beds[k].top;
  for(int j=0;j<count;j++)if(out[beds[j].row].group==a.group)target=mx(target,beds[j].top);
  float drop=mx(0.f,a.p.y+.5f*a.s.y-target);
  a.p.y-=drop;
  if(k&&out[beds[k-1].row].group==a.group)continue;
  for(int j=beds[k].row+1;j<length&&out[j].group==a.group;j++){
   Box& b=out[j];
   if(b.rgb!=chalk||(b.flags&255)!=lit||ab(b.p.y-.24f)>=.018f)continue;
   // The longer sheared stripes may run across an original crossing
   // deck. Retain their top and extend the base to the new road level.
   if(ab(b.s.y-.028f)<.0001f){
    float depth=drop+.004f;
    b.p.y-=.5f*depth;b.s.y+=depth;
   }else b.p.y-=drop;
  }
 }
 logline("LONDON JUNCTION FINISH beds=%d retired centre=%d edge=%d byNetwork=%d",count,centres,edges,repaint);
}
}
