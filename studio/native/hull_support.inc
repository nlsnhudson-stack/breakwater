// Inside Hull, after Skin. What holds what up. A piece is held by whatever it
// touches. Parts drawn a little apart from their support are tied to it when
// the ship is loaded, so the first bullet never shakes loose what was only
// drawn loosely.
constexpr B anchored=255;
static float gapOf(const Piece& p,const Piece& q){
 // Exterior rigging needs loose mounting tolerance. A gap under a cabin
 // fitting must break the support chain when its shelf is lost.
 float gap=mx(p.p.y,q.p.y)>17.f||mx(ab(p.p.z),ab(q.p.z))>10.f?.265f:.024f;
 int s=p.slack==anchored?0:p.slack,t=q.slack==anchored?0:q.slack;
 return mx(gap,.01f*(s>t?s:t));
}
static bool touches(const Piece& p,V a,const Piece& q,V b){
 V d=p.p-q.p,h=a+b;float gap=gapOf(p,q);
 return ab(d.x)<=h.x+gap&&ab(d.y)<=h.y+gap&&ab(d.z)<=h.z+gap;
}
static float slackOf(const Piece& p){return p.slack==anchored?0:.01f*p.slack;}
template<class F>static void bins(V p,V h,F visit){
 auto cell=[](float x,int middle,int count){return int(clamp(fl(x*.5f)+middle,0,count-1));};
 V a=p-h,b=p+h;
 int x0=cell(a.x,48,96),x1=cell(b.x,48,96);
 int y0=cell(a.y,6,32),y1=cell(b.y,6,32);
 int z0=cell(a.z,12,24),z1=cell(b.z,12,24);
 for(int x=x0;x<=x1;x++)for(int y=y0;y<=y1;y++)for(int z=z0;z<=z1;z++)visit((x*32+y)*24+z);
}
template<class F>static void bins(const Piece& q,float pad,F visit){bins(q.p,span(q)+V{pad,pad,pad},visit);}
// Neighbours of a set of pieces, through 2 m cells. Each piece leaves the lists
// the first time it is reached.
struct Web {
 struct Link{int id,next;};
 const Piece* part;const int* id;int n;
 int* heads;Link* link;V* half;int* queue;B* mark;void* block;
 const Piece& at(int j)const{return part[id?id[j]:j];}
 Web(const Piece* pieces,const int* ids,int count):part(pieces),id(ids),n(count){
  heads=make<int>(96*32*24);half=make<V>(n+1);int links=0;
  for(int j=0;j<n;j++){half[j]=span(at(j));float s=slackOf(at(j));bins(at(j).p,half[j]+V{s,s,s},[&](int){++links;});}
  block=alloc((links+1)*sizeof(Link)+n*(sizeof(int)+1)+8);link=(Link*)block;queue=(int*)(link+links+1);mark=(B*)(queue+n);links=0;
  for(int j=0;j<n;j++){float s=slackOf(at(j));bins(at(j).p,half[j]+V{s,s,s},[&](int k){link[++links]={j,heads[k]};heads[k]=links;});}
 }
 ~Web(){dealloc(heads);dealloc(half);dealloc(block);}
 // Everything joined to the first `size` entries of the queue. Returns how many.
 int flood(int size,B tag){
  for(int next=0;next<size;next++){
   int i=queue[next];auto& a=at(i);float s=mx(.265f,slackOf(a));
   bins(a.p,half[i]+V{s,s,s},[&](int k){
    int* to=heads+k;
    while(*to){
     auto& e=link[*to];int j=e.id;
     if(!mark[j]&&touches(a,half[i],at(j),half[j])){mark[j]=tag;queue[size++]=j;}
     if(mark[j])*to=e.next;else to=&e.next;
    }
   });
  }
  return size;
 }
};
// The largest piece of keel, and on an ocean-going hull one at each end, so a
// cut through the middle never discards the entire other half.
static int keels(const Piece* part,int n,int vessel,int* out){
 int root=0,keel[]={-1,-1};float largest=-1,most[]={0,0};
 U type=MarineKit::craft(vessel).type;float reach=MarineKit::length[type]*.35f;bool big=large(type);
 for(int i=0;i<n;i++){
  auto& q=part[i];float weight=q.h.x*q.h.y*q.h.z*(q.p.y-q.h.y<0?1000.f:1.f);
  if(weight>largest){largest=weight;root=i;}
  int j=q.p.x>0;if(big&&ab(q.p.x)>reach&&q.p.y<0&&weight>most[j]){most[j]=weight;keel[j]=i;}
 }
 int k=0;for(int j:keel)if(j>=0)out[k++]=j;
 if(!k)out[k++]=root;
 return k;
}
// How far each piece of an untouched design lies from what carries it, in
// centimetres. Nothing more than 2.4 m away counts: that hangs by itself.
constexpr int tieKinds=160;
static B* ties[tieKinds];
static const B* tiesOf(int vessel){
 if(U(vessel)>=U(tieKinds))fail("Ship number");
 if(ties[vessel])return ties[vessel];
 int n=0;original(vessel,[&](Piece){++n;});
 Piece* part=make<Piece>(n+1);n=0;original(vessel,[&](Piece p){part[n++]=p;});
 B* out=make<B>(n+1);
 int size;{Web w(part,nullptr,n);int root[2];int k=keels(part,n,vessel,root);for(int i=0;i<k;i++){w.queue[i]=root[i];w.mark[root[i]]=1;}size=w.flood(k,1);
  if(size<n){
   // Join the rest at the smallest distance that reaches, nearest first.
   int* rest=make<int>(n-size+1);int m=0;for(int j=0;j<n;j++)if(!w.mark[j])rest[m++]=j;
   int* heads=make<int>(96*32*24);int links=0;for(int j=0;j<n;j++)bins(part[j].p,w.half[j],[&](int){++links;});
   auto* link=make<Web::Link>(links+1);links=0;for(int j=0;j<n;j++)bins(part[j].p,w.half[j],[&](int k){link[++links]={j,heads[k]};heads[k]=links;});
   B* held=make<B>(n+1);for(int j=0;j<n;j++)held[j]=w.mark[j];
   int* queue=make<int>(m+1);
   auto reach=[&](int a,float pad,auto visit){V h=w.half[a]+V{pad,pad,pad};bins(part[a].p,h,[&](int k){for(int l=heads[k];l;l=link[l].next){int j=link[l].id;V d=part[a].p-part[j].p,s=h+w.half[j];if(ab(d.x)<=s.x&&ab(d.y)<=s.y&&ab(d.z)<=s.z)visit(j);}});};
   constexpr float levels[]={.05f,.1f,.2f,.4f,.8f,1.4f,2.4f};
   for(float level:levels){
    for(bool more=true;more;){
     more=false;
     for(int i=0;i<m;i++){
      int a=rest[i];if(held[a])continue;bool near=false;reach(a,level,[&](int j){near|=held[j]!=0;});if(!near)continue;
      out[a]=B(level*100+.5f);part[a].slack=out[a];held[a]=1;more=true;
      int q=0;queue[q++]=a;for(int next=0;next<q;next++)reach(queue[next],.024f,[&](int j){if(!held[j]){held[j]=1;queue[q++]=j;}});
     }
     int keep=0;for(int i=0;i<m;i++)if(!held[rest[i]])rest[keep++]=rest[i];m=keep;
    }
   }
   for(int i=0;i<m;i++)out[rest[i]]=anchored;
   int tied=0;for(int j=0;j<n;j++)tied+=out[j]&&out[j]!=anchored;
   logline("SHIP TIES %d pieces=%d apart=%d tied=%d hanging=%d",vessel,n,n-size,tied,m);
   dealloc(rest);dealloc(heads);dealloc(link);dealloc(held);dealloc(queue);
  }
 }
 dealloc(part);return ties[vessel]=out;
}
// Pieces that have come away together fall as one. Splinters fly on their own.
static void lose(Skin& m,const int* id,int n){
 V lo={1.e6f,1.e6f,1.e6f},hi=lo*-1.f;
 for(int i=0;i<n;i++){auto& p=m.part[id[i]];V h=span(p);lo=minimum(lo,p.p-h);hi=maximum(hi,p.p+h);}
 V size=hi-lo;const bool whole=!m.quiet&&mx(size.x,mx(size.y,size.z))>1.3f&&n>2;
 if(!whole){for(int i=0;i<n;i++)fragment(m,m.part[id[i]]);return;}
 auto* f=make<Skin::Fall>(1);f->part=make<Piece>(n);f->n=n;f->mid=(lo+hi)*.5f;f->half=size*.5f;
 for(int i=0;i<n;i++){f->part[i]=m.part[id[i]];f->part[i].p=f->part[i].p-f->mid;}
 f->next=m.fall;m.fall=f;
}
static void prune(Skin& m,const B* away){int kept=0;for(int j=0;j<m.n;j++)if(!away[j]){if(kept!=j)m.part[kept]=m.part[j];kept++;}m.n=kept;m.bound();}
static void supports(Skin& m){
 if(!m.n)return;
 Web w(m.part,nullptr,m.n);int root[2];int k=keels(m.part,m.n,m.vessel,root),q=0;
 for(int i=0;i<k;i++){w.queue[q++]=root[i];w.mark[root[i]]=1;}
 for(int j=0;j<m.n;j++)if(m.part[j].slack==anchored&&!w.mark[j]){w.queue[q++]=j;w.mark[j]=1;}
 q=w.flood(q,1);if(q==m.n)return;
 B* away=make<B>(m.n);
 for(int j=0;j<m.n;j++){if(w.mark[j]){away[j]|=w.mark[j]==2;continue;}w.queue[0]=j;w.mark[j]=2;int n=w.flood(1,2);lose(m,w.queue,n);for(int i=0;i<n;i++)away[w.queue[i]]=1;}
 prune(m,away);dealloc(away);
}
// After a small hole only the pieces beside it can have lost their hold. If they
// still reach each other nothing has come away, and the rest of the ship need not
// be searched. `fresh` is the first piece the hole left behind.
static void supportsNear(Skin& m,int fresh,const Piece* gone,int nGone){
 if(!nGone)return;
 V lo={1.e6f,1.e6f,1.e6f},hi=lo*-1.f;V half[96];
 for(int i=0;i<nGone;i++){half[i]=span(gone[i]);lo=minimum(lo,gone[i].p-half[i]);hi=maximum(hi,gone[i].p+half[i]);}
 int root[2];const int roots=keels(m.part,m.n,m.vessel,root);
 constexpr float margins[]={1.5f,5.f};
 for(float grow:margins){
  V a=lo-V{grow,grow,grow},b=hi+V{grow,grow,grow};int n=0;int* id=make<int>(m.n);
  m.around(a,b,[&](int j){id[n++]=j;});
  if(n*2>m.n){dealloc(id);break;}
  Web w(m.part,id,n);B* away=make<B>(m.n);int open=0,lost=0;
  for(int j=0;j<n;j++){
   if(w.mark[j])continue;auto& p=w.at(j);bool edge=id[j]>=fresh;
   for(int i=0;i<nGone&&!edge;i++)edge=touches(p,w.half[j],gone[i],half[i]);
   if(!edge)continue;
   w.queue[0]=j;w.mark[j]=1;const int size=w.flood(1,1);bool held=false;
   for(int i=0;i<size&&!held;i++){
    int k=w.queue[i];auto& q=w.at(k);V h=w.half[k];float s=mx(.27f,slackOf(q));
    held=q.slack==anchored||q.p.x-h.x-s<a.x||q.p.y-h.y-s<a.y||q.p.z-h.z-s<a.z||q.p.x+h.x+s>b.x||q.p.y+h.y+s>b.y||q.p.z+h.z+s>b.z;
    for(int r=0;r<roots;r++)held|=id[k]==root[r];
   }
   if(held){++open;continue;}
   for(int i=0;i<size;i++)w.queue[i]=id[w.queue[i]];
   lose(m,w.queue,size);for(int i=0;i<size;i++)away[w.queue[i]]=1;lost+=size;
  }
  if(lost)prune(m,away);
  dealloc(away);dealloc(id);
  if(open<2)return;
  if(lost)break; // the pieces have moved up, so look at the whole ship
 }
 supports(m);
}
