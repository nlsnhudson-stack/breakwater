// The service lane at the east end meets the test aircraft. Keep both the
// avenue and the runway in the street scene's normal collision / damage grid.
namespace StreetField {
int layout(Box* output){
 int n=0;
 auto part=[&](float x,float y,float z,float w,float h,float d,U rgb,U flags,int owner=0){
  if(output)output[n]={streetOrigin+V{x,y+h*.5f,z},{w,h,d},rgb,U(owner*100),flags};
  ++n;
 };
 // Backfill sits below the street, including in the verge past the airstrip.
 // Clip the deep backfill too, using the same bounds for counting and emitting.
 auto fill=[&](auto&& self,float x,float z,float X,float Z,int start)->void{
  if(X-x<.001f||Z-z<.001f)return;
  for(int i=start;i<HighStreet::cutCount;i++){
   const Box& cut=HighStreet::cuts[i];
   V p=cut.p-streetOrigin,h=cut.s*.5f;
   float l=mx(x,p.x-h.x),r=mn(X,p.x+h.x),t=mx(z,p.z-h.z),b=mn(Z,p.z+h.z);
   if(l>=r||t>=b)continue;
   self(self,x,z,l,Z,i+1);self(self,r,z,X,Z,i+1);
   self(self,l,z,r,t,i+1);self(self,l,b,r,Z,i+1);return;
  }
  part((x+X)*.5f,-1.51f,(z+Z)*.5f,X-x,1.27f,Z-z,0x738553,4097);
 };
 for(int z=-6;z<=4;z++)for(int x=-7;x<=21;x++)
  fill(fill,x*36.f-18,z*36.f-18,x*36.f+18,z*36.f+18,0);
 for(int i=0;i<20;i++){
  float x=100+30*i;
  part(x,-.27f,0,30,.27f,32,0x53555a,4098);
  for(int side=-1;side<2;side+=2){
   part(x,.001f,side*14.8f,30,.009f,.15f,0xd1cec2,4098);
   for(int j=-1;j<2;j+=2){
    float at=x+6.9f*j;
    part(at,0,side*15.55f,.21f,.15f,.21f,0x46444b,1028,64000+i);
    part(at,.15f,side*15.55f,.14f,.12f,.14f,0xb4dcff,33799,64000+i);
   }
  }
  if(i>1&&i<19)part(x,.001f,0,14,.008f,.29f,0xdedbd3,4098);
 }
 for(int s=-1;s<=1;s+=2){
  for(int j=1;j<=6;j++)part(667,.001f,s*(.9f+1.88f*j),13,.01f,1.09f,0xe1dfd6,4098);
  for(int k=0;k<9;k++)part(85+k*1.84f,.001f,s*4.06f,1.07f,.01f,.11f,0xdcb046,4098);
  for(int j=0;j<=13;j++){
   int id=64040+(s+1)*8+j;
   float z=s*(5.2f+j*2.62f);
   part(85,0,z,.46f,1.88f,.46f,0x9b5843,1027,id);
   part(85,1.88f,z,.55f,.13f,.55f,0xc8c3b2,1024,id);
   if(j<13){
    part(85,0,z+s*1.31f,.27f,.49f,2.2f,0x835040,1027,id);
    for(int p=1;p<=10;p++)part(85,.49f,z+s*p*.238f,.042f,1.18f,.042f,0x25363e,1028,id);
    for(int p=0;p<2;p++)part(85,.64f+p*.84f,z+s*1.31f,.06f,.062f,2.23f,0x365359,1028,id);
   }
  }
 }
 for(int i=0;i<4;i++)part(111+i*3.f,.002f,0,1.59f,.012f,.12f,0xebb95d,4098);
 // Windbreaks following the service tracks, clear of the taxi and takeoff paths.
 for(int s=-1;s<=1;s+=2)for(int j=0;j<68;j++){
  U salt=HighStreet::hash(387+j*5+s);
  int id=64200+(s>0?68:0)+j;
  float x=86.f+j*8.4f,z=s*(36.8f+float(salt%10)*.18f);
  float tall=1.12f+(salt%15)*.046f;
  for(int u=0;u<6;u++){
   float h=tall+.091f*((salt>>(u*3))&3u);
   part(x+(u-2.5f)*1.4f,-.24f,z,1.41f,h,1.75f,HighStreet::tint(0x425c31,int((salt>>(u*3))&15)),1032,id);
  }
  if(j%3==0){
   part(x,-.24f,z, .42f,4.35f,.44f,0x594434,1030,id);
   for(int k=0;k<11;k++){
    float a=k*2.39996f,r=k*.218f;
    float w=2.66f-.086f*k;
    part(x+r*cosf(a),3.62f-.17f*k+.09f*(salt%10),z+r*sinf(a),w,w*1.23f,w,
      HighStreet::tint(0x385631,int((salt>>(k*2))&31)),1032,id);
   }
  }
 }
 // A windsock and markers at the threshold make the entrance legible.
 part(97,0,-17,.15f,6,.15f,0x999995,1028,64100);
 for(int j=0;j<10;j++)part(97+.28f*j,5.6f-.06f*j,-17,.29f,.57f-.035f*j,.59f-.035f*j,j%2?0xf4eee1:0xe74c2a,1030,64100);
 return n;
}
}
