// Inside MarineKit::Yard. Physical fittings on the three contemporary
// ships. Keep the walkable levels and survey envelope in the same frame.
void edge(float x,float y,float z,float l,float h,float w,float dz,U colour,U mat=4){
 // Fit the centreline to the edge chord. Keep the physical proxy short
 // enough for the corners to meet on a curved bow.
 if(ab(dz)<.0002f){box(x,y,z,l,h,w,colour,mat);return;}
 float run=__builtin_sqrtf(l*l+dz*dz);
 float span=mn(run+.012f,2*(length[k==3?6:k+6]-ab(x)));
 box(x,y,z,span,h,w,colour,Passage::Rivercraft::yaw(mat,atan2f(-dz,l)));
}
void stay(V a,V b,float gauge,U tint){
 V d=b-a;
 int n=1+int(len(d)/(.178f+gauge));
 d=d/float(n);
 for(int j=0;j<n;j++){
  V p=a+d*(j+.5f);
  box(p.x,p.y-.5f*(ab(d.y)+gauge),p.z,ab(d.x)+gauge,ab(d.y)+gauge,ab(d.z)+gauge,tint,6);
 }
}
void buoy(float x,float y,float z,float r){
 for(int j=0;j<24;j++){
  float a=j*.26179939f;
  box(x+r*cosf(a),y+r*sinf(a)-.053f,z,.117f,.117f,.119f,(j+1)%6<2?white:0xf05926);
 }
}
void dome(float x,float y,float z,float r,U hue){
 box(x,y,z,.89f*r,.44f*r,.89f*r,slate);
 for(int i=-5;i<=5;i++){
  float w=r*__builtin_sqrtf(1-i*i/30.25f);
  for(int j=-4;j<=4;j++){
   float l=2*w*__builtin_sqrtf(1-j*j/20.25f);
   box(x,y+r*(1.25f+i*.175f),z+j*w*.22222f,l,.176f*r,w*.2223f,hue);
  }
 }
}
void cleat(float x,float y,float z){
 box(x,y,z,1.31f,.116f,.68f,grey);
 for(int j=-1;j<=1;j+=2){
  box(x+j*.366f,y+.116f,z,.29f,.43f,.29f,iron);
  box(x+j*.37f,y+.546f,z,.41f,.096f,.36f,ink);
 }
}
void fairHull(int count,float width,float y,U paint){
 // Denser stations in the entrance and run. Retain continuous side
 // plating where the waterline converges into the stem and stern.
 auto breadth=[&](float x){
  float u=clamp((x/count-(k?.627f:.602f))/(k?.373f:.398f),0,1);
  float v=clamp((-x/count-.795f)/.205f,0,1);
  return width*(1-.969f*u*u-(k?.27f:.57f)*v*v*v);
 };
 for(int i=0;i<count*8;){
  int step=(i<count||i>count*6)?1:4;
  float x=i*.25f-count+step*.125f,l=.25f*step;
  i+=step;
  float w=breadth(x),p=clamp((x/count-.63f)/.37f,0,1);
  float a=clamp((-x/count-.81f)/.19f,0,1),lip=mx(a,p);
  float shell=.225f+mx(ab(w-breadth(x+l)),ab(w-breadth(x-l)));
  float aft=breadth(x-l*.5f),fore=breadth(x+l*.5f);
  float outer=mx(aft,fore);
  box(x,-3.34f,0,l,.281f,1.55f*outer,0x913929,Passage::Rivercraft::taper(4,aft,fore));
  box(x,y-.29f,0,l,.29f,outer*2,k?0x586963:teak,Passage::Rivercraft::taper(k?4:6,aft,fore));
  for(int s=-1;s<=1;s+=2){
   float z=s*w,dz=s*(fore-aft);
   box(x,-3.09f,z*.792f,l,1.35f,w*.29f,0x9e4031);
   box(x,-1.74f,z*.91f,l,1.94f,w*.18f,0xa44132);
   edge(x,.2f,s*(w-.5f*shell),l,y-.49f,shell,dz,paint);
   edge(x,.18f,z,l,.217f,.041f,dz,ink);
   // A rising sheer stripe gives the bow its line from a distance.
   float crest=(k?.095f:.264f)*sinf(x*.094f)+p*p*.65f;
   float stripe=k?y-1.35f:1.08f;
   edge(x,stripe+crest,z,l,k?.15f:.36f,.055f,dz,k?ochre:blue);
   if(!k)edge(x,stripe+crest-.25f,z,l,.184f,.05f,dz,0x1ca5ab);
   if(lip>0){
    float h=.94f+.71f*p*p+.21f*a*a;
    edge(x,y-.29f,s*(w-shell*.5f),l,h+.29f,shell,dz,paint);
    edge(x,y+h,z-s*shell*.42f,l,.114f,shell+.056f,dz,k?ochre:white);
   }
  }
  if(i==1||i==count*8){
   box(x,-3.08f,0,l*.92f,3.28f,w*1.81f,red);
   box(x,.2f,0,l*.92f,y+.84f,2*w,paint);
  }
 }
 for(int s=-1;s<=1;s+=2){
  for(int i=0;i<(k?12:56);i++){
   float x=k?-45.f+i*1.56f:-55.f+i*1.84f;
   float z=s*breadth(x),h=k?2.79f:2.62f;
   box(x,h,z,.78f,.59f,.135f,k?cream:0xc2d0d1);
   box(x,h+.067f,z+s*.067f,.63f,.452f,.078f,i%7?ink:0xffefc9,7);
   box(x,h+.13f,z+s*.066f,.72f,.327f,.074f,i%7?ink:0xffefc9,7);
  }
  for(int i=0;i<6;i++){
   float x=(k?41.f:49.f)+1.71f*i;
   box(x,y+.334f,s*breadth(x),.71f,.216f,.176f,ink);
  }
 }
}
// A continuous brow over the bridge windows, paired windscreen wipers,
// bridge wings, searchlights and a ladder up to the signal yard.
void bridgeDetails(float x,float y,float w,float depth){
 float face=x+.5f*depth;
 for(int s=-1;s<=1;s+=2){
  box(x,y+2.79f,s*w,depth+.32f,.11f,.41f,blue);
  box(x,y+.863f,s*w,depth,.085f,.28f,teak,6);
  for(int i=-2;i<=2;i++)
   box(x+.191f*i*depth,y+.98f,s*w,.104f,1.56f,.196f,ink);
  float tip=k?9.61f:11.79f;
  float z=s*(w+tip)*.5f;
  box(face-2.86f,y-.28f,z,5.81f,.28f,tip-w,white);
  box(face-2.86f,y,z,5.81f,.93f,tip-w,white);
  box(face-2.86f,y+.93f,s*(tip-.1f),5.81f,.32f,.16f,sea,5);
  box(face-2.86f,y+1.25f,s*(tip-.1f),5.81f,.079f,.197f,teak,6);
  box(face-.18f,y+.93f,z,.29f,.427f,.31f,slate);
  box(face-.1f,y+1.356f,z,.681f,.55f,.6f,iron);
  box(face+.261f,y+1.41f,z,.071f,.44f,.496f,0xffefc9,7);
  for(int j=0;j<7;j++)box(face-5.5f+.68f*j,y+.315f,s*tip,.46f,.294f,.044f,sea);
  box(x-depth*.49f-.149f,y,s*3.16f,.15f,3.32f,.1f,white);
  box(x-depth*.49f-.149f,y,s*3.79f,.15f,3.32f,.1f,white);
  for(int i=0;i<10;i++)box(x-depth*.49f-.149f,y+.332f*i,s*3.47f,.149f,.057f,.72f,iron);
 }
 box(face+.103f,y+2.63f,0,.388f,.152f,2*w+.25f,blue);
 box(face+.12f,y+1,0,.25f,.1f,2*w+.2f,teak,6);
 for(int j=-4;j<=4;j++){
  float z=j*w*2/9;
  box(face+.047f,y+1.058f,z+.52f,.055f,1.413f,.034f,ink);
  box(face+.061f,y+1.52f,z+.52f,.056f,.049f,.34f,ink);
 }
}
// Nine stations per tender with a rounded orange canopy and davit
// suspension links. The white hull narrows under the rub rail.
void tenders(){
 for(int s=-1;s<=1;s+=2)for(int j=-4;j<=3;j++){
  float x=j*10.f,z=s*10.74f;
  for(int i=-4;i<=4;i++){
   float w=1.04f-.029f*i*i;
   float h=.85f-.024f*i*i;
   box(x+i*.87f,8.51f,z,.87f,.35f,w*1.4f,white);
   box(x+i*.87f,8.86f,z,.87f,.31f,2*w,0xef621d);
   box(x+i*.87f,9.17f,z,.87f,.092f,2*w+.07f,ink);
   box(x+i*.87f,9.262f,z,.87f,h,w*1.74f,0xff7621);
   box(x+i*.87f,9.26f+h,z,.87f,.17f,w*1.44f,0xff9332);
   if(ab(i)<4)box(x+i*.87f,9.51f,z+s*w*.87f,.671f,.324f,.069f,0x233a46);
  }
  for(int b=-1;b<=1;b+=2){
   float a=x+b*2.87f;
   box(a,8.15f,s*9.47f,.21f,3.11f,.27f,white);
   box(a,11.05f,s*10.16f,.27f,.26f,1.73f,white);
   box(a,9.83f,z,.086f,1.22f,.084f,iron);
   box(a,10.85f,z,.32f,.26f,.29f,grey);
  }
 }
}
// Curved aft terraces and forward viewing galleries. Each higher deck
// overhangs only its own setback. Grey-blue glazed fascias return all the
// way around the end rather than leaving a tall square blank wall.
void gallery(int level,int end,float x,float y,float w){
 float nose[]={8.1f,6.8f,7.08f,4.11f};
 float run=nose[level]*(end<0?1.f:.88f);
 float previous=0,step=2*w/32;
 for(int j=0;j<32;j++){
  float z=(j-15.5f)*step,u=z/w;
  float extension=run*__builtin_sqrtf(1-.94f*u*u);
  float delta=j?ab(extension-previous):.69f;
  float a=x+end*extension,b=x+end*extension*.5f;
  if(level)box(b,y-.18f,z,extension,.18f,step,0xc49568,6);
  box(b,y+3.01f,z,extension,.21f,step,white);
  box(a,y,z,.31f+delta,1.09f,step,white);
  box(a,y+1.09f,z,.29f+delta,1.34f,step,0x386276,5);
  box(a,y+2.43f,z,.325f+delta,.58f,step,white);
  box(a+end*.08f,y+2.49f,z,.407f+delta,.12f,step,blue);
  if(j%3==1)box(a,y+1.09f,z,.316f+delta,1.34f,.059f,slate);
  previous=extension;
 }
 for(int s=-1;s<=1;s+=2){
  float a=x+end*run*.18f;
  box(a,y,s*(w-.05f),.36f*run,3.02f,.169f,white);
  box(x,y,s*w*.72f,.092f,3.06f,.17f,white);
  if(level<2){
   seat(x+end*1.72f,y,s*4.36f,end,blue,2.66f);
   box(x+end*3.18f,y,s*4.36f,.17f,.701f,.19f,slate);
   box(x+end*3.18f,y+.70f,s*4.36f,.94f,.09f,1.79f,teak,6);
  }
 }
}
void terrace(){
 box(-3,18.19f,0,90,.21f,21.16f,white);
 // Rounded pool deck and stern safety screen.
 for(int end=-1;end<=1;end+=2){
  float root=end==1?42:-48;
  for(int j=0;j<28;j++){
   float z=(j-13.5f)*.75f,u=z/10.5f;
   float reach=5.36f*__builtin_sqrtf(1-.91f*u*u);
   float x=root+end*reach;
   box(root+end*reach*.5f,18.19f,z,reach,.21f,.75f,white);
   box(x,18.4f,z,.145f,.99f,.751f,0x77acb9,5);
   box(x,19.39f,z,.19f,.081f,.751f,teak,6);
   if(j%3==1)box(x,18.4f,z,.16f,1.04f,.092f,white);
  }
 }
 // Shade sails, striped windbreaks and paired hot tubs either side aft.
 for(int s=-1;s<=1;s+=2){
  float z=s*6.05f;
  for(int j=-6;j<=6;j++){
   float w=3.89f*__builtin_sqrtf(1-j*j/42.25f);
   box(-45.6f+.31f*j,18.4f,z,.31f,.63f,w,cream);
   box(-45.6f+.31f*j,19.03f,z,.31f,.134f,w+.04f,white);
   box(-45.6f+.31f*j,19.164f,z,.31f,.016f,w-.49f,0x4dbcbb,7);
  }
  for(int j=0;j<5;j++){
   float x=12.3f+j*3.49f;
   box(x,18.4f,s*9.94f,.132f,2.63f,.13f,white);
   box(x,18.4f,s*5.42f,.132f,2.31f,.13f,white);
   for(int i=0;i<6;i++)
    box(x,20.68f+.068f*i,s*(5.743f+i*.763f),3.49f,.105f,.766f,(i+j)%4?white:0x51b7b8,6);
  }
  for(int i=0;i<3;i++){
   float x=-37.f+17.f*i;
   box(x,18.4f,s*10.06f,.117f,1.53f,.124f,white);
   buoy(x,19.53f,s*9.966f,.307f);
  }
 }
 // Twin raked exhaust trunks. Elliptical cross sections roll into
 // black grilles with a trio of distinct uptakes under each cowl.
 for(int j=0;j<2;j++){
  float x=j?6:-11;
  for(int q=-6;q<=6;q++){
   float f=__builtin_sqrtf(1-q*q/42.25f);
   box(x,18.4f,q*.52f,9.42f*f,2.19f,.52f,white);
   box(x,20.59f,q*.52f,9.56f*f,.143f,.52f,blue);
  }
  for(int i=0;i<15;i++){
   float a=x-.196f*i,y=20.733f+i*.37f;
   float l=7.16f-i*.139f;
   for(int q=-6;q<=6;q++){
    float u=q/6.5f;
    float w=l*__builtin_sqrtf(1-u*u);
    U colour=i>=12?ink:i>=9?white:i==8?aqua:blue;
    box(a,y,q*.35f,w,.37f,.35f,colour);
   }
  }
  for(int f=-1;f<=1;f++){
   box(x-2.64f,26.28f,f*1.17f,1.51f,.69f,.86f,iron);
   box(x-2.64f,26.97f,f*1.17f,1.34f,.034f,.72f,ink);
  }
  for(int s=-1;s<=1;s+=2)for(int f=-3;f<=3;f++)
   box(x+f*.46f,19.13f,s*3.39f,.293f,.887f,.192f,sea);
 }
 for(int s=-1;s<=1;s+=2){
  dome(37.61f,21.63f,s*5.83f,1.44f,white);
  box(34.93f,21.63f,s*7.69f,.109f,3.48f,.099f,white);
  box(34.93f,25.11f,s*7.69f,.19f,.18f,.19f,0xffefc9,7);
  stay({32,27.04f,0},{34.93f,21.73f,s*7.69f},.05f,grey);
 }
 box(32,25.13f,0,.64f,.55f,.68f,white);
 box(32,25.68f,0,.192f,.31f,5.57f,white);
}

// Deck crane with ladder cages, reeving, paired stays and hanging
// tackle. Keep all lifting gear above the container corner castings.
void freighter(){
 for(int s=-1;s<=1;s+=2){
  float z=s*5.2f;
  for(int j=0;j<5;j++){
   box(45,4+j*.38f,z,2.73f-j*.26f,.38f,2.67f-j*.26f,ochre);
   box(45,4.31f+j*.38f,z,2.74f-j*.26f,.081f,2.69f-j*.26f,ink);
  }
  box(45,14.81f,z,.61f,3.54f,.65f,ochre);
  box(45,18.35f,z,.69f,.24f,.95f,slate);
  box(44.77f,12.28f,s*6.44f,2.21f,.79f,1.43f,ochre);
  box(44.77f,13.07f,s*6.44f,2.21f,1.13f,1.42f,0x42616b,5);
  box(44.77f,14.2f,s*6.44f,2.34f,.144f,1.62f,ochre);
  for(int d=-1;d<=1;d+=2){
   box(45.69f,4.5f,z+d*.26f,.071f,9.98f,.074f,iron);
   stay({45,18.39f,z+d*.36f},{30.97f,14.96f,z+d*.36f},.056f,iron);
   stay({45,18.39f,z+d*.36f},{41.68f,14.96f,z+d*.36f},.069f,iron);
   box(31.14f,12.62f,z+d*.21f,.047f,1.76f,.059f,ink);
   for(int j=0;j<8;j++){
    float a=31.51f+j*1.62f;
    box(a,14.26f,z+d*.45f,1.12f,.59f,.14f,0xd48832);
   }
  }
  for(int j=0;j<25;j++)box(45.68f,5.f+j*.375f,z,.107f,.071f,.63f,iron);
  for(int j=0;j<7;j++){
   float a=-18.5f+j*9.24f;
   box(a,4,s*9.05f,.62f,.37f,.76f,ochre);
   box(a,4.37f,s*9.05f,.48f,.18f,.65f,iron);
  }
  // Recoverable enclosed boat on skids behind the accommodation block.
  for(int i=-5;i<=5;i++){
   float w=2.61f-i*i*.076f;
   box(-52+i*.81f,4.91f,s*5.3f,.812f,.79f,w,0xed6122);
   box(-52+i*.81f,5.70f,s*5.3f,.812f,.108f,w+.08f,ink);
   box(-52+i*.81f,5.808f,s*5.3f,.812f,1.02f-.022f*i*i,w*.79f,0xff832d);
   if(ab(i)<4)box(-52+i*.81f,6.05f,s*(5.3f+w*.39f),.59f,.34f,.064f,ink);
  }
  for(int d=-1;d<=1;d+=2){
   box(-52+d*2.62f,4,s*5.3f,.32f,.92f,2.55f,grey);
   box(-52+d*2.62f,4,s*3.72f,.21f,3.63f,.24f,white);
   box(-52+d*2.62f,7.48f,s*4.61f,.21f,.23f,2.06f,white);
   box(-52+d*2.62f,6.55f,s*5.3f,.063f,.99f,.074f,iron);
  }
  for(int d=0;d<3;d++){
   float y=4+3.4f*d;
   box(-36,y+2.39f,s*7.09f,20,.14f,.18f,blue);
   box(-36,y+3.25f,s*8.15f,21,.115f,.12f,0x326965);
   buoy(-42.87f,y+1.54f,s*7.12f,.29f);
   for(int j=-1;j<=1;j+=2){
    box(-36+j*9.74f,y,s*7.37f,.22f,3.21f,.43f,cream);
    box(-36+j*9.74f,y+2.79f,s*7.42f,.42f,.38f,.78f,cream);
   }
  }
  dome(-32.33f,17.43f,s*5.42f,.825f,white);
  box(-41,18.87f,s*1.14f,1.41f,.68f,1.14f,slate);
  for(int i=0;i<4;i++)box(-41,14.8f+i*.58f,s*2.009f,4.31f,.16f,.07f,white);
  cleat(49,4,s*4.25f);
  cleat(-56.56f,4,s*3.21f);
 }
 box(47.56f,4,0,.26f,8.64f,.24f,white);
 box(47.56f,12.63f,0,.27f,.64f,.25f,0xffefc9,7);
}
void fishing(){
 for(int s=-1;s<=1;s+=2){
  float z=s*2.28f;
  // Tiger stripe rails, handholds, fenders hung from the gunwale
  // and a lifebuoy, plus the forward winch and its drum.
  for(int i=-3;i<=3;i++){
   float x=.37f+i*2.73f;
   box(x,1.08f,s*3.644f,.149f,1.13f,.2f,iron);
   box(x,.61f,s*3.565f,.415f,.91f,.361f,ink);
   box(x,.69f,s*3.581f,.493f,.74f,.324f,slate);
   box(x,.91f,s*3.602f,.501f,.118f,.289f,grey);
  }
  box(3.28f,3.817f,z,8.96f,.093f,.101f,0xf07a28);
  box(3.28f,2.43f,z,8.96f,.09f,.167f,0x17466a);
  box(3.28f,4.11f,s*2.39f,9.53f,.122f,.153f,0x17466a);
  for(int i=0;i<9;i++)box(-1.07f+i*1.1f,4.38f,s*2.054f,.063f,.59f,.064f,white);
  box(3.33f,4.94f,s*2.054f,8.86f,.067f,.061f,white);
  buoy(3.83f,1.986f,s*2.347f,.287f);
  for(int d=-1;d<=1;d+=2){
   box(9.88f,1.45f,s*(.82f+d*.32f),.61f,.79f,.099f,iron);
   box(9.88f,2.21f,s*(.82f+d*.32f),.62f,.14f,.156f,ochre);
  }
  box(9.88f,1.74f,s*.82f,.57f,.52f,.64f,grey);
  for(int j=-2;j<=2;j++)box(9.88f,1.86f,s*.82f+.10f*j,.614f,.316f,.043f,teak,6);
  for(int i=0;i<4;i++){
   box(.18f,5.29f+i*.122f,s*1.82f,.44f,.051f,.049f,iron);
  }
  // Roof spotlights and brass horns.
  box(7.07f,4.39f,s*1.09f,.12f,.229f,.17f,grey);
  box(7.15f,4.61f,s*1.09f,.51f,.34f,.41f,blue);
  box(7.416f,4.64f,s*1.09f,.05f,.282f,.32f,0xffefc9,7);
  for(int i=0;i<4;i++)
   box(5.46f+.12f*i,4.52f-.024f*i,s*.69f,.12f,.17f+.048f*i,.159f+.044f*i,brass);
  box(5.52f,4.39f,s*.69f,.119f,.21f,.1f,brass);
 }
 dome(1.46f,4.39f,.05f,.529f,white);
}
