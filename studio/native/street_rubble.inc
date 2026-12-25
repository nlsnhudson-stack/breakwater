// Resting fragments retain one editable collision shape. Once supported,
// subdivide their visible faces into chipped brick courses, aggregate or
// split timber, in the part's own axes. Waking or recutting the part
// invalidates this decoration through the normal pose-dirty page.
namespace StreetBreak {
// A settled pose can be visible for thousands of frames and in both eyes.
// Remember its local subdivisions until the body changes. Limit retention
// to 10 MiB of Draw records. An oversized pile still gets the same details
// by building uncached records beyond this bound.
struct FinishRun {int start,count;};
static Pool<FinishRun> finish;
static Pool<Draw> rubble;
static constexpr int finishCapacity=262144,finishMax=5*6*2;
static void clearFinish(){rubble.n=finish.n=0;}
static Pool<B> dress;
static int detailed;
static U tone(U ink,float gain){
 U value=ink&0xff000000u;
 for(int j=0;j<24;j+=8)value|=U(clamp(((ink>>j)&255)*gain,0,255))<<j;
 return value;
}
template<bool Raw=false>static int restingSurface(int k,Draw* pieces){
 const auto m=models[k];
 int mat=m.mat&255;
 bool wood=mat==6,brick=mat==3,glass=mat==5;
 if((!wood&&!brick&&!glass&&(mat!=0||mapMode))||longest(m.h)<.072f)return 0;
 float pitch=(m.rgb&0x08000000u)?(int(m.mat)>>16)/8192.f:0;
 Basis basis=rotation(m.yaw,m.tilt,pitch);
 int u=majorAxis(m.h),v=(u+1)%3,w=(u+2)%3;
 if(axis(m.h,v)<axis(m.h,w)){int swap=v;v=w;w=swap;}
 float length=axis(m.h,u)*2,width=axis(m.h,v)*2,depth=axis(m.h,w)*2;
 int rows=int(clamp(width/(wood?.088f:brick?.127f:.21f),1,5));
 int cols=int(clamp(length/(wood?.66f:brick?.235f:.31f)+.84f,1,6));
 // Concrete breaks where it likes: a few lumps of all sizes, never a grid.
 const bool lump=mapMode&&mat==0;
 if(lump){rows=int(clamp(width/.62f+.5f,1,3));cols=int(clamp(length/.78f+.6f,1,4));}
 auto cut=[&](int j){return !lump||j==0||j==rows?width*j/rows:width*(j+.62f*(noise(k*31u+j*7u)-.5f))/rows;};
 int count=0;
 auto submit=[&](const Draw& piece){
  if constexpr(Raw){
   if(!count)pieces[0]=piece;else emit(piece);
  }else pieces[count]=piece;
  ++count;
 };
 for(int j=0;j<rows;j++){
  float x0=0;
  for(int i=0;i<cols;i++){
   U seed=mix(k*947u+j*97u+i*13u);
   float shift=lump?.8f*(noise(seed)-.5f):brick?(j%2?.24f:-.24f):.41f*(noise(seed)-.5f);
   float x1=i==cols-1?length:(i+1+shift)*length/cols;
   float h=mx(.002f,.5f*depth-(glass?0:mn(depth*.17f,.027f)*noise(seed+1)));
   const float y0=cut(j),y=cut(j+1)-y0;
   V local=flat.col(u)*(.5f*(x0+x1-length))+flat.col(v)*(y0+.5f*y-.5f*width);
   V ext=flat.col(u)*((x1-x0)*(lump?.496f:.487f))+flat.col(v)*(y*(lump?.494f:.485f))+flat.col(w)*h;
   Draw piece=m;piece.p=m.p+basis.turn(local);piece.h=ext;
   piece.rgb=tone(m.rgb,.81f+.31f*noise(seed+2));
   submit(piece);
   // One sharp arris per exposed split. It is rooted just inside the
   // parent. Nothing is placed on a guessed ground plane or left behind.
   if(!glass&&depth>.043f&&noise(seed+3)>.53f){
    V face=flat.col(w)*(basis.col(w).y>=0?1.f:-1.f);
    V tip=face*h+flat.col(u)*((x1-x0)*.25f)+flat.col(v)*(y*(noise(seed+4)-.5f)*.69f);
    piece.p+=basis.turn(tip);
    piece.h=flat.col(u)*mn(wood?.139f:.063f,(x1-x0)*.24f)+flat.col(v)*mn(.042f,y*.13f)+flat.col(w)*mn(.029f,depth*.21f);
    piece.rgb=tone(m.rgb,1.11f+.23f*noise(seed+5));
    submit(piece);
   }
   x0=x1;
  }
 }
 return count;
}
static void drawResting(int batches){
 detailed=0;
 for(int j=0;j<batches;j++){
  auto& b=view06[j];
  for(int i=0;i<b.n&&b.start+i<MAX_DRAW;i++){
   int k=j*256+b.slots[i];if(!dress[k]||parts[k].paint||!building(boxes[parts[k].src].group/100))continue;
   if(rawRubble){
    detailed+=restingSurface<true>(k,visible+b.start+i);
    continue;
   }
   // Splits a hand wide mean nothing far off. A big heap is dressed only near by.
   if(mapMode){const auto& m=models[k];const V d=m.p-camera.eye;const float reach=mn(66.f,20.f+62.f*longest(m.h));if(dot(d,d)>reach*reach)continue;}
   auto& run=finish[k];
   Draw scratch[finishMax];
   if(run.count<0)continue;
   if(!run.count){
    if(mapMode&&rubble.n+finishMax>finishCapacity){const int had=finish.n;clearFinish();finish.need(had);finish.n=had;for(int q=0;q<had;q++)finish[q]={};}
    bool keep=rubble.n+finishMax<=finishCapacity;
    if(keep&&!rubble.cap)rubble.need(finishCapacity);
    int n=restingSurface(k,keep?rubble.v+rubble.n:scratch);
    if(!n){run.count=-1;continue;}
    if(keep){run={rubble.n,n};rubble.n+=n;}
    else run={-1,n};
   }
   const Draw* src=run.start<0?scratch:rubble.v+run.start;
   int n=run.count;detailed+=n;
   visible[b.start+i]=src[0];
   if(n>1){
    // The city emit path accepts every point below 75 m. A bounding
    // radius covering the chipped tips permits one contiguous copy.
    const auto& m=models[k];
    V d=m.p-camera.eye;
    if(dot(d,d)<70.f*70.f&&dot(m.h,m.h)<4.f&&submitted+n-1<=MAX_DRAW){
     __builtin_memcpy(visible+submitted,src+1,(n-1)*sizeof(Draw));
     submitted+=n-1;
    }else for(int t=1;t<n;t++)emit(src[t]);
   }
   if(run.start<0)run={};
  }
 }
}
}
