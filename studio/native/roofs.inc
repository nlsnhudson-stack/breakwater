// How high everything stands over a map, on a grid of a couple of metres. The
// light uses it to tell how much sky each wall can see down its street, and
// the rain uses it to stop at roofs.
namespace Roofs {
constexpr int N=4096;constexpr float drop=64.f; // heights are centimetres above -64 m
static U texture;static float x0,z0,cell=1;static char define[96];
static void place(){
 cell=mx(2.f,2.f*(World::reach+60)/N);x0=streetOrigin.x+World::middle.x-.5f*N*cell;z0=streetOrigin.z+World::middle.z-.5f*N*cell;
 sprintf(define,"#define ROOF_AT vec3(%.3f,%.3f,%.9f)\n",x0,z0,1.f/(N*cell));
}
static const char* source(){if(!define[0])place();return define;}
static void build(){
 using u16=unsigned short;const double t=now();
 source();static u16 *map,*thin;map=make<u16>(N*N);thin=make<u16>(N*N);
 auto code=[](float y){return u16(clamp((y+drop)*100.f,0.f,65535.f));};
 const u16 floor0=code(streetOrigin.y);for(int i=0;i<N*N;i++)map[i]=floor0;
 // Group the copies of each building, so its shape is worked out once.
 const int kinds=int(4*World::head.parts),copies=int(World::head.places);
 int* start=make<int>(kinds+1);int* order=make<int>(copies+1);
 for(int i=0;i<=kinds;i++)start[i]=0;
 auto kind=[](int i){auto& a=World::places[i];return int(4*a.part+(a.owner>>30));};
 for(int i=0;i<copies;i++)start[kind(i)+1]++;
 for(int i=0;i<kinds;i++)start[i+1]+=start[i];
 {int* at=make<int>(kinds+1);for(int i=0;i<kinds;i++)at[i]=start[i];for(int i=0;i<copies;i++)order[at[kind(i)]++]=i;dealloc(at);}
 constexpr float fine=.8f;constexpr int most=1<<22;float* top=make<float>(most);
 for(int k=0;k<kinds;k++){
  if(start[k]==start[k+1])continue;
  const auto& v=World::turnedParts[k];const int rows=int(World::parts[k>>2].rows);
  float ax=1e9f,az=1e9f,bx=-1e9f,bz=-1e9f;
  for(int r=0;r<rows;r++){auto& b=v.src[r];const V h=b.s*.5f;ax=mn(ax,b.p.x-h.x);bx=mx(bx,b.p.x+h.x);az=mn(az,b.p.z-h.z);bz=mx(bz,b.p.z+h.z);}
  if(mx(bx-ax,bz-az)<3.f)continue; // Lamps, bins and people cast no canyon.
  const int w=int((bx-ax)/fine)+1,h=int((bz-az)/fine)+1;if(Q(w)*h>most)continue;
  for(int i=0;i<w*h;i++)top[i]=-1e9f;
  for(int r=0;r<rows;r++){
   auto& b=v.src[r];const U q=v.roof&&(v.roof[r]>>31)?v.roof[r]:0;if(q&&(q&World::Unseen))continue;
   const V half=q?World::poseReach(b,q):b.s*.5f;
   int i0=int((b.p.x-half.x-ax)/fine+.5f),i1=int((b.p.x+half.x-ax)/fine+.5f),j0=int((b.p.z-half.z-az)/fine+.5f),j1=int((b.p.z+half.z-az)/fine+.5f);
   i0=mx(i0,0);j0=mx(j0,0);i1=mn(i1,w);j1=mn(j1,h);if(i1<=i0||j1<=j0)continue;
   const float y=b.p.y+.5f*b.s.y;float along=0,over=0;
   if(q){const float t=World::tiltOf(q),lean=b.rgb&0x08000000u?float(int(b.flags)>>16)*(1.f/8192.f):0.f;if(!(q&16383u)){along=sinf(t)/cosf(t);over=sinf(lean)/(cosf(lean)*cosf(t));}}
   for(int j=j0;j<j1;j++)for(int i=i0;i<i1;i++){
    const float at=q?y+(ax+(i+.5f)*fine-b.p.x)*along-(az+(j+.5f)*fine-b.p.z)*over:y;
    float& c=top[j*w+i];if(at>c)c=at;
   }
  }
  for(int n=start[k];n<start[k+1];n++){
   const V move=World::places[order[n]].p+streetOrigin;
   const float px=move.x+ax-x0,pz=move.z+az-z0;
   const int i0=mx(0,int(fl(px/cell+.5f))),i1=mn(N,int(fl((px+w*fine)/cell+.5f))),j0=mx(0,int(fl(pz/cell+.5f))),j1=mn(N,int(fl((pz+h*fine)/cell+.5f)));
   for(int j=j0;j<j1;j++)for(int i=i0;i<i1;i++){
    const int a=int(((i+.5f)*cell-px)/fine),b=int(((j+.5f)*cell-pz)/fine);if(a<0||b<0||a>=w||b>=h)continue;
    const float y=top[b*w+a];if(y<-1e8f)continue;const u16 c=code(y+move.y);u16& m=map[j*N+i];if(c>m)m=c;
   }
  }
 }
 // Take away whatever is only one square wide: awnings, signs, garden walls.
 parallel(N,64,[](int from,int to){for(int j=from;j<to;j++)for(int i=0;i<N;i++){
  const int a=mn(i+1,N-1),b=mn(j+1,N-1);thin[j*N+i]=mn(mn(map[j*N+i],map[j*N+a]),mn(map[b*N+i],map[b*N+a]));}});
 parallel(N,64,[](int from,int to){for(int j=from;j<to;j++)for(int i=0;i<N;i++){
  const int a=mx(i-1,0),b=mx(j-1,0);map[j*N+i]=mx(mx(thin[j*N+i],thin[j*N+a]),mx(thin[b*N+i],thin[b*N+a]));}});
 GenTextures(1,&texture);ActiveTexture(T0+5);BindTexture(TEX,texture);
 TexParameteri(TEX,0x2800,0x2601);TexParameteri(TEX,0x2801,0x2703);TexParameteri(TEX,0x2802,0x812f);TexParameteri(TEX,0x2803,0x812f);
 TexImage2D(TEX,0,0x822a,N,N,0,0x1903,0x1403,map);GenerateMipmap(TEX);BindTexture(TEX,0);
 dealloc(top);dealloc(order);dealloc(start);dealloc(thin);dealloc(map);
 logline("ROOFS cell_cm=%d ms=%.0f",int(cell*100),1000*(now()-t));
}
}
