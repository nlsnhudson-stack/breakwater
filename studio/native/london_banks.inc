// The open fields are solid, level tiles. Keep each tile as the subsoil
// and grade its lower side with solid turf, so wheels and feet use exactly
// the same profile as the visible surface.
namespace Banks {
struct Span {float lo,hi;};
struct Edge {
 int base,count,pieces;
 float sign,low,rise,span,tread;
 V centre,half;
 bool alongX;
 Span clear[6];
 // Farm dykes and planted crop beds can occupy only one end of a
 // terrace. Cut their projection out before emitting any fill. A gap
 // too small for a graded shoulder stays as the original field edge.
 void avoid(float at,float radius){
  float a=at-radius-.65f,b=at+radius+.65f;
  float limit=mx(3.f,tread*count*.75f);
  for(int j=0;j<pieces;j++){
   Span s=clear[j];
   if(s.hi<=a||s.lo>=b)continue;
   if(a-s.lo>=limit){
    clear[j].hi=a;
    if(s.hi-b>=limit&&pieces<6)clear[pieces++]={b,s.hi};
   }else if(s.hi-b>=limit)clear[j].lo=b;
   else {clear[j]=clear[--pieces];j--;}
  }
 }
};
static float top(const Box& b){return b.p.y+.5f*b.s.y;}
static bool field(const Box& b){
 return !b.group&&b.flags==1&&b.rgb==0x7a9451&&ab(b.p.y-.5f*b.s.y+8)<.001f&&
        b.s.x>225&&b.s.x<230&&b.s.z>=164&&b.s.z<195;
}
static void build(int n){
 if(n<nbox||n>nbox+length||sourceCount<=42226)return;
 Edge edges[29]={};int total=0;
 auto edge=[&](int a,int b){
  const Box& u=boxes.plain[a];const Box& v=boxes.plain[b];
  if(!field(u)||!field(v)||ab(u.s.x-v.s.x)+ab(u.s.z-v.s.z)>.001f)return;
  float dy=top(v)-top(u);V d=v.p-u.p;
  bool x=ab(d.x)>1;
  if(dy<.45f||dy>4.f||ab(x?d.z:d.x)>.001f||ab(ab(x?d.x:d.z)-(x?u.s.x:u.s.z))>.002f)return;
  Edge& e=edges[total++];
  e.base=a;e.alongX=x;e.sign=(x?d.x:d.z)>0?1.f:-1.f;
  e.count=int(dy/.074f);e.low=top(u);e.rise=dy/(e.count+1);
  e.span=x?u.s.z:u.s.x;
  // Stay west of the hedge along the old plot boundary (row 2761571).
  e.tread=a==42071?.375f:.435f;
  e.pieces=1;e.clear[0]={-.5f*e.span,.5f*e.span};
  float run=e.tread*e.count;
  e.centre=u.p;e.half=u.s*.5f;
  if(x){e.centre.x+=e.sign*(u.s.x-run)*.5f;e.half.x=run*.5f;}
  else {e.centre.z+=e.sign*(u.s.z-run)*.5f;e.half.z=run*.5f;}
 };
 edge(42195,42210);edge(42181,42196);edge(42225,42226);
 edge(41021,41022);edge(41620,41621);edge(41640,41641);
 edge(42071,42056);edge(42073,42058);edge(41964,41949);
 for(int i=40595;i<=40899;i+=76){
  edge(i,i-19);edge(i,i+19);edge(i,i-1);edge(i,i+1);
 }
 // Keep roads, tracks, fences, trees and later extensions clear.
 // Only the turf tiles and grass roots are exempt.
 const int rows=nbox+length;
 int firstRoot=sourceCount,lastRoot=-1;
 for(int i=0;i<rows;i++){
  const Box& b=boxes.plain[i];
  if(b.flags==18440){
   // The eastern fringe is the only affected area with grass clumps.
   if(i<sourceCount&&ab(b.p.x-2611)<6&&ab(b.p.z-3155)<94){
    if(i<firstRoot)firstRoot=i;
    lastRoot=i;
   }
   continue;
  }
  if(field(b)||b.p.y-.5f*b.s.y>7||top(b)<-.2f)continue;
  V h=ext(b);
  if(b.p.z-h.z> -1850&&b.p.z+h.z<1944)continue;
  for(int k=0;k<total;k++){
   Edge& e=edges[k];
   if(!e.pieces||ab(b.p.x-e.centre.x)>=e.half.x+h.x+.65f||ab(b.p.z-e.centre.z)>=e.half.z+h.z+.65f)continue;
   e.avoid(e.alongX?b.p.z-e.centre.z:b.p.x-e.centre.x,e.alongX?h.z:h.x);
  }
 }
 int made=0,start=length,lifted=0,budget=0;
 for(int k=0;k<total;k++)budget+=edges[k].count*edges[k].pieces;
 if(length+budget>=londonCapacity)return;
 for(int k=0;k<total;k++){
  const Edge& e=edges[k];
  float tread=e.tread;
  if(!e.pieces||e.pieces>1||e.clear[0].hi-e.clear[0].lo<e.span-.01f)
   logline("LONDON BANKS clipped base=%d clear spans=%d",e.base,e.pieces);
  if(!e.pieces)continue;
  const Box& u=boxes.plain[e.base];
  for(int part=0;part<e.pieces;part++)for(int j=0;j<e.count;j++){
   float rise=(e.count-j)*e.rise;
   // Feather the ends of an isolated bank. In the five enclosed
   // hollows mitre adjacent runs by height, giving ties to the X run.
   Span cut=e.clear[part];
   float taper=(e.count-1-j)*mn(tread,.32f*(cut.hi-cut.lo)/e.count);
   float left=cut.lo+.5f*e.span+taper,right=.5f*e.span-cut.hi+taper;
   for(int r=0;r<total;r++){
    const Edge& s=edges[r];
    if(s.pieces!=1||s.clear[0].hi-s.clear[0].lo<s.span-.01f||s.base!=e.base||s.alongX==e.alongX)continue;
    if(s.sign<0?cut.lo>-.5f*e.span:cut.hi<.5f*e.span)continue;
    int trim=0;
    while(trim<s.count&&(s.count-trim)*s.rise>rise+(e.alongX?.0001f:-.0001f))trim++;
    (s.sign<0?left:right)=trim*tread;
   }
   float move=e.sign*((e.alongX?u.s.x:u.s.z)*.5f-(j+.5f)*tread);
   float mid=(left-right)*.5f,span=e.span-left-right;
   V p=u.p+(e.alongX?V{move,0,mid}:V{mid,0,move});
   p.y=e.low+.5f*(rise-.012f);
   V size=e.alongX?V{tread+.001f,rise+.012f,span}:V{span,rise+.012f,tread+.001f};
   out[length++]={p,size,u.rgb,0,1};
   if(e.base==42195)for(int i=firstRoot;i<=lastRoot;i++){
    Box& b=boxes.plain[i];
    if(b.flags!=18440||ab(b.p.x-p.x)>.5f*size.x||ab(b.p.z-p.z)>.5f*size.z||
       ab(b.p.y-.5f*b.s.y-e.low)>.01f)continue;
    b.p.y+=rise;lifted++;
   }
  }
  made++;
 }
 logline("LONDON BANKS open edges=%d of %d turf rows=%d roots=%d",made,total,length-start,lifted);
}
} // namespace Banks
