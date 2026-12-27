// Use the actual upper surfaces of each imported mesh. Rasterisation runs
// once at load, in aircraft space. Samples remain valid at any attitude.
// Separate layers keep wings accessible even underneath the cabin roof.
struct Deck {
 int nx,nz;
 float* height;
 B* support; // 1..16 hinge index plus one, 255 when backed by fixed wing skin
 int cell(float x,float z)const{
  int i=fl(10*x)+nx/2,j=fl(10*z)+nz/2;
  return U(i)<U(nx)&&U(j)<U(nz)?j*nx+i:-1;
 }
 float sample(V p,bool roof)const{
  if(roof){int i=cell(p.x,p.z);return i<0?-1000:height[i];}
  auto& a=currentAir();int k=p.x<0?2:3;
  // Invert the aft bend before sampling the undeformed mesh raster.
  p.z-=flexOffset(wingGuide(a.model),a.wings[k-2].bend,p).z;
  int i=cell(p.x,p.z);
  if(i<0||height[i+nx*nz]<-999)return -1000;
  // A shed trailing edge can no longer carry a walker. Preserve support
  // wherever a fixed skin triangle is still present beneath the hinge.
  if(support[i]&&support[i]!=255&&Systems::lost(a,support[i]-1))return -1000;
  p.y=height[i+nx*nz];
  return bentWing(a,k,p).y;
 }
};
static Deck deck[count];
static void mapSurfaces(Model& m,int id,B* data){
 Deck& map=deck[id];map.nx=4+2*int(span(id)*5);map.nz=4+2*int(length(id)*5);
 int stride=map.nx*map.nz;
 map.height=make<float>(stride*2);map.support=make<B>(stride);
 for(int i=0;i<stride*2;i++)map.height[i]=-1000;
 auto& spec=m.spec;
 U* ix=(U*)(data+spec.vertices*32);
 for(U i=0;i<spec.sections[0]+spec.sections[1];i+=3){
  U owner=((U*)data)[8*ix[i]+7]&255;if(owner>=40)continue; // the door and its slide
  int k=m.joint[owner].parent;
  if(!wing(k)&&(k||i<spec.sections[0]))continue;
  V a=*(V*)(data+32*ix[i]),b=*(V*)(data+32*ix[i+1]),c=*(V*)(data+32*ix[i+2]);
  V d=b-a,e=c-a;
  float det=d.x*e.z-d.z*e.x;if(ab(det)<1.e-6f)continue;
  V lo=Phys::least(a,Phys::least(b,c)),hi=Phys::most(a,Phys::most(b,c));
  for(int z=fl(lo.z*10);z<=fl(hi.z*10);z++){
   float v=(z+.5f)*.1f-a.z;
   for(int x=fl(lo.x*10);x<=fl(hi.x*10);x++){
    float u=(x+.5f)*.1f-a.x;
    float f=(u*e.z-v*e.x)/det,g=(v*d.x-u*d.z)/det;
    if(f<0||g<0||f+g>1)continue;
    int col=x+map.nx/2,row=z+map.nz/2;
    if(U(col)>=U(map.nx)||U(row)>=U(map.nz))continue;
    if(k){
     B& key=map.support[row*map.nx+col];
     if(key!=255)key=m.joint[owner].role==3?B(owner+1):255;
    }
    float& top=map.height[row*map.nx+col+(k?stride:0)];
    top=mx(top,a.y+d.y*f+e.y*g);
   }
  }
 }
}
struct Cabin {float floor,z0,half,aisle,eyes,ceiling;};
// Source cabin.floorY, minZ, halfWidth, halfAisle, eyeHeight, height.
static Cabin cabin[]={
 {-.59f,-2.01f,.708f,.216f,1.075f,1.306f},
 {-.78f,-7.55f,1.09f,.32f,1.52f,1.86f},
 {-.81f,-14.4f,1.87f,.364f,1.63f,2.306f},
 {-.92f,-24.81f,2.83f,.493f,1.62f,2.58f},
 {-1.25f,-16,2.27f,.74f,1.64f,2.94f},
 {-.69f,-6.02f,.944f,.295f,1.338f,1.644f},
 {-.769f,-20.94f,1.389f,.339f,1.59f,2.013f},
 {-2.40f,-29.77f,3.15f,.55f,1.62f,2.58f}
};
static_assert(sizeof cabin/sizeof *cabin==count);
static bool stair07(V p){return p.z>=stairsFrom&&p.z<=stairsTo&&p.x<stairsSide;}
static Cabin cabinAt07(int model,V p){
 Cabin c=cabin[model];
 if(model!=7)return c;
 if(stair07(p)){
  c.floor+=2.8f*grown*clamp((p.z-stairsFrom)/(stairsTo-stairsFrom),0,1);
  c.ceiling=topDeck-c.floor;
 }else if(p.y>.12f)c.floor=upDeck;
 return c;
}
static bool emptySkinOf(const State& a,V p,V ext={}){
 for(int i=0;i<a.tears;i++){
  auto& h=a.hole[i];
  if(roundedOpening(p,{h.p,h.h+ext}))return true;
 }
 return a.tears&&fallenOut(a,p);
}
static bool emptySkin(V p,V ext={}){return emptySkinOf(currentAir(),p,ext);}
static bool wingHere(V p){
 auto& a=currentAir();int k=p.x<0?2:3;
 return !a.piece[k].away&&ab(p.x)<a.spar[k].reach;
}
static bool roofHere(V p){
 return (!currentAir().snapped||p.z<currentAir().seam)&&!emptySkin(p);
}
