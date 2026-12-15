// Kingshaven frontages. All four elevations are made from the same cuttable
// courses as the rest of the building. Glazing sits in a real opening.
static U pointing(const Plot& a){
 return a.t==Lofts||a.t==School||a.t==Local||a.t==Warehouse?0xc6956a:
        a.t==Hospital||a.t==Hotel||a.t==Practice?0xe7d6b4:stone;
}
static void courses(F f,float r,float h,U c,int bays,float span,float sill,float head,U frame,bool bars,bool arch){
 float pitch=2*r/bays,w=mn(span,pitch-.324f);
 for(int i=0;i<=bays;i++){
  float pier=(pitch-w)*(i==0||i==bays?.5f:1);
  float x=i*pitch-r;
  f.b(x+(i==0?.5f*pier:i==bays?-.5f*pier:0),0,.16f,pier,h,.32f,c,brick|post);
  if(i==bays)break;
  F a=f.sub(x+pitch*.5f,0,0);
  a.b(0,0,.16f,w,sill,.32f,tint(c,-7),brick);
  a.b(0,head,.16f,w,h-head,.32f,c,brick);
  a.b(0,sill,.152f,w,head-sill,.073f,glass,pane);
  a.b(0,sill-.063f,.016f,w+.146f,.091f,.152f,arch?stone:frame);
  a.b(0,head-.011f,.022f,w+.122f,.134f,.161f,arch?0xd2b596:frame);
  if(bars){
   a.b(0,sill,.085f,.057f,head-sill,.076f,frame,metal);
   a.b(0,head-.377f,.073f,w,.049f,.078f,frame,metal);
  }
  if(arch)for(int j=-1;j<=1;j+=2){
   a.b(j*(w*.5f-.043f),sill,.081f,.086f,head-sill,.119f,frame,wood);
   a.b(j*(w*.5f-.131f),head-.103f,.019f,.264f,.119f,.164f,0xc99b78,brick);
  }
 }
}
// Exposed terrace ends have chimney breasts, a stepped plinth and a small
// high stair light. Keep projection inside the 14 cm party-wall gap.
static void ginnel(F s,const Plot& a,int j,int level,float h,U c){
 int t=a.t,n=a.n;bool home=a.house();
 bool exposed=t==Cottage||(t>=Paired&&t<=Manor);
 bool light=(j>0||exposed||(!home&&a.p.floors==1))&&t!=Local;
 float x=j>0?.346f:exposed&&!level?3.103f:-2.063f,w=home?.947f:1.206f;
 if(light){
  float sill=h-1.284f,top=h-.287f;
  for(int k=-1;k<=1;k+=2){
   float side=4.93f-k*x-w*.5f;
   s.b(x+k*(side+w)*.5f,0,.142f,side,h,.284f,c,brick|post);
  }
  s.b(x,0,.142f,w,sill,.284f,c,brick);
  s.b(x,top,.142f,w,h-top,.284f,c,brick);
  s.b(x,sill,.116f,w,top-sill,.094f,glass,pane);
  s.b(x,sill,.062f,.067f,top-sill,.108f,a.trim,wood);
  s.b(x,top-.296f,.053f,w,.073f,.112f,a.trim,wood);
  s.b(x,sill-.054f,.019f,w+.203f,.093f,.16f,stone);
  s.b(x,top,.019f,w+.242f,.158f,.147f,pointing(a));
 }else s.b(0,0,.142f,9.86f,h,.284f,c,brick|post);
 if(!a.rich)return;
 U plaster=t==Local?0xc8b08e:0xe7dfd0;
 if(light){
  s.b(0,0,.296f,9.86f,h-1.284f,.028f,plaster);
  for(int k=-1;k<=1;k+=2){
   float width=4.93f-k*x-w*.5f;
   s.b(x+k*(width+w)*.5f,h-1.284f,.296f,width,1.284f,.028f,plaster);
  }
  s.b(x,h-.287f,.296f,w,.287f,.028f,plaster);
 }else s.b(0,0,.296f,9.86f,h,.028f,plaster);
 s.b(0,0,.324f,9.86f,.132f,.029f,oak,wood);
 if(!level)s.b(0,.024f,-.021f,9.86f,.443f,.056f,tint(c,-35),brick);
 s.b(0,h-.028f,-.011f,9.86f,.198f,.071f,tint(c,n%3?-19:18),brick);
 s.b(4.42f*j,-.171f,-.028f,.071f,h+.178f,.07f,iron,metal);
 if(j<0){
  float shaft=t==Local?2.33f:.47f*(n%5-2);
  s.b(shaft,-.178f,-.018f,.973f,h+.178f,.05f,tint(c,-13),brick);
  for(int k=-1;k<=1;k+=2)s.b(shaft+.476f*k,-.17f,-.026f,.144f,h+.17f,.074f,tint(c,-26),brick);
 }
}
// The sash reveals and lintel courses repeat along the lane. Carry the
// low and high brick bands through, with separate bearing piers between
// the true openings and a raised cross rail on individual lights.
static void laneLights(F f,float r,float h,U c,U frame,int bays,float width,int seed,bool high=false){
 float pitch=2*r/bays,w=mn(width,pitch-.586f);
 float head=high?h-.419f:2.382f,sill=high?head-1.569f:.913f;
 f.b(0,0,.151f,2*r,sill,.293f,tint(c,-6),brick);
 f.b(0,head,.151f,2*r,h-head,.293f,c,brick);
 for(int i=0;i<=bays;i++){
  float x=pitch*i-r,gap=(pitch-w)*(i==0||i==bays?.5f:1.f);
  f.b(x+(i==0?.5f*gap:i==bays?-.5f*gap:0),0,.162f,gap,h,.324f,c,brick|post);
  if(i==bays)break;
  F a=f.sub(x+.5f*pitch,0,0);
  a.b(0,sill,.127f,w,head-sill,.074f,glass,pane);
  a.b(0,sill-.073f,.034f,w+.17f,.097f,.173f,stone);
  a.b(0,sill+.729f+((i+seed)%3)*.192f,.054f,w,.069f,.104f,frame,wood);
  if(w>1.475f)a.b(0,sill,.069f,.057f,head-sill,.136f,frame,wood);
  if(high||w<1.6f)continue;
  a.b(0,head,.016f,w+.158f,.132f,.124f,tint(c,24),brick);
  if(w<2.1f)for(int j=-1;j<=1;j+=2){
   a.b(j*(w*.5f-.041f),sill,.056f,.082f,head-sill,.118f,frame,wood);
   if(hash(seed+i)%4==0)a.b(j*w*.387f,sill,.227f,w*.217f,head-sill,.044f,accent(seed+i),wood);
  }
 }
}
// Return windows over the service yard. Rear shop glazing is high enough
// to leave the display cabinets and preparation counters in place.
static void yardFace(F back,const Plot& a,int level,float h){
 float r=a.half();int t=a.t;
 U c=a.p.clay;
 if(t==Rail||t==Terminal){
  for(int j=-1;j<=1;j+=2){
   back.b(j*(r+1.214f)*.5f,0,.16f,r-1.214f,h,.32f,c,brick|post);
   back.b(j*1.381f,0,-.047f,.232f,3.262f,.194f,stone);
   back.b(j*(r+1.214f)*.5f,1.173f,-.036f,2.418f,1.486f,.091f,iron,metal);
   back.b(j*(r+1.214f)*.5f,1.264f,-.091f,2.271f,1.295f,.081f,glass,pane);
  }
  back.b(0,2.799f,.16f,2.428f,h-2.799f,.32f,c,brick);
  back.b(0,2.765f,-.079f,3.647f,.256f,.374f,a.p.band,metal);
 }else if(a.tower())thinElevation(back,r,h,c,3,true);
 else if(t==DelBoy)laneLights(back,r,h,c,chalk,3,2.702f,level);
 else if(level||a.house()){
  int bays=r<4.13f?2:3;
  laneLights(back,r,h,c,a.trim,bays,r<4.13f?1.613f:r<5.6f?1.694f:1.891f,a.n+level*31);
 }
 else if(t==Church){
  lancets(back,h,c,a.rich);
  for(int j=-1;j<=1;j+=2)back.b(j*(r+4.93f)*.5f,0,.16f,r-4.93f,h,.32f,c,brick|post);
 }
 else{
  bool works=a.shed()||t==Currys;
  float head=works?h-.524f:h-.382f;
  courses(back,r,h,c,works?4:3,works?2.083f:1.802f,head-(works?1.534f:1.106f),head,works?iron:a.trim,true,false);
  if(a.rich){
   F hatch=back.sub(-r+1.551f,.013f,0);
   hatch.b(0,0,-.041f,1.106f,1.893f,.102f,iron,metal);
   hatch.b(0,.038f,-.099f,.997f,1.79f,.044f,a.p.band,metal);
   for(int i=0;i<5;i++)hatch.b(0,1.319f+i*.073f,-.133f,.71f,.037f,.045f,steel,metal);
   hatch.b(.341f,.884f,-.152f,.131f,.058f,.055f,brass,metal);
  }
 }
 if(a.rich&&!a.tower()){
  back.b(r-.264f,-.177f,-.057f,.116f,h+.18f,.139f,iron,metal);
  back.b(0,h-.017f,-.047f,2*r,.15f,.159f,t==DelBoy?stone:iron,metal);
  if(!level)back.b(r-.264f,.066f,-.086f,.167f,.415f,.201f,slate,metal);
 }
}
// Purpose-built entrances. The signage is inset on a short portico above
// the central fanlight, leaving both wings as masonry window bays.
static bool courtEntry(int t){
 return (t>=Council&&t<=Lofts)||t==Practice||t==Hotel||t==Hospital||t==School||t==Police||t==Rail;
}
static void entrance(F f,const Plot& a,float h){
 int t=a.t;float r=a.half();
 bool civic=t==School||t==Police||t==Hospital||t==Rail;
 bool modern=t==Apartments||t==DelBoy||t==Hospital;
 bool grand=t==Practice||t==Hotel||t==Police;
 float spring=t==Rail?3.568f:h;
 U c=a.p.clay,stonework=pointing(a),paint=a.p.band;
 U frame=modern?(t==DelBoy?chalk:iron):t==Lofts||t==Rail?iron:a.trim;
 for(int j=-1;j<=1;j+=2){
  F wing=f.sub(j*(r+1.021f)*.5f,0,0);
  courses(wing,(r-1.021f)*.5f,spring,c,modern?1:2,modern?3.614f:1.616f,
     modern?.537f:.784f,t==Rail?3.216f:2.562f,frame,true,!modern);
  f.b(j*1.112f,0,-.198f,.211f,2.701f,.465f,grand?stonework:paint);
  f.b(j*1.112f,0,-.216f,.31f,.439f,.522f,stonework);
  f.b(j*1.112f,2.454f,-.213f,.338f,.135f,.517f,stonework);
  f.b(j*.933f,0,.582f,.107f,2.279f,1.093f,paint,wood);
  if(!modern)f.b(j*.872f,.678f,.516f,.049f,1.248f,.791f,0x657985,pane);
  if(grand||civic){
   f.b(j*(r-.209f),0,-.042f,.412f,h,.12f,stonework);
   for(int i=0;i<5;i++)f.b(j*(r-.241f),.148f+i*.512f,-.118f,.48f,.229f,.096f,tint(stonework,-14));
  }
 }
 f.b(0,2.639f,.16f,2.042f,spring-2.639f,.32f,c,brick);
 f.b(0,2.236f,.151f,2.042f,.403f,.085f,glass,pane);
 f.b(0,2.214f,.07f,2.074f,.091f,.19f,paint,wood);
 for(int j=-2;j<=2;j++)f.b(j*.351f,2.265f,.064f,.038f,.374f,.052f,paint,metal);
 float w=t==Rail?7.181f:civic?5.633f:t==Hotel?5.144f:3.96f;
 float d=grand||civic||modern?1.482f:.726f;
 f.b(0,2.586f,-d*.5f,w,.142f,d,stonework);
 f.b(0,2.728f,-d+.097f,w-.086f,.566f,.246f,paint,metal);
 f.b(0,3.292f,-d*.5f,w+.131f,.121f,d+.146f,grand?stonework:slate,metal);
 f.b(0,2.553f,-d+.184f,1.262f,.052f,.105f,ember,lamp);
 if(a.rich)f.text(a.p.title,0,2.843f,-d-.056f,civic?.342f:.316f,t==Hotel||t==Practice?0xffda90:cream,1.074f);
 if(grand||t==Rail){
  for(int j=-1;j<=1;j+=2){
   f.b(j*(w*.5f-.213f),0,-d+.211f,.132f,2.595f,.152f,paint,metal);
   f.b(j*(w*.5f-.213f),0,-d+.211f,.211f,.41f,.216f,brass,metal);
  }
 }
 if(t==Police||t==Hospital){
  for(int j=-1;j<=1;j+=2){
   F light=f.sub(j*1.462f,1.993f,-.341f);
   light.b(0,.103f,.163f,.084f,.091f,.393f,iron,metal);
   light.b(0,0,-.121f,.34f,.438f,.266f,paint,metal);
   if(t==Hospital){
    light.b(0,.182f,-.262f,.276f,.086f,.032f,cream,lit);
    light.b(0,.091f,-.262f,.086f,.268f,.032f,cream,lit);
   }else{
    light.b(0,.061f,-.126f,.373f,.299f,.287f,0x387bc5,lit);
    slope(light,0,.438f,-.121f,.438f,.185f,.354f,.103f,.081f,iron,metal);
   }
  }
 }
 if(t==Rail){
  f.b(0,3.418f,-.047f,2*r,.15f,.19f,stonework);
  courses(f.sub(0,spring,0),r,h-spring,c,7,1.284f,.111f,1.136f,paint,true,true);
  f.b(0,h-.191f,-.081f,r*2,.145f,.194f,stonework);
  for(int k=-7;k<=7;k++)f.b(k*.446f,2.406f,-d+.02f,.323f,.185f,.093f,cream,wood);
 }
}

// Double-height bays on suburban semi-detached houses, and one projecting
// oriel above the shop cornice. The lower sash opens between glazed cheeks.
static void orielStorey(F f,const Plot& a,float h,U c,int seed){
 float r=a.half();int bays=r<5.6f?3:4;
 float pitch=2*r/bays,prev=-r;
 int bay=a.house()?0:1;
 for(int i=0;i<bays;i++){
  float x=(i+.5f)*pitch-r,w=i==bay?pitch*.756f:1.539f;
  float gap=x-.5f*w-prev;
  f.b(prev+.5f*gap,0,.16f,gap,h,.32f,c,brick|post);
  window(f.sub(x,0,0),w,.673f,1.656f,h,c,a.trim,seed+i*3,i==bay);
  if(i==bay){
   f.b(x,-.18f,-.336f,w+.232f,.211f,.763f,stone);
   for(int k=-1;k<=1;k+=2)f.b(x+k*w*.413f,.116f,-.668f,.145f,.449f,.077f,a.trim,wood);
  }
  prev=x+w*.5f;
 }
 f.b((r+prev)*.5f,0,.16f,r-prev,h,.32f,c,brick|post);
 f.b(0,h-.111f,-.041f,2*r,.138f,.208f,stone);
}
static void residences(F f,const Plot& a,int level,float h,U c){
 float r=a.half();int t=a.t;
 bool concrete=t==DelBoy,modern=t==Apartments;
 U frame=modern?iron:chalk;
 // A tile-hung stair bay runs the height of the council tower. The lower
 // mansion blocks have smaller casements behind alternating balcony rails.
 if(concrete){
  float stair=2.213f;
  f.b(-r+stair*.5f,0,.16f,stair,h,.32f,0x914534,brick|post);
  f.b(-r+stair*.5f,.684f,-.03f,.723f,1.682f,.113f,iron,metal);
  f.b(-r+stair*.5f,.763f,-.112f,.598f,1.53f,.072f,0x88a2a9,pane);
  f.b(-r+stair*.5f,1.741f,-.158f,.672f,.086f,.093f,chalk);
  courses(f.sub(stair*.5f,0,0),r-stair*.5f,h,c,3,2.89f,.64f,2.577f,frame,true,false);
 }else courses(f,r,h,c,4,modern?2.251f:1.886f,modern?.342f:.723f,modern?2.61f:2.375f,frame,true,!modern);
 float x=concrete?1.143f:(level%2?-1:1)*r*.5f;
 float w=concrete?2*r-2.621f:modern?5.12f:4.133f;
 U rail=modern?iron:concrete?0xb8b5a7:a.p.band;
 f.b(x,-.171f,-.487f,w,.196f,1.176f,stone);
 f.b(x,.092f,-1.022f,w,.818f,.107f,modern?glass:rail,modern?pane:metal);
 f.b(x,.911f,-1.027f,w,.087f,.154f,iron,metal);
 for(int j=-1;j<=1;j+=2)f.b(x+j*(w*.5f-.046f),0,-.534f,.106f,.987f,1.042f,rail,metal);
 if(a.rich){
  int n=a.n+level*17;
  for(int j=-2;j<=2;j++)f.b(x+j*w*.176f,.022f,-1.082f,.052f,.954f,.072f,iron,metal);
  if(n%3==0)pot(f.sub(x+.997f,.02f,-.494f),.417f,0xb0683b,n);
  if(n%4==1)f.b(x-1.463f,.09f,-.463f,.802f,.937f,.49f,accent(n),wood);
 }
 if(modern){
  for(int j=-1;j<=1;j+=2)f.b(j*(r-.187f),-.18f,-.102f,.356f,h+.18f,.276f,0x97563c,brick);
  f.b(0,-.178f,-.143f,.198f,h+.18f,.307f,0x744032,brick);
 }
}
// Different facade grids for the low shipping exchange and the taller
// quayside towers. Group the upper glazing in two- and three-storey runs.
static void officeFace(F f,const Plot& a,float r,float h,int level,bool front){
 int n=a.n,t=a.t;bool tall=t==Sky;
 int bays=front?(tall?5:4):3;
 U mullion=tall?(n%3==0?0x58848e:n%3==1?0x557394:0x547782):0x3b5158;
 U fin=tall?(n%2?0xb2bbc1:0xadc4bd):n%3==0?0x9d5142:n%3==1?0xba8860:0xd6c2a5;
 bool band=level%(tall?4:3)==0;
 float pitch=2*r/bays,postW=tall?.154f:.33f;
 float sill=tall?.155f:.382f,top=h-(tall?.149f:.237f);
 f.b(0,0,.153f,2*r,sill,.292f,mullion,metal);
 f.b(0,top,.153f,2*r,h-top,.292f,mullion,metal);
 f.b(0,-.18f,front?-.026f:.069f,2*r,band?.294f:.18f,band&&front?.362f:.205f,band?fin:mullion,metal);
 for(int i=0;i<=bays;i++){
  bool outer=i==0||i==bays;
  float x=i*pitch-r,w=postW*(outer?.5f:1);
  bool deep=outer||(!tall&&i%2)||(tall&&i==1+int(n%(bays-1)));
  f.b(x+(i==0?w*.5f:i==bays?-w*.5f:0),-.18f,front?(deep?-.061f:.042f):.129f,w,h+.18f,
      deep?(front?.754f:.379f):.342f,deep?fin:mullion,metal|post);
  if(i==bays)continue;
  f.b(x+pitch*.5f,sill,.118f,pitch-postW,top-sill,.092f,tall?0x6899b0:0x89a3a3,pane);
  if(front&&(!tall||i%2))f.b(x+pitch*.5f,sill,.063f,.064f,top-sill,.122f,mullion,metal);
 }
 if(front&&tall){
  float x=(n%2?1:-1)*(r*.404f);
  float d=1.032f-.43f*float(level)/a.p.floors;
  f.b(x,-.177f,-d*.5f,.328f,h+.177f,d+.075f,a.p.band,metal);
  f.b(x,-.177f,-d-.036f,.108f,h+.177f,.072f,band?0xdac797:fin,band?lit:metal);
 }
}
static void finishShop(F f,const Plot& a){
 int t=a.t;float r=a.half();
 if(t==Shell||t==Currys||t==Terminal)return;
 U edge=t==Local||t==Bistro?brass:t==Tesco?navy:pointing(a);
 for(int j=-1;j<=1;j+=2){
  F pier=f.sub(j*(r-.248f),0,0);
  pier.b(0,2.711f,-.231f,.429f,.778f,.314f,a.p.band,wood);
  pier.b(0,3.377f,-.248f,.477f,.128f,.352f,edge);
  pier.b(0,2.613f,-.246f,.46f,.117f,.323f,edge);
  if(t!=Local)pier.b(0,.218f,-.117f,.199f,2.402f,.19f,a.p.band,wood);
 }
 if(t==Bistro||t==Charity||t==Agent||t==TeaRoom||t==Corner){
  f.b(0,3.361f,-.296f,2*r-.863f,.063f,.066f,edge,metal);
  for(int j=-1;j<=1;j+=2){
   float w=r-1.821f;
   f.b(j*(1.286f+w*.5f),.102f,-.037f,w-.104f,.214f,.134f,tint(a.p.band,-21),wood);
   for(int i=-1;i<=1;i++)f.b(j*(1.286f+w*.5f)+i*w*.313f,.152f,-.114f,w*.267f,.124f,.035f,a.p.band,wood);
  }
 }
}
