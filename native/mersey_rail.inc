// All railways are physical. Sleeper ends, platforms and the running rails
// can be cut by the same tools as the adjacent buildings.
static void rail(F line,int distance,bool underground=false,bool raised=true){
 for(int x=0;x<distance;x+=12){
  F a=line.sub(x+6,0,0).item();
  a.b(0,-.31f,0,12,.31f,4.3f,0x625d58);
  for(int i=0;i<12;i++)a.b(i-5.5f,0,0,.22f,.106f,2.49f,0x554839,wood);
  for(int i=-1;i<=1;i+=2)a.b(0,.106f,i*.718f,12,.11f,.105f,0x979699,metal);
  if(underground){
   if(x%24==0)a.b(0,5.81f,0,1.45f,.072f,.26f,0xede9ce,lamp);
   for(int i=-1;i<=1;i+=2){
    float h=line.o.z+x+6-merseyOrigin.z;
    bool platform=i<0&&h-480*fl(h/480)<96;
    if(!platform)a.b(0,-.64f,i*2.6f,12,7.1f,.3f,0x665f5a,brick);
   }
  }else if(raised){
   if(x%48==0){
    a.b(0,-9.4f,0,1.46f,8.96f,3.23f,0x908880,brick);
    a.b(0,-.89f,0,2.66f,.61f,4.31f,stone);
   }
   for(int s=-1;s<=1;s+=2)a.b(0,-.38f,s*2.13f,12,.65f,.127f,0x435d59,metal);
  }
 }
}
static void transport(){
 rail(site(-300,-1920,1,-7.43f),4320,true,false);
 for(int i=-4;i<=4;i++){
  float z=i*480.f;F p=site(-302,z,1,-6.57f);
  p.b(16,5.424f,-5,32,.136f,10,0x776e63);p.b(74,5.424f,-5,44,.136f,10,0x776e63);
  p.b(42,5.424f,-2.25f,20,.136f,4.5f,0x776e63);
  block(-319,.001f,z+39,14,.053f,46,0xb1a799,0);
  block(-313,.001f,z+56,22,.053f,6,0xb1a799,0);
  p.b(48,-1.39f,-5,96,1.39f,10,0xb1a897);
  p.b(48,.002f,-.35f,96,.027f,.19f,0xf7bc21);
  p.b(48,0,-9.88f,96,5.6f,.244f,0xd8ceb6,brick);
  p.b(48,2.59f,-9.69f,96,.35f,.14f,0x174762);
  for(int j=0;j<4;j++){
   float x=9+23*j;
   F f=p.sub(x,0,-2.43f).item();f.b(0,0,0,.48f,5.57f,.51f,teal,metal);
   f.b(0,5.14f,0,.64f,.42f,2.34f,iron,metal);
   bench(p.sub(x,0,-4.13f).item());
   F sign=p.sub(x,2.3f,-2.f,2).item();
   sign.b(0,0,0,4.5f,.89f,.12f,navy,metal);
   sign.text(i==0?"HIGH STREET":i<0?"NORTH LINE":"SOUTH LINE",0,.26f,-.081f,.37f,chalk);
   mount(p.sub(x+4,0,-4),5.52f,chalk);
  }
  for(int j=0;j<36;j++)p.b(32+j*.535f,-.02f,-7, .537f,(j+1)*.1825f,3.6f,stone);
  F top=site(-309,z+51,1).item();
  for(int j=-1;j<=1;j+=2){
   top.b(-9,0,j*2.02f,19,1,.14f,teal,metal);
   top.b(0,0,j*2.02f,.12f,3.3f,.12f,iron,metal);
  }
  F sign=top.sub(0,0,0,1);
  sign.text("UNDERGROUND",0,2.89f,.108f,.355f,chalk);
  sign.b(0,2.7f,0,4.4f,.8f,.18f,navy,metal);
  sign.text("UNDERGROUND",0,2.89f,-.108f,.355f,chalk);
 }
 for(int s=-1;s<=1;s+=2){
  rail(site(-1500,1680*s,0,7.2f),3000);
  rail(site(1500*s,-1680,1,7.2f),3360);
  rail(site(1500*s,840,s>0?0:2,7.2f),1584);
  for(int i=0;i<12;i++)rail(site(-780+4*s,416-12*i,3,.08f+i*.647f),12,false,false);
  rail(site(-780+4*s,272,3,7.2f),1956);
 }
}
