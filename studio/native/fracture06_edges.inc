// Fine fracture surfaces live on the retained physical part. Their rest
// coordinates follow interpolation, release, sleep and replay.
struct Edge06 {
 V from,run,bend;
 int part,born;
 U kind;
};
static Pool<Edge06> seams;
static bool present(const Edge06& e){
 const Part& p=parts[e.part];
 V limit=p.h+V{.002f,.002f,.002f};
 return together(e.from-p.at,limit)&&(e.kind||together(e.from+e.run-p.at,limit));
}
static void lip(int part,V from,V run,V bend,U kind){
 if(seams.n==seams.cap&&seams.n){
  int j=0;
  for(int k=0;k<seams.n;k++)if(present(seams[k]))seams[j++]=seams[k];
  seams.n=j;
 }
 seams.add({from,run,bend,part,frame,kind});
}
static void traceEdge(int part,Leaf* src,int n,int j,int& count){
 const auto& fixed=parts[part];const auto& box=boxes[fixed.src];int m=materialOf(fixed.src);
 if(count>=18||box.flags&(512|2048|4096|16384)||box.flags>>16||
    !(m==0||m==3||m==4||m==5||m==6)||longest(fixed.h)<.082f)return;
 // Only mark a shared face between a cut and an intact leaf. Bound the
 // search to nearby leaves in the partition's local order.
 for(int k=j>16?j-16:0;k<n&&k<=j+16;k++){
  auto& cut=src[k];if(!cut.cut)continue;
  V lo=most(fixed.at-fixed.h,cut.p-cut.h),hi=least(fixed.at+fixed.h,cut.p+cut.h);
  V overlap=hi-lo;int d=minorAxis(overlap),t=(d+1)%3,u=(d+2)%3;
  if(ab(axis(overlap,d))>.001f||axis(overlap,t)<.024f||axis(overlap,u)<.024f)continue;
  U key=mix(part*7u+fixed.src*11u);
  V out=flat.col(d)*(axis(cut.p-fixed.at,d)>0?1.f:-1.f),origin=(hi+lo)*.5f;
  float width=axis(cut.h,d)*2;
  if((m==0||m==4||m==6)&&width>.115f&&noise(key)<(m==0?.32f:.68f)){
   int a=axis(overlap,t)>axis(overlap,u)?t:u;
   float span=mn(width*.86f,(m==6?.1f:.17f)+noise(key+1)*.25f);
   float bend=mn(axis(overlap,a)*.41f,span*.45f)*(noise(key+2)>.5f?1.f:-1.f);
   lip(part,origin,out*span,flat.col(a)*bend,m==6?2:1);++count;
  }
  if(m==4||axis(fixed.h,d)<.076f)return;
  // Follow a crack onto the exterior skin only where the cut reaches
  // that face. Keep the branch within the surviving span.
  for(int a=0;a<2;a++){
   int normal=a?t:u,tangent=a?u:t;
   for(int face=-1;face<=1;face+=2){
    float surface=axis(box.p,normal)+face*.5f*axis(box.s,normal);
    if(ab(axis(face>0?hi:lo,normal)-surface)>.0015f)continue;
    V start=origin;setAxis(start,normal,surface+face*.001f);
    float length=mn(1.72f*axis(fixed.h,d),.16f+.72f*noise(key+3));
    float bend=mn(axis(overlap,tangent)*.36f,.24f*length)*(noise(key+4)>.5f?1.f:-1.f);
    lip(part,start,-out*length,flat.col(tangent)*bend,0);++count;
    return;
   }
  }
  return;
 }
}
