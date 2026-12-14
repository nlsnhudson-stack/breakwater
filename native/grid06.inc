// Persistent 4m cells. Reuse memberships until the swept body crosses a
// cell boundary. Doubly linked buckets allow constant-time local removal.
#include "dense06.inc"
static Pool<int> membership06;
static int freeEntry06;
static void resetGrid06(){
 Dense06::reset();
 membership06.n=ranges.n=entries.n=freeEntry06=0;
 __builtin_memset(heads,0,sizeof heads);
}
static void refreshGrid06(int i){
 auto& b=bodies[i];Run r{cell(b.p-b.ext),cell(b.p+b.ext)};
 while(membership06.n<=i){membership06.add(0);ranges.add({});}
 int& first=membership06[i];
 if(first&&!__builtin_memcmp(&ranges[i],&r,sizeof r))return;
 while(first){
  int index=first;auto& e=entries[index-1];first=e.sibling;--Dense06::bucket[address(e.c)].count;
  (e.prev?entries[e.prev-1].next:heads[address(e.c)])=e.next;
  if(e.next)entries[e.next-1].prev=e.prev;
  e.next=freeEntry06;freeEntry06=index;
 }
 ranges[i]=r;
 visit(r,[&](Cell c){
  ++Dense06::bucket[address(c)].count;int& h=heads[address(c)];int j=freeEntry06;
  if(j)freeEntry06=entries[j-1].next;else j=entries.add({})+1;
  int prev=0,next=h;
  if(bodies.n<512)while(next&&entries[next-1].body>i){prev=next;next=entries[next-1].next;}
  entries[j-1]={c,i,next,prev,first};if(next)entries[next-1].prev=j;
  (prev?entries[prev-1].next:h)=first=j;
 });
}
static void indexBodies(){
 for(int k=0;k<live06.n;k++){
  int i=live06[k];refreshGrid06(i);
  if(bodies.n>200&&tilesUsed<2048&&refs.n<=1048576){
   Run r=ranges[i];visit({parent(r.lo),parent(r.hi)},cache);
  }
 }
}
