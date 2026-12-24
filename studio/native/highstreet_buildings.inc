// Window reveals, stop ends, sash rails and blinds are real parts. Open
// sashes have a clear lower opening all the way through the wall.
static void sash(F f,float w,float h,U trim,int state,bool bay=false){
 bool raised=(state%7==2);
 f.b(0,raised?h*.375f:0,.153f,w,raised?h*.625f:h,.058f,glass,pane);
 for(int j=-1;j<=1;j+=2)f.b(j*(w*.5f-.036f),0,.089f,.076f,h,.125f,trim,wood);
 f.b(0,h-.054f,.09f,w,.055f,.133f,trim,wood);
 f.b(0,raised?h*.375f:0,.083f,w,.064f,.122f,trim,wood);
 float crossbar=h*(state%3==0?.68f:.519f);
 f.b(0,crossbar,.058f,w,.062f,.113f,trim,wood);
 int count=w>2.2f?3:state%4==1?1:2;
 for(int i=1;i<count;i++){
  f.b((float(i)/count-.5f)*w,raised?h*.38f:0,.073f,.057f,raised?h*.62f:h,.097f,trim,wood);
 }
 if(state%5==1){
  int slats=4+state%9;
  for(int i=0;i<slats;i++)f.b(0,h-.092f*(i+1),.22f,w-.07f,.069f,.039f,stone,wood);
 }else if(state%5==3){
  for(int j=-1;j<=1;j+=2)f.b(j*w*.376f,.013f,.25f,w*.24f,h-.013f,.069f,accent(state+11),wood);
 }else if(state%6==0&&!bay){
  f.b(0,-.142f,-.199f,w*.857f,.195f,.247f,teal,wood);
  for(int i=0;i<6;i++){
   f.b(w*.124f*(i-2.5f),.05f,-.184f,.164f,.166f,.217f,0x486337,leaf);
   f.b(w*.124f*(i-2.5f),.19f,-.19f,.114f,.09f,.117f,i%2?cream:ox,wood);
  }
 }
}
static void window(F f,float w,float low,float h,float wall,U brickColor,U trim,int seed,bool bay,bool rear=false){
 float d=bay?-.64f:.0f;
 f.b(0,0,.16f,w,low,.32f,brickColor,brick);
 f.b(0,low+h,.16f,w,wall-h-low,.32f,tint(brickColor,5),brick);
 sash(f.sub(0,low,d),w,h,trim,seed,bay);
 if(bay){
  f.b(0,.02f,-.316f,w+.163f,low-.02f,.638f,tint(brickColor,-8),brick);
  f.b(0,h+low,-.323f,w+.163f,.236f,.65f,stone);
  f.b(0,h+low+.236f,-.358f,w+.36f,.139f,.787f,slate,metal);
  for(int i=-1;i<=1;i+=2){
   f.b(i*(w*.5f+.017f),low,-.194f,.058f,h,.662f,glass,pane);
   f.b(i*(w*.5f-.024f),low,-.536f,.131f,h,.167f,trim,wood);
   f.b(i*(w*.5f+.017f),low+h*.53f,-.195f,.093f,.07f,.666f,trim,wood);
   f.b(i*(w*.5f-.024f),low,-.025f,.11f,h,.158f,trim,wood);
  }
 }
 f.b(0,low-.072f,d-.035f,w+.234f,.103f,.332f,stone);
 if(rear)return;
 U lintel=seed%3==0?0xb8694c:stone;
 f.b(0,low+h,d-.021f,w+.235f,.166f,.206f,lintel);
 if(seed%2)f.b(0,low+h+.166f,d-.076f,w+.307f,.059f,.175f,trim);
 f.b(0,low+h-.026f,d-.109f,.222f,.23f,.084f,trim);
 if(seed%8==1&&!bay){
  f.b(0,low+.44f,-.206f,w+.228f,.044f,.055f,iron,metal);
  int num=int(w/.134f)+1;
  for(int j=0;j<=num;j++)f.b(w*(float(j)/num-.5f),low,-.189f,.027f,.469f,.031f,iron,metal);
 }
}
static void upstairs(F f,float r,float height,U c,U trim,int seed,bool rear=false){
 int bays=r<4.1f?2:r<5.6f?3:r<7.2f?4:5;
 float pitch=2*r/bays,w=mn(1.64f,pitch*.579f);
 float sill=rear?.931f:.612f+.062f*(seed%4),h=rear?1.453f:1.703f-.059f*(seed%3);
 float prev=-r;
 for(int i=0;i<bays;i++){
  float x=(i+.5f)*pitch-r,gap=x-w*.5f-prev;
  f.b(prev+gap*.5f,0,.16f,gap,height,.32f,tint(c,int(hash(seed+i)%13)-6),brick|post);
  window(f.sub(x,0,0),w,sill,h,height,c,trim,seed+i*3,false,rear);
  prev=x+w*.5f;
 }
 f.b((prev+r)*.5f,0,.16f,r-prev,height,.32f,c,brick|post);
 if(!rear){
  f.b(0,height-.093f,-.026f,r*2,.148f,.19f,stone);
  f.b(0,height-.171f,-.01f,r*2,.08f,.095f,tint(c,-18),brick);
 }
}
static void frontDoor(F f,float h,U c,U trim,int n){
 // The door leaf is swung back 90 degrees against the reveal.
 f.b(0,2.544f,.16f,1.3f,h-2.544f,.32f,c,brick);
 f.b(0,2.165f,.161f,1.294f,.379f,.07f,glass,pane);
 for(int j=-1;j<=1;j+=2){
  f.b(j*.627f,0,.073f,.119f,2.557f,.297f,trim,wood);
  f.b(j*.697f,0,-.043f,.124f,2.574f,.167f,stone);
 }
 f.b(0,2.125f,.057f,1.305f,.101f,.272f,trim,wood);
 f.b(0,2.551f,-.134f,1.68f,.18f,.511f,stone);
 U color=accent(n*43);
 // Painted sidelight, moulded panels, transom, and brass knocker catch the
 // light even when the door is swung open and seen almost edge-on.
 f.b(0,2.185f,.028f,1.155f,.313f,.041f,color,wood);
 for(int j=-1;j<=1;j+=2)f.b(j*.249f,2.238f,-.008f,.385f,.203f,.036f,0x7898a5,pane);
 f.b(.923f,.037f,-.018f,.362f,2.395f,.096f,color,wood);
 for(int i=0;i<3;i++){
  f.b(.923f,.196f+i*.731f,-.079f,.272f,.61f,.037f,tint(color,26),wood);
  f.b(.923f,.239f+i*.731f,-.099f,.2f,.525f,.026f,i==2?glass:color,i==2?pane:wood);
 }
 f.b(.924f,1.36f,-.136f,.069f,.104f,.059f,brass,metal);
 f.b(.923f,.894f,-.142f,.289f,.053f,.061f,brass,metal);
 F a=f.sub(.536f,0,.669f,3);
 a.b(0,0,0,1.106f,2.119f,.074f,color,wood);
 for(int i=-1;i<=1;i+=2)for(int j=0;j<2;j++){
  a.b(i*.24f,.131f+1.019f*j,-.047f,.416f,.783f,.034f,tint(color,36),wood);
  a.b(i*.24f,.195f+1.019f*j,-.07f,.337f,.65f,.035f,tint(color,8),wood);
 }
 a.b(0,1,-.068f,.37f,.093f,.068f,brass,metal);
 a.b(.478f,1.06f,-.086f,.083f,.091f,.111f,brass,metal);
 f.b(-.918f,1.464f,-.049f,.322f,.239f,.105f,navy,metal);
 char number[3]={char('0'+(n/10)%10),char('0'+n%10),0};
 f.text(number,-.918f,1.513f,-.115f,.144f,cream,.998f,wood);
 f.b(0,0,-.37f,1.44f,.054f,.763f,0x99948c);
 f.b(0,.055f,-.287f,.902f,.035f,.426f,0x865638,wood);
 if(n%4!=0){
  float proj=n%3?.94f:1.436f;
  f.b(0,2.438f,-proj*.5f,1.864f,.121f,proj,trim,wood);
  f.b(0,2.554f,-proj*.5f,2.007f,.106f,proj+.045f,slate,metal);
  for(int j=-1;j<=1;j+=2){
   if(n%3==0){
    f.b(j*.821f,0,-proj+.154f,.173f,2.445f,.183f,trim,wood);
    f.b(j*.821f,0,-proj+.154f,.349f,.679f,.359f,c,brick);
    f.b(j*.821f,.679f,-proj+.154f,.392f,.083f,.405f,stone);
   }else f.b(j*.74f,2.199f,-.227f,.118f,.239f,.492f,trim,wood);
  }
  f.b(0,2.367f,-proj*.66f,.255f,.078f,.222f,ember,lamp);
 }
}
static void homefront(F f,float r,float h,U c,U trim,int n){
 float door=r-1.256f,w=r<4.2f?2.578f:3.228f,x=-1.163f;
 if(n%3==1)x+=.155f;
 float a=x-w*.5f,b=x+w*.5f;
 f.b((a-r)*.5f,0,.16f,a+r,h,.32f,tint(c,-7),brick|post);
 window(f.sub(x,0,0),w,.593f,1.652f,h,c,trim,n,n%3!=0);
 f.b((b+door-.65f)*.5f,0,.16f,door-.65f-b,h,.32f,tint(c,5),brick|post);
 frontDoor(f.sub(door,0,0),h,c,n%4?chalk:trim,n);
 f.b((r+door+.65f)*.5f,0,.16f,r-door-.65f,h,.32f,c,brick|post);
 f.b(0,h-.098f,-.025f,2*r,.134f,.109f,n%3?stone:chalk);
 if(n%4==2){
  f.b((a-r)*.5f,.187f,-.022f,a+r,.09f,.097f,0x603b33,brick);
  for(int i=0;i<6;i++){
   float y=.847f+i*.064f;
   f.b(-r+.52f+.053f*(i%2),y,-.032f,.563f-.054f*(i%4),.048f,.051f,i%3?0x305461:0x70938d,wood);
  }
  const char* mark=n%16==2?"J8":n%16==6?"S3":n%16==10?"INK":"FLY";
  f.text(mark,-r+.503f,1.126f,-.078f,.228f,0xebe1bb,.87f,wood);
  for(int i=0;i<13;i++){
   float h=.019f+.11f*(hash(n*53+i)%9)*.125f;
   f.b(-r+.24f+.043f*i,1.127f-h,-.071f,.013f,h,.012f,i%3?0x367274:0xd98642,wood);
  }
 }
}
static U shopColour(Use t){
 switch(t){
 case Pub:return 0x174739;case Bakery:return 0x084b93;case Library:return 0x783b2b;
 case Chemist:return 0x147161;case Market:return 0xf4f0de;case Cafe:return 0x803334;
 case Office:return 0x35495d;case Cinema:return 0x802b33;case Records:return 0x282233;
 case Florist:return 0x385845;case Barber:return 0x1d3440;default:return 0x205477;
 }
}
static const char* shopTitle(Use t){
 switch(t){
 case Pub:return "THE FOX";case Bakery:return "GREGGS";case Library:return "BELL LIBRARY";
 case Chemist:return "CHEMIST";case Market:return "TESCO";case Cafe:return "BELLA CAFE";
 case Office:return "HART AND CO";case Cinema:return "ORBIT";case Records:return "ROUGH CUT";
 case Florist:return "IRIS";case Barber:return "LEN BARBERS";default:return "FISH AND CHIPS";
 }
}
static void shade(F f,float w,U c){
 int strips=2*int(w/.716f)+1;
 for(int j=0;j<strips;j++){
  float x=w*((j+.5f)/strips-.5f);
  f.b(x,2.588f,-.803f,w/strips,.081f,1.614f,(j%2?cream:c)|woven,wood);
  f.b(x,2.402f,-1.587f,w/strips,.213f,.087f,(j%2?cream:c)|woven,wood);
 }
 for(int j=-1;j<=1;j+=2)f.b(j*(w*.5f-.103f),2.524f,-.816f,.055f,.079f,1.611f,steel,metal);
}
static void shopfront(F f,Use t,float r,float h,U c){
 U band=shopColour(t),edge=(t==Pub||t==Cafe||t==Barber)?brass:t==Market?navy:stone;
 bool old=t==Pub||t==Library;
 float low=old?.731f:.36f;
 for(int i=-1;i<=1;i+=2){
  f.b(i*(r-.28f),0,.16f,.56f,h,.32f,c,brick|post);
  f.b(i*1.18f,0,.16f,.31f,h,.32f,c,brick|post);
  float w=r-.56f-1.335f,x=i*(1.335f+w*.5f);
  f.b(x,0,.16f,w,low,.32f,band,wood);
  f.b(x,low,.126f,w,2.626f-low,.082f,glass,pane);
  f.b(x,2.599f,.16f,w,h-2.599f,.32f,c,brick);
  f.b(x,low-.072f,-.012f,w,.101f,.258f,edge,wood);
  f.b(x,2.094f,.046f,w,.094f,.133f,band,wood);
  int panes=old?4:3;
  for(int j=0;j<panes;j++){
   float u=x-w*.5f+(j+.5f)*w/panes;
   if(j)f.b(u-w/float(panes)*.5f,low,.058f,.078f,2.612f-low,.168f,band,wood);
   if(old){
    f.b(u,.096f,-.031f,w/panes-.143f,low-.241f,.084f,tint(band,18),wood);
    f.b(u,.148f,-.082f,w/panes-.231f,low-.341f,.044f,band,wood);
    f.b(u,2.209f,.039f,.048f,.38f,.147f,edge,metal);
    f.b(u,2.319f,.037f,w/panes,.037f,.167f,edge,metal);
   }
  }
  for(int k=0;k<2;k++){
   float u=i*(k?1.18f:r-.28f);
   f.b(u,0,-.05f,k?.314f:.508f,2.86f,.157f,band,wood);
   f.b(u,0,-.105f,k?.385f:.564f,.298f,.243f,tint(band,-16),wood);
   f.b(u,2.421f,-.138f,k?.412f:.638f,.245f,.289f,band,wood);
   f.b(u,2.58f,-.148f,k?.44f:.668f,.092f,.312f,edge,metal);
   if(old)f.b(u,.36f,-.148f,.086f,1.978f,.067f,edge,metal);
  }
  if(t==Cafe||t==Florist||t==Chippy)shade(f.sub(x,0,0),w,band);
 }
 f.b(0,2.599f,.16f,2.056f,h-2.599f,.32f,c,brick);
 f.b(0,2.245f,.175f,2.056f,.359f,.081f,glass,pane);
 f.b(0,2.225f,.04f,2.074f,.071f,.205f,band,wood);
 f.b(0,2.614f,-.024f,2*r,.894f,.453f,band,wood);
 f.b(0,2.628f,-.259f,2*r,.061f,.154f,edge,metal);
 f.b(0,3.419f,-.062f,2*r+.012f,.13f,.526f,edge,wood);
 f.b(0,3.551f,-.056f,2*r+.042f,.11f,.648f,stone);
 if(t!=Cinema){
  U paint=t==Market?0xc71d29:t==Pub?0xf4c772:cream;
  f.text(shopTitle(t),0,2.824f,-.279f,.461f,paint,t==Market?1.59f:1.29f);
 }
 if(t==Market)for(int i=-2;i<=2;i++)f.b(i*.615f,2.744f,-.281f,.532f,.044f,.048f,navy,wood);
 if(t==Bakery)for(int i=0;i<4;i++)f.b(-2.147f+(i%2)*.249f,2.818f+.248f*(i/2),-.282f,.221f,.219f,.072f,0xffad24,lit);
 if(t==Chemist){
  f.b(-2.68f,2.738f,-.284f,.213f,.631f,.085f,cream,lit);
  f.b(-2.68f,2.944f,-.282f,.641f,.211f,.081f,cream,lit);
 }
 if(t==Barber){
  for(int j=0;j<12;j++)f.b(-1.263f,1.017f+j*.101f,-.247f,.18f,.101f,.216f,j%2?cream:j%4?red:navy,metal);
  f.b(-1.263f,2.214f,-.246f,.268f,.116f,.272f,brass,metal);
 }
 if(t==Pub){
  // Wrought iron projecting sign with a painted fox on both faces.
  f.b(-r+.35f,3.69f,-.967f,.089f,.091f,2.055f,iron,metal);
  for(int j=0;j<2;j++)f.b(-r+.35f,3.388f,-1-j*.74f,.048f,.303f,.048f,brass,metal);
  f.b(-r+.35f,2.294f,-1.369f,.156f,1.098f,.987f,brass,metal);
  for(int j=-1;j<=1;j+=2){
   F a=f.sub(-r+.35f+j*.091f,2.343f,-1.368f,j>0?3:1);
   a.b(0,0,0,.893f,1,.067f,band,wood);
   a.b(0,.264f,-.041f,.54f,.369f,.041f,0xe99143,wood);
   for(int k=-1;k<=1;k+=2){
    a.b(k*.216f,.599f,-.042f,.136f,.199f,.041f,0xe99143,wood);
    a.b(k*.117f,.465f,-.063f,.056f,.051f,.029f,ink,wood);
   }
   a.b(0,.182f,-.062f,.285f,.192f,.048f,cream);
   a.b(0,.297f,-.087f,.121f,.082f,.035f,ink,wood);
  }
 }
}
// Roof tapers use the engine's two-axis roof ratios. The collision spans
// follow the diminishing width of the actual courses, not one tall box.
static void slope(F f,float x,float y,float z,float w,float h,float d,float tw,float td,U c,U mat=0){
 if(out){
  U a=U(clamp(tw/w*255.f+.5f,0,255)),b=U(clamp(td/d*255.f+.5f,0,255));
  tapers[length]=49152u|(f.dx?a:b)<<16|(f.dx?b:a)<<24;
 }
 f.b(x,y,z,w,h,d,c,mat);
}
static void roof(F f,float r,U c,int seed,bool hip,bool work){
 float h=2.23f+.127f*(seed%5),w=2*r+.042f,d=depth+.622f;
 U tile=seed%3?0x444b54:0x805342;
 for(int i=0;i<10;i++){
  float a=w-(hip?i*.432f:0),b=d-1.069f*i;
  U finish=tint(tile,((seed+i)%3)*4);
  // A shell around the loft. Keep the ridge and eaves continuous while
  // leaving the inside empty so an opened roof sheds slates, not a solid mass.
  if(i==9)slope(f,0,h*i*.1f,5.25f,a,h*.1f,b,a-(hip?.432f:0),b-1.069f,finish);
  else for(int j=-1;j<=1;j+=2){
   slope(f,0,h*i*.1f,5.25f+j*(b-1.224f)*.5f,a,h*.1f,1.224f,a-(hip?.432f:0),.155f,finish);
   float side=hip?.618f:.2f;
   float edge=(a-side)*.5f+(hip?0:.018f);
   slope(f,j*edge,h*i*.1f,5.25f,side,h*.1f,b-.09f,hip?.186f:side,b-1.159f,hip?finish:c,hip?0:brick);
  }
 }
 f.b(0,h,5.25f,w-(hip?4.28f:0),.164f,.403f,0x88533b,brick);
 int side=seed%2?1:-1;
 float x=(r-(hip?2.455f:.706f))*side;
 if(seed%6!=1){
  F a=f.sub(x,h-.025f,5.224f);
  a.b(0,-.374f,0,.892f,1.446f,.679f,c,brick);
  a.b(0,.82f,0,1.047f,.078f,.779f,tint(c,-27),brick);
  a.b(0,1.073f,0,1.11f,.087f,.868f,stone);
  for(int i=-1;i<=1;i+=2){
   a.b(i*.244f,1.16f,0,.306f,.443f,.278f,0xb8623d,brick);
   a.b(i*.244f,1.557f,0,.338f,.087f,.313f,0x8e4428,brick);
   a.b(i*.244f,1.644f,0,.207f,.009f,.184f,ink);
  }
 }
 if(seed%4==3){
  F a=f.sub(-x,h-.042f,5.25f);
  a.b(0,0,0,.054f,1.623f,.054f,steel,metal);
  a.b(0,1.578f,0,1.308f,.046f,.046f,steel,metal);
  for(int i=-3;i<=3;i++)a.b(.18f*i,1.62f,0,.025f,.024f,.59f-.038f*i,steel,metal);
 }
 if(work){
  // A stack of new slates under a folded waterproof sheet.
  for(int j=0;j<4;j++){
   float z=.256f+.535f*j;
#ifdef LONDON_BOROUGHS
   if(londonBase&&out==boxes+londonBase){
    // Follow the same four tapered front courses as the tiles above.
    // These existing centres are 43-45 mm downslope of the slate faces.
    // Match the taper exactly, including its packed precision, and lift
    // only the two timber battens clear of the waterproof covering.
    float y=h*j*.1f,rise=h*.1f;
    slope(f,0,y,z,2.761f,rise,1.224f,2.761f,.155f,0x22689b,wood);
    for(int k=-1;k<=1;k+=2)
     slope(f,k*1.16f,y+.022f,z,.081f,rise,1.224f,.081f,.155f,oak,wood);
    continue;
   }
#endif
   f.b(0,.1f*h*(j+1),z,2.761f,.077f,.57f,0x22689b,wood);
   for(int k=-1;k<=1;k+=2)f.b(k*1.16f,.1f*h*(j+1)+.074f,z,.081f,.041f,.558f,oak,wood);
  }
 }
}
static void clockTower(F f){
 f.b(0,0,0,3.86f,.53f,3.844f,stone);
 f.b(0,.53f,0,3.403f,3.497f,3.4f,0xa15b3e,brick);
 for(int turn=0;turn<4;turn++){
  F a=f.sub(0,0,0,turn).sub(0,2.14f,-1.74f);
  for(int i=-1;i<=1;i+=2)a.b(i*1.482f,-1.61f,0,.228f,3.496f,.221f,stone);
  a.b(0,-1.138f,0,1.126f,2.276f,.207f,ink,metal);
  a.b(0,-.88f,0,1.812f,1.76f,.205f,ink,metal);
  a.b(0,-.582f,0,2.28f,1.164f,.204f,ink,metal);
  a.b(0,-1.047f,-.113f,1.017f,2.094f,.108f,cream,lit);
  a.b(0,-.814f,-.112f,1.626f,1.628f,.108f,cream,lit);
  a.b(0,-.493f,-.111f,2.076f,.986f,.106f,cream,lit);
  for(int i=0;i<12;i++){
   float ang=i*.523599f;
   a.b(sinf(ang)*.872f,cosf(ang)*.872f-.069f,-.184f,.093f,.138f,.051f,ink,metal);
  }
  a.b(0,-.07f,-.218f,.09f,.797f,.054f,ink,metal);
  a.b(-.236f,-.068f,-.219f,.595f,.134f,.064f,ink,metal);
 }
 f.b(0,4.01f,0,3.829f,.216f,3.847f,stone);
 slope(f,0,4.225f,0,3.82f,1.693f,3.836f,1.394f,1.399f,0x3d7065,metal);
 f.b(0,5.918f,0,1.244f,.606f,1.252f,0x346159,metal);
 slope(f,0,6.52f,0,1.57f,1.319f,1.57f,.231f,.231f,0x498576,metal);
 f.b(0,7.835f,0,.128f,.824f,.124f,brass,metal);
}
static void modernRoof(F f,float r,Use t){
 for(int j=-1;j<=1;j+=2){
  f.b(j*(r-.104f),0,5.25f,.208f,.495f,10.5f,stone);
  f.b(0,0,5.25f+j*5.133f,2*r-.412f,.495f,.226f,stone);
  f.b(0,.495f,5.25f+j*5.133f,2*r,.069f,.297f,slate,metal);
 }
 if(t==Library)clockTower(f.sub(0,0,1.854f));
 else{
  for(int i=0;i<2;i++){
   F a=f.sub(-r+1.928f+2.3f*i,0,7.643f);
   a.b(0,0,0,1.747f,1.018f,1.413f,steel,metal);
   a.b(0,1.018f,0,1.804f,.096f,1.529f,iron,metal);
   for(int j=0;j<7;j++)a.b(0,.156f+.117f*j,-.708f,1.459f,.066f,.055f,slate,metal);
  }
 }
}
static void marquee(F f,float r){
 // Art Deco fins, a raised central blade and a stepped projecting canopy.
 for(int i=-1;i<=1;i+=2){
  for(int j=0;j<3;j++){
   float x=i*(r-1.22f-.694f*j),h=8.142f+.446f*j;
   f.b(x,0,-.096f,.597f,h,.401f,0xe4cda7);
   f.b(x,3.546f,-.31f,.133f,h-3.61f,.079f,0xe06444,lit);
  }
 }
 f.b(0,3.545f,-.136f,9.714f,4.439f,.465f,0xdabf96);
 f.b(0,3.629f,-.369f,8.836f,3.627f,.26f,ox,wood);
 for(int i=0;i<3;i++)f.b(0,5.856f+.271f*i,-.52f,8.664f,.088f,.078f,brass,metal);
 f.b(0,4.05f,-.643f,3.081f,5.646f,.464f,cream);
 f.b(0,4.114f,-.865f,2.393f,6.061f,.24f,0x303442);
 f.b(0,4.182f,-1.011f,1.62f,6.395f,.186f,0x1a2739);
 for(int i=0;i<5;i++){
  char a[2]={"ORBIT"[i],0};
  f.text(a,0,9.102f-i*1.1f,-1.128f,.896f,0xffbd5a,1.438f);
 }
 f.b(0,2.694f,-1.356f,2*r-2.16f,.57f,2.75f,ox,wood);
 f.b(0,2.786f,-2.729f,2*r-2.156f,.432f,.154f,0xffe6b3,lit);
 f.text("NOW SHOWING",0,2.876f,-2.823f,.234f,ink,1.34f,wood);
 for(int i=0;i<2;i++){
  f.b(0,2.622f+i*.613f,-1.389f,2*r-1.98f,.086f,2.904f,brass,metal);
  for(int j=-11;j<=11;j++)f.b(j*.607f,2.548f,-1.056f-i*1.351f,.107f,.078f,.106f,ember,lit);
 }
}
static void returnWall(F side,int i,Use t,int floor,float h,U c,U trim){
 if(floor){upstairs(side,4.93f,h,c,trim,floor*3+(i>0?1:7));return;}
 bool pub=t==Pub;U band=shopColour(t);
 // Retain the full carrying masonry behind a pub's painted return and
 // the library's historic exhibition cabinets.
 side.b(0,0,-.054f,9.867f,.59f,.142f,band,wood);
 side.b(0,.549f,-.093f,9.867f,.1f,.177f,brass,metal);
 side.b(0,3.166f,-.104f,9.867f,.377f,.269f,band,wood);
 side.b(0,3.445f,-.122f,9.867f,.113f,.335f,stone);
 for(int j=-2;j<=2;j++){
  float x=j*2.373f;
  side.b(x,0,-.063f,.247f,3.176f,.18f,band,wood);
  side.b(x,0,-.108f,.361f,.422f,.239f,band,wood);
  side.b(x,2.942f,-.153f,.341f,.231f,.203f,brass,metal);
 }
 side.text(pub?"THE FOX":"BELL LIBRARY",0,3.205f,-.256f,.202f,cream,1.301f);
 side.b(-i*3.514f,2.248f,-.073f,1.977f,.434f,.131f,chalk,metal);
 side.text("BELL STREET",-i*3.514f,2.397f,-.154f,.135f,ink,1,wood);
 if(pub){
  side.b(0,.977f,-.087f,4.372f,1.862f,.184f,0x734133,wood);
  side.b(0,1.033f,-.169f,4.251f,1.742f,.073f,band,wood);
  side.text("FOX",0,1.804f,-.222f,.691f,0xe4b96c,1.632f,wood);
  side.text("LONDON ALE",0,1.325f,-.222f,.236f,cream,1.227f,wood);
  board(side.sub(i*3.537f,1.272f,-.083f),"KITCHEN",1.679f,iron,cream);
 }else for(int k=-1;k<=1;k+=2){
  F a=side.sub(k*1.177f,.948f,-.087f);
  print(a,1.538f,1.748f,k*2+9);
  a.text(k>0?"BOOKS":"READ",0,.234f,-.103f,.202f,cream,1.132f);
 }
 for(int j=-1;j<=1;j+=2){
  side.b(j*2.379f,2.759f,-.281f,.046f,.066f,.485f,ink,metal);
  side.b(j*2.379f,2.422f,-.481f,.242f,.331f,.233f,ember,lamp);
  side.b(j*2.379f,2.735f,-.481f,.323f,.08f,.324f,iron,metal);
  side.b(j*2.379f,2.363f,-.481f,.269f,.075f,.266f,iron,metal);
 }
}
static void shell(F f,float r,float h,U c,U paint,Use t,int level,U trim){
 for(int i=-1;i<=1;i+=2){
  if((t==Pub&&i==1)||(t==Library&&i==-1)){
   returnWall(f.sub(i*r,0,5.25f,i>0?3:1),i,t,level,h,c,trim);
   if(level)continue;
  }
  f.b(i*(r-.14f),0,5.25f,.28f,h,9.86f,c,brick|post);
  f.b(i*(r-.294f),0,5.25f,.028f,h,9.86f,paint|plastered);
  f.b(i*(r-.321f),0,5.25f,.027f,.138f,9.86f,oak,wood);
 }
}
static void stairs(F f,float r,float rise,U c,bool hasAbove,bool hasBelow){
 // Risers at approximately 19 cm: they mirror the sole's collision
 // surfaces and leave a full height landing behind each successive flight.
 float x=r-.979f;
 if(hasAbove){
  int steps=rise>3.3f?19:16;
  for(int i=0;i<steps;i++){
   float y=(i+1)*rise/steps,z=2.615f+(i+.5f)*4.42f/steps;
   f.b(x,y-rise/steps,z,1.28f,rise/steps,4.42f/steps,c,wood);
   f.b(x,y-.042f,z-2.212f/steps,1.28f,.046f,.07f,tint(c,33),wood);
  }
  f.b(r-1.673f,0,4.809f,.109f,rise-.18f,4.561f,0xe0d6c1|plastered,wood);
 }else if(hasBelow){
  f.b(r-1.673f,.812f,4.809f,.098f,.091f,4.561f,walnut,wood);
  for(int j=0;j<16;j++)f.b(r-1.673f,0,2.565f+j*.297f,.055f,.815f,.055f,iron,metal);
 }
}
static void floorPlate(F f,float r,bool hole,U c){
 if(!hole)f.b(0,-.18f,5.25f,2*r,.18f,depth,c);
 else{
  f.b(-.814f,-.18f,5.25f,2*r-1.628f,.18f,depth,c);
  f.b(r-.814f,-.18f,1.298f,1.628f,.18f,2.596f,c);
  f.b(r-.814f,-.18f,8.767f,1.628f,.18f,3.466f,c);
  f.b(r-.154f,-.18f,4.815f,.308f,.18f,4.438f,c);
 }
}
// Treatments from different periods of alteration, kept separate from the
// bearing masonry. Projecting bays and porches remain clear of the entrance.
static void dressHouse(F f,Use type,float r,int level,int n,U c,U trim){
 U paint=n%3?stone:chalk;
 if(!level){
  // Patterned tile path and boot scraper.
  float door=r-1.256f;
  if(n%2){
   for(int i=-2;i<=2;i++)for(int j=0;j<3;j++){
    f.b(door+i*.227f,.053f,-.596f+j*.212f,.222f,.008f,.203f,
        (i+j)%2?0xa26654:0xd6c3a4);
   }
  }
  if(n%5==0||type==Semi){
   F a=f.sub(-r+.689f,0,-.347f);
   a.b(0,2.327f,.11f,.068f,.072f,.623f,iron,metal);
   a.b(0,2.067f,-.166f,.037f,.282f,.039f,iron,metal);
   pot(a.sub(0,1.759f,-.167f),.396f,0x8c5743,n|1);
  }
  if(n%4==3){
   // Short, darker courses below the bay and old pale repointing.
   for(int k=0;k<7;k++){
    float x=-r+.628f+(k%3)*.241f;
    f.b(x,.099f+.108f*(k/3),-.022f,.226f,.084f,.048f,tint(c,-27+(k%3)*15),brick);
   }
  }
  return;
 }
 if(type==Townhouse){
  for(int j=-1;j<=1;j+=2){
   for(int i=0;i<6;i++){
    float w=(i%2?.314f:.443f);
    f.b(j*(r-w*.5f-.019f),.109f+.441f*i,-.063f,w,.405f,.138f,paint);
   }
  }
  f.b(0,2.718f,-.117f,2*r,.081f,.171f,paint);
  if(n%2){
   for(float x=-r+.219f;x<r-.05f;x+=.338f)
    f.b(x,2.613f,-.071f,.101f,.112f,.168f,paint);
  }
 }
 if(type==Semi||type==Detached){
  f.b(0,-.075f,-.095f,2*r,.21f,.252f,trim,wood);
  for(int j=-1;j<=1;j+=2){
   float x=j*(r-.455f);
   f.b(x,.115f,-.077f,.105f,2.632f,.145f,trim,wood);
   f.b(x,2.485f,-.147f,.258f,.18f,.229f,trim,wood);
  }
  f.b(0,2.625f,-.101f,2*r,.106f,.222f,trim,wood);
 }
 if(type==Terrace&&n%2==0){
  f.b(0,.068f,-.064f,2*r,.126f,.18f,n%4?0x824338:stone,brick);
  for(int j=0;j<4;j++){
   float x=(j-1.5f)*r*.49f;
   f.b(x,2.58f,-.078f,.121f,.212f,.173f,paint);
   f.b(x,2.718f,-.135f,.237f,.081f,.223f,paint);
  }
 }
 if(n%3==2){
  float x=r-.38f;
  f.b(x,.957f,-.114f,.153f,.198f,.274f,slate,metal);
  f.b(x,.889f,-.261f,.379f,.356f,.103f,0x517486,metal);
  f.b(x,.978f,-.355f,.068f,.071f,.194f,iron,metal);
 }
}
static void building(F base,int owner,Use t,float w,int floors,U color,bool work=false){
 int n=owner-63000+11;
 U trim=n%5==1?0x36514b:n%5==3?0x594438:chalk;
 bool shop=t>=Pub;
 float r=w*.5f,dy=0;
 for(int i=0;i<floors;i++){
  F f=base.owner(owner,i).sub(0,dy,0);
  float rise=shop&&!i?shopRise:storey,h=rise-.18f;
  U c=tint(color,int(hash(n+i*11)%13)-6),paint=i?0xe8dfc9:t==Pub?0xcaad88:t==Cinema?0x8e4448:0xe1dacc;
  floorPlate(f,r,i!=0,!i&&shop?(t==Pub?0x936544:0xbbb6ac):0xc0a17d);
  shell(f,r,h,c,paint,t,i,trim);
  if(!i){
   if(shop)shopfront(f,t,r,h,c);
   else homefront(f,r,h,c,trim,n);
  }else if(t==Cinema)f.b(0,0,.16f,w,h,.32f,c,post);
  else upstairs(f,r,h,c,trim,n+13*i);
  if(!i&&shop)f.b(0,0,10.34f,w,h,.32f,c,post|brick);
  else upstairs(f.sub(0,0,depth,2),r,h,c,trim,n+31*i,true);
  if(!shop)dressHouse(f,t,r,i,n,c,trim);
  stairs(f,r,rise,shop?0xa79681:oak,i+1<floors,i!=0);
  interior(f,t,i,r,n+i*11);
  for(int k=0;k<2;k++)for(int j=-1;j<=1;j+=2){
   if(t==Cinema&&i&&j>0)continue;
   float x=j*(r-1.047f)*.526f-.51f;
   bool pendant=t==Pub||t==Cafe||(!shop&&n%3);
   mount(f.sub(x,0,k?7.012f:2.656f),h,pendant?brass:t==Market||t==Chemist?0xdfedf1:0xffe1a7,pendant);
  }
  if(!i&&t==Cinema)marquee(f,r);
  if((i||!shop)&&t!=Cinema){
   f.b(-r+.263f,0,-.135f,.103f,rise,.117f,iron,metal);
   for(int j=0;j<2;j++)f.b(-r+.263f,.557f+j*1.826f,-.093f,.162f,.067f,.236f,steel,metal);
  }
  if(i&&t==Library)for(int k=0;k<5;k++){
   float x=(k-2)*w*.2f;
   f.b(x,0,-.204f,.273f,rise,.319f,stone);
   f.b(x,rise-.523f,-.228f,.458f,.224f,.381f,chalk);
  }
  dy+=rise;
 }
 F top=base.owner(owner,floors).sub(0,dy,0);
 floorPlate(top,r,false,slate);
 top.b(0,-.178f,-.064f,w+.031f,.2f,.366f,iron,metal);
 if(t==Library||t==Office||t==Flat||t==Cinema||t==Market)modernRoof(top,r,t);
 else roof(top,r,color,n,t==Detached||t==Semi||t==Pub,work);
}
