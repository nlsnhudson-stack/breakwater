// Runtime London placements and fixture connectivity. The base map retains
// its original row IDs. Only sites.gd's additional physical parts are appended.
#ifdef STREET_KIT
namespace Terrain {
// The continuous support stays a height field. A grate, bench or wall
// above the slab still belongs to the normal material cutter.
static bool paved06(const Box& b){
 // On a Studio map every road, kerb and footway is marked as ground, at any height.
 if(mapMode)return !b.group&&(b.flags&4096)&&!(b.flags>>16)&&(b.flags&255)<=2&&b.s.y<1.2f;
 if(b.group||b.flags&(256|512|2048|4096|8192|16384))return false;
 U mat=b.flags&255;
 if(b.p.y<-.07f||b.p.y>.34f||b.s.y>.35f)return false;
 if(mat==2)return true;
 if(mat!=0)return false;
 return b.p.y+b.s.y*.5f<=.34f&&(b.s.x*b.s.z>.68f||mx(b.s.x,b.s.z)>1.25f||b.s.y<.034f);
}
static void reindex06();
static void landing06(int row,V point,float energy);
}
namespace Streets {
struct Header {U tag,base,extra,canopy,lights,sites,rows;};
struct Canopy {U row;V p;U lamp;};
static_assert(sizeof(Header)==28&&sizeof(Canopy)==20);
struct Site {float bed;U *rows;int count,pin;bool dirty;};
static Header *head;
static Canopy *canopies;
static Site *sites;
static int *changed,nChanged;
static unsigned short *owner;
static constexpr int first=4235047,last=5731400;
static int slot(int r){
 if(!owner)return -1; // A Studio map has none of London's street furniture.
 if(r>=first&&r<last)return r-first;
 return head&&r>=sourceCount&&r<sourceCount+int(head->extra)?r-sourceCount+last-first:-1;
}
int extra(){
 H file=openf("streets.bin");
 if(!valid(file))fail("streets.bin missing");
 U n=GetFileSize(file,nullptr);
 if(n<sizeof(Header)||n>4000000)fail("street kit size");
 head=(Header*)alloc(n);
 if(!get(file,head,n))fail("street kit read");
 closef(file);
 auto& h=*head;
 if(h.tag!=0x33545742||h.base!=sourceCount||h.base!=9689587||h.extra!=508||h.lights!=3114||
    h.canopy!=22||h.sites!=19302||h.rows!=308882||
    n!=sizeof(Header)+sizeof(Box)*h.extra+sizeof(Canopy)*h.canopy+4*h.lights+8*h.sites+4*h.rows)fail("street kit version");
 return h.extra;
}
void append(){
 const auto& h=*head;
 Box* additions=(Box*)(head+1);
 for(U j=0;j<h.extra;++j)boxes.plain[sourceCount+j]=additions[j];
 canopies=(Canopy*)(additions+h.extra);
 for(U i=0;i<h.canopy;i++)if(canopies[i].row>=h.base||!boxes.plain[canopies[i].row].group)fail("canopy support");
 U *ptr=(U*)(canopies+h.canopy);
 for(U j=0;j<h.lights;++j){
  U row=*ptr++;
  if(row<first||row>=last||(boxes.plain[row].flags&255)!=7)fail("lamp owner");
  boxes.plain[row].flags|=32768;
 }
 sites=make<Site>(h.sites+1);
 changed=make<int>(h.sites);
 owner=make<unsigned short>(last-first+h.extra);
 U *end=ptr+h.rows+h.sites*2;
 for(U i=1;i<=h.sites;++i){
  if(end-ptr<2)fail("street support header");
  auto& s=sites[i];memcpy(&s.bed,ptr++,4);s.count=*ptr++;s.rows=ptr;
  if(s.count<1||s.count>128||end-ptr<s.count)fail("street support range");
  for(int j=0;j<s.count;++j){
   int k=slot(*ptr++);if(k<0||owner[k])fail("street support duplicate");
   owner[k]=(unsigned short)i;
  }
 }
 if(ptr!=end)fail("street support size");
 logline("STREETS physical=%u sites=%u supports=%u lit=%u soffits=%u",h.extra,h.sites,h.rows,h.lights,h.canopy);
}
void draw(){
 for(U i=0;i<head->canopy;++i){
  auto& c=canopies[i];V d=c.p-camera.eye;
  if(removed[c.row]||dot(d,d)>42*42)continue;
  emit({c.p-V{0,.035f,0},{.68f,.035f,.105f},0x253137,4,0,0});
  emit({c.p-V{0,.09f,0},{.625f,.02f,.085f},c.lamp,32768|7,0,0});
  for(int j=-1;j<=1;j+=2)emit({c.p+V{j*.65f,-.094f,0},{.025f,.024f,.10f},0xf9f0dc,7,0,0});
 }
}
inline void mark(int row){
 int k=slot(row);
 if(k<0||!owner[k])return;
 int id=owner[k];auto& s=sites[id];
 if(s.dirty)return;
 s.dirty=true;s.pin=-1;changed[nChanged++]=id;
}
struct Link {int body,next;};
struct Piece {V p,h;int row,body;};
// Only impacted sites participate. A cut may have left several anchored
// strips in place, each one providing support by its actual remaining shape.
template<class Bodies,class Skip,class Detach>int release(Bodies& bodies,Skip skip,Detach detach){
 if(!nChanged)return 0;
 static Link* links;static int cap;
 static Piece* nodes;static int size;
 if(cap<bodies.n){
  if(links)dealloc(links);cap=bodies.n+bodies.n/2+64;links=make<Link>(cap);
 }
 int n=0,loose=0;
 for(int j=0;j<bodies.n;++j){
  if(skip(j)){j+=31;continue;}
  auto& b=bodies[j];if(!b.pinned)continue;
  int k=slot(b.base);if(k<0||!owner[k])continue;
  auto& s=sites[owner[k]];if(!s.dirty)continue;
  links[n]={j,s.pin};s.pin=n++;
 }
 if(size<n+128){
  if(nodes)dealloc(nodes);size=n+n/2+128;nodes=make<Piece>(size);
 }
 for(int i=0;i<nChanged;++i){
  auto& s=sites[changed[i]];s.dirty=false;
  int total=0,attached=0;
  auto connect=[&](int j){auto temp=nodes[j];nodes[j]=nodes[attached];nodes[attached++]=temp;};
  auto add=[&](V p,V h,int row,int body){
   nodes[total++]={p,h,row,body};if(p.y-h.y<=s.bed+.003f)connect(total-1);
  };
  for(int j=0;j<s.count;++j){
   int r=s.rows[j];if(removed[r])continue;
   add(boxes.plain[r].p,boxes.plain[r].s*.5f,r,-1);
  }
  for(int j=s.pin;j>=0;j=links[j].next){
   int idx=links[j].body;auto& b=bodies[idx];add(b.p,b.half,b.base,idx);
  }
  for(int j=0;j<attached;j++){
   auto& a=nodes[j];
   for(int k=attached;k<total;k++){
    auto& b=nodes[k];V gap=a.p-b.p,sum=a.h+b.h;
    if(ab(gap.x)<sum.x+.003f&&ab(gap.y)<sum.y+.003f&&ab(gap.z)<sum.z+.003f)connect(k);
   }
  }
  for(int k=attached;k<total;++k){detach(nodes[k].row,nodes[k].body);++loose;}
 }
 nChanged=0;
 return loose;
}
}
#endif
