// Inside Actors::MarineKit. SS Meridian, a mail and passenger packet.
// Every plate, spar and fitting goes through Yard, so the helm, deck
// collision, hull cuts and render all see the very same pieces.
struct Meridian : Yard {
 static constexpr U soot=0x1c232c,boot=0x993d32,buff=0xeab05c,bone=0xfff3d7,
   moss=0x24655e,claret=0x792e36,mahog=0x613020,oak=0xb77943,
   lintel=0xd5bd84,pearl=0xffefc9,sky=0x7199a7,bottle=0x285449;
 static float breadth(float x){
  float bow=clamp((x-41)/30,0,1),aft=clamp((-x-51)/20,0,1);
  return 11.88f-11.39f*bow*bow-9.69f*aft*aft*aft;
 }
 void line(V a,V b,float gauge,U paint){
  int n=1+int(len(b-a)/.29f);
  V d=(b-a)/float(n);
  for(int j=0;j<n;j++){
   V p=a+d*(j+.5f);
   box(p.x,p.y-.5f*(ab(d.y)+gauge),p.z,ab(d.x)+gauge,ab(d.y)+gauge,ab(d.z)+gauge,paint,6);
  }
 }
 void port(float x,float y,float z,int s,U c){
  // Stepped bronze bezel, inset lens and weather eyebrow.
  box(x,y-.213f,z,.61f,.426f,.074f,brass);
  box(x,y-.30f,z,.425f,.60f,.076f,brass);
  box(x,y-.17f,z+s*.046f,.47f,.34f,.042f,c,7);
  box(x,y-.23f,z+s*.047f,.335f,.46f,.045f,c,7);
  box(x,y+.293f,z,.52f,.055f,.18f,soot);
 }
 void plates(){
  // Straight waist, fine entry and rounded counter. Carry each shell
  // strake inward to the adjacent station so no daylight opens at a chine.
  for(int i=-142;i<142;i++){
   float x=.5f*i+.25f,w=breadth(x);
   float join=mx(ab(w-breadth(x-.5f)),ab(w-breadth(x+.5f)));
   float aft=breadth(x-.25f),fore=breadth(x+.25f),outer=mx(aft,fore);
   box(x,-3.36f,0,.50f,.30f,outer*1.53f,boot,Passage::Rivercraft::taper(4,aft,fore));
   box(x,4.50f,0,.50f,.30f,2*outer,teak,Passage::Rivercraft::taper(6,aft,fore));
   for(int s=-1;s<=1;s+=2){
    float skin=.29f+join;
    box(x,-3.09f,s*.795f*w,.50f,1.19f,.30f*w,boot);
    box(x,-1.90f,s*.916f*w,.50f,2.08f,.168f*w,boot);
    edge(x,.18f,s*(w-skin*.50f),.50f,4.32f,skin,s*(fore-aft),soot);
    edge(x,.17f,s*w,.50f,.20f,.042f,s*(fore-aft),boot);
    if(x< -54||x>42){
     float sheer=.77f+clamp((x-47)*.038f,0,.86f);
     edge(x,4.8f,s*(w-skin*.5f),.5f,sheer,skin,s*(fore-aft),soot);
     edge(x,4.8f+sheer,s*(w-.1f),.5f,.117f,.26f,s*(fore-aft),oak,6);
     edge(x,4.55f,s*w,.5f,.104f,.075f,s*(fore-aft),brass);
    }else{
     box(x,4.52f,s*w,.5f,.106f,.09f,brass);
     box(x,4.8f,s*(w-.12f),.5f,3.19f,.24f,soot);
     box(x,7.89f,s*w,.5f,.105f,.09f,brass);
     if(s>0)box(x,7.99f,0,.5f,.21f,w*2,bone,6);
    }
   }
   if(i==-142||i==141)box(x,-3.11f,0,.32f,8.68f,1.84f*w,soot);
  }
  for(int s=-1;s<=1;s+=2)for(int j=0;j<8;j++)for(int i=-1;i<=1;i+=2){
   float x=packetPlan[0].centre(j)+i*2.65f;
   port(x,6.49f,s*(breadth(x)+.012f),s,sky);
   port(x,6.49f,s*(breadth(x)-.245f),-s,glass);
  }
 }
 void stack(float x){
  box(x,15,0,7.56f,1.7f,6.12f,bone);
  box(x,16.7f,0,7.73f,.19f,6.3f,oak,6);
  for(int s=-1;s<=1;s+=2){
   for(int j=-4;j<=4;j++)
    box(x+j*.72f,15.5f,s*3.07f,.45f,.78f,.071f,ink);
   float a=x+2.63f,z=s*3.67f;
   box(a,15,z,.73f,1.7f,.78f,bone);
   box(a,16.7f,z,.75f,.61f,1.01f,bone);
   box(a+.28f,17.31f,z,1.31f,.63f,1.37f,bone);
   box(a+.61f,16.85f,z,.73f,.47f,1.26f,bone);
   box(a+.967f,16.91f,z,.056f,.94f,1.15f,red);
   box(a+1.002f,17.03f,z,.033f,.71f,.94f,claret);
   line({x-3.73f,15,s*5.32f},{x-2.05f,24.16f,s*1.83f},.048f,iron);
   line({x+3.73f,15,s*5.32f},{x+.45f,24.16f,s*1.83f},.048f,iron);
  }
  for(int j=0;j<12;j++){
   float a=x-j*.113f,h=16.89f+j*.85f;
   U paint=j>=9?soot:buff;
   for(int k=-5;k<=5;k++){
    float f=__builtin_sqrtf(1-k*k/30.25f);
    float w=4.9f*f;
    if(j==11&&ab(k)<5){
     float edge=ab(k)+1;
     float inner=2.45f*__builtin_sqrtf(1-edge*edge/30.25f)-.17f;
     for(int s=-1;s<=1;s+=2)box(a+s*(w*.5f+inner)*.5f,h,k*.373f,w*.5f-inner,.85f,.373f,paint);
    }else box(a,h,k*.373f,w,.85f,.373f,paint);
    if(j==0||j==8||j==10)
     box(a,h+.019f,k*.376f,w+.081f,.108f,.376f,j==0?ochre:iron);
   }
  }
 }
 void gig(float x,int s,int seq){
  float z=s*8.82f;
  for(int j=-4;j<=4;j++){
   float a=x+j*.838f,w=1.86f-.072f*j*j;
   box(a,15.41f,z,.839f,.26f,w*.73f,oak,6);
   for(int side=-1;side<=1;side+=2){
    box(a,15.66f,z+side*w*.352f,.839f,.46f,w*.29f,bone);
    box(a,16.12f,z+side*w*.469f,.839f,.09f,.14f,walnut,6);
   }
   if(seq%2==0)box(a,16.2f,z,.84f,.17f,w+.16f,0xbca984,6);
   else if(j%2)box(a,15.92f,z,.31f,.094f,w*.85f,teak,6);
  }
  for(int i=-1;i<=1;i+=2){
   float a=x+i*2.74f;
   box(a,15,s*7.43f,.183f,2.76f,.208f,bone);
   box(a,17.65f,s*8.16f,.189f,.214f,1.66f,bone);
   box(a,17.42f,z,.27f,.26f,.211f,brass);
   box(a,15.64f,z,.055f,1.79f,.063f,mahog,6);
   box(a,15,z,.34f,.42f,1.4f,walnut,6);
   box(a,15.39f,z,.34f,.24f,1.1f,oak,6);
  }
 }
 void boatDeck(){
  box(39,14.79f,0,6,.21f,21.85f,teak,6);
  for(int j=0;j<4;j++)stack(-31+18*j);
  for(int s=-1;s<=1;s+=2){
   rail(0,15,s*10.69f,84);
   for(int i=0;i<7;i++)gig(-37.4f+i*10.47f,s,i);
   // Skylights between the exhaust casings. A continuous 1.5 m pass
   // remains outside their coamings and inside the davits.
   for(int j=0;j<3;j++){
    if(!j)continue; // Stair landing in place of the aft skylight.
    float x=-22+18*j;
    box(x,15,s*1.46f,5.81f,.57f,2.92f,mahog,6);
    for(int r=0;r<4;r++){
     float z=s*(2.54f-r*.72f);
     box(x,15.57f,z,5.76f,.13f+r*.19f,.72f,sky,5);
     for(int k=-2;k<=2;k++)box(x+1.34f*k,15.57f,z,.105f,.17f+r*.19f,.72f,oak,6);
    }
    for(int i=-1;i<=1;i+=2){
     seat(x+i*1.55f,15,s*3.79f,-i,moss,.86f);
     box(x+i*1.55f,15.54f,s*3.79f,.27f,.088f,.85f,oak,6);
    }
   }
   for(int i=0;i<=8;i++){
    if(s==1)box(-41.82f,15,(i-4)*2.62f,.095f,1.02f,.09f,bone);
    if(i==2)for(int j=1;j<=3;j++)box(-41.82f,15+.326f*j,s*5.34f,.084f,.073f,10.69f,j==3?teak:bone);
   }
  }
 }
 void bridge(){
  // Raised wheelhouse above a chart store with open side passages.
  endFrame(30.6f,15,4.64f,true);
  for(int s=-1;s<=1;s+=2){
   box(36,15,s*4.64f,10.81f,3.19f,.18f,bone);
   box(36,15,s*4.11f,9,.95f,.85f,mahog,6);
   box(36,15.95f,s*4.11f,9,.08f,.9f,oak,6);
   for(int j=-4;j<=4;j++){
    box(36+j,15.09f,s*3.67f,.94f,.78f,.05f,oak,6);
    box(36+j,15.63f,s*3.61f,.23f,.06f,.08f,brass);
    box(36+j,16.03f,s*4.04f,.69f,.035f,.54f,j%2?cream:sky,7);
   }
  }
  box(41.32f,15,0,.16f,3.19f,9.46f,bone);
  box(36,18.19f,0,12.04f,.21f,21.83f,teak,6);
  box(36,21.34f,0,11.54f,.21f,17.31f,bone);
  for(int s=-1;s<=1;s+=2){
   for(int i=-3;i<=3;i++)port(36+1.36f*i,16.47f,s*4.75f,s,sky);
   rail(36,18.4f,s*10.77f,11.86f);
   box(36,18.4f,s*8.11f,10.84f,.98f,.17f,bone);
   box(36,19.38f,s*8.11f,10.84f,1.58f,.1f,glass,5);
   box(36,20.96f,s*8.11f,10.84f,.38f,.17f,oak,6);
   for(int j=-3;j<=3;j++)box(36+j*1.51f,19.38f,s*8.11f,.11f,1.58f,.19f,mahog,6);
   box(30.68f,18.4f,s*4.66f,.17f,2.94f,6.97f,mahog,6);
   box(30.68f,20.71f,s*.59f,.17f,.63f,1.18f,oak,6);
   box(40.72f,21.55f,s*8.18f,.54f,.42f,.35f,s<0?0xff5141:0x58dfaa,lamp);
   box(36,21.23f,s*2.61f,1.98f,.11f,.35f,pearl,7);
   // Engine-order telegraphs.
   float z=s*2.29f;
   box(38.54f,18.4f,z,.43f,.24f,.54f,mahog,6);
   box(38.54f,18.64f,z,.21f,.69f,.21f,brass);
   box(38.54f,19.33f,z,.32f,.65f,.63f,brass);
   box(38.37f,19.38f,z,.038f,.54f,.54f,bone);
   for(int i=0;i<9;i++){
    float a=.39269908f*i;
    box(38.34f,19.61f+.199f*sinf(a),z+.2f*cosf(a),.033f,.048f,.044f,ink);
   }
   box(38.32f,19.63f,z,.055f,.36f,.037f,iron);
   box(38.32f,19.99f,z,.078f,.11f,.095f,red);
   // Chart table. Keep the centre clear for the helm camera.
   box(34.37f,18.4f,s*5.68f,2.77f,.96f,2.14f,walnut,6);
   box(34.37f,19.36f,s*5.68f,2.9f,.13f,2.32f,oak,6);
   box(34.37f,19.49f,s*5.68f,2.09f,.018f,1.55f,cream,7);
   for(int i=-2;i<=2;i++)box(34.37f,19.507f,s*5.68f+i*.29f,2.06f,.011f,.017f,sea,7);
   for(int j=-2;j<=2;j++)box(34.37f+j*.37f,19.516f,s*5.68f,.018f,.013f,1.52f,sea,7);
  }
  box(41.31f,18.4f,0,.22f,1.03f,16.36f,bone);
  box(41.31f,19.43f,0,.29f,.09f,16.36f,oak,6);
  box(41.31f,20.99f,0,.21f,.35f,16.36f,mahog,6);
  for(int j=-5;j<=5;j++){
   box(41.31f,19.52f,j*1.47f,.09f,1.47f,1.47f,glass,5);
   box(41.31f,19.52f,(j+.5f)*1.47f,.18f,1.47f,.095f,oak,6);
  }
  // Eight-spoke ship's wheel with projecting grips.
  box(38.69f,18.4f,0,.43f,1.04f,.39f,mahog,6);
  box(38.45f,19.28f,0,.46f,.25f,.25f,brass);
  for(int j=0;j<40;j++){
   float a=j*.15707963f,u=sinf(a),v=cosf(a);
   box(38.23f,19.33f+u*.473f,v*.473f,.108f,.101f,.102f,oak,6);
   if(j%5==0)for(int n=1;n<=6;n++)
    box(38.23f,19.34f+u*.102f*n,v*.102f*n,.083f,.111f,.111f,n==5?brass:mahog,6);
  }
 }
 void spars(int s){
  float x=s>0?54.f:-58.f;
  box(x,4.8f,0,.52f,10.48f,.52f,oak,6);
  box(x,15.28f,0,.335f,7.16f,.335f,oak,6);
  box(x,22.44f,0,.185f,6.21f,.185f,bone);
  box(x,28.65f,0,.21f,.26f,.21f,pearl,7);
  box(x,14.53f,0,1.67f,.84f,1.59f,mahog,6);
  box(x,15.37f,0,1.84f,.13f,1.76f,bone);
  box(x,19.7f,0,.22f,.24f,9.44f,oak,6);
  box(x,22.32f,0,.209f,.16f,6.86f,oak,6);
  for(int side=-1;side<=1;side+=2){
   line({x,19.72f,side*4.6f},{x,22.43f,0},.055f,walnut);
   line({x,22.43f,side*3.28f},{x,26.52f,0},.055f,walnut);
   line({x,18.74f,0},{x-s*5.f,4.89f,side*9.84f},.058f,iron);
   line({x,26.4f,0},{x,19.7f,side*4.55f},.042f,iron);
   // Windlass, warping drums, capstan and paired mooring bitts.
   float a=x+3.42f*s,z=side*4.67f;
   box(a,4.8f,z,3.81f,.34f,3.29f,slate);
   for(int k=-2;k<=2;k++){
    float radius=k%2?.55f:.77f;
    box(a,5.14f,z+k*.5f,radius*2,radius*2,.51f,k%2?walnut:iron);
   }
   box(a,5.66f,z,.45f,.46f,3.36f,brass);
   for(int k=-1;k<=1;k+=2){
    box(a+k*.77f,4.8f,side*7.29f,.53f,.72f,.55f,soot);
    box(a+k*.77f,5.52f,side*7.29f,.73f,.13f,.75f,iron);
   }
  }
  line({x,26.42f,0},{s*68.f,5.39f,0},.068f,iron);
  if(s<0){
   box(x-1.36f,25.29f,0,2.71f,1.71f,.086f,claret,6);
   box(x-1.36f,25.95f,0,2.74f,.37f,.098f,bone,6);
   box(x-.96f,25.28f,0,.36f,1.73f,.108f,bone,6);
  }
 }
 void name(int s){
  // Raised cast lettering on the black waist. Mirror the advance on
  // the opposite side, keeping each letter readable from its quay.
  constexpr int word[8][5]={{17,27,21,17,17},{31,16,30,16,31},{30,17,30,18,17},
    {31,4,4,4,31},{30,17,17,17,30},{31,4,4,4,31},{14,17,31,17,17},{17,25,21,19,17}};
  for(int j=0;j<8;j++)for(int r=0;r<5;r++)for(int k=0;k<5;k++)
   if(word[j][r]&(16>>k))
    box(35+s*(6*j+k-23)*.177f,1.91f-.176f*r,s*11.899f,.18f,.18f,.065f,bone,7);
 }
 void fit(){
  plates();
  passengerDecks(true);
  boatDeck();bridge();
  for(int s=-1;s<=1;s+=2){spars(s);name(s);}
 }
};
