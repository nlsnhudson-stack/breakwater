// Included inside Phys::Patch. The serialized centre and velocity describe
// both endpoints, so playback does not need the original flight probes.
// Test a finite cylinder and its two hemispheres against each scan line.
// Only the cross section is sampled. Along the entire edge track the
// intersection is continuous, even at several metres per simulation tick.
void Operation::swept(int m){
 V path=w.travel;int u=majorAxis(mag(path)),v=(u+1)%3,d=(u+2)%3;
 if(axis(path,u)<0)path=-path;
 const double x=axis(path,u),y=axis(path,v),z=axis(path,d);
 const double span=x*x+y*y+z*z,side=y*y+z*z;
 const double r=w.rad;
 // Align joints in world/rest coordinates. A subsequent sweep cuts the
 // same cells, regardless of how the original wall was split into strips.
 const double step=lower(.155,upper(.055,r*.345));
 auto spacing=[&](int k){return m==3&&k==1?.105:step;};
 const double dv=spacing(v),dd=spacing(d);
 auto sample=[&](double by,double bz,int j,int k,double& lo,double& hi){
  // Variations are stable per original course. They only reduce the
  // effective reach, so a close pass outside the radius stays a miss.
  U grain=U(j)*7639u+U(k)*757u+U(w.row)*17u;
  double rag=m==5?.136:m==6?.104:m==4?.031:.074;
  double radius=r*(1.-rag*noise(grain)),rr=radius*radius;
  lo=1.e9;hi=-1.e9;
  auto cap=[&](double sign){
   double b=by-sign*y,c=bz-sign*z;
   double room=rr-b*b-c*c;
   if(room<=0)return;
   double half=__builtin_sqrt(room);
   lo=lower(lo,sign*x-half);hi=upper(hi,sign*x+half);
  };
  cap(-1);cap(1);
  if(side>1.e-13&&x>1.e-8){
   // The nearest point is interior iff -span <= dot(P,path) <= span.
   double along=y*by+z*bz,across=y*bz-z*by;
   double room=rr*side-across*across;
   if(room>0){
    double edge=__builtin_sqrt(span*room),mid=x*along;
    double a=upper((mid-edge)/side,(-span-along)/x);
    double b=lower((mid+edge)/side,(span-along)/x);
    if(b>a){lo=lower(lo,a);hi=upper(hi,b);}
   }
  }
 };
 // Coordinates relative to the strike retain precision on the far bank.
 double a[3],b[3];
 for(int i=0;i<3;i++){a[i]=double(axis(w.lo,i))-axis(w.hit,i);b[i]=a[i]+axis(w.s,i);}
 auto box=[&](double x0,double x1,double y0,double y1,double z0,double z1,bool cut=false){
  if(x1<=x0||y1<=y0||z1<=z0)return;
  V p{},h{};
  auto coord=[&](int k,double low,double high){
   setAxis(p,k,float(axis(w.hit,k)+(low+high)*.5));setAxis(h,k,float((high-low)*.5));
  };
  coord(u,x0,x1);coord(v,y0,y1);coord(d,z0,z1);
  if(output)output[count]={p,h,cut};
  ++count;
 };
 const double cy=axis(w.hit,v),cz=axis(w.hit,d);
 auto band=[&](int k,double at,double pitch,double extent,double& low,double& high){
  low=upper(a[k],down((at-extent-r)/pitch)*pitch-at);
  high=lower(b[k],-down(-(at+extent+r)/pitch)*pitch-at);
 };
 double y0,y1,z0,z1;
 band(v,cy,dv,__builtin_fabs(y),y0,y1);band(d,cz,dd,__builtin_fabs(z),z0,z1);
 if(y1<=y0||z1<=z0){leaf(w.lo,w.s,false);return;}
 box(a[u],b[u],a[v],b[v],a[d],z0);
 box(a[u],b[u],a[v],b[v],z1,b[d]);
 box(a[u],b[u],a[v],y0,z0,z1);
 box(a[u],b[u],y1,b[v],z0,z1);
 for(double l=z0;l<z1;){
  int k=down((l+cz)/dd+1.e-7);double h=lower(z1,(k+1)*dd-cz);
  if(h<=l)h=z1;
  for(double bot=y0;bot<y1;){
   int j=down((bot+cy)/dv+1.e-7);double top=lower(y1,(j+1)*dv-cy);
   if(top<=bot)top=y1;
   double left,right;
   sample((bot+top)*.5,(l+h)*.5,j,k,left,right);
   left=upper(left,a[u]);right=lower(right,b[u]);
   // Roundoff at kilometre-scale map coordinates must not turn one
   // shared boundary into a fresh splinter on an identical second pass.
   if(right-left>.00075&&top-bot>.00075&&h-l>.00075){
    if(left-a[u]<.001)left=a[u];
    if(b[u]-right<.001)right=b[u];
    box(a[u],left,bot,top,l,h);
    box(left,right,bot,top,l,h,true);
    box(right,b[u],bot,top,l,h);
   }else box(a[u],b[u],bot,top,l,h);
   bot=top;
  }
  l=h;
 }
}
