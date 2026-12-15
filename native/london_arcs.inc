// Paired carriageways between the two eastern roundabouts. Work only on
// their grass-facing edges. The central barrier and all four sets of
// lane paint remain on the original road, including at the slip roads.
namespace Arcs {
struct Turn {float x,z,r,sign;int first,count,second,other;};
constexpr Turn turns[]={
 {585,1889,115,-1,743416,58,743569,66},
 {560,3550,140, 1,745328,71,745515,79}
};
constexpr int steps=160;
static bool course(const Turn& a,int row){
 return (row>=a.first&&row<a.first+a.count)||(row>=a.second&&row<a.second+a.other);
}
static bool matches(const Turn& a){
 if(a.second+a.other>sourceCount)return false;
 for(int i=a.first;i<a.second+a.other;i++)if(course(a,i)){
  const Box& b=boxes[i];
  float radius=a.r+(i<a.second?-7.9f:7.9f),x=b.p.x-a.x,z=b.p.z-a.z;
  if((b.flags&255)!=2||b.group||b.rgb!=0x454e57||ab(b.s.y-.14f)>.0001f||
     ab(x*x+z*z-radius*radius)>14||ab(b.p.y-.168f)>.001f)return false;
 }
 return true;
}
// A chord of the same quarter-circle as the old road. Switch shear
// direction once so neither ratio exceeds one. At the outside corner
// extend the two meeting chords just far enough to cover their mitre.
static Box strip(const Turn& a,int side,int j,float offset,float width,float top,U rgb,U mat){
 float r=a.r+(side>0?14.50f:-14.38f);
 float t=j*(1.570796327f/steps),u=(j+1)*(1.570796327f/steps);
 float x=r*cosf(t),z=a.sign*r*sinf(t),dx=r*cosf(u)-x,dz=a.sign*r*sinf(u)-z;
 bool vertical=j<steps/2;
 float slope=vertical?dx/dz:dz/dx;
 float scale=__builtin_sqrtf(1+slope*slope);
 float extend=side>0&&(j==steps/2-1||j==steps/2)?.84f:0.f;
 float across=(offset+.5f*width)*scale*side;
 float px=a.x+x+.5f*dx+(vertical?across+.5f*slope*extend*a.sign:.5f*extend);
 float pz=a.z+z+.5f*dz+(vertical?.5f*a.sign*extend:across*a.sign+.5f*slope*extend);
 float w=vertical?width*scale:ab(dx)+extend+.003f;
 float d=vertical?ab(dz)+extend+.003f:width*scale;
 top+=(j&1)*.0012f;
 U k=U(int((vertical?4+slope:slope)*4096))<<16;
 return {{px,.5f*(top-.018f),pz},{w,top+.018f,d},rgb,0,street|mat|k};
}
struct Shear {float x,z;};
static Shear skew(const Box& b){
 float k=float(int(b.flags)>>16)/4096.f;
 return k>=2?Shear{k-4,0}:Shear{0,k};
}
// Project B onto the two normals of A. World-space AABBs alone would
// mistake a painted dash diagonally alongside a kerb for an obstruction.
static bool apart(const Box& a,const Box& b){
 V p=b.p-a.p;
 Shear u=skew(a),v=skew(b);
 return ab(p.x-u.x*p.z)>.5f*(a.s.x+ab(1-u.x*v.z)*b.s.x+ab(v.x-u.x)*b.s.z)+.055f||
        ab(p.z-u.z*p.x)>.5f*(a.s.z+ab(1-u.z*v.x)*b.s.z+ab(v.z-u.z)*b.s.x)+.055f;
}
static void build(int n){
 if(n<nbox||n>nbox+length||length+8*steps>=londonCapacity)return;
 struct Part {Box footprint;V h;bool held;};
 Part* all=make<Part>(4*steps);
 int rows=nbox+length,issued=0;
 for(int i=0;i<2;i++){
  const auto& a=turns[i];
  if(!matches(a))continue;
  Part* parts=all+2*steps*i;
  for(int j=0;j<2*steps;j++){
   auto& q=parts[j];q.footprint=strip(a,j<steps?-1:1,j%steps,0,1.15f,.264f,0,0);
   q.h=ext(q.footprint);q.held=false;
  }
  // Include the source, generated lots and crossing fixtures already
  // issued in this pass. Leave every adjoining road mouth unobstructed.
  for(int k=0;k<rows;k++){
   const Box& b=boxes[k];
   if((b.flags&16384)||b.p.y-.5f*b.s.y>2.15f||b.p.y+.5f*b.s.y<.015f||
      ((b.flags&255)==1&&!b.group&&b.p.y+.5f*b.s.y<.19f)||course(a,k))continue;
   V h=ext(b);
   if(ab(b.p.x-a.x-a.r*.5f)>h.x+a.r*.5f+17||
      ab(b.p.z-a.z-a.sign*a.r*.5f)>h.z+a.r*.5f+17)continue;
   for(int j=0;j<2*steps;j++){
    auto& q=parts[j];V d=b.p-q.footprint.p;
    if(q.held||ab(d.x)>h.x+q.h.x+.08f||ab(d.z)>h.z+q.h.z+.08f)continue;
    if(!apart(q.footprint,b)&&!apart(b,q.footprint))q.held=true;
   }
  }
  for(int j=0;j<2*steps;j++){
   if(parts[j].held)continue;
   int s=j<steps?-1:1,k=j%steps;
   // The carriageway is at .238. Keep these flush enough for a tyre
   // leaving the shoulder. Short overlapping seams hide rounding cracks.
   out[length++]=strip(a,s,k,0,.174f,.264f,0xcfc9b9,0);
   out[length++]=strip(a,s,k,.172f,.978f,.251f,0x677d43,1);
   issued++;
  }
 }
 dealloc(all);
 logline("LONDON ARCS grass-facing strips=%d of %d rows=%d",issued,4*steps,issued*2);
}
} // namespace Arcs
