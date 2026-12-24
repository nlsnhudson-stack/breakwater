// Run from BellQA on the same rows that the game indexes and cuts. Compare
// geometry in frontage coordinates, without relying on the owners, addresses,
// street orientation or world positions to make a pair of houses distinct.
namespace Audit {
static U add(U h,float x){return (h^U(fl(x*100.f+.5f)))*16777619u;}
static bool beside(const Box& a,const Box& b){
 V d=a.p-b.p,h=(a.s+b.s)*.5f;
 return ab(d.x)<h.x+.018f&&ab(d.y)<h.y+.018f&&ab(d.z)<h.z+.018f;
}
struct Home {U paint,shape;int owner;};
static bool physical(int row){
 return row>=firstRow&&row-firstRow<built&&!(boxes[row].flags&(4096|16384))&&
        boxes[row].s.x>0&&boxes[row].s.y>0&&boxes[row].s.z>0;
}
static int fixtureCheck(int owner,int& physicalCount){
 int a=ownerStart[owner],end=ownerStart[owner+1],n=end-a;
 if(!n||n>512)return 1;
 int linked[512],count=0,invalid=0;
 auto row=[&](int i){return ownerRows[a+i];};
 float base=1.e6f;
 for(int i=0;i<n;i++){
  const auto& b=boxes[row(i)];base=mn(base,b.p.y-b.s.y*.5f);
  linked[i]=i;
  if(!physical(row(i))||!(b.flags&street))++invalid;else ++physicalCount;
 }
 auto add=[&](int i){int k=linked[i];linked[i]=linked[count];linked[count++]=k;};
 bool grounded=false;
 for(int i=0;i<n;i++){
  const Box& b=boxes[row(i)];
  if(b.p.y-b.s.y*.5f>base+.004f)continue;
  add(i);
  if(!grounded)for(int j=0;j<built;++j){
   const Box& g=boxes[firstRow+j];
   if(g.group||(g.flags&255)>2)continue;
   float top=g.p.y+.5f*g.s.y;
   if(top<base-.041f||top>base+.177f)continue;
   if(ab(b.p.x-g.p.x)<.5f*(b.s.x+g.s.x)&&ab(b.p.z-g.p.z)<.5f*(b.s.z+g.s.z)){
    grounded=true;break;
   }
  }
 }
 // Flood the fittings from their real feet. Use the same 18 mm neighbour
 // tolerance as the post-impact connected component test.
 for(int i=0;i<count;i++)for(int k=count;k<n;k++){
  if(beside(boxes[row(linked[i])],boxes[row(linked[k])]))add(k);
 }
 if(!grounded||invalid||count!=n){
  const auto& b=boxes[row(linked[count==n?0:count])];
  logline("BELL FIXTURE owner=%d invalid=%d grounded=%d attached=%d/%d row=%.3f,%.3f,%.3f size=%.3f,%.3f,%.3f",
          owner,invalid,int(grounded),count,n,b.p.x,b.p.y,b.p.z,b.s.x,b.s.y,b.s.z);
 }
 return int(!grounded)+invalid+n-count;
}
}
bool audit(){
 using namespace Audit;
 Home homes[sizeof(lots)/sizeof(Lot)]={};
 int nHomes=0,duplicates=0,shapePairs=0,posts=0,slabs=0,issues=0,fixtures=0,parts=0,fixtureIssues=0;
 for(const Lot& l:lots){
  F a=frame(siteOrigin,l);float r=.5f*l.w;
  Home home={2166136261u,2166136261u,l.owner};
  bool front[8]={},rear[8]={},deck[8]={};int count=0;
  for(int j=ownerStart[l.owner];j<ownerStart[l.owner+1];j++){
   int row=ownerRows[j];const Box& b=boxes[row];int level=b.group%100;
   if(!physical(row)||level>l.floors||level>=8){++issues;continue;}
   V p=b.p-a.o;
   float x=p.x*a.dx+p.z*a.dz,z=p.x*a.dz-p.z*a.dx;
   float w=a.dx?b.s.x:b.s.z,d=a.dx?b.s.z:b.s.x;
   float y=storey*level+(level&&l.type>=Pub?shopRise-storey:0);
   if(b.flags&post){
    ++posts;
    float h=(level==0&&l.type>=Pub?shopRise:storey)-.18f;
    if(ab(p.y-.5f*b.s.y-y)>.003f||ab(b.s.y-h)>.003f)++issues;
    if(z<.33f)front[level]=true;
    if(z>depth-.33f)rear[level]=true;
   }
   if(ab(p.y+b.s.y*.5f-y)<.003f&&ab(b.s.y-.18f)<.003f&&w>l.w-1.64f&&d>depth-.02f)deck[level]=true;
   // Omit the house-number plaque and its letters. Keep the actual door,
   // windows and surrounds. Both signatures ignore map location and owner.
   if(l.type>Flat||z>.34f||(ab(x-(r-2.174f))<.23f&&p.y>1.43f&&p.y<1.74f))continue;
   U key=add(add(add(add(add(add(137u,x),p.y),z),w),b.s.y),d)^b.flags;
   home.shape=(home.shape^key)*16777619u;
   home.paint=(home.paint^key^b.rgb)*16777619u;
   ++count;
  }
  for(int k=0;k<=l.floors;k++){
   if(deck[k])++slabs;else ++issues;
   if(k<l.floors&&(!front[k]||!rear[k]))++issues;
  }
  if(l.type<=Flat){
   if(count==0)++issues;
   for(int i=0;i<nHomes;i++){
    if(homes[i].shape==home.shape)++shapePairs;
    if(homes[i].paint==home.paint){
     logline("BELL REPEATED FRONTAGE %d %d",homes[i].owner,l.owner);++duplicates;
    }
   }
   homes[nHomes++]=home;
  }
 }
 for(int id=63101;id<=fixture;id++){++fixtures;fixtureIssues+=fixtureCheck(id,parts);}
 logline("BELL CONSTRUCTION homes=%d identical_exteriors=%d equal_geometry=%d continuous_bearings=%d decks=%d faults=%d fixtures=%d fixture_parts=%d fixture_faults=%d",
         nHomes,duplicates,shapePairs,posts,slabs,issues,fixtures,parts,fixtureIssues);
 return nHomes>0&&duplicates==0&&posts>0&&issues==0&&fixtures>0&&fixtureIssues==0;
}
