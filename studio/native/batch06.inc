// Split visibility work across independent pages. Cache settled bounds.
// Two eyes share the poses but each chooses its own visible rows.
struct ViewBatch06 {V p;float radius;int start,n,details,changed,greens;B slots[256],dress[256],green[256];};
static Pool<ViewBatch06> view06;
static void select06(int start,int end){
 for(int j=start;j<end;j++){
  auto& batch=view06[j];batch.n=batch.details=batch.greens=0;
  int begin=j*256,last=begin+256;if(last>models.n)last=models.n;
  if(batch.changed){batch.changed=0;
   V lo{1.e8f,1.e8f,1.e8f},hi=-lo;
   for(int k=begin;k<last;k++){
    const auto& m=models[k];if(m.h.x<=0)continue;float l=len(m.h);V h={l,l,l};
    lo=least(lo,m.p-h);hi=most(hi,m.p+h);
   }
   if(lo.x>hi.x){batch.radius=-1;continue;}
   batch.p=(hi+lo)*.5f;batch.radius=len(hi-lo)*.5f+1.f;
  }
  // Empty slots and the placeholders buried under the mound keep their
  // simulation IDs, but never enter the glass, lighting or shadow passes.
  if(batch.radius<0)continue;
  V from=batch.p-camera.eye;float r=batch.radius,sq=dot(from,from);
  if(sq>(75+r)*(75+r)&&!inView(from,r,sq))continue;
  for(int k=begin;k<last;k++){
   const auto& m=models[k];if(m.h.x<=0)continue;V d=m.p-camera.eye;float dist=dot(d,d),size=dot(m.h,m.h);
   if(dist>10000&&size*360000<dist)continue;
   if(inView(d,__builtin_sqrtf(size),dist)){if(mapMode&&(m.mat&255)==8&&dist<105*105&&size>.004f)batch.green[batch.greens++]=B(batch.n);batch.slots[batch.n++]=B(k-begin);}
   if(dist<155*155&&!(m.rgb&0x04000000u)&&!parts[k].paint){
   }
  }
 }
}
static void submit06(int start,int end){
 for(int j=start;j<end;j++){
  auto& b=view06[j];
  for(int i=0;i<b.n&&b.start+i<MAX_DRAW;i++)visible[b.start+i]=models[256*j+b.slots[i]];
 }
}
