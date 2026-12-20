// Keep the existing encounter order and exact oriented contact tests.
// Only index crowded buckets touched repeatedly in this tick. A bit set
// in both prefix and suffix tables can overlap on this axis. Quantization
// is conservative, and the caller still rejects hash collisions.
namespace Dense06 {
constexpr int bins=32, slots=65536;
struct Bucket{int count,queries,first,words;};
static Bucket bucket[slots];
static int touched[slots],tasks[slots],used;
static Pool<Q> masks;
static Pool<int> links;
static void reset(){__builtin_memset(bucket,0,sizeof bucket);used=0;}
static int bin(float v,int cell){
 int p=fl((v-4.f*cell)*(bins*.25f));
 return p<0?0:p>=bins?bins-1:p;
}
struct Bound{int x,y,z;};
static Bound bin3(V v,Cell c){return {bin(v.x,c.x),bin(v.y,c.y),bin(v.z,c.z)};}
static void build(int start,int end){
 for(int t=start;t<end;t++){
  int key=tasks[t];const auto& b=bucket[key];
  int w=b.words;Q* m=masks.v+b.first*bins*6;
  __builtin_memset(m,0,sizeof(Q)*w*bins*6);
  int p=0;
  for(int e=heads[key];e;e=entries[e-1].next,++p){
   auto& l=entries[e-1];const auto& r=bodies[l.body];
   links[b.first*64+p]=e;
   V ext=r.ext+V{.001f,.001f,.001f};
   Bound lo=bin3(r.p-ext,l.c),hi=bin3(r.p+ext,l.c);
   Q bit=Q(1)<<(p&63);Q* word=m+(p>>6);
   word[lo.x*w]|=bit;word[(bins+lo.y)*w]|=bit;word[(2*bins+lo.z)*w]|=bit;
   word[(4*bins-1-hi.x)*w]|=bit;word[(5*bins-1-hi.y)*w]|=bit;word[(6*bins-1-hi.z)*w]|=bit;
  }
  for(int a=0;a<6;a++){
   Q* row=m+a*bins*w;
   for(int i=w;i<bins*w;i++)row[i]|=row[i-w];
  }
 }
}
static void prepare(){
 for(int i=0;i<used;i++){auto& b=bucket[touched[i]];b.queries=b.words=0;}
 used=0;
 if(moving<96)return;
 for(int i=0;i<live06.n;i++)visit(ranges[live06[i]],[&](Cell c){
  int k=address(c);auto& b=bucket[k];
  if(b.count>=96&&!b.queries++)touched[used++]=k;
 });
 int count=0,total=0;
 for(int i=0;i<used;i++){
  int k=touched[i];auto& b=bucket[k];
  if(b.queries<12)continue;
  int words=(b.count+63)/64;
  if(total+words>32768)continue;
  b.first=total;b.words=words;total+=words;tasks[count++]=k;
 }
 if(!count)return;
 masks.need(total*6*bins);links.need(total*64);
 parallel(count,1,build);
}
template<class F>static inline void each(Cell c,const Rigid& r,F fn){
 int k=address(c);auto& b=bucket[k];int w=b.words;
 if(!w){for(int e=heads[k];e;e=entries[e-1].next)fn(e);return;}
 V ext=r.ext+V{.001f,.001f,.001f};
 Bound lo=bin3(r.p-ext,c),hi=bin3(r.p+ext,c);
 const Q* m=masks.v+b.first*bins*6;
 for(int i=0;i<w;i++,m++){
  Q bits=m[hi.x*w]&m[(bins+hi.y)*w]&m[(2*bins+hi.z)*w]&
         m[(4*bins-1-lo.x)*w]&m[(5*bins-1-lo.y)*w]&m[(6*bins-1-lo.z)*w];
  while(bits){
   int p=__builtin_ctzll(bits);bits&=bits-1;
   fn(links[(b.first+i)*64+p]);
  }
 }
}
}
