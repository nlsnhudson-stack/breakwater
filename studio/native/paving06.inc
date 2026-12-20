// Included in Terrain. A blast reaches a physical wearing surface through
// its radius, never a distant street beneath an upper-storey impact.
int burst06(V point,float radius){
 if(radius<.55f||!header)return 0;
 float limit=mn(1.65f,.52f*radius),best=-1000.f;
 int row=-1;
 query(point,{.002f,limit+1.f,.002f},[&](int i){
  const Box& b=boxes[i];
  if(!paved06(b)&&!eligible(b))return;
  if(ab(point.x-b.p.x)>b.s.x*.5f||ab(point.z-b.p.z)>b.s.z*.5f)return;
  float y=topAt(i,point);
  if(y>best&&y<=point.y+.18f&&y>=point.y-limit){best=y;row=i;}
 });
 if(row<0)return 0;
 float factor=1-.78f*clamp((point.y-best)/limit,0,1);
 float width=clamp(radius*.72f*factor,.38f,4.6f);
 float penetration=clamp((.075f+.12f*radius)*factor,.045f,.83f);
 point.y=best;
 return indent06(point,point,80,true,width,penetration,row)>0;
}
static void landing06(int row,V point,float energy){
 if(!header||removed[row]||(!paved06(boxes[row])&&!eligible(boxes[row])))return;
 point.y=topAt(row,point);
 float force=__builtin_sqrtf(energy);
 indent06(point,point,80,true,clamp(.32f+.012f*force,.68f,1.75f),
          clamp(.043f+.0027f*force,.12f,.48f),row);
}

// Consecutive spans follow the quarter-metre cutting grid. Refit coarse
// runs once on the owner thread before launching contact workers, keeping
// the original narrow-phase visitation order and therefore replay results.
struct PatchRun06 {int begin,end;float x,z,X,Z;};
struct PatchRange06 {int begin,end;};
static Phys::Pool<PatchRun06> runs06;
static Phys::Pool<PatchRange06> ranges06;
static void reindex06(){
 if(!indexDirty06)return;
 runs06.n=ranges06.n=0;
 for(int i=0;i<layers.n;i++){
  int start=runs06.n;
  for(int k=layers[i].head;k>=0;){
   auto& a=spans[k];PatchRun06 batch{k,a.next,a.x,a.z,a.X,a.Z};
   k=a.next;
   for(int n=1;n<16&&k>=0;n++){
    const auto& q=spans[k];
    if(mx(batch.X,q.X)-mn(batch.x,q.x)>4.f||mx(batch.Z,q.Z)-mn(batch.z,q.z)>4.f)break;
    batch.x=mn(batch.x,q.x);batch.z=mn(batch.z,q.z);
    batch.X=mx(batch.X,q.X);batch.Z=mx(batch.Z,q.Z);
    batch.end=k=q.next;
   }
   runs06.add(batch);
  }
  ranges06.add({start,runs06.n});
 }
 indexDirty06=false;
}
