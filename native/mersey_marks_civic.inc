// Public halls and span roofs, a through concourse leading directly to
// twin buffer stops, a covered football terrace and a seaside wheel.
static void station(F f){
 F hall=f.sub(0,0,12);
 deck(hall,53,18,0xc4b4a1);
 for(int j=-1;j<=1;j+=2){
  hall.b(j*26.227f,0,0,.547f,12,18,sandstone,brick|post);
  hall.b(j*19.734f,0,8.741f,13.528f,12,.518f,sandstone,brick|post);
  for(int i=-2;i<=2;i++)print(hall.sub(j*25.924f,1.366f,i*3.145f,j>0?1:3),2.228f,2.136f,i+j+5);
  for(int i=-1;i<=1;i++){
   till(hall.sub(j*(13.87f+4*i)+j*4,0,3.754f),3.55f,teal);
   seats(hall.sub(j*(17.62f+4*i),0,-4.641f,2),5,ox);
  }
  panel(hall.sub(j*17.942f,3.422f,8.431f),j>0?"TICKETS":"INFORMATION",12.534f,1.477f,teal);
  for(int i=0;i<4;i++){
   F b=f.sub(j*4,-.008f,24+i*7);
   b.b(0,-.151f,3.5f,4,.151f,7,0x79746c);
   for(int k=0;k<7;k++)b.b(0,0,.5f+k,2.49f,.106f,.22f,walnut,wood);
   for(int k=-1;k<=1;k+=2)b.b(k*.718f,.106f,3.5f,.105f,.11f,7,steel,metal);
  }
  f.b(j*4,0,23.718f,3.681f,.929f,.996f,iron,metal);
  f.b(j*4,.929f,23.785f,3.734f,.317f,.88f,red,metal);
  f.b(j*9.387f,-.184f,36.435f,6.774f,.27f,30.87f,stone);
  f.b(j*6.305f,.086f,36.435f,.178f,.026f,30.87f,gold);
  for(int i=0;i<6;i++){
   colonnette(f.sub(j*12.26f,.086f,21.765f+i*5.865f),9.914f,.461f,teal,metal);
   if(i%2)bench(f.sub(j*10.423f,.086f,21.662f+i*5.865f,j>0?1:3));
  }
  f.b(j*10.723f,9.882f,32.145f,3.31f,.206f,2.373f,teal,metal);
  F p=f.sub(j*9.183f,.086f,32.145f);
  p.b(0,7.36f,0,.142f,2.554f,.156f,iron,metal);
  panel(p.sub(0,6,0),j>0?"2":"1",1.616f,1.613f,navy);
 }
 f.b(0,-.178f,36.445f,4,.272f,30.89f,stone);
 f.b(0,-.182f,22.507f,25,.222f,3,stone);
 vault(level(f.sub(0,10,36.371f),1),25.571f,6.41f,30.999f,verdigris,true,false);
 for(int i=-2;i<=2;i++){
  F w=f.sub(i*10.5f,0,3.278f);
  colonnette(w.sub(-4.592f,0,0),12,1.077f,sandstone,brick);
  colonnette(w.sub(4.592f,0,0),12,1.077f,sandstone,brick);
  arch(w.sub(0,5.37f,0),8.091f,3.99f,.556f,sandstone,6.63f);
  w.b(0,3.128f,0,8.115f,6.232f,.118f,glass,pane);
  if(i)w.b(0,0,0,8.093f,3.128f,.124f,glass,pane);
  w.b(0,3.041f,0,8.147f,.183f,.207f,teal,metal);
  for(int j=-1;j<=1;j++)w.b(j*1.806f,3.182f,0,.176f,5.011f,.216f,teal,metal);
  mount(hall.sub(i*10.5f,0,0),12,brass,true);
 }
 F roof=level(hall.sub(0,12.2f,0),1);
 deck(roof,54.128f,19.02f,slate);
 roof.b(0,-.24f,-9.5f,54.326f,.448f,.681f,buff);
 slope(roof,0,.208f,-8.938f,24,6.171f,1.617f,.478f,1.615f,sandstone,brick);
 face(roof.sub(0,2.522f,-9.825f),2.019f);
 // Place the sprung sign beyond the two projecting column capitals.
 for(int j=-1;j<=1;j+=2)for(int k=0;k<2;k++)
  f.b(j*5.248f,9.767f+k*1.464f,2.689f,.348f,.166f,1.027f,iron,metal);
 panel(f.sub(0,9.646f,2.134f),"KINGSHAVEN CENTRAL",26.63f,1.86f,teal);
 F board=f.sub(0,4.376f,17);
 for(int j=-1;j<=1;j+=2)board.b(j*4.639f,0,0,.08f,7.624f,.099f,iron,metal);
 panel(board,"DEPARTURES",12.461f,1.357f,ink,gold);
 for(int j=-1;j<=1;j+=2)panel(board.sub(j*3.035f,-.751f,0),j>0?"1315  YORK":"1250  LEEDS",6.07f,.761f,ink,amber);
}
static void ground(F f){
 F field=f.sub(0,0,38);
 for(int i=0;i<12;i++)field.b(0,-.148f,-27.5f+i*5,44,.148f,5,i%2?0x40824b:0x397741,1);
 field.b(0,0,0,38,.024f,.137f,chalk);
 for(int i=0;i<80;i++){
  float a=tau*i/80;
  field.b(5.177f*sinf(a),0,5.177f*cosf(a),.396f,.021f,.396f,chalk);
 }
 for(int j=-1;j<=1;j+=2){
  field.b(j*19,0,0,.149f,.026f,53.89f,chalk);
  field.b(0,0,j*26.881f,38,.026f,.134f,chalk);
  field.b(0,0,j*17.126f,23,.022f,.135f,chalk);
  for(int k=-1;k<=1;k+=2){
   field.b(k*11.5f,0,j*22,.142f,.023f,9.768f,chalk);
   field.b(k*3.654f,0,j*26.887f,.142f,2.446f,.138f,chalk,metal);
   field.b(k*3.654f,0,j*28.393f,.093f,2.446f,.095f,chalk,metal);
   field.b(k*3.654f,2.446f,j*27.64f,.141f,.128f,1.642f,chalk,metal);
   F corner=field.sub(k*19,0,j*26.881f);
   corner.b(0,0,0,.052f,1.327f,.055f,chalk,metal);
   corner.b(.232f,1.103f,0,.469f,.231f,.059f,red,wood);
  }
  field.b(0,2.446f,j*26.887f,7.474f,.128f,.158f,chalk,metal);
  for(int i=-13;i<=13;i++)field.b(.28f*i,0,j*28.393f,.032f,2.464f,.031f,chalk,wood);
  for(int i=0;i<9;i++)field.b(0,i*.305f,j*28.393f,7.31f,.031f,.036f,chalk,wood);
  F side=field.sub(j*24,0,0,j>0?3:1);
  for(int i=0;i<11;i++){
   float y=.477f*i;
   for(int k=-2;k<=2;k++){
    F row=side.sub(k*11.78f,y,-i*1.073f);
    row.b(0,-.08f,0,10.1f,.56f,1.073f,stone);
    row.b(0,.48f,0,9.777f,.257f,.516f,(i+k)%4?blue:chalk,wood);
    row.b(0,.737f,-.231f,9.777f,.37f,.113f,(i+k)%4?blue:chalk,wood);
    for(int s=-7;s<=7;s++)row.b(.646f*s,.719f,-.178f,.057f,.408f,.21f,navy,metal);
   }
  }
  for(int i=-2;i<2;i++)flight(side.sub((i+.5f)*11.78f,0,.536f,2),1.646f,5.247f,11.803f,slate,30);
  for(int i=-3;i<=3;i++){
   colonnette(side.sub(i*9.355f,0,-11.57f),12.5f,.547f,steel,metal);
   side.b(i*9.355f,11.78f,-5.157f,.376f,.721f,16.287f,iron,metal);
  }
  F canopy=level(side,1);
  canopy.b(0,12.5f,-5.157f,60,.25f,16.7f,0xbbc5c9,metal);
  canopy.b(0,11.943f,3.239f,60,.818f,.263f,blue,metal);
  for(int k=-1;k<=1;k+=2){
   F end=field.sub(k*11.8f,0,j*35.197f,j<0?0:2);
   end.b(0,0,0,17.811f,5.235f,.624f,tile,brick|post);
   end.b(0,4.932f,0,18.202f,.382f,1.01f,stone);
   F flood=field.sub(k*34,0,j*32.86f);
   flood.b(0,0,0,.433f,22,.433f,slate,metal|post);
   flood.b(0,21.92f,0,5.504f,3.128f,.416f,iron,metal);
   for(int i=-3;i<=3;i++)for(int u=0;u<4;u++)flood.b(i*.746f,22.042f+u*.742f,-j*.272f,.674f,.623f,.23f,cream,lamp);
   // Brick refreshment rooms behind the rake with a clear route through.
   F room=field.sub(j*40,0,k*15,j<0?1:3);
   deck(room,25,8,slate);
   curtain(room.sub(0,0,3.88f),25,4,4,3,blue);
   for(int s=-1;s<=1;s+=2)room.b(s*12.377f,0,0,.25f,4,8,tile,brick|post);
   room.b(0,4,0,25.612f,.229f,8.52f,slate);
   for(int n=-1;n<=1;n+=2){
    if(k>0)table(room.sub(n*6.6f,0,0),oak);
    else {till(room.sub(n*5.34f,0,-1.41f),4.586f,navy);cabinet(room.sub(n*6.01f,0,3.222f),7,teal,9);}
   }
  }
 }
 field.b(0,4.18f,-35.196f,8,.858f,.67f,blue,metal);
 panel(field.sub(0,4.187f,-35.753f),"KINGSHAVEN ROVERS",29,1.936f,navy);
 field.b(0,4.278f,35.162f,11.471f,3.12f,.661f,iron,metal);
 panel(field.sub(0,4.873f,34.752f),"HOME 2  1 AWAY",10.5f,1.791f,ink,gold);
}
static void observatory(F f){
 F core=f.sub(0,0,27);
 deck(core,25,25,0x86878b);
 for(int i=0;i<4;i++){
  F w=core.sub(0,0,0,i).sub(0,0,-12.327f);
  // Narrow sash pairs flank the astronomy charts inside.
  for(int j=-1;j<=1;j+=2){
   w.b(j*2.44f,0,0,.81f,7.27f,.354f,stone,brick|post);
   w.b(j*6.54f,0,0,4.39f,7.27f,.354f,stone,brick|post);
   w.b(j*11.367f,0,0,2.264f,7.27f,.354f,stone,brick|post);
   w.b(j*7.267f,0,-.15f,10.464f,.668f,.296f,ashlar,brick);
   w.b(j*7.267f,.647f,-.199f,10.464f,.122f,.36f,buff);
   w.b(j*2.259f,0,-.169f,.448f,4.056f,.48f,ashlar);
   for(int k=0;k<2;k++){
    F sash=w.sub(j*(k?9.485f:3.595f),0,0);
    sash.b(0,0,0,1.5f,1.077f,.354f,stone,brick);
    sash.b(0,3.829f,0,1.5f,3.441f,.354f,stone,brick);
    sash.b(0,1.077f,0,1.5f,2.752f,.085f,0x526e88,pane);
    for(int u=-1;u<=1;u++)sash.b(u*.733f,1.077f,-.092f,.077f,2.752f,.178f,navy,wood);
    for(int b=1;b<=3;b++)sash.b(0,1.047f+b*.688f,-.092f,1.51f,.063f,.196f,navy,wood);
    sash.b(0,.939f,-.156f,1.933f,.179f,.431f,ashlar);
    sash.b(0,3.792f,-.171f,1.996f,.221f,.318f,ashlar);
    sash.b(0,3.743f,-.281f,.321f,.383f,.184f,buff);
   }
   for(int k=0;k<8;k++)w.b(j*12.107f,.178f+k*.794f,-.148f,k%2?.786f:1.104f,.52f,.224f,buff,brick);
  }
  w.b(0,3.995f,-.187f,5.332f,.263f,.573f,buff);
  w.b(0,6.31f,-.155f,25.461f,.329f,.529f,ashlar);
  for(int k=-12;k<=12;k++)w.b(k,6.147f,-.279f,.29f,.178f,.294f,ashlar);
  w.b(0,3.62f,0,4.077f,3.65f,.354f,stone,brick);
  w.b(0,6.639f,0,25.922f,.632f,.951f,verdigris,metal);
  if(i==2)w.b(0,0,0,4.077f,3.62f,.124f,glass,pane);
  if(i%2==0)for(int j=-1;j<=1;j+=2)print(w.sub(6*j,1.405f,.205f,2),3.18f,2.216f,j+6);
 }
 panel(core.sub(0,4.392f,-12.573f),"BEACON HILL OBSERVATORY",17.641f,1.422f,navy);
 F top=level(core.sub(0,7.27f,0),1);
 for(int j=-1;j<=1;j+=2)top.b(0,0,j*10.97f,25.13f,.52f,3.199f,slate,metal);
 for(int j=-1;j<=1;j+=2)top.b(j*10.97f,0,0,3.199f,.52f,18.78f,slate,metal);
 // Hollow, segmented observing dome. Clear meridian slot over the telescope.
 for(int k=0;k<24;k++){
  float angle=k*tau/96,r=12.57f*cosf(angle),y=12.57f*sinf(angle);
  float d=r-12.57f*cosf(angle+tau/96),dy=12.57f*sinf(angle+tau/96)-y;
  for(int i=0;i<56;i++){
   float a=i*tau/56,x=r*sinf(a),z=r*cosf(a);
   if(z<.03f&&ab(x)<1.836f)continue;
   float span=r*.118f+.026f;
   top.b(x,y,z,ab(cosf(a))*span+ab(sinf(a))*(d+.31f),dy+.033f,
    ab(sinf(a))*span+ab(cosf(a))*(d+.31f),i%7?(k%8?0xcdcecf:steel):0xa0acb5,metal);
  }
 }
 core.b(0,0,0,3.81f,1.112f,3.81f,slate,metal);
 core.b(0,1.112f,0,1.989f,3.616f,1.989f,navy,metal);
 for(int j=-1;j<=1;j+=2)core.b(j*1.438f,3.44f,0,.451f,3.059f,2.081f,steel,metal);
 for(int i=0;i<34;i++)core.b(0,2.319f+.379f*i,3.314f-.397f*i,2.469f,.762f,2.55f,i%7?chalk:brass,metal);
 core.b(0,14.911f,-10.226f,2.297f,.661f,.716f,0x2a719b,pane);
 for(int j=-1;j<=1;j+=2){
  for(int k=-1;k<=1;k++)desk(core.sub(j*8.93f,0,k*2.55f,j>0?1:3),k+9);
  bookcase(core.sub(j*6.7f,0,11.977f),2.742f,j+7);
  mount(core.sub(0,0,j*10.749f),7.27f,cream);
  F chart=core.sub(j*8.843f,0,-9.773f,2);
  chart.b(0,0,0,4.776f,3.056f,.224f,navy,wood);
  for(int i=0;i<55;i++)chart.b((int(hash(i)%420)-210)*.01f,.565f+(hash(i+141)%219)*.01f,-.123f,.057f,.061f,.038f,i%5?cream:gold,lit);
 }
}

static void market(F f){
 F hall=f.sub(0,0,26);
 deck(hall,42,42,0xb49c87);
 for(int j=-1;j<=1;j+=2){
  F end=hall.sub(0,0,j*20.811f,j>0?2:0);
  for(int i=-1;i<=1;i++){
   F w=end.sub(i*14,0,0);
   for(int s=-1;s<=1;s+=2){
    F pier=w.sub(s*5.837f,0,0);
    pier.b(0,0,0,2.323f,7,.378f,0x923e2b,brick|post);
    pier.b(0,0,-.193f,2.31f,.53f,.433f,ashlar);
    pier.b(0,.513f,-.213f,2.311f,.198f,.464f,buff);
    pier.b(0,.702f,-.244f,1.569f,2.894f,.193f,sandstone,brick);
    pier.b(0,.893f,-.338f,1.166f,2.451f,.071f,tile,brick);
    pier.b(0,3.427f,-.221f,2.356f,.214f,.521f,buff);
    pier.b(0,3.618f,-.237f,2.391f,.145f,.564f,stone);
    pier.b(s*.627f,3.735f,-.188f,.817f,2.967f,.286f,sandstone,brick);
    for(int k=0;k<4;k++)pier.b(s*.627f,4.041f+.611f*k,-.337f,.821f,.113f,.12f,buff);
   }
   arch(w.sub(0,3.616f,0),9.364f,2.846f,.375f,tile,3.384f);
   w.b(0,3.526f,0,9.373f,2.981f,.089f,glass,pane);
   w.b(0,3.431f,0,9.377f,.211f,.317f,teal,metal);
  }
  end.b(0,6.699f,-.201f,42.156f,.287f,.527f,buff);
  end.b(0,6.973f,-.182f,42.349f,.18f,.681f,verdigris,metal);
  for(int k=-25;k<=25;k++)end.b(k*.81f,6.548f,-.217f,.221f,.159f,.271f,stone);
  panel(end.sub(0,6.391f,-.581f),"BUTTERMARKET",16.773f,1.619f,teal);
  curtain(hall.sub(j*20.897f,0,0,j>0?3:1),42,7,6,4,teal);
  for(int i=-3;i<=3;i++){
   colonnette(hall.sub(j*7,0,i*6.62f),7,.336f,teal,metal);
   if(i==0)continue;
   for(int k=0;k<2;k++){
    F stall=hall.sub(j*(k?16.42f:4.344f),0,i*5.531f,j>0?1:3);
    U c=k?(i%2?teal:ox):i%2?blue:0xd6712b;
    for(int s=-1;s<=1;s+=2)stall.b(s*2.076f,0,0,.128f,2.784f,.136f,walnut,wood);
    for(int u=-4;u<=4;u++){
     stall.b(.524f*u,2.667f,0,.524f,.127f,3.2f,u%2?cream:c,wood);
     stall.b(.524f*u,2.344f,-1.548f,.524f,.339f,.105f,u%2?cream:c,wood);
    }
    stall.b(0,0,-.893f,4.339f,.884f,1.169f,c,wood);
    stall.b(0,.884f,-.893f,4.427f,.104f,1.291f,oak,wood);
    for(int u=-1;u<=1;u++){
     F tray=stall.sub(u*1.362f,.988f,-.997f);
     tray.b(0,0,0,1.201f,.121f,.871f,walnut,wood);
     if(k&&i%2){books(tray.sub(0,.121f,-.239f),8,.126f,i+u);continue;}
     if(k){bottles(tray.sub(0,.121f,-.203f),7,i+u+19);continue;}
     for(int v=0;v<15;v++)tray.b((v%5-2)*.211f,.121f,(v/5-1)*.212f,.185f,.156f,.197f,u?u<0?red:amber:0x699138,wood);
    }
   }
  }
 }
 for(int i=-1;i<=1;i++)vault(level(hall.sub(i*14,7,0),1),14,4.189f,42.364f,verdigris);
 for(int k=-3;k<=3;k++){
  hall.b(0,6.714f,k*6.621f,42,.287f,.211f,teal,metal);
  for(int i=-1;i<=1;i++)mount(hall.sub(i*14,0,k*6.621f),6.714f,brass,true);
 }
}
static void empire(F f){
 F house=f.sub(0,0,26);
 deck(house,37,42,0x6e3134);
 for(int j=-1;j<=1;j+=2){
  house.b(j*18.277f,0,0,.448f,15,41.996f,0x883937,brick|post);
  house.b(j*14.292f,0,-20.745f,8.421f,15,.51f,0xdcc8a6,brick|post);
  for(int i=0;i<3;i++)house.b(j*(10.844f+.777f*i),0,-21.214f,.532f,19-i*1.287f,.992f,chalk);
  print(house.sub(j*15.689f,1.026f,-21.041f),3.08f,4.236f,j+3);
  for(int i=0;i<4;i++)house.b(j*14.199f,7+i*1.553f,-21.123f,8.174f,.222f,.426f,brass,metal);
  till(house.sub(j*12,0,-16.31f),6.926f,ox);
  panel(house.sub(j*12,2.671f,-13.56f),j>0?"BAR":"BOX OFFICE",6.332f,.912f,wine);
  house.b(j*11.49f,0,-13.332f,13.1f,5,.378f,walnut,wood);
  for(int i=0;i<9;i++){
   seats(house.sub(j*5.986f,0,-10.348f+i*1.871f,2),13,wine);
   colonnette(house.sub(j*16.986f,0,-10.348f+i*2.281f),15,.653f,brass,metal);
   print(house.sub(j*18.024f,1.261f,-10.348f+i*2.281f,j>0?1:3),1.473f,1.846f,i);
  }
  flight(house.sub(j*13,0,6.685f),2.194f,1.199f,2.123f,oak,7,wood);
  for(int i=0;i<11;i++)house.b(j*(9.17f+i*.51f),1.199f,9.278f,.529f,10,.573f+i%2*.267f,i%2?ox:wine,wood);
  house.b(j*14.847f,0,9.583f,6.44f,14.562f,.562f,0x68211e,wood);
  colonnette(house.sub(j*11,0,8.659f),12,.787f,brass,metal);
  for(int i=0;i<5;i++){
   house.b(j*(1.14f+2.073f*i),10.767f,8.624f,.442f,.588f,.643f,iron,metal);
   house.b(j*(1.14f+2.073f*i),10.716f,8.624f,.341f,.053f,.371f,ember,lamp);
  }
 }
 curtain(house.sub(0,0,-20.87f),20.172f,5,3,5.47f,brass);
 house.b(0,5,-20.746f,20.18f,10,.516f,0xe2bc8e,brick);
 house.b(0,0,20.76f,36.29f,15,.482f,wine,brick|post);
 house.b(0,4.114f,-22.758f,25,.435f,4.35f,ox,metal);
 panel(house.sub(0,4.351f,-24.978f),"TONIGHT   THE TEMPEST",24.837f,1.337f,cream,ox);
 panel(house.sub(0,8.166f,-21.052f),"EMPIRE",18.779f,4.19f,red,gold);
 for(int i=-20;i<=20;i++)house.b(i*.596f,4.204f,-24.96f,.15f,.143f,.114f,gold,lamp);
 house.b(0,0,14.83f,31,1.199f,12.066f,oak,wood);
 house.b(0,11.181f,9.117f,30,2.469f,1.162f,ox,wood);
 house.b(0,10.661f,8.889f,29,.385f,.428f,brass,metal);
 house.b(0,1.199f,19.128f,26,10.88f,.417f,0x243b59,wood);
 for(int i=0;i<98;i++)house.b((int(hash(i)%240)-120)*.1f,2.637f+.079f*(hash(2*i)%100),18.897f,.101f,.099f,.072f,gold,lit);
 F roof=level(house.sub(0,15.2f,0),1);deck(roof,37.61f,42.384f,slate);
 for(int i=0;i<3;i++)roof.b(0,0,-20.468f,18-i*4,1+i*1.157f,1.258f,buff,brick);
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)mount(house.sub(i*11,0,j*7.268f-5),15,brass,true);
}
static void museum(F f){
 F h=f.sub(0,0,28);
 deck(h,46,34,0xd2c3ae);
 for(int j=-1;j<=1;j+=2){
  h.b(j*22.74f,0,0,.52f,11,34,buff,brick|post);
  h.b(j*13,0,-16.76f,20,11,.48f,buff,brick|post);
  for(int i=-2;i<=2;i++){
   float z=i*6.17f;
   print(h.sub(j*22.449f,1.306f,z,j<0?3:1),3.629f,2.551f,5+i);
   colonnette(h.sub(j*9,0,z),11,.753f,stone);
   F casework=h.sub(j*15.7f,0,z,j>0?1:3);
   casework.b(0,0,0,3.436f,.83f,1.538f,walnut,wood);
   casework.b(0,.83f,0,3.453f,.102f,1.577f,brass,metal);
   for(int k=-1;k<=1;k+=2){
    casework.b(0,.932f,k*.749f,3.378f,1.479f,.034f,glass,pane);
    casework.b(1.63f*k,.932f,0,.038f,1.479f,1.492f,glass,pane);
   }
   casework.b(0,2.411f,0,3.448f,.072f,1.574f,brass,metal);
   if(i%2){
    for(int u=-2;u<=2;u++){
     float ht=.333f+.16f*(hash(u+i+11)%5);
     casework.b(u*.531f,.932f,0,.216f,ht,.273f,brass,metal);
     casework.b(u*.531f,.932f+ht,0,.337f,.212f,.36f,teal,metal);
    }
   }else{
    casework.b(0,.932f,0,2.7f,.27f,.584f,navy,wood);
    for(int k=-1;k<=1;k+=2){
     casework.b(k*.59f,1.202f,0,.047f,1.013f,.05f,oak,wood);
     casework.b(k*.59f,1.43f,-.04f,.784f,.621f,.055f,cream,wood);
    }
   }
   mount(casework,11,brass,true);
  }
  till(h.sub(j*6.473f,0,-13.228f),3.947f,teal);
  for(int i=0;i<3;i++)bench(h.sub(j*6.791f,0,i*5.022f-5,j>0?1:3));
 }
 h.b(0,0,16.763f,45,11,.474f,buff,brick|post);
 for(int j=-1;j<=1;j+=2){
  // Banded rustication and recessed fielded panels around an open portal.
  for(int n=0;n<3;n++){
   F bay=h.sub(j*(7.91f+n*5.248f),0,-17.023f);
   bay.b(0,1.016f,0,3.46f,7.458f,.213f,stone);
   bay.b(0,1.462f,-.126f,2.949f,6.611f,.08f,sandstone,brick);
   bay.b(0,1.647f,-.174f,2.57f,6.21f,.098f,0x567780,pane);
   for(int k=-1;k<=1;k++)bay.b(0,4.489f+k*1.459f,-.246f,2.588f,.114f,.096f,brass,metal);
   bay.b(0,1.673f,-.242f,.151f,6.16f,.134f,brass,metal);
  }
  for(int k=0;k<6;k++)h.b(j*13,.824f+k*1.657f,-17.023f,20,.115f,.107f,stone);
  colonnette(h.sub(j*3.089f,0,-17.344f),6.301f,.568f,stone,brick);
  h.b(j*2.817f,0,-16.108f,.134f,4.109f,1.746f,walnut,wood);
 }
 h.b(0,4.12f,-17.318f,7,.321f,.726f,stone);
 panel(h.sub(0,4.623f,-17.051f),"FREE ENTRY",4.728f,.759f,teal);
 h.b(0,4.12f,-16.76f,6,6.88f,.478f,buff,brick);
 for(int i=-4;i<=4;i++)if(i)colonnette(h.sub(i*5.266f,0,-22.77f),11,1.274f,stone);
 h.b(0,-.189f,-20.184f,46,.189f,6.442f,stone);
 F roof=level(h.sub(0,11.2f,-3.566f),1);deck(roof,47,41.994f,stone);
 panel(roof.sub(0,.006f,-20.129f),"MARITIME MUSEUM",46.77f,2.139f,buff,ink);
 slope(roof,0,2.145f,-20.069f,46.977f,5.992f,1.453f,.661f,1.449f,stone);
 // Raised bronze anchor in the tympanum.
 F emblem=roof.sub(0,2.409f,-20.886f);
 emblem.b(0,.272f,0,.237f,3.282f,.237f,verdigris,metal);
 emblem.b(0,2.769f,0,2.516f,.231f,.237f,verdigris,metal);
 for(int i=0;i<20;i++){
  float t=i*tau/20;
  emblem.b(.46f*sinf(t),3.873f+.46f*cosf(t),0,.201f,.201f,.231f,verdigris,metal);
 }
 for(int j=-1;j<=1;j+=2){
  bar(emblem,{0,.349f,0},{j*2.231f,1.056f,0},.225f,verdigris);
  emblem.b(j*2.168f,.829f,0,.367f,.884f,.238f,verdigris,metal);
 }
 // Preserved clinker-built boat, on two timber cradles.
 for(int j=-1;j<=1;j+=2){
  h.b(0,0,j*5.15f,5.892f,.852f,.854f,walnut,wood);
  for(int k=0;k<6;k++)h.b(j*(1.47f+k*.206f),.842f+k*.331f,0,.235f,.34f,15+k*.864f,k==5?navy:oak,wood);
  if(j==1)for(int k=0;k<4;k++)h.b(0,1.863f,k*2.73f-4,4.139f,.192f,.588f,walnut,wood);
  h.b(0,.997f,j*3.142f,.202f,7.11f,.201f,walnut,wood);
  h.b(0,7.088f,j*3.142f,.2f,.176f,5.62f,oak,wood);
  h.b(0,3.869f,j*3.142f,.093f,3.219f,4.773f,cream,wood);
  rail(h.sub(j*3.932f,0,0,1),21.38f,brass,9);
 }
 h.b(0,.832f,0,3.03f,.173f,15.47f,oak,wood);
}
static void wheel(F f){
 F a=f.sub(0,0,28);
 // Twin rims with lighted gondolas suspended between them. The low cabin
 // is aligned with the accessible loading floor. This is a static attraction.
 a.b(0,-.182f,0,40,.182f,15,stone);
 for(int j=-1;j<=1;j+=2){
  for(int k=-1;k<=1;k+=2){
   a.b(j*11,0,k*5.827f,3.347f,1.698f,3.328f,slate,post);
   bar(a,{j*11.f,1.354f,k*5.827f},{0,22.533f,k*3.441f},.902f,chalk,metal|post);
  }
  for(int i=0;i<240;i++){
   float angle=tau*i/240,x=sinf(angle),y=-cosf(angle);
   F p=a.sub(19.512f*x,22.533f+19.512f*y,j*2.114f);
   p.b(0,-.346f,0,.699f,.699f,.388f,chalk,metal);
   if(!(i%3))p.b(0,-.122f,j*.226f,.247f,.246f,.153f,i%2?gold:0x49c5ff,lit);
  }
 }
 a.b(0,21.603f,0,1.86f,1.86f,8.864f,blue,metal);
 for(int i=0;i<16;i++){
  float angle=tau*i/16,x=19.512f*sinf(angle),y=22.533f-19.512f*cosf(angle);
  F p=a.sub(x,y,0);
  bar(a,{0,22.533f,0},{x,y,0},.257f,chalk);
  p.b(0,-.227f,0,.429f,.439f,4.518f,slate,metal);
  U c=i%3?i%3==1?teal:ox:blue;
  p.b(0,-.771f,0,.214f,.762f,.214f,iron,metal);
  p.b(0,-.797f,0,2.943f,.202f,3.424f,c,metal);
  p.b(0,-3.021f,0,2.943f,.211f,3.424f,c,metal);
  p.b(0,-2.81f,1.49f,2.737f,2.013f,.085f,glass,pane);
  if(i)p.b(0,-2.81f,-1.49f,2.737f,2.013f,.085f,glass,pane);
  for(int j=-1;j<=1;j+=2){
   p.b(j*1.38f,-2.81f,0,.136f,.797f,3.15f,c,metal);
   p.b(j*1.38f,-2.013f,0,.095f,1.216f,3.15f,glass,pane);
   p.b(j*1.086f,-2.81f,0,.499f,.419f,2.359f,navy,wood);
   for(int k=-1;k<=1;k+=2)p.b(j*1.38f,-2.81f,k*1.496f,.164f,2.013f,.164f,c,metal);
  }
 }
 a.b(0,21.121f,-4.52f,3.215f,3.211f,.212f,navy,metal);
 a.text("K",0,21.469f,-4.639f,2.446f,gold,1.153f);
 a.b(0,0,-7.186f,3.868f,.159f,11.396f,blue,metal);
 for(int j=-1;j<=1;j+=2)rail(a.sub(j*1.86f,.159f,-7.881f,1),9.987f,blue,9);
 F kiosk=f.sub(-7,0,11.818f);
 deck(kiosk,6.4f,5,slate);
 for(int i=0;i<4;i++)curtain(kiosk.sub(0,0,0,i).sub(0,0,i%2?-3.153f:-2.458f),i%2?5:6.4f,3.25f,2,i?0:2.115f,blue);
 till(kiosk.sub(0,0,.537f),3.523f,blue);
 kiosk.b(0,3.25f,0,7.14f,.436f,5.634f,blue,metal);
 panel(kiosk.sub(0,3.338f,-2.887f),"WHEEL TICKETS",6.768f,1.041f,blue);
 for(int j=-1;j<=1;j+=2)lampPost(f.sub(j*3.283f,-.088f,7.029f),4.684f,blue);
}
