// Resting fragments retain one editable collision shape. Once supported,
// subdivide their visible faces into chipped brick courses, aggregate or
// split timber, in the part's own axes. Waking or recutting the part
// invalidates this decoration through the normal pose-dirty page.
namespace StreetBreak {
static Pool<B> dress;
static int detailed;
static U tone(U ink,float gain){
 U value=ink&0xff000000u;
 for(int j=0;j<24;j+=8)value|=U(clamp(((ink>>j)&255)*gain,0,255))<<j;
 return value;
}
static void restingSurface(int k,Draw& target){
 const auto m=models[k];
 int mat=m.mat&255;
 bool wood=mat==6,brick=mat==3,glass=mat==5;
 if((!wood&&!brick&&!glass&&mat!=0)||longest(m.h)<.072f)return;
 float pitch=(m.rgb&0x08000000u)?(int(m.mat)>>16)/8192.f:0;
 Basis basis=rotation(m.yaw,m.tilt,pitch);
 int u=majorAxis(m.h),v=(u+1)%3,w=(u+2)%3;
 if(axis(m.h,v)<axis(m.h,w)){int swap=v;v=w;w=swap;}
 float length=axis(m.h,u)*2,width=axis(m.h,v)*2,depth=axis(m.h,w)*2;
 int rows=int(clamp(width/(wood?.088f:brick?.127f:.21f),1,5));
 int cols=int(clamp(length/(wood?.66f:brick?.235f:.31f)+.84f,1,6));
 bool first=true;
 for(int j=0;j<rows;j++){
  float x0=0;
  for(int i=0;i<cols;i++){
   U seed=mix(k*947u+j*97u+i*13u);
   float shift=brick?(j%2?.24f:-.24f):.41f*(noise(seed)-.5f);
   float x1=i==cols-1?length:(i+1+shift)*length/cols;
   float h=mx(.002f,.5f*depth-(glass?0:mn(depth*.17f,.027f)*noise(seed+1)));
   float y=width/rows;
   V local=flat.col(u)*(.5f*(x0+x1-length))+flat.col(v)*((j+.5f)*y-.5f*width);
   V ext=flat.col(u)*((x1-x0)*.487f)+flat.col(v)*(y*.485f)+flat.col(w)*h;
   Draw piece=m;piece.p=m.p+basis.turn(local);piece.h=ext;
   piece.rgb=tone(m.rgb,.81f+.31f*noise(seed+2));
   if(first){target=piece;first=false;}else emit(piece);
   ++detailed;
   // One sharp arris per exposed split. It is rooted just inside the
   // parent. Nothing is placed on a guessed ground plane or left behind.
   if(!glass&&depth>.043f&&noise(seed+3)>.53f){
    V face=flat.col(w)*(basis.col(w).y>=0?1.f:-1.f);
    V tip=face*h+flat.col(u)*((x1-x0)*.25f)+flat.col(v)*(y*(noise(seed+4)-.5f)*.69f);
    piece.p+=basis.turn(tip);
    piece.h=flat.col(u)*mn(wood?.139f:.063f,(x1-x0)*.24f)+flat.col(v)*mn(.042f,y*.13f)+flat.col(w)*mn(.029f,depth*.21f);
    piece.rgb=tone(m.rgb,1.11f+.23f*noise(seed+5));
    emit(piece);++detailed;
   }
   x0=x1;
  }
 }
}
static void drawResting(int batches){
 detailed=0;
 for(int j=0;j<batches;j++){
  auto& b=view06[j];
  for(int i=0;i<b.n&&b.start+i<MAX_DRAW;i++){
   int k=j*256+b.slots[i];if(!dress[k]||parts[k].paint||!building(boxes[parts[k].src].group/100))continue;
   restingSurface(k,visible[b.start+i]);
  }
 }
}
}
