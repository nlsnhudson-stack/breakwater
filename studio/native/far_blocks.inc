// The country beyond a few streets off, in blocks 128 metres square. What each
// shows is on the graphics card from the start, whatever is seen from furthest
// first, so a frame only says how much of each it wants. Any block which has
// something knocked out of it is written again.
namespace FarBlocks {
constexpr int side=4,across=RC/side,down=RZ/side,least=56;
struct Block {V center;float radius;V lo,hi;int first,end;Q start;int room;int upTo[256];Draw* roofs;int roofsTo[256];bool dirty;};
static Block* all;static int n;static int* at;static Q total;
static Draw* stage;                      // everything, until it has been sent
struct Fresh {int block;Draw* rows;int count;};
static Fresh* fresh;static int freshN,freshRoom;
static int* stale;static int staleN;constexpr int perFrame=64;
static bool usable(){return mapMode&&all;}
// Up to this far off the smaller sections are used, which know much more.
static float from(){return mx(420.f,392.f*view.focal);}
static bool roof(U mat){return (mat&49152u)==49152u;}
static bool shown(int r){return !removed[r]&&!Terrain::ignore(r)&&!Doors::owns(r);}
static bool shut(const Box& b,int r){return b.s.y<.95f&&b.s.x*b.s.z>=20&&(!Phys::broken(int(b.group/100))||StreetPages::closed(U(b.group)))&&World::backed(r);}
static bool wanted(U entry,U flags){return !(entry&Indoors)&&!(flags&(512|8192));}
static int write(const Block& b,Draw* out,int* upTo,Draw*& roofs,int* roofsTo){
 int n[257]={},m[257]={};
 for(int pass=0;pass<2;pass++){
  if(pass){int c=0,d=0;for(int k=255;k>=0;k--){const int a=n[k],e=m[k];n[k]=c;m[k]=d;c+=a;d+=e;upTo[k]=c;roofsTo[k]=d;}roofs=d?make<Draw>(d):nullptr;}
  for(int i=b.first;i<b.end;i++){const Page& p=pages[tiles[i].key];
   for(int j=0;j<p.n;j++){const U entry=renderRows[p.start+j];const int r=int(entry&RowMask),k=rowRank[r];if(k<least)break;if(!shown(r))continue;
    const Box& q=boxes[r];if(!wanted(entry,q.flags))continue;const bool back=shut(q,r);
    if(!pass){n[k]+=1+back;m[k]+=roof(q.flags|HighStreet::taper(r));continue;}
    const Draw d=drawn(r);out[n[k]++]=d;if(back)out[n[k]++]=World::backingOf(r);if(roof(q.flags|HighStreet::taper(r)))roofs[m[k]++]=d;}}
 }
 return upTo[0];
}
static int most(const Block& b){int n=0;
 for(int i=b.first;i<b.end;i++){const Page& p=pages[tiles[i].key];for(int j=0;j<p.n;j++){const U entry=renderRows[p.start+j];const int r=int(entry&RowMask);if(rowRank[r]<least)break;const Box& q=boxes[r];if(wanted(entry,q.flags))n+=1+(q.s.y<.95f&&q.s.x*q.s.z>=20&&World::backed(r));}}
 return n;
}
static void prepare(){
 if(!mapMode||opt("--no-far-blocks"))return;const double t=now();
 at=make<int>(across*down);for(int i=0;i<across*down;i++)at[i]=-1;
 Block* made=make<Block>(tileN);
 for(int i=0;i<tileN;){
  const int key=tiles[i].key,x=key%RC/side,z=key/RC/side;Block& b=made[n];b={};b.first=i;V lo{1e7f,1e7f,1e7f},hi=-lo;
  for(;i<tileN&&tiles[i].key%RC/side==x&&tiles[i].key/RC/side==z;i++){const Page& p=pages[tiles[i].key];for(int j=0;j<3;j++){(&lo.x)[j]=mn((&lo.x)[j],(&p.lo.x)[j]);(&hi.x)[j]=mx((&hi.x)[j],(&p.hi.x)[j]);}}
  b.end=i;b.lo=lo;b.hi=hi;b.center=(lo+hi)*.5f;b.radius=.5f*len(hi-lo);at[z*across+x]=n++;
 }
 all=make<Block>(n);memcpy(all,made,sizeof(Block)*size_t(n));dealloc(made);
 parallel(n,16,[](int a,int b){for(int k=a;k<b;k++)all[k].room=most(all[k]);});
 total=0;for(int k=0;k<n;k++){all[k].start=total;total+=all[k].room;}
 stage=make<Draw>(size_t(total)+1);stale=make<int>(n);
 parallel(n,16,[](int a,int b){for(int k=a;k<b;k++){Block& q=all[k];write(q,stage+q.start,q.upTo,q.roofs,q.roofsTo);}});
 logline("VIS06 far blocks=%d rows=%llu ms=%.0f",n,total,1000*(now()-t));
}
static void touch(int key){
 if(!all)return;const int x=key%RC/side,z=key/RC/side;
 for(int j=-1;j<2;j++)for(int i=-1;i<2;i++)if(x+i>=0&&x+i<across&&z+j>=0&&z+j<down){const int k=at[(z+j)*across+x+i];if(k>=0)all[k].dirty=true;}
}
static void touchAll(){for(int k=0;k<n;k++)all[k].dirty=true;}
static void want(int k){if(all[k].dirty&&staleN<perFrame)stale[staleN++]=k;}
// Written again before the picture asks how much there is of each.
static void refresh(){
 if(!staleN||stage){staleN=0;return;}
 if(freshN+staleN>freshRoom){freshRoom=freshN+perFrame*4;Fresh* q=make<Fresh>(freshRoom);if(fresh){memcpy(q,fresh,sizeof(Fresh)*size_t(freshN));dealloc(fresh);}fresh=q;}
 parallel(staleN,1,[](int a,int e){for(int i=a;i<e;i++){Block& b=all[stale[i]];Fresh& f=fresh[freshN+i];f={stale[i],make<Draw>(b.room+1),0};if(b.roofs)dealloc(b.roofs);b.roofs=nullptr;f.count=write(b,f.rows,b.upTo,b.roofs,b.roofsTo);b.dirty=false;}});
 freshN+=staleN;staleN=0;
}
// How finely a block is shown from here.
static int band(const Block& b,float away){
 const float d=mx(0.f,len(b.center-camera.eye)-.2f*b.radius)/(view.focal*(mapMode?eased(away):1.f));
 return int(clamp(__builtin_sqrtf(8.f*d)+.999f,float(least),255.f));
}
}
