// Lights, the windows they fill and what happens to both when they break.
// Works on source rows, so Bell Street, Studio buildings and London share it.
// Nothing is prepared at load: a lost light looks for the panes it lit.
namespace RoomPower {
constexpr U darkPane=0x02000000u,cutBits=0x03000000u;
static bool lamp(U flags,U rgb,V size,float height){
 if((flags&49152u)==32768u)return true;
 return (flags&255u)==7u&&size.y<.45f&&mx(size.x,size.z)>1.21f&&height>2.f&&
  ((rgb>>16)&255)>224&&((rgb>>8)&255)>204&&(rgb&255)>145;
}
static bool lamp(const Box& b){return lamp(b.flags,b.rgb,b.s,b.p.y);}
// A cut lamp has lost its supply. Long sign boxes are wired in sections,
// so the part still fixed to the building stays lit.
static void debris(const Box& src,V half,bool pinned,U& ink,U& flags){
 if(!lamp(flags,src.rgb,src.s,src.p.y))return;
 if(pinned&&src.s.y>.3f&&mx(src.s.x,src.s.z)>1.7f&&mx(half.x,half.z)>.24f)return;
 flags&=~32768u;
 U c=ink&0xffffffu;
 ink=(ink&0xff000000u)|((((c>>16)&255)*108>>8)<<16)|((((c>>8)&255)*112>>8)<<8)|((c&255)*116>>8);
}
static int queue[4096],waiting,*dim,dims,dimCap;
static void lost(int row){
 if(row<0||row>=nbox||waiting>=4096||(boxes[row].flags&1024u)||!lamp(boxes[row]))return;
 queue[waiting++]=row;
}
static bool pane(const Box& b){
 // Glass made in Studio carries its own tint family, whatever its size.
 if((b.flags&255u)==5u&&(b.rgb&0xfffff0u)==0x92bbc0u)return b.s.y>.2f&&mx(b.s.x,b.s.z)>.2f;
 return (b.flags&255u)==5u&&b.s.y>.34f&&mx(b.s.x,b.s.z)>.3f&&mn(b.s.x,b.s.z)<.4f;
}
static V middle(U owner){
 static U last;static V centre;
 if(owner==last)return centre;
 V lo{1e9f,1e9f,1e9f},hi{-1e9f,-1e9f,-1e9f};
 for(int i=ownerStart[owner];i<ownerStart[owner+1];i++){
  const Box& b=boxes[ownerRows[i]];V h=b.s*.5f;
  for(int k=0;k<3;k++){(&lo.x)[k]=mn((&lo.x)[k],(&b.p.x)[k]-(&h.x)[k]);(&hi.x)[k]=mx((&hi.x)[k],(&b.p.x)[k]+(&h.x)[k]);}
 }
 last=owner;return centre=(lo+hi)*.5f;
}
// Same storey, on the room side of the glass, with no wall between.
static bool fills(V light,int row){
 const Box& g=boxes[row];U owner=g.group/100;V d=g.p-light;
 if(!owner||owner>=OWNER_MAX||ab(d.y)>2.5f||dot(d,d)>60.f)return false;
 V c=middle(owner)-g.p;
 float room=g.s.x<g.s.z?c.x:c.z,side=g.s.x<g.s.z?-d.x:-d.z;
 if(room*side<=0||ab(side)<.2f)return false;
 float length=len(d);V dir=d*(1.f/length);bool open=true;
 query(light+d*.5f,{ab(d.x)*.5f+.01f,ab(d.y)*.5f+.01f,ab(d.z)*.5f+.01f},[&](int r){
  const Box& b=boxes[r];U kind=b.flags&255u;
  if(!open||b.group/100!=owner||kind==5||kind>=7||r==row)return;
  if(int(b.s.x>.6f)+int(b.s.y>.6f)+int(b.s.z>.6f)<2)return;
  V n;float reach=length-.3f;if(rayBox(light,dir,b.p,b.s*.5f,reach,n))open=false;
 });
 return open;
}
static void repaint(int row,bool dark){
 if(!boxes.plain)Copies::shade(row,dark?darkPane:0u);
 else{U& ink=boxes.plain[row].rgb;ink=(ink&~cutBits)|(dark?darkPane:0u);}
 // Rebuild only the resident page which holds this pane.
 using namespace Visibility06::StreetPages;
 if(table){auto& c=table[pageOf(boxes[row].p)];c.merge=!Merge06::enabled;Visibility06::FarBlocks::touch(pageOf(boxes[row].p));}
}
static void update(){
 // When a tower comes down hundreds go at once. On a map they go out over the
 // next few pictures, so that none of them has to wait for all.
 const double begun=now();int i=0;
 for(;i<waiting&&(!mapMode||now()-begun<.0007);i++){
  const V light=boxes[queue[i]].p;
  if(!removed[queue[i]])continue;
  query(light,{7.6f,2.5f,7.6f},[&](int r){
   if(!pane(boxes[r])||(boxes[r].rgb&cutBits)||!fills(light,r))return;
   bool lit=false;
   query(boxes[r].p,{7.6f,2.5f,7.6f},[&](int j){
    if(!lit&&!(boxes[j].flags&1024u)&&lamp(boxes[j])&&fills(boxes[j].p,r))lit=true;
   });
   if(lit)return;
   if(dims==dimCap){
    int cap=dimCap?dimCap*2:256;int* next=make<int>(cap);
    for(int k=0;k<dims;k++)next[k]=dim[k];
    if(dim)dealloc(dim);dim=next;dimCap=cap;
   }
   dim[dims++]=r;repaint(r,true);
  });
 }
 waiting-=i;if(i&&waiting)__builtin_memmove(queue,queue+i,sizeof(int)*size_t(waiting));
}
static void reset(){for(int i=0;i<dims;i++)repaint(dim[i],false);dims=waiting=0;}
}
// Everything solid between a lamp and its pool of light. Independent of the
// camera, so a shadow cannot change when its caster leaves the view.
static int lampCasters(V p,float reach,float below,Draw* out,int cap){
 int n=0;
 query(p+V{0,-.5f*reach,0},{reach,.5f*reach,reach},[&](int r){
  const Box& b=boxes[r];U kind=b.flags&255u;
  if(n>=cap||kind==5||kind==8||(b.flags&(16384u|32768u)))return;
  #ifdef LONDON_PLUS
  if(Terrain::ignore(r)||Doors::veiled(r))return;
  #endif
  if(b.p.y-.5f*b.s.y>p.y-below)return;
  // Small parts of the fitting itself never shade the bulb they carry.
  V d=b.p-p;if(d.x*d.x+d.z*d.z<.17f&&d.y>-.55f&&mx(b.s.x,mx(b.s.y,b.s.z))<.75f)return;
  Draw q={b.p,b.s*.5f,b.rgb,b.flags,0,0};
  #ifdef LONDON_PLUS
  if(Details::rotated(r)){auto& a=Details::pose(r);q.h=a.h;q.yaw=a.yaw;q.tilt=a.tilt;}
  else if(r<detailRows)q.mat|=Details::tapers[r];
  else if(r>=streetFirst||(londonBase&&r>=londonBase))q.mat|=HighStreet::taper(r);
  #endif
  q.rgb&=0xffffffu;out[n++]=q;
 });
 return n;
}
