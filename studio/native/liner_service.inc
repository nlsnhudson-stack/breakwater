// Inside Yard. Each work bay stays inside one pressure compartment.
// Keep the inboard 3 metres clear for the stairs and fore/aft service aisle.
void serviceDeck(bool steam){
 const float floor=steam?-3.06f:-3.059f;
 U enamel=steam?0x37534e:0x347c83,pipe=steam?0xb67744:ochre;
 for(int side=-1;side<=1;side+=2){
  auto put=[&](float x,float h,float z,float l,float tall,float w,U rgb,U mat=4){
   box(x,floor+h,z*side,l,tall,w,rgb,mat);
  };
  for(int bay=0;bay<3;bay++){
   float lo=bay==0?-55.f:bay==1?-18.f:16.f;
   float hi=bay==0?-18.f:bay==1?16.f:48.f;
   float mid=(lo+hi)*.5f,run=hi-lo-.25f;
   // Insulated mains, hangers, overhead strip lights and striped aisle edges.
   for(int i=0;i<3;i++)put(mid,6.67f,4.4f+i*.47f,run,.26f,.26f,i==1?pipe:iron);
   put(mid,.002f,3.16f,run,.014f,.09f,ochre);
   for(float x=lo+2;x<hi-1;x+=4){
    put(x,6.57f,4.88f,.09f,.1f,1.61f,slate);
    put(x,6.67f,2.95f,2,.78f,.08f,iron);
    put(x,6.53f,2.95f,2,.14f,.42f,0xffefc9,7);
   }
   if(!bay){
    // Twin engine halls. Tall steam cylinders or low diesel banks,
    // service covers, lagged exhaust risers and local gauge panels.
    for(int bank=0;bank<3;bank++){
     float x=-48+bank*10.6f;
     put(x,0,5.54f,8.4f,.43f,3.06f,slate);
     put(x,.43f,5.54f,7.86f,1.64f,2.72f,enamel);
     for(int i=-2;i<=2;i++){
      float a=x+1.47f*i,h=steam?3.04f:1.54f;
      put(a,2.07f,5.54f,1.18f,h,1.68f,steam?iron:grey);
      put(a,2.07f+h,5.54f,1.33f,.19f,1.84f,pipe);
      put(a,2.26f+h,5.54f,.29f,4.41f-h,.29f,iron);
      put(a,.72f,4.13f,1.17f,.99f,.12f,slate);
      put(a,.81f,4.05f,.98f,.81f,.06f,grey);
      put(a,1.03f,3.99f,.37f,.37f,.07f,brass);
      put(a,1.12f,3.94f,.2f,.2f,.04f,ink);
      put(a,1.84f,4.02f,.09f,1.07f,.09f,pipe);
     }
     put(x,2.86f,4.02f,7.31f,.12f,.12f,pipe);
     put(x,2.86f,4.36f,.12f,.12f,.69f,pipe);
    }
    for(int i=0;i<6;i++){
     float a=-24+i*.84f;
     put(a,0,5.87f,.8f,2.3f,1.25f,grey);
     put(a,1.29f,5.22f,.73f,.8f,.07f,ink);
     for(int j=-1;j<=1;j++){
      put(a+j*.21f,1.76f,5.16f,.163f,.18f,.06f,cream);
      put(a+j*.21f,1.41f,5.16f,.1f,.1f,.07f,j?red:aqua);
     }
    }
   }else if(bay==1&&side<0){
    // Laundry and pressing room. Washer windows, controls, folded
    // towels, a pressing table and garments on the collection rail.
    for(int j=0;j<7;j++){
     float x=-16+j*1.78f;
     put(x,0,5.83f,1.65f,2.06f,1.95f,cream);
     put(x,.33f,4.82f,1.16f,1.14f,.12f,grey);
     put(x,.46f,4.74f,.89f,.9f,.05f,blue,5);
     put(x,1.68f,4.81f,1.47f,.25f,.13f,enamel);
     put(x+.51f,1.73f,4.72f,.12f,.12f,.08f,red);
    }
    for(int j=0;j<3;j++){
     float x=-1+j*3;
     put(x,0,5.68f,2.96f,.93f,1.72f,enamel);
     put(x,.93f,5.68f,3,.09f,1.8f,white);
     for(int i=0;i<=j+2;i++)put(x+.81f,1.02f+i*.116f,5.73f,.93f,.115f,1,i%2?white:aqua,6);
     put(x-.72f,1.02f,5.54f,.37f,.14f,.61f,grey);
     put(x-.72f,1.16f,5.54f,.12f,.12f,.39f,ink);
    }
    for(int i=-1;i<=1;i+=2)put(11+i*3,0,5.66f,.11f,2.47f,.11f,iron);
    put(11,2.4f,5.66f,6.1f,.09f,.1f,iron);
    for(int i=0;i<19;i++)put(8.31f+i*.29f,.69f,5.66f,.18f,1.71f,1.06f,i%3?white:navy,6);
   }else if(bay==1){
    // Repair shop with tool boards, vices, spare shafts and parts bins.
    for(int j=0;j<5;j++){
     float x=-14.4f+j*6.42f;
     put(x,0,5.72f,5.76f,.88f,1.96f,iron);
     put(x,.88f,5.72f,5.88f,.16f,2,teak,6);
     put(x,1.04f,6.62f,5.64f,1.52f,.15f,enamel);
     for(int i=-4;i<=4;i++){
      float a=x+i*.58f;
      put(a,1.46f,6.47f,.09f,.71f,.16f,i%2?ochre:grey);
      put(a,2.13f,6.47f,.29f,.15f,.17f,slate);
      put(a,.18f,4.69f,.54f,.52f,.14f,i%3?blue:red);
      put(a,.53f,4.59f,.23f,.06f,.08f,cream);
     }
     put(x-2,1.04f,4.96f,.68f,.36f,.56f,blue);
     put(x-2,1.21f,4.53f,.11f,.11f,.37f,grey);
     for(int i=0;i<3;i++)put(x+1,1.04f,5.25f+i*.3f,2.65f,.21f,.21f,grey);
    }
   }else{
    // Forward dry stores and refrigerated provisions. Leave picking
    // space between racks and the outboard return passage.
    for(int j=0;j<7;j++){
     float x=18.6f+j*4.35f;
     if(!steam&&side>0&&j>=3){
      if(j==3)crewMess();
      continue;
     }
     if(side>0&&j<3){
      put(x,0,5.71f,4.2f,2.8f,2.5f,white);
      for(int i=-1;i<=1;i+=2){
       put(x+i,0,4.42f,1.96f,2.6f,.11f,grey);
       put(x+i*.23f,1,4.31f,.09f,.65f,.12f,brass);
       put(x+i,1.72f,4.34f,1.42f,.57f,.053f,blue,5);
      }
      continue;
     }
     for(int i=-1;i<=1;i+=2)for(int d=-1;d<=1;d+=2)
      put(x+i*1.91f,0,5.68f+d*.91f,.13f,4.52f,.13f,enamel);
     for(int row=0;row<4;row++){
      float h=.12f+row*1.13f;
      put(x,h,5.68f,3.92f,.12f,1.84f,iron);
      for(int i=-1;i<=1;i++){
       float a=x+i*1.19f;
       put(a,h+.12f,5.68f,1.11f,.86f,1.55f,(j+i+row)%3?teak:walnut,6);
       put(a,h+.12f,4.89f,.13f,.87f,.04f,brass);
       put(a+.29f,h+.54f,4.88f,.31f,.21f,.05f,cream,7);
      }
     }
    }
   }
  }
 }
}
