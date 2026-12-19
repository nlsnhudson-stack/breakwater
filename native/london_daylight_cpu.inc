// Four compact window rectangles, using only the existing shopWindows lane.
// Negative w selects London, -1 marks an empty list. Integer payloads use
// at most 24 bits so the std140 float round trip is exact.
static void londonPane(Frame& data,const Draw& d,V delta,float* score,bool broken=false){
 if(d.h.y<.38f||d.h.y>7.9f||d.tilt!=0||d.yaw!=0||(d.rgb&0x0c000000u))return;
 bool acrossX=d.h.x>d.h.z;
 float width=mx(d.h.x,d.h.z),depth=mn(d.h.x,d.h.z);
 if(depth>.36f||width<.33f||depth>width*.58f)return;
 float area=mn(6.f,width*d.h.y);
 float dy=mx(0.f,ab(delta.y)-d.h.y);
 float along=mx(0.f,ab(acrossX?delta.x:delta.z)-width);
 float normal=acrossX?delta.z:delta.x;
 float range=normal*normal+along*along+dy*dy*5.f;
 if(range>=400.f)return;
 float merit=(.48f+area)/(4.f+range)*(broken?.68f:1.f);
 if(merit<=score[3])return;
 int j=3;
 for(int i=0;i<4&&score[i]>0;++i){
  V q=d.p-data.shopWindows[i].xyz;
  if(dot(q,q)<.49f){
   if(merit<=score[i])return;
   j=i;break;
  }
 }
 while(j&&score[j-1]<merit){
  score[j]=score[j-1];data.shopWindows[j]=data.shopWindows[j-1];--j;
 }
 U w=U(mn(width*16.f+.5f,255.f)),h=U(d.h.y*16.f+.5f);
 U thick=U(depth*32.f+.5f);
 U layout=(d.rgb>>28)&7u;
 U bits=w|(h<<8)|(thick<<15)|(layout<<19)|(acrossX?1u<<22:0u);
 if(broken)bits|=1u<<23;
 data.shopWindows[j]={d.p,-float(bits)};
 score[j]=merit;
}

// The immutable city grid retains the dimensions of a cut pane after
// its draw disappears. Use its footprint only for diffuse daylight.
// Surviving strips still supply the sash test via their live draws.
static void londonOpenings(Frame& data,float* score){
 if(!removed||!gridStart||!gridRows||daylight<.05f)return;
 V p=data.eye;
 int x0=cell(p.x-8),x1=cell(p.x+8),z0=cellZ(p.z-8),z1=cellZ(p.z+8);
 for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++){
  int g=z*AX+x;
  for(int i=gridStart[g];i<gridStart[g+1];i++){
   int r=gridRows[i];
   if(!removed[r])continue;
   const Box& b=boxes[r];
   if((b.flags&255u)!=5u||ab(b.p.y-p.y)>4.5f)continue;
   V delta=b.p-p;
   if(dot(delta,delta)>100.f)continue;
   Draw aperture={b.p,b.s*.5f,b.rgb,b.flags,0,0};
   londonPane(data,aperture,delta,score,true);
  }
 }
}
