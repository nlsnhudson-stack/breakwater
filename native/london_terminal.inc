// London Gatwick. Local +z runs from the departure bridges to the kerb.
// All finishes are ordinary breakable room rows on their host slab.
namespace Terminal {
constexpr U snow=0xf3f5ed, alloy=0xb2c2c6, zinc=0x647480, seam=0x304453,
 marine=0x103659, pool=0x008884, saffron=0xffc833, mist=0xd7e0e1,
 berry=0x613053, honey=0xc98e57, maple=0xe0b57d, ice=0xe9fcff;

// Index the actual floor and soffit penetrations of these buildings only.
// In particular, the level above the staircase has no slab across its well.
// Trim the inlays and ceiling cassettes around feet, posts and sign hangers.
struct Rect {float l,r,b,t;};
struct Survey {
 int *indices,n;
 Rect *cuts;
 explicit Survey(int count):n(0){
  int size=0;
  for(int i=0;i<count;i++)if(local(boxes[i].group))size++;
  indices=make<int>(size);cuts=make<Rect>(size+1);
  for(int i=0;i<count;i++)if(local(boxes[i].group))indices[n++]=i;
 }
 static bool local(U g){return (g>=500&&g<2100)||(g>=31700&&g<31900);}
 ~Survey(){dealloc(indices);dealloc(cuts);}
};
struct Finish {
 F f;Rect* cuts;int n;
 Finish(Survey& s,F a,float bottom,float top,bool stair=false):f(a),cuts(s.cuts),n(0){
  if(stair)cuts[n++]={-6.74f,6.16f,7.17f,14.82f};
  for(int i=0;i<s.n;i++){
   const Box& q=boxes[s.indices[i]];
   if(q.group/100!=a.group/100||(q.flags&16384))continue;
   float y=q.p.y-a.o.y;
   if(y+q.s.y*.5f<=bottom+.002f||y-q.s.y*.5f>=top-.002f)continue;
   float x=q.p.x-a.o.x,z=a.o.z-q.p.z,w=.5f*q.s.x+.014f,d=.5f*q.s.z+.014f;
   cuts[n++]={x-w,x+w,z-d,z+d};
  }
 }
 void trim(Rect p,float y,float h,U c,U m,int first=0)const{
  if(p.r-p.l<.038f||p.t-p.b<.038f)return;
  for(int i=first;i<n;i++){
   Rect q=cuts[i];
   if(q.r<=p.l||q.l>=p.r||q.b>=p.t||q.t<=p.b)continue;
   if(q.l>p.l)trim({p.l,q.l,p.b,p.t},y,h,c,m,i+1);
   if(q.r<p.r)trim({q.r,p.r,p.b,p.t},y,h,c,m,i+1);
   float l=mx(q.l,p.l),r=mn(q.r,p.r);
   if(q.b>p.b)trim({l,r,p.b,q.b},y,h,c,m,i+1);
   if(q.t<p.t)trim({l,r,q.t,p.t},y,h,c,m,i+1);
   return;
  }
  f.b((p.r+p.l)*.5f,y,(p.b+p.t)*.5f,p.r-p.l,h,p.t-p.b,c,m);
 }
 void strip(float x,float y,float z,float w,float h,float d,U c,U m=metal)const{
  trim({x-w*.5f,x+w*.5f,z-d*.5f,z+d*.5f},y,h,c,m);
 }
};

// Differentiate the pale stone of check-in, the lounge's striped carpet
// islands and the wood-look porcelain of the restaurants. Preserve both
// existing yellow guide lines and the cross routes at the stair landings.
static void paving(Survey& s,F a,int level,U band){
 Finish g(s,a,0,.035f,true);
 for(int i=-28;i<28;i++){
  float x=2.5f*i+1.25f;
  for(int j=-9;j<=9;j++){
   float z=2.4f*j;
   if(ab(x)>68||!j)continue;
   int k=int(hash((i+28)*23+j+9)%7)-3;
   bool island=ab(z)>5&&ab(z)<18&&ab(x)>10&&ab(x)<57;
   U c=(j==1||j==-1)?0x93a8b1:ab(z)>19?0xc9c5b9:0xd7d8d0;
   if(island&&level==1)c=(i%4==0)?0x425f72:0x547686;
   if(island&&level==2)c=0xc8a988;
   g.strip(x,0,z,2.484f,.016f,2.386f,tint(c,k*2),0);
   if(island&&level){
    for(int b=-2;b<=2;b++){
     float dz=z+.464f*b;
     g.strip(x,.016f,dz,2.48f,.005f,level==1?.066f:.042f,
        level==1?(b?0x648392:0x8ba4ac):0xb99370,level==1?0:wood);
    }
   }
  }
 }
 for(int j=-1;j<=1;j+=2){
  for(int i=-8;i<=8;i++){
   float x=i*8.f;
   g.strip(x,0,j*.82f,7.98f,.018f,.756f,0xbecbd0,0);
   for(int k=0;k<3;k++){
    float z=3.38f+7.64f*k;
    if(k==1)continue;
    g.strip(x,.016f,j*z,7.98f,.008f,.148f,band);
    g.strip(x,.016f,j*(z+.134f),7.98f,.008f,.054f,level?maple:snow);
   }
  }
  // Ribbed barrier matting on the public side of each sliding-door set.
  if(!level)for(int k=-1;k<=1;k++){
   float x=k*40.f;
   g.strip(x,0,j*23.65f,5.4f,.016f,1.69f,seam);
   for(int p=-7;p<=7;p++)g.strip(x,.016f,j*(23.65f+p*.11f),5.37f,.007f,.042f,zinc);
  }
 }
}

// Dropped rafts follow the original 20 m structural bays in four modules.
// The old centre and lateral light troughs remain exposed between them.
static void ceiling(Survey& s,F a,int level,U band,bool east){
 Finish g(s,a,4.02f,4.56f,true);
 constexpr float edges[]={.46f,3.84f,7.28f,10.84f,14.36f,15.04f,19.04f,22.98f};
 for(int sign=-1;sign<=1;sign+=2)for(int i=-14;i<14;i++)for(int k=0;k<7;k++){
  if(k==4)continue;
  float x=4.9f*(i+.5f),z=sign*(edges[k]+edges[k+1])*.5f,d=edges[k+1]-edges[k]-.072f;
  bool timber=level==2?(k==2||k==5||i%3==0):k==6||((i+14)%4==1&&k!=0);
  bool light=(i+k+level)%2==0;
  g.strip(x,4.466f,z,4.86f,.094f,d,timber?seam:(light?snow:mist));
  if(timber){
   for(int v=-6;v<=6;v++){
    float h=.116f+.019f*(6-ab(float(v)));
    g.strip(x+v*.363f,4.466f-h,z,.146f,h,d-.046f,v%3?east?maple:honey:oak,wood);
   }
   for(int j=-1;j<=1;j+=2)
    g.strip(x+j*1.269f,4.256f,z,.141f,.21f,d-.22f,cream,lit);
  }else{
   for(int v=-1;v<=1;v++)g.strip(x+v*1.217f,4.421f,z,.049f,.045f,d,alloy);
   if(light){
    for(int j=-1;j<=1;j+=2){
     g.strip(x+j*.608f,4.401f,z,.438f,.065f,d-.41f,zinc);
     g.strip(x+j*.608f,4.364f,z,.328f,.037f,d-.54f,level==2?cream:ice,lit);
    }
   }else{
    // Slotted return grilles and a separate square inspection hatch.
    g.strip(x-.606f,4.421f,z,.82f,.045f,.897f,seam);
    for(int v=-4;v<=4;v++)g.strip(x-.606f,4.396f,z+v*.095f,.789f,.025f,.049f,alloy);
    g.strip(x+.606f,4.431f,z,.813f,.035f,.813f,alloy);
    g.strip(x+.606f,4.412f,z,.757f,.019f,.757f,snow);
   }
  }
  if(k==0||k==5){
   g.strip(x,4.213f,z-sign*(d*.5f+.034f),4.9f,.253f,.067f,band);
   g.strip(x,4.172f,z-sign*(d*.5f+.034f),4.9f,.041f,.067f,alloy);
  }
 }
}

// The frame looks from the room towards the glass. Leave clear views of
// aircraft between the manifestation bands and the clerestory sun fins.
static void glazing(F b,float w,U c,bool sill){
 int n=int(w/2.48f+.5f);
 float pitch=w/n,base=sill?.624f:.134f;
 b.b(0,3.283f,0,w,.135f,.117f,seam,metal);
 for(int j=-1;j<=1;j+=2)b.b(j*w*.349f,3.418f,0,.092f,1.142f,.103f,zinc,metal);
 for(int j=0;j<4;j++)
  b.b(0,3.44f+j*.147f,-.204f,w,.062f,.305f,j==3?c:alloy,metal);
 for(int j=0;j<n;j++){
  float x=-w*.5f+pitch*(j+.5f);
  b.b(x,base,0,.093f,3.283f-base,.113f,zinc,metal);
  b.b(x,base,-.072f,.052f,3.283f-base,.031f,snow,metal);
  for(int k=-1;k<=1;k+=2){
   b.b(x+k*pitch*.25f,1.028f,0,pitch*.5f-.105f,.045f,.052f,alloy,metal);
   for(int p=0;p<4;p++)
    b.b(x+k*(.18f+p*(pitch*.5f-.26f)/3),1.461f,0,.105f,.085f,.038f,p?snow:c,metal);
  }
 }
 if(sill){
  b.b(0,0,-.06f,w,.112f,.197f,seam,metal);
  b.b(0,.112f,-.06f,w,.434f,.197f,alloy,metal);
  b.b(0,.546f,-.092f,w,.078f,.295f,maple,wood);
  for(int i=0;i<n;i++){
   float x=(i+.5f)*pitch-w*.5f;
   b.b(x,.219f,-.173f,pitch*.79f,.213f,.029f,seam,metal);
   for(int p=0;p<3;p++)b.b(x,.247f+p*.068f,-.197f,pitch*.8f,.035f,.019f,zinc,metal);
  }
 }else b.b(0,0,-.037f,w,.134f,.149f,seam,metal);
}
static void doorway(F b,const char* title,U band){
 // Sliding leaves stack behind the side lights. The entire opening stays clear.
 for(int j=-1;j<=1;j+=2){
  float x=j*3.087f;
  b.b(x,0,0,.219f,3.396f,.298f,seam,metal);
  b.b(x,0,-.169f,.157f,3.396f,.038f,alloy,metal);
  b.b(x,.84f,-.199f,.146f,.42f,.022f,band,metal);
  b.b(x,1.164f,-.22f,.091f,.047f,.02f,0x65ffbd,lit);
 }
 for(int j=-1;j<=1;j+=2)b.b(j*2.541f,4.312f,0,.124f,.248f,.151f,alloy,metal);
 b.b(0,3.396f,0,6.416f,.916f,.283f,band,metal);
 b.b(0,3.396f,-.177f,6.416f,.059f,.071f,saffron,lit);
 b.b(0,3.301f,0,.805f,.095f,.221f,seam,metal);
 b.text(title,0,3.59f,-.158f,.479f,snow,1);
}
static void wrap(F p,U c,const char* code){
 p.b(0,0,0,1.549f,.238f,.138f,zinc,metal);
 p.b(0,.238f,0,1.549f,4.322f,.138f,c,metal);
 for(int i=-5;i<=5;i++)p.b(i*.137f,.238f,-.091f,.068f,1.599f,.044f,honey,wood);
 p.b(0,1.837f,-.091f,1.55f,.06f,.044f,alloy,metal);
 p.text(code,0,2.305f,-.086f,.737f,snow,1.01f);
 for(int j=-1;j<=1;j+=2){
  p.b(j*.769f,0,.78f,.061f,4.56f,1.422f,alloy,metal);
  p.b(j*.811f,1.793f,.78f,.022f,.254f,1.422f,c,metal);
  p.b(j*.698f,3.284f,-.112f,.054f,.993f,.086f,ice,lit);
 }
 p.b(0,4.284f,-.088f,1.529f,.095f,.041f,saffron,metal);
}

// Framed, layered Sussex travel posters with rolling hills, beach huts or
// a silhouette of the city. Integral edge lighting behind the picture rails.
static void poster(F b,int theme){
 U sky=theme==0?0x518db4:theme==1?0xe5a276:0x4d8593;
 b.b(0,0,0,4.158f,2.6f,.143f,seam,metal);
 b.b(0,.076f,-.083f,4.01f,2.45f,.025f,sky,metal);
 b.b(-1.291f,1.301f,-.105f,.565f,.571f,.02f,0xffd788,lit);
 b.b(0,.076f,-.106f,4.01f,.397f,.021f,marine,metal);
 for(int i=0;i<32;i++){
  float x=(i-15.5f)*.125f;
  float h=theme==1?.18f+.05f*(hash(i+1)%13):.59f+.217f*sinf(i*.269f)+.093f*cosf(i*.627f);
  b.b(x,.473f,-.123f,.125f,h,.026f,theme==1?0x374e6a:0x3f796a,metal);
  if(theme==1){
   for(int k=0;k<int(h*6);k++)b.b(x,.529f+k*.143f,-.144f,.047f,.054f,.016f,k%2?maple:snow,lit);
  }else{
   b.b(x,.473f,-.144f,.125f,.295f+.118f*sinf(i*.318f),.016f,theme?0x88af60:0x63c1c3,metal);
  }
 }
 if(!theme)for(int i=-3;i<=3;i++){
  b.b(.376f*i,.529f,-.161f,.269f,.329f,.02f,i%2?ox:cream,wood);
  for(int k=0;k<3;k++)b.b(.376f*i,.858f+.041f*k,-.161f,.318f-.091f*k,.041f,.02f,marine,wood);
 }
 b.text(theme==0?"BRIGHTON":theme==1?"LONDON":"SUSSEX",0,2.005f,-.119f,.362f,snow,1.16f);
 b.text(theme==0?"BY THE SEA":theme==1?"ON THE THAMES":"SOUTH DOWNS",0,.181f,-.135f,.177f,snow,1.09f);
 b.b(0,2.6f,0,4.158f,.072f,.403f,alloy,metal);
 b.b(0,2.553f,-.151f,3.942f,.047f,.071f,cream,lit);
}
static void walls(F a,int level,U band){
 char floorCode[]={'0',char('0'+level),0};
 for(int j=-1;j<=1;j+=2){
  F face=a.sub(0,0,24.46f*j,j<0?2:0);
  bool doors=!level||(level==1&&j<0);
  for(int i=-14;i<14;i++){
   float x=i*5+2.5f;
   if(ab(x)>66)continue;
   int bay=(i+18)%8;
   bool entry=doors&&bay<4;
   float w=4.951f;
   if(entry&&(bay==1||bay==2)){
    w=1.698f;x+=(bay==1?-1.633f:1.633f);
   }
   // Ten load-bearing columns have deep reveals into these modules.
   float start=x-w*.5f,end=x+w*.5f;
   for(int k=-2;k<=2;k++){
    float postX=k?34.f*k:-5.3f*j;
    if(postX>=start-1&&postX<=end+1){
     if(postX<x)start=mx(start,postX+.84f);
     else end=mn(end,postX-.84f);
    }
   }
   if(end-start>1.35f)glazing(face.sub((start+end)*.5f,0,0),end-start,band,!entry);
  }
  for(int k=-2;k<=2;k++)
   wrap(face.sub(k?k*34.f:-5.3f*j,0,-1.429f),band,floorCode);
  if(doors)for(int k=-1;k<=1;k++)
   doorway(face.sub(k*40.f,0,-.465f),level?"BOARDING":j<0?"WAY OUT":"CHECK IN",band);
  // Return elevations have their own wider doors and lower spandrels.
  F end=a.sub(j*68.951f,0,0,j>0?1:3);
  for(int k=-1;k<=1;k+=2){
   for(int p=0;p<4;p++){
    F paneBay=end.sub(k*(6.69f+p*4.4f),0,0);
    glazing(paneBay,4.328f,band,false);
    if(p==2||p==0)poster(paneBay.sub(0,.419f,-.301f),(level+p/2+(k>0))%3);
   }
  }
 }
}

static void bridge(F a,U band){
 // Existing glazed walkways run 25.35 to 53.85 metres from the building
 // centre. The side openings in the enlarged end pod are kept unobstructed.
 for(int k=0;k<7;k++){
  F b=a.sub(0,0,-(28.218f+k*3.833f));
  b.b(0,0,0,4.498f,.018f,3.803f,k%2?0x39586b:0x45667c,0);
  for(int j=-1;j<=1;j+=2){
   b.b(j*1.648f,.018f,0,.119f,.011f,3.803f,saffron,metal);
   b.b(j*1.793f,.018f,0,.052f,.011f,3.803f,snow,metal);
   b.b(j*2.332f,0,0,.166f,.185f,3.833f,seam,metal);
   b.b(j*2.375f,.185f,0,.114f,.594f,3.833f,alloy,metal);
   b.b(j*2.32f,.779f,0,.222f,.075f,3.833f,honey,wood);
   b.b(j*2.38f,2.662f,0,.132f,.212f,3.833f,band,metal);
   for(int i=-2;i<=2;i++)b.b(j*2.408f,1.52f,i*.681f,.038f,.094f,.341f,snow,metal);
   b.b(j*1.346f,3.11f,0,1.963f,.17f,3.799f,mist,metal);
   for(int i=0;i<4;i++)b.b(j*(.479f+i*.468f),3.054f,0,.077f,.056f,3.773f,alloy,metal);
   b.b(j*2.191f,3.016f,0,.151f,.094f,3.759f,ice,lit);
  }
  b.b(0,2.906f,1.866f,4.655f,.106f,.141f,zinc,metal);
 }
 F end=a.sub(0,0,-57.773f,2);
 for(int j=-1;j<=1;j+=2)end.b(j*2.51f,3.302f,0,.088f,.078f,.129f,zinc,metal);
 end.b(0,2.44f,0,6.22f,.862f,.212f,marine,metal);
 end.text("LONDON GATWICK",0,2.636f,-.124f,.39f,snow,1);
 for(int j=-1;j<=1;j+=2){
  end.b(j*2.863f,0,0,.225f,2.44f,.222f,alloy,metal);
  end.b(j*1.492f,.925f,0,2.514f,.148f,.174f,band,metal);
 }
}

// Light boxes over the working gates and reclaim belts. Route and status
// repeat the nearby departure board, including its two sets of destinations.
static void lightbox(F b,float y,float width,const char* title,const char* small,U band){
 b.b(0,y,0,width,.946f,.207f,seam,metal);
 b.b(0,y+.316f,-.121f,width-.07f,.593f,.035f,band,metal);
 b.text(title,0,y+.414f,-.157f,mn(.377f,width/(.88f*strlen(title))),snow,1);
 b.text(small,0,y+.065f,-.124f,.194f,saffron,1);
 for(int j=-1;j<=1;j+=2){
  b.b(j*(width*.5f-.272f),y+.946f,0,.071f,4.56f-y-.946f,.077f,zinc,metal);
  b.b(j*(width*.5f-.19f),y+.139f,-.146f,.106f,.106f,.064f,pool,lit);
 }
 b.b(0,y-.049f,0,width,.049f,.342f,alloy,metal);
 b.b(0,y-.082f,0,width-.257f,.033f,.137f,ice,lit);
}
static void gate(F a,int i,bool east,U band){
 constexpr const char* close[]={"DUBLIN","PARIS","MADRID","ROME"};
 constexpr const char* far[]={"LISBON","TENERIFE","ATHENS","TORONTO"};
 constexpr const char* state[]={"1105  BOARDING","1121  GO TO GATE","1137  ON TIME","1148  WAIT"};
 lightbox(a.sub(0,0,.276f),3.243f,5.693f,east?far[i]:close[i],state[i],band);
 // Slatted low back behind the reader, plus a cabin bag sizing frame.
 a.b(0,0,1.067f,2.383f,.151f,.299f,zinc,metal);
 a.b(0,.151f,1.067f,2.363f,.904f,.249f,band,metal);
 for(int j=-9;j<=9;j++)a.b(j*.12f,.151f,.918f,.057f,.904f,.049f,honey,wood);
 a.b(0,1.055f,1.067f,2.425f,.063f,.358f,maple,wood);
 F rack=a.sub(-2.446f,0,.041f);
 rack.b(0,0,0,.681f,.065f,.433f,zinc,metal);
 for(int j=-1;j<=1;j+=2){
  rack.b(j*.302f,.065f,.161f,.048f,1.331f,.048f,alloy,metal);
  rack.b(j*.302f,.065f,-.161f,.048f,.624f,.048f,alloy,metal);
  rack.b(j*.302f,.689f,-.024f,.051f,.044f,.322f,saffron,metal);
  rack.b(0,.309f,j*.161f,.556f,.047f,.047f,alloy,metal);
 }
 rack.b(0,.965f,.115f,.704f,.418f,.047f,band,metal);
 rack.text("CABIN",0,1.201f,.074f,.107f,snow,1);
 rack.text("BAGS",0,1.026f,.074f,.107f,saffron,1);
}

// Planter troughs divide the window seats from the through route. Layered
// leaves, powder-coated liners, sill lighting and alternating oak fins.
static void trough(F a,U band,int seed){
 a.b(0,0,0,3.61f,.13f,.651f,seam,metal);
 a.b(0,.13f,0,3.771f,.542f,.763f,band,metal);
 a.b(0,.672f,0,3.831f,.064f,.826f,maple,wood);
 a.b(0,.736f,0,3.622f,.039f,.651f,soil,wood);
 for(int j=-1;j<=1;j+=2){
  a.b(0,.594f,j*.397f,3.722f,.043f,.031f,cream,lit);
  for(int p=-14;p<=14;p++)a.b(p*.128f,.139f,j*.422f,.067f,.446f,.081f,p%3?oak:honey,wood);
 }
 for(int i=0;i<13;i++){
  float x=(i-6)*.271f,h=.279f+(hash(seed+i)%14)*.039f;
  for(int j=-1;j<=1;j++){
   U colour=tint(j==0?0x4b824d:0x285a43,(i*7+seed)%27);
   a.b(x+j*.065f,.775f,j*.197f,.219f,h*(j?.65f:1),.179f,colour,leaf);
  }
  if(i%4==0)a.b(x,.775f+h,0,.175f,.116f,.155f,seed%2?cream:0xd27661,leaf);
 }
}

// Window work bench with upholstered stools, twin sockets, individual
// task lights, folders and a laptop with a physical keyboard.
static void bench(F a,U c,int seed){
 a.b(0,.969f,0,5.653f,.087f,.791f,honey,wood);
 a.b(0,1.056f,.351f,5.653f,.189f,.079f,c,metal);
 for(int i=-2;i<=2;i++){
  F b=a.sub(1.114f*i,0,0);
  if(!(i%2))b.b(0,0,0,.107f,.969f,.708f,seam,metal);
  b.b(0,1.103f,.293f,.238f,.09f,.037f,snow,metal);
  for(int j=-1;j<=1;j+=2)b.b(j*.061f,1.137f,.266f,.052f,.028f,.018f,seam,metal);
  b.b(0,0,-.799f,.402f,.046f,.402f,zinc,metal);
  b.b(0,.046f,-.799f,.086f,.593f,.086f,seam,metal);
  b.b(0,.639f,-.799f,.459f,.116f,.42f,c,wood);
  b.b(0,.755f,-.975f,.452f,.168f,.068f,c,wood);
  if((i+seed)%3==0){
   b.b(0,1.056f,-.017f,.421f,.023f,.299f,alloy,metal);
   b.b(0,1.079f,.117f,.421f,.272f,.027f,seam,metal);
   b.b(0,1.094f,.095f,.397f,.241f,.017f,0x5689ad,lit);
   for(int k=0;k<5;k++)b.b(0,1.079f,.077f-k*.028f,.377f,.005f,.018f,seam,metal);
  }else if(i%2){
   b.b(.127f,1.056f,.024f,.225f,.036f,.289f,snow,wood);
   b.b(.127f,1.092f,.024f,.229f,.009f,.293f,c,wood);
   b.b(-.205f,1.056f,.044f,.102f,.035f,.105f,porcelain,wood);
   b.b(-.205f,1.155f,.044f,.102f,.037f,.105f,porcelain,wood);
   b.b(-.205f,1.192f,.044f,.117f,.023f,.12f,seam,metal);
   b.b(-.205f,1.091f,.044f,.106f,.064f,.109f,honey,wood);
  }
  if(i%2==0){
   b.b(.362f,1.056f,.202f,.041f,.554f,.044f,zinc,metal);
   b.b(.362f,1.61f,.044f,.112f,.067f,.426f,c,metal);
   b.b(.362f,1.58f,-.02f,.089f,.03f,.268f,cream,lit);
  }
 }
}

// Tri-stream recycling station and bottle filler for the two public ends.
static void water(F f,U c){
 f.b(0,0,0,2.94f,.089f,.559f,seam,metal);
 f.b(0,.089f,0,2.886f,1.11f,.515f,alloy,metal);
 f.b(0,1.199f,0,2.944f,.057f,.563f,seam,metal);
 constexpr const char* labels[]={"PAPER","CANS","WASTE"};
 for(int i=0;i<3;i++){
  F p=f.sub(-1.079f+.713f*i,0,0);
  p.b(0,.112f,-.272f,.679f,1.069f,.029f,i==0?pool:i==1?marine:zinc,metal);
  p.b(0,.854f,-.309f,.466f,.185f,.046f,ink,metal);
  p.text(labels[i],0,.584f,-.306f,.116f,snow,1);
 }
 F tap=f.sub(1.061f,0,0);
 tap.b(0,.141f,-.277f,.694f,.994f,.039f,c,metal);
 tap.b(0,1.256f,.175f,.73f,.692f,.137f,c,metal);
 tap.b(0,1.948f,0,.73f,.107f,.509f,c,metal);
 tap.b(0,1.83f,-.056f,.093f,.118f,.096f,alloy,metal);
 tap.b(0,1.256f,-.083f,.434f,.026f,.287f,zinc,metal);
 tap.text("REFILL",0,1.582f,.089f,.115f,snow,.96f);
}

// A separate food-market canopy over each source serving line. Pendant
// heights clear the customers and serving hatch, even on the centre aisle.
static void canopy(F b,int k,U c){
 constexpr const char* names[]={"BAKERY","DELI","HOT FOOD","GRILL","TEA ROOM"};
 b.b(0,3.561f,0,5.79f,.137f,2.992f,seam,metal);
 for(int j=-1;j<=1;j+=2){
  for(int i=-1;i<=1;i+=2)b.b(2.48f*i,3.698f,j*.803f,.06f,.862f,.06f,zinc,metal);
  F face=b.sub(0,0,1.48f*j,j>0?2:0);
  face.b(0,3.08f,0,5.79f,.481f,.144f,c,metal);
  face.text(names[k],0,3.158f,-.091f,.296f,cream,1.19f);
  face.b(0,3.036f,0,5.81f,.044f,.203f,maple,wood);
 }
 for(int i=-11;i<=11;i++)b.b(i*.246f,3.439f,0,.115f,.122f,2.804f,i%3?honey:oak,wood);
 for(int i=-1;i<=1;i++){
  F p=b.sub(1.722f*i,0,0);
  p.b(0,2.896f,0,.047f,.543f,.048f,seam,metal);
  p.b(0,2.789f,0,.298f,.107f,.298f,brass,metal);
  p.b(0,2.694f,0,.478f,.095f,.478f,c,metal);
  p.b(0,2.642f,0,.411f,.052f,.411f,cream,lit);
 }
}

static void fit(F a,int l,bool east,U c){
 for(int j=-1;j<=1;j+=2){
  for(int k=-1;k<=1;k+=2){
   F side=a.sub(0,0,k*22.159f,k<0?2:0);
   trough(side.sub(25.22f*j,0,0),c,7+j+k+l);
   if(l||j*k<0)bench(side.sub(46.91f*j,0,0),c,5+l+j);
   if(l==2)bench(side.sub(58.11f*j,0,0),c,8+j);
   if(!l&&j==1)lightbox(a.sub(62,0,k*11.65f,1),2.845f,4.991f,k<0?"BELT 1":"BELT 2","BAGGAGE RECLAIM",c);
  }
  water(a.sub(j*66.87f,0,6.96f,j>0?1:3),c);
  if(l==1){
   trough(a.sub(21.125f*j,0,12.771f,1),c,8+j);
   bench(a.sub(j*13.776f,0,14.54f,1),c,7+j);
  }
  if(!l){
   // Tie the two check-in banks together with overhead zone directories.
   lightbox(a.sub(j*39.83f,0,-10.162f),2.906f,6.504f,j<0?"CHECK IN A":"CHECK IN B","BAG DROP",c);
   lightbox(a.sub(j*20,0,13.355f,2),2.947f,5.193f,"ARRIVALS","MEETING POINT",c);
  }
  if(l==2){
   trough(a.sub(j*20.39f,0,-7.759f),c,14+j);
   trough(a.sub(j*41.29f,0,8.284f),c,19+j);
   lightbox(a.sub(j*19.994f,0,5.785f),3.015f,4.413f,"WORK BAR","POWER POINTS",c);
   bench(a.sub(j*19.994f,0,5.785f),c,4+j);
   for(int k=0;k<3;k++)if(j<0||k>0){
    float x=(k*20.f+10.f);
    if(j>0)x=-x;
    canopy(a.sub(x-.487f,0,13.45f*j),k+(j>0?2:0),k%2?teal:c);
   }
  }
 }
 if(l==1){
  constexpr float gates[]={-32,-15,15,32};
  for(int i=0;i<4;i++)gate(a.sub(gates[i],0,-20.784f,2),i,east,c);
  for(int i=-1;i<=1;i++)bridge(a.sub(i*40.f,0,0),c);
 }
}

// The building at 315,3720 has a check-in hall and four levels of twin
// guest wings. Keep the centre corridor and its stair slot open throughout.
static void guest(F a,int side,int n,int level){
 U c=(level+n)%2?marine:pool;
 F plate=a.sub(3.027f*side,0,21.626f-6.95f*n,side>0?1:3);
 char code[]={char('0'+level),char('0'+(n*2+(side>0)+1)/10),char('0'+(n*2+(side>0)+1)%10),0};
 plate.b(0,1.395f,0,.711f,.429f,.149f,c,metal);
 plate.text(code,0,1.505f,-.094f,.194f,snow,1.06f);
 // Pair of reading lights and a padded headboard behind the source pillow.
 F b=a.sub(side*11.876f,0,19.45f-6.95f*n,side>0?1:3);
 b.b(0,0,0,3.247f,1.586f,.115f,oak,wood);
 for(int i=-2;i<=2;i++)b.b(i*.627f,.902f,-.096f,.609f,.562f,.077f,c,wood);
 for(int i=-1;i<=1;i+=2){
  b.b(i*1.201f,1.586f,0,.057f,.417f,.068f,brass,metal);
  b.b(i*1.201f,1.944f,-.182f,.204f,.162f,.295f,cream,lit);
 }
 // Window drapes and an inset landscape over the luggage bench.
 F wall=a.sub(side*18.108f,0,20.85f-6.95f*n,side>0?1:3);
 wall.b(0,2.704f,0,6.192f,.186f,.307f,oak,wood);
 for(int i=-1;i<=1;i+=2)for(int k=0;k<6;k++)
  wall.b(i*(2.07f+.188f*k),.145f,k%2?.059f:-.059f,.182f,2.559f,.176f,k%2?mist:alloy,wood);
 F d=a.sub(side*6.147f,0,17.982f-6.95f*n,2);
 d.b(0,0,0,2.608f,.394f,.716f,c,wood);
 for(int k=-5;k<=5;k++)d.b(k*.234f,.394f,0,.184f,.065f,.722f,maple,wood);
 d.b(0,1.055f,.264f,2.607f,1.338f,.097f,walnut,wood);
 d.b(0,1.112f,.202f,2.479f,1.224f,.027f,0x9fc7d4,metal);
 d.b(.627f,1.817f,.172f,.346f,.335f,.033f,0xffdc88,metal);
 for(int i=-10;i<=10;i++)
  d.b(i*.116f,1.12f,.143f,.116f,.427f+.146f*sinf((i+n)*.514f),.024f,c,metal);
}

static void transfer(){
 for(int l=0;l<5;l++){
  F a={{315,.24f+l*3.76f,3720},1,0,U(31800+l),512};
  for(int j=-1;j<=1;j+=2){
   if(l)for(int i=0;i<7;i++)guest(a,j,i,l);
   else{
    bench(a.sub(j*12.63f,0,19.672f),pool,5+j);
    trough(a.sub(j*12.19f,0,3.196f),marine,11+j);
    water(a.sub(j*17.502f,0,-10.174f,j>0?1:3),pool);
    F wall=a.sub(j*18.118f,.097f,6.17f,j>0?1:3);
    poster(wall,j>0?0:1);
   }
  }
  if(!l){
   F b=a.sub(0,0,7.43f);
   b.b(0,0,0,12.817f,3.52f,.164f,marine,wood);
   for(int k=-29;k<=29;k++)b.b(k*.214f,0,-.126f,.112f,3.52f,.088f,k%3?oak:honey,wood);
   b.b(0,2.143f,-.255f,7.818f,1.077f,.17f,marine,metal);
   b.text("GATWICK HOTEL",0,2.398f,-.359f,.497f,snow,1.13f);
   b.b(0,2.144f,-.359f,7.818f,.056f,.038f,cream,lit);
  }
 }
}

// Deep workshop roof lattice and inspection lamps. No columns or equipment
// in the centre of the aircraft path. The sixth hangar has a shorter span.
static void shed(F a,bool wide){
 float x=wide?45.95f:37.831f,step=wide?7.779f:9.624f;
 for(int k=-3;k<=3;k++){
  F b=a.sub(0,0,k*step);
  for(int j=-1;j<=1;j+=2){
   b.b(j*x*.5f,10.138f,0,x,.195f,.354f,seam,metal);
   b.b(j*(x-2.1f),11.397f,0,.229f,.373f,.236f,alloy,metal);
   b.b(j*x*.5f,11.104f,0,x,.293f,.379f,zinc,metal);
   for(int v=0;v<9;v++){
    float p=j*(v+.5f)*x/9;
    b.b(p,10.333f,0,.148f,.771f,.161f,alloy,metal);
    if(v%3==1){
     b.b(p,9.966f,0,2.14f,.172f,.506f,zinc,metal);
     b.b(p,9.91f,0,1.94f,.056f,.398f,ice,lit);
    }
   }
  }
 }
}

static void connected(Survey& s){
 // Suspended ceiling grid and acoustic panels over the guest wings and
 // adjacent staff rooms, sized to each building's original floor planes.
 auto grid=[&](F a,int nx,int nz,float w,float d,float h,bool skipWell){
  Finish ceilingMask(s,a,h-.239f,h);
  for(int i=-nx;i<nx;i++)for(int k=-nz;k<nz;k++){
   float x=(i+.5f)*w,z=(k+.5f)*d;
   if(skipWell&&ab(x)<w&&z<-9.4f&&z>-22.4f)continue;
   if(!skipWell&&ab(x)<7.f&&z>0&&z<8.f)continue;
   ceilingMask.strip(x,h-.081f,z,w-.057f,.081f,d-.057f,(i+k)%2?mist:snow);
   ceilingMask.strip(x,h-.124f,z,w-.081f,.043f,.071f,alloy);
   if((i+2*k)%3==0){
    ceilingMask.strip(x,h-.148f,z+.61f,1.468f,.067f,.446f,zinc);
    ceilingMask.strip(x,h-.182f,z+.61f,1.313f,.034f,.34f,cream,lit);
   }else for(int v=-1;v<=1;v++)
    ceilingMask.strip(x+.631f*v,h-.157f,z-.774f,.092f,.076f,1.424f,k%3?alloy:honey);
  }
 };
 for(int l=0;l<5;l++){
  F a={{315,.24f+l*3.76f,3720},1,0,U(31800+l),512};
  grid(a,5,7,3.673f,3.37f,3.52f,true);
  Finish g(s,a,0,.028f);
  for(int i=-5;i<=5;i++)for(int k=-6;k<=6;k++){
   if(!i&&k<-2&&k>-6)continue;
   float x=i*3.239f,z=k*3.47f;
   g.strip(x,0,z,3.219f,.016f,3.44f,i==0?0x567485:l?0xc2b3a0:0xd5d3c9,0);
   if(!i)for(int j=-1;j<=1;j+=2)g.strip(j*1.437f,.016f,z,.118f,.007f,3.44f,maple);
  }
 }
 for(int i=0;i<7;i++)for(int l=0;l<1+(i==0||i==4);l++){
  F a={{i<3?117.f-210*i:327.f-210*(i-3),.34f+4.4f*l,i<3?3720.f:4260.f},1,0,U(1400+100*i+l),512};
  grid(a,7,7,4.15f,4.13f,4.06f,false);
  Finish g(s,a,0,.049f);
  for(int j=-1;j<=1;j+=2)for(int k=-6;k<=6;k++){
   if(j>0&&k>=-1&&k<=1)continue;
   g.strip(k*4.132f,0,j*2.284f,4.094f,.017f,3.311f,0xa5b5ba,0);
   g.strip(k*4.132f,.017f,j*3.807f,4.094f,.009f,.145f,i%2?marine:pool);
  }
 }
 // Crew tower. Keep the full staircase slot clear up through the control room.
 for(int i=0;i<=6;i++){
  F a={{333,.44f+5.4f*i,3866},1,0,U(500+i),512};
  Finish roof(s,a,4.51f,4.96f);
  for(int k=-2;k<=2;k++){
   roof.strip(k*2.112f,4.827f,-1.833f,2.06f,.133f,6.361f,mist);
   for(int j=-1;j<=1;j+=2)
    roof.strip(k*2.112f+j*.672f,4.721f,-1.833f,.131f,.106f,5.87f,j<0?alloy:ice,j<0?metal:lit);
  }
 }
 for(int i=0;i<6;i++){
  F a={{i==5?-224.f:304.f-i*148,.23f,i==5?3807.f:4171.f},1,0,U((i==5?13:7+i)*100),512};
  Finish g(s,a,0,.039f);
  for(int j=-1;j<=1;j+=2)for(int k=-6;k<=6;k++){
   g.strip(j*19.81f,0,k*3.62f,.146f,.021f,3.618f,saffron);
   for(int p=-3;p<=3;p++)g.strip(j*20.304f,0,k*3.62f+p*.511f,.699f,.021f,.235f,p%2?seam:saffron);
  }
 }
 // Painted level and row codes on the actual short-stay car park piers.
 for(int k=0;k<s.n;k++){
  const Box& p=boxes[s.indices[k]];
  if(p.group/100!=317||p.flags!=post||ab(p.s.y-3.5f)>.01f||ab(p.p.x+107)>50||p.p.z<3545||p.p.z>3600)continue;
  int l=p.group%100;
  for(int j=-1;j<=1;j+=2){
   F a={{p.p.x,p.p.y+.131f,p.p.z+j*.556f},j,0,p.group,512};
   char code[]={p.p.x<-107?'A':'B',char('1'+l),0};
   a.b(0,0,0,1.017f,.948f,.079f,l?pool:marine,metal);
   a.text(code,0,.241f,-.058f,.437f,snow,1);
   a.b(0,.049f,-.056f,1.017f,.066f,.032f,saffron,metal);
  }
 }
}
struct View {const char* name;V eye,aim;};
static constexpr View views[]={
 {"terminal-entrance",{0.45f,2.12f,3823.31f},{-7.34f,2.54f,3806.91f}},
 {"terminal-checkin",{-16,2.12f,3813},{-21,2.7f,3805.6f}},
 {"terminal-reclaim",{287,2.14f,3801.8f},{292,2.39f,3812}},
 {"terminal-gates",{245,7.1f,3813},{244,7.55f,3820.78f}},
 {"terminal-bridge",{-40.87f,7.11f,3842},{-39.62f,7.15f,3820}},
 {"terminal-lounge",{232,7.16f,3797},{246,7.38f,3786}},
 {"terminal-market",{30,12.12f,3801},{31.46f,12.33f,3795.7f}},
 {"terminal-hotel",{316.4f,1.87f,3727.2f},{315,2.18f,3714}}
};

static void generate(int count){
 int start=length;
 for(int i=0;i<2;i++){
  U band=i?berry:marine;
  for(int l=0;l<3;l++){
   F a={{i*230.f,.44f+l*5,3800},1,0,U((i?1200:600)+l),512};
   walls(a,l,band);fit(a,l,i,band);
  }
 }
 transfer();
 for(int i=0;i<6;i++){
  F a={{i==5?-224.f:304.f-i*148,.23f,i==5?3807.f:4171.f},1,0,U((i==5?13:7+i)*100),512};
  shed(a,i==5);
 }
 // The new furniture now occupies contiguous rows after the input sample.
 // Include its feet and hanging rods in the finish cut-outs as well.
 Survey s(count+length-start);
 connected(s);
 for(int i=0;i<2;i++){
  U band=i?berry:marine;
  for(int l=0;l<3;l++){
   F a={{i*230.f,.44f+l*5,3800},1,0,U((i?1200:600)+l),512};
   paving(s,a,l,band);ceiling(s,a,l,band,i);
  }
 }
}
}
