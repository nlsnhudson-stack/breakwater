// Village greens sit along the country through roads. Farm tracks meet
// gates, with wide headlands left clear for vehicles.
static void countryside(){
 for(int side=-1;side<=1;side+=2){
  for(int v=0;v<3;v++){
   float z=(v-1)*1920,x=side*3880;
   F local=site(x,z);
   local.b(0,-.094f,38,181,.102f,57,0x799351,1);
   for(int j=-5;j<=5;j++){
    plot(local.sub(15*j,0,12),j==-2?18:j==0?36:j==2?13:0);
    plot(local.sub(15*j,0,-12,2),j==1?14:0);
   }
   for(int j=-3;j<=3;j++)tree(local.sub(19*j,0,-48).item(),j+v*13,1.67f);
   boards(local.sub(-99,0,6,3),side>0?"ELMWICK":"ASHBURY",teal);
  }
  for(int j=-3;j<=4;j++){
   if(!j)continue;
   float z=304*j,x=side*(2560+95*((j+4)%4));
   F lane=site(2100*side,z,side<0?2:0);
   float len=ab(x)-2100;
   for(int i=0;i<16;i++){
    float u=(i+.5f)*len/16;
    lane.b(u,-.075f,0,len/16,.084f,5,0x99856a,1);
    for(int s=-1;s<=1;s+=2)lane.b(u,.01f,s*.87f,len/16,.012f,.44f,0xb09e7e,1);
    lane.b(u,-.05f,3.79f,.18f,1.13f,.18f,walnut,wood);
    if(i)lane.b(u,.62f,3.79f,len/16,.118f,.086f,oak,wood);
   }
   plot(site(x,z-6),7);plot(site(x+20,z-6),35);plot(site(x-24,z+6,2),35);
   F yard=site(x,z);
   yard.b(0,-.063f,0,70,.083f,11,0x9b8b70,1);
   yard.b(0,-.059f,0,9,.081f,46,0x968970,1);
   for(int dir=-1;dir<=1;dir+=2){
    for(int t=0;t<24;t++){
     F hedge=yard.sub(-69+t*6,0,dir*35).item();
     hedge.b(0,-.04f,0,6,.61f,.56f,0x917c60,brick);
     hedge.b(0,.56f,0,6.01f,.61f+.12f*(hash(j*4+t)%6),.79f,0x516130,leaf);
     if(t%3==0)tree(hedge.sub(0,0,2).item(),j+t,1.6f);
    }
    for(int t=0;t<8;t++){
     F h=yard.sub(dir*(10+t*2),.014f,dir*3.7f).item();
     if(dir<0)Props::cargo(h,t%2);
     else for(int l=0;l<=t%3;l++){
      h.b(0,l*.71f,0,1.46f,.69f,.87f,tint(0xc2a257,t*5),wood);
      for(int r=-1;r<=1;r+=2)h.b(r*.419f,l*.71f,0,.043f,.707f,.892f,0x998156,wood);
     }
    }
   }
   for(int k=0;k<100;k++){
    float q=x-124+k*2.49f;
    block(q,-.06f,z+87,2.49f,.16f,96,k&1?0xb3a052:0xa6944a,1);
    if(k%2)for(int r=-4;r<=4;r++)block(q,.079f,z+87+10*r,1.43f,.44f+.023f*((k+r+9)%5),9.82f,0xb8a354,8);
   }
   for(int k=-9;k<=9;k++)tree(site(x+14*k,z-64).item(),j*117+k,1.42f);
  }
 }
 // Break up the belts with clearings. The trunk and crown volumes are
 // individually cuttable and use Bell Street's close foliage expansion.
 for(int i=0;i<173;i++){
  U h=hash(2548*i+7);float x=(i%2?-1.f:1.f)*(2250+h%957),z=int(hash(h)%4600)-1900;
  if(ab(z)<146||ab(z-1920)<142||ab(z+1920)<146||ab(z-840)<148||ab(z-2400)<90)continue;
  for(int j=0;j<256;j++){
   U r=hash(h+j*43);
   float u=x+(int(j%16)-7.5f)*9.15f+((r>>12)%19)*.26f;
   float v=z+(j/16-7.5f)*9.17f+((r>>23)%19)*.23f;
   if(ab(u)<2175||ab(u)>3260||ab(v-1920)<28||ab(v-840)<40)continue;
   if(ab(v)<1380&&ab(u)<3025)continue;
   float scale=1.2f+.014f*(r%125);
   F a=site(u,v).item();
   a.b(0,-.1f,0,.36f*scale,4.38f*scale,.38f*scale,0x584236,wood);
   for(int k=0;k<5;k++){
    float angle=k*1.257f,w=(2.1f+.016f*((r+k)%47))*scale;
    a.b(k?scale*cosf(angle):0,(k?2.8f:4.1f)*scale,k?scale*sinf(angle):0,w,w*.96f,w,tint(0x436632,int((r+k*7)%36)-12),leaf);
   }
   ++forestN;
   if(out&&forestN==1244)forestSpot=a.o;
  }
 }
 if(out)logline("HAVEN forest=%d total buildings=%d",forestN,buildingN);
}
