// Clay: solid shapes given as functions of a point (less than nothing inside),
// turned into a mesh, thinned out for the distance, and measured for how much
// sky each point of the surface sees. Used once, when the people are made.
export const clamp=(x,a=0,b=1)=>x<a?a:x>b?b:x
export const mix=(a,b,t)=>a+(b-a)*t
export const ramp=(a,b,x)=>{x=clamp((x-a)/(b-a));return x*x*(3-2*x)}
export const bell=(x,c,w)=>{x=(x-c)/w;return Math.exp(-x*x)}
const {abs,min,max,sqrt,floor,sign,hypot,pow}=Math
// Soft joins: k is how wide the fillet is.
export const join=(a,b,k)=>{const h=max(k-abs(a-b),0)/k;return min(a,b)-h*h*k*.25}
export const both=(a,b,k)=>-join(-a,-b,k)
export const cut=(a,b,k)=>-join(-a,b,k)
export const ball=(x,y,z,cx,cy,cz,r)=>sqrt((x-cx)**2+(y-cy)**2+(z-cz)**2)-r
export const egg=(x,y,z,cx,cy,cz,rx,ry,rz)=>{const a=(x-cx)/rx,b=(y-cy)/ry,c=(z-cz)/rz,k=sqrt(a*a+b*b+c*c),g=sqrt((a/rx)**2+(b/ry)**2+(c/rz)**2);return g<1e-6?-min(rx,ry,rz):k*(k-1)/g}
// A rod between two points, thicker at one end if asked.
export const rod=(x,y,z,a,b,ra,rb=ra)=>{const dx=b[0]-a[0],dy=b[1]-a[1],dz=b[2]-a[2],px=x-a[0],py=y-a[1],pz=z-a[2],t=clamp((px*dx+py*dy+pz*dz)/(dx*dx+dy*dy+dz*dz));return hypot(px-dx*t,py-dy*t,pz-dz*t)-mix(ra,rb,t)}
export const box=(x,y,z,cx,cy,cz,hx,hy,hz,r=0)=>{const a=abs(x-cx)-hx+r,b=abs(y-cy)-hy+r,c=abs(z-cz)-hz+r;return hypot(max(a,0),max(b,0),max(c,0))+min(max(a,b,c),0)-r}
// Turn a point about a centre, in the plane of two axes.
export const spin=(a,b,ca,cb,t)=>{const c=Math.cos(t),s=Math.sin(t);a-=ca;b-=cb;return[ca+a*c-b*s,cb+a*s+b*c]}
// Sections along a length, joined by a smooth curve. Rows: [along, ...values].
export function curve(rows,steps=256){
 const n=rows[0].length-1,lo=rows[0][0],hi=rows.at(-1)[0],t=new Float64Array((steps+1)*n)
 const slope=(i,k)=>{const a=rows[max(0,i-1)],b=rows[min(rows.length-1,i+1)],o=rows[i];if(i&&i<rows.length-1&&(o[k]-a[k])*(b[k]-o[k])<=0)return 0;return(b[k]-a[k])/(b[0]-a[0])}
 for(let s=0,i=0;s<=steps;s++){const x=mix(lo,hi,s/steps);while(i<rows.length-2&&rows[i+1][0]<x)i++;const a=rows[i],b=rows[i+1],h=b[0]-a[0],u=clamp((x-a[0])/h),u2=u*u,u3=u2*u
  for(let k=1;k<=n;k++)t[s*n+k-1]=a[k]*(2*u3-3*u2+1)+slope(i,k)*h*(u3-2*u2+u)+b[k]*(3*u2-2*u3)+slope(i+1,k)*h*(u3-u2)}
 const scale=steps/(hi-lo);return{n,lo,hi,at(x,k){x=(x-lo)*scale;if(x<=0)return t[k];if(x>=steps)return t[steps*n+k];const i=x|0;return t[i*n+k]+(t[i*n+n+k]-t[i*n+k])*(x-i)}}
}
// Distance out from a section with its own reach in front, behind and beside.
export const section=(a,b,front,back,side,p=2)=>{const u=abs(a)/(a>0?front:back),v=abs(b)/side,r=p===2?sqrt(u*u+v*v):pow(pow(u,p)+pow(v,p),1/p);return r<1e-5?-min(front,back,side):sqrt(a*a+b*b)*(1-1/r)}
// ---- Noise --------------------------------------------------------------------
const seedOf=(x,y,z)=>{let h=Math.imul(x,374761393)+Math.imul(y,668265263)+Math.imul(z,2147483647)|0;h=Math.imul(h^h>>>13,1274126177);return((h^h>>>16)>>>0)/4294967296}
export function noise(x,y,z){const i=floor(x),j=floor(y),k=floor(z);x-=i;y-=j;z-=k;x=x*x*(3-2*x);y=y*y*(3-2*y);z=z*z*(3-2*z)
 const l=(a,b,t)=>a+(b-a)*t;return l(l(l(seedOf(i,j,k),seedOf(i+1,j,k),x),l(seedOf(i,j+1,k),seedOf(i+1,j+1,k),x),y),l(l(seedOf(i,j,k+1),seedOf(i+1,j,k+1),x),l(seedOf(i,j+1,k+1),seedOf(i+1,j+1,k+1),x),y),z)*2-1}
// Creases: sharp along their tops, soft between, 0 to 1.
export const crease=(x,y,z)=>{const n=1-abs(noise(x,y,z));return n*n*n}
// ---- From clay to a mesh ----------------------------------------------------------
export function mesh(f,lo,hi,step){
 const nx=Math.ceil((hi[0]-lo[0])/step)+1,ny=Math.ceil((hi[1]-lo[1])/step)+1,nz=Math.ceil((hi[2]-lo[2])/step)+1,d=new Float32Array(nx*ny*nz).fill(1),B=4
 const X=i=>lo[0]+i*step,Y=j=>lo[1]+j*step,Z=k=>lo[2]+k*step,at=(i,j,k)=>(k*ny+j)*nx+i,far=step*B*1.75
 // Blocks nowhere near the surface are left out.
 for(let k=0;k<nz;k+=B)for(let j=0;j<ny;j+=B)for(let i=0;i<nx;i+=B){const c=f(X(i+1.5),Y(j+1.5),Z(k+1.5)),skip=abs(c)>far;for(let c2=k;c2<min(k+B,nz);c2++)for(let b=j;b<min(j+B,ny);b++)for(let a=i;a<min(i+B,nx);a++)d[at(a,b,c2)]=skip?c:f(X(a),Y(b),Z(c2))}
 const id=new Int32Array(nx*ny*nz).fill(-1),p=[]
 for(let k=0;k<nz-1;k++)for(let j=0;j<ny-1;j++)for(let i=0;i<nx-1;i++){
  let m=0;for(let c=0;c<8;c++)if(d[at(i+(c&1),j+(c>>1&1),k+(c>>2))]<0)m|=1<<c;if(m===0||m===255)continue
  let sx=0,sy=0,sz=0,n=0;const edge=(a,b)=>{const u=m>>a&1,v=m>>b&1;if(u===v)return;const da=d[at(i+(a&1),j+(a>>1&1),k+(a>>2))],db=d[at(i+(b&1),j+(b>>1&1),k+(b>>2))],t=da/(da-db);sx+=mix(a&1,b&1,t);sy+=mix(a>>1&1,b>>1&1,t);sz+=mix(a>>2,b>>2,t);n++}
  edge(0,1);edge(2,3);edge(4,5);edge(6,7);edge(0,2);edge(1,3);edge(4,6);edge(5,7);edge(0,4);edge(1,5);edge(2,6);edge(3,7)
  id[at(i,j,k)]=p.length/3;p.push(X(i+sx/n),Y(j+sy/n),Z(k+sz/n))}
 const t=[];const quad=(a,b,c,e,flip)=>{if(a<0||b<0||c<0||e<0)return;flip?t.push(a,c,b,b,c,e):t.push(a,b,c,b,e,c)}
 for(let k=1;k<nz-1;k++)for(let j=1;j<ny-1;j++)for(let i=1;i<nx-1;i++){const s=d[at(i,j,k)]<0
  if(s!==d[at(i+1,j,k)]<0)quad(id[at(i,j-1,k-1)],id[at(i,j,k-1)],id[at(i,j-1,k)],id[at(i,j,k)],!s)
  if(s!==d[at(i,j+1,k)]<0)quad(id[at(i-1,j,k-1)],id[at(i-1,j,k)],id[at(i,j,k-1)],id[at(i,j,k)],!s)
  if(s!==d[at(i,j,k+1)]<0)quad(id[at(i-1,j-1,k)],id[at(i,j-1,k)],id[at(i-1,j,k)],id[at(i,j,k)],!s)}
 const v=Float64Array.from(p),g=[0,0,0]
 // Settle each point on to the surface itself.
 for(let r=0;r<2;r++)for(let i=0;i<v.length;i+=3){const c=f(v[i],v[i+1],v[i+2]);slope(f,v[i],v[i+1],v[i+2],step*.4,g);const l=hypot(...g);if(l<1e-6)continue;const m=clamp(c/l,-step*.5,step*.5)/l;for(let a=0;a<3;a++)v[i+a]-=g[a]*m}
 return{v,t:Uint32Array.from(t)}
}
export function slope(f,x,y,z,h,o){o[0]=(f(x+h,y,z)-f(x-h,y,z))/(2*h);o[1]=(f(x,y+h,z)-f(x,y-h,z))/(2*h);o[2]=(f(x,y,z+h)-f(x,y,z-h))/(2*h);return o}
// Fewer triangles for the same shape: edges that matter least go first. `care`
// says how much more a place matters than the rest.
export function thin({v,t},want,care){
 const nv=v.length/3;let n=t.length/3;v=Float64Array.from(v);const T=Uint32Array.from(t),dead=new Uint8Array(n),dirty=new Uint8Array(n),q=new Float64Array(nv*10),N=new Float64Array(n*3),err=new Float64Array(n*4)
 const face=(i,o,k)=>{const a=T[i*3]*3,b=T[i*3+1]*3,c=T[i*3+2]*3,ux=v[b]-v[a],uy=v[b+1]-v[a+1],uz=v[b+2]-v[a+2],wx=v[c]-v[a],wy=v[c+1]-v[a+1],wz=v[c+2]-v[a+2];let x=uy*wz-uz*wy,y=uz*wx-ux*wz,z=ux*wy-uy*wx;const l=hypot(x,y,z)||1;o[k]=x/l;o[k+1]=y/l;o[k+2]=z/l;return l}
 for(let i=0;i<n;i++){const l=face(i,N,i*3),a=T[i*3]*3,x=N[i*3],y=N[i*3+1],z=N[i*3+2],e=-(x*v[a]+y*v[a+1]+z*v[a+2]),w=(care?care(v[a],v[a+1],v[a+2]):1)*l*1e4,m=[x*x,x*y,x*z,x*e,y*y,y*z,y*e,z*z,z*e,e*e];for(let c=0;c<3;c++){const o=T[i*3+c]*10;for(let k=0;k<10;k++)q[o+k]+=m[k]*w}}
 const s=new Float64Array(10),cost=(x,y,z)=>s[0]*x*x+2*s[1]*x*y+2*s[2]*x*z+2*s[3]*x+s[4]*y*y+2*s[5]*y*z+2*s[6]*y+s[7]*z*z+2*s[8]*z+s[9]
 const best=[0,0,0],edge=(a,b)=>{for(let k=0;k<10;k++)s[k]=q[a*10+k]+q[b*10+k];const D=s[0]*(s[4]*s[7]-s[5]*s[5])-s[1]*(s[1]*s[7]-s[5]*s[2])+s[2]*(s[1]*s[5]-s[4]*s[2]);a*=3;b*=3
  const mx=(v[a]+v[b])/2,my=(v[a+1]+v[b+1])/2,mz=(v[a+2]+v[b+2])/2,l=(v[a]-v[b])**2+(v[a+1]-v[b+1])**2+(v[a+2]-v[b+2])**2
  if(abs(D)>1e-7){const x=-(s[3]*(s[4]*s[7]-s[5]*s[5])-s[1]*(s[6]*s[7]-s[5]*s[8])+s[2]*(s[6]*s[5]-s[4]*s[8]))/D,y=-(s[0]*(s[6]*s[7]-s[8]*s[5])-s[3]*(s[1]*s[7]-s[5]*s[2])+s[2]*(s[1]*s[8]-s[6]*s[2]))/D,z=-(s[0]*(s[4]*s[8]-s[5]*s[6])-s[1]*(s[1]*s[8]-s[6]*s[2])+s[3]*(s[1]*s[5]-s[4]*s[2]))/D
   if((x-mx)**2+(y-my)**2+(z-mz)**2<l){best[0]=x;best[1]=y;best[2]=z;return cost(x,y,z)+l*1e-3}}
  const c0=cost(v[a],v[a+1],v[a+2]),c1=cost(v[b],v[b+1],v[b+2]),c2=cost(mx,my,mz);if(c0<=c1&&c0<=c2){best[0]=v[a];best[1]=v[a+1];best[2]=v[a+2];return c0+l*1e-3}if(c1<=c2){best[0]=v[b];best[1]=v[b+1];best[2]=v[b+2];return c1+l*1e-3}best[0]=mx;best[1]=my;best[2]=mz;return c2+l*1e-3}
 const weigh=i=>{for(let c=0;c<3;c++)err[i*4+c]=edge(T[i*3+c],T[i*3+(c+1)%3]);err[i*4+3]=min(err[i*4],err[i*4+1],err[i*4+2])}
 for(let i=0;i<n;i++)weigh(i);let live=n,first,list;const gone=new Uint8Array(nv)
 const refs=()=>{first=new Uint32Array(nv+1);for(let i=0;i<n;i++)if(!dead[i])for(let c=0;c<3;c++)first[T[i*3+c]+1]++;for(let i=0;i<nv;i++)first[i+1]+=first[i];const at=first.slice();list=new Uint32Array(live*3);for(let i=0;i<n;i++)if(!dead[i])for(let c=0;c<3;c++)list[at[T[i*3+c]]++]=i}
 const o=[0,0,0];let stuck=0
 for(let pass=0;pass<260&&live>want;pass++){const had=live
  if(pass%3===0)refs();dirty.fill(0)
  // Only the cheapest few go in one round, so what is left stays even.
  const some=[],every=max(1,live/4000|0);for(let i=0,c=0;i<n;i++)if(!dead[i]&&++c%every===0)some.push(err[i*4+3]);some.sort((a,b)=>a-b);const limit=some[min(some.length-1,(some.length*(min(.95,(live>want*1.6?.10:.05)+stuck*.05))|0)+(pass>120?pass:0))]
  const extra=new Map()
  for(let i=0;i<n&&live>want;i++){if(dead[i]||dirty[i]||err[i*4+3]>limit)continue
   for(let c=0;c<3;c++){if(err[i*4+c]>limit)continue;const a=T[i*3+c],b=T[i*3+(c+1)%3];edge(a,b);const px=best[0],py=best[1],pz=best[2];let bad=false
    const around=a=>{const l=[];for(let r=first[a];r<first[a+1];r++)l.push(list[r]);const e=extra.get(a);if(e)l.push(...e);return l.filter(j=>!dead[j]&&(T[j*3]===a||T[j*3+1]===a||T[j*3+2]===a))}
    const ra=around(a),rb=around(b);let shared=0
    for(const [list_,me,other] of[[ra,a,b],[rb,b,a]])for(const j of list_){if(bad)break;const k=T[j*3]===me?0:T[j*3+1]===me?1:2,p1=T[j*3+(k+1)%3],p2=T[j*3+(k+2)%3];if(p1===other||p2===other){shared++;continue}
      const ax=v[p1*3]-px,ay=v[p1*3+1]-py,az=v[p1*3+2]-pz,bx=v[p2*3]-px,by=v[p2*3+1]-py,bz=v[p2*3+2]-pz,la=hypot(ax,ay,az)||1e-9,lb=hypot(bx,by,bz)||1e-9;if(abs(ax*bx+ay*by+az*bz)/(la*lb)>.998){bad=true;break}
      const nx=ay*bz-az*by,ny=az*bx-ax*bz,nz=ax*by-ay*bx,l=hypot(nx,ny,nz)||1;if((nx*N[j*3]+ny*N[j*3+1]+nz*N[j*3+2])/l<.25)bad=true}
    if(bad||shared!==4)continue
    const near=new Set();for(const r of[ra,rb])for(const j of r)for(let k=0;k<3;k++)near.add(T[j*3+k])
    // Never pinch: the two ends may share just the two corners beside the edge.
    const na=new Set(),both_=new Set();for(const j of ra)for(let k=0;k<3;k++)na.add(T[j*3+k]);for(const j of rb)for(let k=0;k<3;k++)if(na.has(T[j*3+k]))both_.add(T[j*3+k]);if(both_.size>4)continue
    v[a*3]=px;v[a*3+1]=py;v[a*3+2]=pz;for(let k=0;k<10;k++)q[a*10+k]+=q[b*10+k];gone[b]=1
    for(const j of rb){const has=T[j*3]===a||T[j*3+1]===a||T[j*3+2]===a;if(has){dead[j]=1;live--;continue}for(let k=0;k<3;k++)if(T[j*3+k]===b)T[j*3+k]=a;let e=extra.get(a);if(!e)extra.set(a,e=[]);e.push(j)}
    for(const j of[...ra,...rb])if(!dead[j]){face(j,N,j*3);weigh(j);dirty[j]=1}
    break}}
  // When the cheapest are all ones that would fold the surface, look further.
  stuck=had-live<had*.004?stuck+1:max(0,stuck-1)
  // What was added while the list was old is folded in with the next one.
  if((pass+1)%3)refs()
 }
 const map=new Int32Array(nv).fill(-1),V=[],R=[];for(let i=0;i<n;i++)if(!dead[i])for(let c=0;c<3;c++){const a=T[i*3+c];if(map[a]<0){map[a]=V.length/3;V.push(v[a*3],v[a*3+1],v[a*3+2])}R.push(map[a])}
 return{v:Float64Array.from(V),t:Uint32Array.from(R)}
}
