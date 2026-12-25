// Inside Hull, after Piece. The true shape of a ship's plate. What is drawn,
// walked on, shot at and cut all ask here, so they can never disagree.
// Kinds of plate, from the top four bits of the material: 1 to 3 are turned
// about one axis, 4 narrows towards one end, 5 follows the side of the hull.
using Facing=Passage::Rivercraft::Facing;
static bool turned(U mat){U k=mat>>28;return k&&k!=4&&k<6;}
static bool tapered(U mat){return mat>>28==4;}
static V into(const Facing& s,V d){return {dot(d,s.f),dot(d,s.u),dot(d,s.r)};}
static V outof(const Facing& s,V q){return s.f*q.x+s.u*q.y+s.r*q.z;}
static V spread(const Facing& s,V h){
 return {ab(s.f.x)*h.x+ab(s.u.x)*h.y+ab(s.r.x)*h.z,ab(s.f.y)*h.x+ab(s.u.y)*h.y+ab(s.r.y)*h.z,ab(s.f.z)*h.x+ab(s.u.z)*h.y+ab(s.r.z)*h.z};
}
// Half the size of the upright box round a piece.
static V span(const Piece& q){return turned(q.mat)?spread(Passage::Rivercraft::facing(q.mat),q.h):q.h;}
// How wide a narrowing plate is at a distance u from its middle, as a share.
static float narrow(U mat,float u,float half){
 float t=float((mat>>16)&255)/255;
 return 1-t*clamp(.5f+.5f*(mat&0x01000000u?-u:u)/mx(.001f,half),0,1);
}
// A narrowing plate as plain boxes, side by side.
template<class F>static void slices(const Piece& q,float each,F visit){
 int n=int(clamp(2*q.h.x/each+.999f,1,24));float w=q.h.x/n;
 for(int i=0;i<n;i++){
  float u=-q.h.x+(2*i+1)*w,z=q.h.z*narrow(q.mat,u,q.h.x);if(z<.02f)continue;
  Piece s=q;s.p.x+=u;s.h={w,q.h.y,z};s.mat=q.mat&0xffffu;visit(s);
 }
}
// Any piece as upright boxes no longer than about half a metre where it lies at
// an angle, for the few askers that only know upright boxes.
template<class F>static void upright(const Piece& q,F visit){
 if(tapered(q.mat)){slices(q,.5f,visit);return;}
 if(!turned(q.mat)){visit(q);return;}
 auto s=Passage::Rivercraft::facing(q.mat);
 int n[3];for(int i=0;i<3;i++)n[i]=int(clamp((&q.h.x)[i]*4+.5f,1,10));
 V h={q.h.x/n[0],q.h.y/n[1],q.h.z/n[2]};Piece t=q;t.h=spread(s,h);t.mat=q.mat&255u;
 for(int i=0;i<n[0];i++)for(int j=0;j<n[1];j++)for(int k=0;k<n[2];k++){
  t.p=q.p+outof(s,{(2*i+1)*h.x-q.h.x,(2*j+1)*h.y-q.h.y,(2*k+1)*h.z-q.h.z});visit(t);
 }
}
static bool within(const Piece& q,V at,float pad){
 V d=at-q.p;
 if(turned(q.mat))d=into(Passage::Rivercraft::facing(q.mat),d);
 float z=tapered(q.mat)?q.h.z*narrow(q.mat,d.x,q.h.x):q.h.z;
 return ab(d.x)<q.h.x+pad&&ab(d.y)<q.h.y+pad&&ab(d.z)<z+pad;
}
static bool struck(const Piece& q,V o,V dir,float& range,V& n){
 if(turned(q.mat)){
  V d=o-q.p;float reach=len(q.h),along=-dot(d,dir);V miss=d+dir*along;
  if(along<-reach||along-reach>range||dot(miss,miss)>reach*reach)return false;
  auto s=Passage::Rivercraft::facing(q.mat);V m;
  if(!rayBox(into(s,d),into(s,dir),{0,0,0},q.h,range,m))return false;
  n=outof(s,m);return true;
 }
 if(tapered(q.mat)){
  float far=range;V m;if(!rayBox(o,dir,q.p,q.h,far,m))return false;
  bool any=false;slices(q,.3f,[&](const Piece& s){if(rayBox(o,dir,s.p,s.h,range,n))any=true;});return any;
 }
 return rayBox(o,dir,q.p,q.h,range,n);
}
