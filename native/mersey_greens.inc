static void parkland(){
 for(int k=0;k<2;k++){
  int x=k?-1740:3520,z=k?1500:-3280,top=k?26:86;
  F f=site(x,z,0,top-.05f);
  f.b(0,-.01f,-39,5.85f,.05f,42,0xac9479);
  for(int s=-1;s<=1;s+=2){
   f.b(30*s,-.018f,-51,60,.049f,3.78f,0xac9479);
   for(int q=-4;q<=4;q++){
    int u=(hash(k*4+q*7+s)%14)+38;
    tree(f.sub(s*u,0,q*11).item(),q+12,1.56f+.21f*(u%4));
    if(q%2==0)bench(f.sub(s*32,0,q*10,s<0?1:3).item());
    F border=f.sub((q+4)*6.34f*s+4*s,0,-58);
    border.item().b(0,-.05f,0,6.33f,.927f,.87f,0x93866a,brick);
    border.item().b(0,.872f,0,6.33f,.16f,.91f,stone,brick);
   }
   for(int q=0;q<5;q++){
    if(q>=2)tree(f.sub(s*(7+6*q),0,-55).item(),s+4*q,1.56f);
    if(q%2==0)lantern(f.sub(s*3.91f,0,-24-8*q).item());
    bench(f.sub(s*(7+6*q),0,-48.52f).item());
   }
   for(int j=0;j<top;j++){
    // Stone steps meet the summit path and the foot of each hill.
    F wall=site(x+2.38f*s,z+60+(top-j-.5f)*3.65f,0,j).item();
    wall.b(0,-1,0,.56f,2.15f,3.65f,0x938369,brick);
    wall.b(0,1.146f,0,.637f,.16f,3.67f,0xb2a486,brick);
    if(j%6==0)lantern(wall.sub(0,1.3f,0).item());
    float radius=60+(top-j-1)*3.42f;
    for(int q=0;q<9;q++){
     U h=hash(3217*s+433*j+17*q);
     float u=(.002f*(h%1000)-1)*radius;
     if(ab(u)<(s==1?32:10)||ab(u)>63)continue;
     float scale=1.37f+.01f*(h%129);
     tree(site(x+u,z+s*(radius-1.85f),0,j+.95f).item(),q+j,scale);
     if(ab(u)>22)tree(site(x+s*(radius-1.85f),z+u,0,j+.95f).item(),13+q+j,scale);
    }
   }
  }
  boards(f.sub(-7,0,-59),k?"OBSERVATORY":"CASTLE",teal);
  if(k)way(site(x,1655,1),18,5.3f,false);
  else {
   Parish::coach({{3520,-2901},{3664,-2886},{3761,-2967},{3905,-2922},{4022,-3022}},5.5f);
   boards(site(3527,-2896),"CASTLE",0x844836);
   boards(site(3932,-2925,1),"CASTLE",0x844836);
  }
 }
}
static void greens(){
 parkland();
}
