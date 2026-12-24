// Test-only connectivity check. Build fresh contacts instead of trusting
// stored sleep anchors. Glancing contact can support a jammed multi-part pile.
static int disconnected(){
 using namespace Phys;
 indexBodies();int n=bodies.n,terrainContacts=0;
 int* parent=make<int>(n+1);for(int j=0;j<=n;j++)parent[j]=j;
 auto root=[&](int j){while(parent[j]!=j){parent[j]=parent[parent[j]];j=parent[j];}return j;};
 V skin{.047f,.047f,.047f};
 for(int i=0;i<n;i++){
  auto& b=bodies[i];if(b.pinned)parent[root(i)]=n;
  for(int k=b.first;!b.pinned&&k>=0;k=parts[k].next){
   auto& a=parts[k];V p=world(b,a);V h=b.r.extent(a.h+skin);
   bool supported=false;
   query(p,h,[&](int row){
    if(supported||Terrain::ignore(row))return;
    const auto& s=boxes[row];V normal;float depth;
    supported=intersect(p-s.p,b.r,a.h+skin,flat,s.s*.5f,normal,depth);
   });
   // Ignored London rows were physically replaced by terrain spans.
   // Rebuild these links from the current boxes using the same OBB test
   // and tolerance as untouched ground, independently of the sleep anchor.
   if(!supported){
    soilQuery(p,h,[&](int,const Box& s){
     if(supported)return;
     V normal;float depth;
     supported=intersect(p-s.p,b.r,a.h+skin,flat,s.s*.5f,normal,depth);
    });
    if(supported)++terrainContacts;
   }
   if(supported){parent[root(i)]=n;break;}
  }
  visit({cell(b.p-b.ext-skin*2),cell(b.p+b.ext+skin*2)},[&](Cell c){
   for(int e=heads[address(c)];e;e=entries[e-1].next){
    auto& link=entries[e-1];int j=link.body;if(j>=i||link.c.x!=c.x||link.c.y!=c.y||link.c.z!=c.z||root(i)==root(j))continue;
    auto& t=bodies[j];if(!together(b.p-t.p,b.ext+t.ext+skin*2))continue;
    bool hit=false;
    for(int k=b.first;k>=0&&!hit;k=parts[k].next)for(int q=t.first;q>=0;q=parts[q].next){
     auto& a=parts[k];auto& m=parts[q];V normal;float depth;
     if(intersect(world(b,a)-world(t,m),b.r,a.h+skin,t.r,m.h,normal,depth)){hit=true;break;}
    }
    if(hit){int x=root(i),y=root(j);if(x==n)parent[y]=x;else parent[x]=y;}
   }
  });
 }
 int floating=0;
 for(int i=0;i<n;i++)if(root(i)!=n){
  if(floating<3)logline("GAP i=%d at=%.3f %.3f %.3f anchor=%d",i,bodies[i].p.x,bodies[i].p.y,bodies[i].p.z,bodies[i].anchor);
  floating++;
 }
 logline("CONNECTIVITY bodies=%d unconnected=%d tolerance=0.047 terrain_contacts=%d",n,floating,terrainContacts);
 dealloc(parent);return floating;
}
