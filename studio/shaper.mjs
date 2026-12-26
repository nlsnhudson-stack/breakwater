// Turns a short description of a vehicle into a body made of small blocks.
// The body is a smooth shape filled in on a grid. Matching neighbours are then
// joined, so a flat door costs one block and only the curves cost more. Every
// corner that shows is then moved onto the smooth surface, and onto the edge of
// the window, lamp or wheel arch beside it. The engine draws those corners and
// breaks the plain blocks. Axes: forward, up, right. This file reads no files.
const clamp=(v,a,b)=>Math.min(b,Math.max(a,v)),mix=(a,b,t)=>a+(b-a)*t,sq=v=>v*v
const ramp=(v,a,b)=>clamp((v-a)/(b-a),0,1)
const line=pts=>x=>{let i=0;while(i<pts.length-2&&x>pts[i+1][0])i++;const a=pts[i],b=pts[i+1];return mix(a[1],b[1],ramp(x,a[0],b[0]))}
const soft=(f,r)=>x=>{let s=0;for(let k=-3;k<=3;k++)s+=f(x+k*r/3);return s/7}
export const ink={PAINT:'#000000',DARK:'#161d27',SEAM:'#0b111b',GLASS:'#729eb4',TYRE:'#17181d',LAMP:'#fff3c3',AMBER:'#ff9e28',RED:'#ed2931',CHROME:'#c9d3d4',STEEL:'#56616b',BLUE:'#1559b5',WHITE:'#f4f4ee'}
const {PAINT,DARK,SEAM,GLASS,TYRE,LAMP,AMBER,RED,CHROME,STEEL,BLUE,WHITE}=ink
// Finishes, as the engine numbers them.
export const coats={paint:0,head:1,brake:2,plain:3,metal:4,signal:5,glass:8,glow:9,blueA:11,blueB:12}
const C=coats
const rows={A:'25755',B:'65656',C:'34443',D:'65556',E:'74647',F:'74644',G:'34553',H:'55755',I:'72227',J:'11153',K:'55655',L:'44447',M:'57755',N:'57775',O:'25552',P:'65644',Q:'25573',R:'65655',S:'34216',T:'72222',U:'55557',V:'55552',W:'55775',X:'55255',Y:'55222',Z:'71247',0:'75557',1:'26227',2:'71747',3:'71317',4:'55711',5:'74717',6:'74757',7:'71122',8:'75757',9:'75717','-':'00700'}

// A set of blocks being built, with the small parts every vehicle shares.
const side=[-1,1]
// A ring made facing sideways, turned to face forwards.
function turnBlock(b,x,z){
 const c=[],cn=[];for(let k=0;k<8;k++){const from=k>>2|(k&2)|(k&1)<<2;for(const i of [2,1,0]){c.push(b.c[3*from+i]);cn.push(b.cn[3*from+i])}}
 b.p=[b.p[2]+x,b.p[1],b.p[0]+z];b.s=[b.s[2],b.s[1],b.s[0]];b.c=c;b.cn=cn}
export function bench(){
 const blocks=[]
 const B={blocks,
  box(zone,p,s,color=PAINT,coat=color===PAINT?C.paint:C.plain,rake=0,n){if(s.every(v=>v>.0015))blocks.push({p,s,zone,color,coat,mat:coat===C.glass?5:4,rake,...(n?{n}:{})})},
  text(zone,str,x,y,z,size,color,side=0,coat=side?C.plain:C.glow,back=false){
   const w=str.length;for(let c=0;c<w;c++){const bits=rows[str[c]];if(!bits)continue
    for(let r=0;r<5;r++)for(let a=0;a<3;){if(!(+bits[r]>>(2-a)&1)){a++;continue}let e=a;while(e<2&&+bits[r]>>(1-e)&1)e++
     const off=(c*4+(a+e)/2-2*w+.5)*size,len=(e-a+1)*size;B.box(zone,[x+(side?side*off:0),y+(2-r)*size,z+(side?0:back?off:-off)],side?[len,size,.012]:[.012,size,len],color,coat);a=e+1}}},
  // A block given by its eight corners. The first bit of a corner's number is
  // forward, the second up, the third right. n: which way each corner faces.
  hex(zone,P,color=PAINT,coat=color===PAINT?C.paint:C.plain,n,skip=0){
   const lo=[9e9,9e9,9e9],hi=[-9e9,-9e9,-9e9];for(const q of P)for(let i=0;i<3;i++){lo[i]=Math.min(lo[i],q[i]);hi[i]=Math.max(hi[i],q[i])}
   for(let i=0;i<3;i++)if(hi[i]-lo[i]<.002){lo[i]-=.001;hi[i]+=.001}
   const c=[],cn=[];P.forEach((q,k)=>{for(let i=0;i<3;i++){c.push(Math.round(1e4*(q[i]-(k>>i&1?hi[i]:lo[i]))));cn.push(n?Math.round(127*n[k][i]):0)}})
   blocks.push({p:lo.map((v,i)=>(v+hi[i])/2),s:lo.map((v,i)=>hi[i]-v),zone,color,coat,mat:coat===C.glass?5:4,rake:0,c,cn,loose:1,...(skip?{skip}:{})})},
  // A shape drawn through a row of rectangles, each [x, y, z, first size, second
  // size]. Along x those are height and width, along y length and width.
  loft(zone,list,color=PAINT,coat=color===PAINT?C.paint:C.plain,{axis='x',round=1}={}){
   for(let i=0;i<list.length-1;i++){const P=[],N=[],a=list[i],b=list[i+1],up=axis==='x'?b[0]>a[0]:b[1]>a[1]
    for(let k=0;k<8;k++){const X=k&1,Y=k>>1&1,Z=k>>2,q=((axis==='x'?X:Y)===1)===up?b:a,e=Z?1:-1
     if(axis==='x'){P.push([q[0],q[1]+(Y?.5:-.5)*q[3],q[2]+e*q[4]/2]);N.push([0,(Y?1:-1)*.7071,e*.7071])}else{P.push([q[0]+(X?.5:-.5)*q[3],q[1],q[2]+e*q[4]/2]);N.push([(X?1:-1)*.7071,0,e*.7071])}}
    B.hex(zone,P,color,coat,round?N:null)}},
  // Part of a ring, seen from the side. a and b are angles, q and r how far out.
  arc(zone,x,y,a,b,q,r,z0,z1,color,coat,{z2=z0,z3=z1,smooth=true,skip}={}){
   const m=(a+b)/2,up=Math.abs(Math.sin(m))>Math.abs(Math.cos(m)),P=[],n=[]
   for(let k=0;k<8;k++){const X=k&1,Y=k>>1&1,Z=k>>2,out=up?(Math.sin(m)>0?Y:1-Y):(Math.cos(m)>0?X:1-X),round=up?(Math.sin(m)>0?1-X:X):(Math.cos(m)>0?Y:1-Y),t=round?b:a,d=out?r:q
    P.push([x+Math.cos(t)*d,y+Math.sin(t)*d,out?(Z?z3:z2):(Z?z1:z0)]);n.push([Math.cos(t)*(out?1:-1),Math.sin(t)*(out?1:-1),0])}
   B.hex(zone,P,color,coat,smooth?n:null,skip)},
  // A flat round thing facing sideways or forwards, in rows.
  disc(zone,x,y,z,r,thick,face,color,coat,g=.03,hole=0){
   if(hole){const n=Math.max(8,Math.min(20,Math.round(2*Math.PI*r/Math.max(.05,g*2))));for(let k=0;k<n;k++){const a=2*Math.PI*k/n,b=2*Math.PI*(k+1)/n
     if(face==='z')B.arc(zone,x,y,a,b,hole,r,z-thick/2,z+thick/2,color,coat);else{const L=B.blocks.length;B.arc(zone,0,y,a,b,hole,r,-thick/2,thick/2,color,coat);turnBlock(B.blocks[L],x,z)}}return}
   const n=Math.max(4,Math.min(10,2*Math.round(r/g/1.6)))
   for(let j=0;j<n;j++){const v=k=>-Math.cos(Math.PI*k/n)*r,w=k=>Math.sin(Math.PI*k/n)*r,P=[],N=[]
    for(let k=0;k<8;k++){const Y=j+(k>>1&1),long=face==='x'?(k>>2?1:-1):(k&1?1:-1),t=(face==='x'?k&1:k>>2)?thick/2:-thick/2;P.push(face==='x'?[x+t,y+v(Y),z+long*w(Y)]:[x+long*w(Y),y+v(Y),z+t]);const e=[0,v(Y)/r,0];e[face==='x'?2:0]=long*w(Y)/r;N.push(e)}
    B.hex(zone,P,color,coat,N)}},
  // A straight pole between two points, lit as if it were round.
  tube(zone,a,b,w,color,coat,g=.04,w2=w){const d=b.map((v,i)=>v-a[i]),L=Math.hypot(...d)||1,u=d.map(v=>v/L),main=u.map(Math.abs).indexOf(Math.max(...u.map(Math.abs)))
   const p=[0,0,0];p[(main+1)%3]=1;const k=u[(main+1)%3],s=p.map((v,i)=>v-u[i]*k),l=Math.hypot(...s),e=s.map(v=>v/l),f=[u[1]*e[2]-u[2]*e[1],u[2]*e[0]-u[0]*e[2],u[0]*e[1]-u[1]*e[0]],n=Math.max(1,Math.round(L/.6))
   for(let j=0;j<n;j++){const P=[],N=[];for(let c=0;c<8;c++){const far=(c>>main&1)===(u[main]>0?1:0),t=(j+(far?1:0))/n,q=c>>(main+1)%3&1?1:-1,r=c>>(main+2)%3&1?1:-1,W=(w+(w2-w)*t)/2,side=e.map((v,i)=>v*q+f[i]*r)
     P.push(a.map((v,i)=>v+d[i]*t+side[i]*W));N.push(side.map(v=>v*Math.SQRT1_2))}
    // The second side must point the way its corner numbers do.
    if(f[(main+2)%3]<0){for(const m of [P,N])for(let c=0;c<8;c++)if(!(c>>(main+2)%3&1)){const o=c|1<<(main+2)%3,h=m[c];m[c]=m[o];m[o]=h}}
    B.hex(zone,P,color,coat,N)}},
  // One wheel. Tyre, rim, brake and pattern, all turning together.
  wheel(zone,x,z,r,width,{style='five',rim=.68,hub=CHROME,spoke='#aeb9c2',caliper}={}){
   const s=zone&1?1:-1,R=r*rim,n=r>.6?26:20,step=2*Math.PI/n,out=z+s*width/2,back=z-s*width/2,lip=Math.min(.022,r*.055),plain=style==='steel'||style==='bus'
   const span=(a,b)=>a<b?[a,b]:[b,a],ring=(a,b,q,t,z0,z1,color,coat,more)=>B.arc(zone,x,r,a,b,q,t,...span(z0,z1),color,coat,more)
   for(let k=0;k<n;k++){const a=k*step,b=a+step,m=width*.075
    const [y0,y1]=span(back,out);ring(a,b,R,r-lip,back,out,TYRE,C.plain,{skip:0});ring(a,b,r-lip,r,back,out,TYRE,C.plain,{z2:y0+m,z3:y1-m})}
   // The rim: a bright lip, a dark well and the brake inside it.
   const L=R*.93,deep=Math.min(.075,width*.34),f=z+s*(width/2-.012)
   for(let k=0;k<n;k++)ring(k*step,(k+1)*step,L,R+.002,out-s*.030,out+s*.004,hub,C.metal)
   B.disc(zone,x,r,z+s*(width/2-deep-.02),L+.004,.012,'z',plain?spoke:SEAM,plain?C.metal:C.plain,r*.09)
   const slab=(a,q,t,w0,w1,z0,z1,d,color,coat)=>{const ux=Math.cos(a),uy=Math.sin(a),flat=Math.abs(ux)>Math.abs(uy),P=[]
    for(let k=0;k<8;k++){const X=k&1,Y=k>>1&1,Z=k>>2,far=flat?(ux>0?X:1-X):(uy>0?Y:1-Y),side=flat?(ux>0?(Y?1:-1):(Y?-1:1)):(uy>0?(X?-1:1):(X?1:-1)),D=far?t:q,W=(far?w1:w0)/2*side,zz=(far?z1:z0)+(Z?d/2:-d/2);P.push([x+ux*D-uy*W,r+uy*D+ux*W,zz])}
    B.hex(zone,P,color,coat)}
   if(plain){
    // Pressed steel: a raised ring, slots and a cap or nuts.
    const k=style==='bus'?10:8;for(let j=0;j<k;j++)slab((j+.5)*2*Math.PI/k,R*.62,R*.80,R*.20,R*.26,out-s*(deep+.008),out-s*(deep+.008),.012,SEAM,C.plain)
    B.disc(zone,x,r,z+s*(width/2-deep*.55),R*.50,deep*.8,'z',spoke,C.metal,r*.06)
    B.disc(zone,x,r,out-s*.012,R*(style==='bus'?.26:.30),.030,'z',hub,C.metal,r*.05)
    const nuts=style==='bus'?10:5;for(let j=0;j<nuts;j++){const a=j*2*Math.PI/nuts;B.box(zone,[x+Math.cos(a)*R*.40,r+Math.sin(a)*R*.40,z+s*(width/2-deep*.12)],[R*.075,R*.075,.016],style==='bus'?CHROME:SEAM,C.metal)}
   }else{
    const disc=z+s*(width/2-deep);B.disc(zone,x,r,disc,R*.70,.012,'z','#8f989e',C.metal,r*.09)
    for(const a of [.35,.85])ring(a,a+.5,R*.46,R*.80,disc-s*.004,disc+s*.026,caliper??'#5a6066',caliper?C.paint:C.metal)
    const arms={five:5,six:6,star:10,wire:20,mesh:10}[style]??5,T=.024
    for(let j=0;j<arms;j++){const a=Math.PI/2+j*2*Math.PI/arms
     if(style==='wire')slab(a,R*.12,L+.01,.008,.008,j&1?f-s*.004:f-s*.035,f-s*.022,.008,spoke,C.metal)
     else if(style==='star'){slab(a,R*.16,L+.012,R*.105,R*.13,f-s*.008,f-s*.012,T,spoke,C.metal)}
     else if(style==='mesh')for(const e of side)slab(a+e*.13,R*.16,L+.012,R*.06,R*.06,f-s*.010,f-s*.012,T,spoke,C.metal)
     else if(style==='six'){slab(a,R*.14,L+.012,R*.24,R*.30,f-s*.010,f-s*.010,T,spoke,C.metal);slab(a,R*.40,R*.82,R*.05,R*.10,f-s*.003,f-s*.003,T*.7,SEAM,C.plain)}
     else for(const e of side)slab(a+e*.17,R*.14,L+.012,R*.15,R*.12,f-s*.010,f-s*.012,T,spoke,C.metal)}
    B.disc(zone,x,r,f-s*.004,R*(style==='wire'?.13:.23),.030,'z',spoke,C.metal,r*.05)
    B.disc(zone,x,r,f+s*.012,R*(style==='wire'?.09:.11),.012,'z',style==='wire'?hub:SEAM,C.metal,r*.03)
    if(style!=='wire')for(let j=0;j<5;j++){const a=j*2*Math.PI/5+.3;B.box(zone,[x+Math.cos(a)*R*.17,r+Math.sin(a)*R*.17,f+s*.011],[R*.04,R*.04,.008],SEAM,C.metal)}
   }
  },
  seat(x,y,z,w,cloth,{bench=false}={}){const Z=1
   B.loft(Z,[[x-.26,y+.015,z,.11,w-.05],[x+.02,y+.02,z,.13,w-.02],[x+.19,y+.025,z,.125,w-.03],[x+.265,y+.005,z,.07,w-.08]],cloth,C.plain,{round:0})
   B.loft(Z,[[x-.205,y+.05,z,.13,w-.04],[x-.235,y+.24,z,.125,w-.02],[x-.290,y+.47,z,.115,w-.05],[x-.325,y+.61,z,.075,w-.15]],cloth,C.plain,{axis:'y',round:0})
   if(!bench){for(const s of side){B.loft(Z,[[x-.17,y+.05,z+s*(w/2-.045),.08,.07],[x-.20,y+.24,z+s*(w/2-.035),.10,.065],[x-.255,y+.44,z+s*(w/2-.055),.07,.05]],cloth,C.plain,{axis:'y',round:0});B.box(Z,[x-.325,y+.625,z+s*.06],[.014,.07,.014],CHROME,C.metal)}
    B.loft(Z,[[x-.328,y+.635,z,.075,.22],[x-.335,y+.70,z,.085,.25],[x-.335,y+.765,z,.055,.21]],cloth,C.plain,{axis:'y',round:0})}},
  steering(x,y,z,r=.165){const from=blocks.length;B.disc(1,x,y,z,r+.014,.03,'x',SEAM,C.plain,.022,r-.014);
   // It leans away from the driver at the top.
   for(const b of blocks.slice(from)){const lean=[];for(let k=0;k<8;k++){const Y=b.p[1]+(k&2?.5:-.5)*b.s[1]+b.c[3*k+1]*1e-4;lean.push(-(Y-y)*.32)}const lo=Math.min(...lean),hi=Math.max(...lean);b.p[0]+=(lo+hi)/2;const s0=b.s[0];b.s[0]+=hi-lo;for(let k=0;k<8;k++)b.c[3*k]=Math.round(1e4*(lean[k]-(lo+hi)/2+(k&1?.5:-.5)*(s0-b.s[0])))}
   B.box(1,[x,y,z],[.03,.045,2*r-.02],DARK);B.box(1,[x+.025,y-.07,z],[.028,.13,.04],DARK);B.box(1,[x-.01,y,z],[.04,.085,.10],DARK);B.box(1,[x+.12,y-.01,z],[.2,.055,.06],SEAM)}
 }
 return B
}

const at=(zone,s)=>zone+(s>0?1:0)
// The skin of a body. See the vehicles below for what goes in.
// o.dist(x,y,a) is above nothing inside the body: how deep a point is, roughly.
function skin(B,o){
 const g=o.g,x0=o.rearX-.08,x1=o.frontX+.08,yTop=o.high+.08,W=Math.ceil((x1-x0)/g),H=Math.ceil(yTop/g),half=Math.ceil((o.wide+.1)/g),D=2*half
 const X=i=>x0+(i+.5)*g,Y=j=>(j+.5)*g,Z=k=>(k-half+.5)*g,id=(i,j,k)=>(i*H+j)*D+k,fill=new Uint8Array(W*H*D),reach=new Float32Array(W*H)
 // 0 air, 1 body, 2 opened up for a wheel or a load.
 for(let i=0;i<W;i++)for(let j=0;j<H;j++){const x=X(i),y=Y(j),q=o.column(x,y);if(q.in<=(Math.abs(x)<o.flat?0:-.3))continue;reach[i*H+j]=q.half
  for(let k=0;k<D;k++){const z=Z(k),a=Math.abs(z);if((Math.abs(x)<o.flat?o.deep(q,a):o.dist(x,y,z))>0)fill[id(i,j,k)]=o.gap(x,y,a,z)?2:1}}
 const get=(i,j,k)=>i>=0&&j>=0&&k>=0&&i<W&&j<H&&k<D?fill[id(i,j,k)]:0,body=(i,j,k)=>get(i,j,k)===1
 // What each block is: a finish, an opening (-2) or hidden (-1).
 const kinds=[],names=new Map(),cell=new Int16Array(W*H*D).fill(-1)
 for(let i=0;i<W;i++)for(let j=0;j<H;j++){if(!reach[i*H+j])continue;for(let k=0;k<D;k++){if(!body(i,j,k))continue
  let edge=false;for(let a=-1;a<2&&!edge;a++)for(let b=-1;b<2&&!edge;b++)for(let c=-1;c<2;c++)if((a!==0)+(b!==0)+(c!==0)<3&&!body(i+a,j+b,k+c)){edge=true;break}
  if(!edge)continue
  const z=Z(k),q=o.look(X(i),Y(j),Math.abs(z),z,reach[i*H+j]);if(!q){cell[id(i,j,k)]=-2;continue}
  const name=q.join();let n=names.get(name);if(n===undefined){n=kinds.push(q)-1;names.set(name,n)}cell[id(i,j,k)]=n}}
 // The corners. Each is worked out once and shared by all the blocks round it.
 const LH=H+1,LD=D+1,lid=(i,j,k)=>(i*LH+j)*LD+k,known=new Map(),top=1.25*g
 const label=(x,y,z)=>{const a=Math.abs(z);if(o.gap(x,y,a,z))return -3;const q=o.look(x,y,a,z,o.half(x,y));return q?names.get(q.join())??-1:-2}
 const kindAt=(i,j,k)=>{const f=get(i,j,k);return f===0?-4:f===2?-3:cell[id(i,j,k)]}
 const slope=(x,y,z)=>{const e=.011,a=o.dist(x+e,y,z)-o.dist(x-e,y,z),b=o.dist(x,y+e,z)-o.dist(x,y-e,z),c=o.dist(x,y,z+e)-o.dist(x,y,z-e),l=Math.hypot(a,b,c)||1;return [-a/l,-b/l,-c/l,l/(2*e)]}
 const settle=p=>{for(let t=0;t<4;t++){const d=o.dist(...p);if(Math.abs(d)<.0002)break;const n=slope(...p),m=clamp(d/Math.max(.5,n[3]),-g,g);for(let i=0;i<3;i++)p[i]+=n[i]*m}return p}
 const show=(i,j,k)=>{
  const key=lid(i,j,k);let q=known.get(key);if(q!==undefined)return q
  const P=[x0+i*g,j*g,(k-half)*g],near=[];let air=false,labels=new Set()
  for(let c=0;c<8;c++){const v=kindAt(i-(c&1),j-(c>>1&1),k-(c>>2));if(v===-4)air=true;else if(v!==-1)labels.add(v);near.push(v)}
  if(!air&&!labels.has(-3)&&!labels.has(-2)&&labels.size<2){known.set(key,null);return null}
  const p=[...P];let n=null
  if(air){settle(p);n=slope(...p).slice(0,3)}
  if(labels.size>1){const A=labels.has(-3)?-3:labels.has(-2)?-2:Math.min(...labels),s=[0,0,0],t=[0,0,0];let ns=0,nt=0
   for(let a=-2;a<2;a++)for(let b=-2;b<2;b++)for(let c=-2;c<2;c++){const v=kindAt(i+a,j+b,k+c);if(v===-4||v===-1)continue;const w=[a+.5,b+.5,c+.5];if(v===A){ns++;for(let d=0;d<3;d++)s[d]+=w[d]}else{nt++;for(let d=0;d<3;d++)t[d]+=w[d]}}
   if(ns&&nt){const m=s.map((v,d)=>t[d]/nt-v/ns);if(n){const d=m[0]*n[0]+m[1]*n[1]+m[2]*n[2];for(let c=0;c<3;c++)m[c]-=n[c]*d}
    const l=Math.hypot(...m);if(l>.25){for(let d=0;d<3;d++)m[d]/=l
     const sink=n?.5*g:0,is=t=>label(p[0]+m[0]*t-(n?n[0]*sink:0),p[1]+m[1]*t-(n?n[1]*sink:0),p[2]+m[2]*t-(n?n[2]*sink:0))===A
     let best=null;const h=g*.16;let up=is(0),down=up;for(let r=1;r<=8&&best===null;r++){const u=is(r*h),d=is(-r*h);if(up&&!u)best=[(r-1)*h,r*h];else if(!down&&d)best=[-r*h,-(r-1)*h];up=u;down=d}
     if(best){let [a,b]=best;for(let r=0;r<6;r++){const c=(a+b)/2;if(is(c))a=c;else b=c}const c=(a+b)/2;for(let d=0;d<3;d++)p[d]+=m[d]*c;if(n){settle(p);n=slope(...p).slice(0,3)}}}}}
  q={d:p.map((v,c)=>clamp(v-P[c],-top,top)),n};known.set(key,q);return q}
 // A corner under the skin goes along with those over it.
 const under=new Map(),none=[0,0,0]
 const corner=(i,j,k)=>{const q=show(i,j,k);if(q)return q;const key=lid(i,j,k);let u=under.get(key);if(u)return u
  let s=[0,0,0],n=0;for(let a=-1;a<2;a++)for(let b=-1;b<2;b++)for(let c=-1;c<2;c++){const v=show(i+a,j+b,k+c);if(v&&v.n){n++;for(let d=0;d<3;d++)s[d]+=v.d[d]}}
  u={d:n?s.map(v=>v/n):none,n:null,soft:true};under.set(key,u);return u}
 // How true a block of these corners would be to all the corners it covers.
 const tol=.003
 const true_=(f,n)=>{
  const C=[];for(let c=0;c<8;c++)C.push(corner(f[0]+(c&1?n[0]:0),f[1]+(c&2?n[1]:0),f[2]+(c&4?n[2]:0)))
  const steps=n.map(v=>v===1?[0,1]:null)
  for(let d=0;d<3;d++)if(!steps[d]){const m=n[d],q=new Set([0,m,m>>1,m>>2,m-(m>>2)]);steps[d]=[...q]}
  const test=(a,b,c)=>{const q=show(f[0]+a,f[1]+b,f[2]+c);if(!q)return true;const x=a/n[0],y=b/n[1],z=c/n[2];let e=[0,0,0],m=[0,0,0],w=0
   for(let t=0;t<8;t++){const k=(t&1?x:1-x)*(t&2?y:1-y)*(t&4?z:1-z);if(!k)continue;const v=C[t];for(let d=0;d<3;d++)e[d]+=k*v.d[d];if(v.n){w+=k;for(let d=0;d<3;d++)m[d]+=k*v.n[d]}}
   if(Math.abs(e[0]-q.d[0])>tol||Math.abs(e[1]-q.d[1])>tol||Math.abs(e[2]-q.d[2])>tol)return false
   if(q.n&&w>.5){const l=Math.hypot(...m)||1;if((m[0]*q.n[0]+m[1]*q.n[1]+m[2]*q.n[2])/l<.985)return false}return true}
  // Along the edges, all of them; across the faces, a few.
  for(let d=0;d<3;d++){const u=(d+1)%3,v=(d+2)%3;for(let t=1;t<n[d];t++)for(const a of [0,n[u]])for(const b of [0,n[v]]){const q=[0,0,0];q[d]=t;q[u]=a;q[v]=b;if(!test(...q))return false}}
  for(const a of steps[0])for(const b of steps[1])for(const c of steps[2])if(!test(a,b,c))return false
  return true}
 const used=new Uint8Array(W*H*D),lim=[W,H,D]
 for(let i=0;i<W;i++)for(let j=0;j<H;j++)for(let k=0;k<D;k++){const c=id(i,j,k),kind=cell[c];if(kind<0||used[c])continue
  const q=slope(X(i),Y(j),Z(k)),axis=q.slice(0,3).map(Math.abs),order=axis[2]>.7?[0,1,2]:axis[1]>.7?[2,0,1]:[2,1,0],from=[i,j,k],n=[1,1,1]
  const ok=(a,b,e)=>{const q=id(a,b,e);return cell[q]===kind&&!used[q]}
  for(const d of order)while(from[d]+n[d]<lim[d]){const m=[...n];m[d]=1;let good=true
   for(let a=0;a<m[0]&&good;a++)for(let b=0;b<m[1]&&good;b++)for(let e=0;e<m[2];e++){const q=[i+a,j+b,k+e];q[d]+=n[d];if(!ok(...q)){good=false;break}}
   if(!good)break;const t=[...n];t[d]++;if(!true_(from,t))break;n[d]++}
  for(let a=0;a<n[0];a++)for(let b=0;b<n[1];b++)for(let e=0;e<n[2];e++)used[id(i+a,j+b,k+e)]=1
  const [zone,color,coat]=kinds[kind],bend=[],shine=[],sum=[0,0,0]
  for(let t=0;t<8;t++){const v=corner(i+(t&1?n[0]:0),j+(t&2?n[1]:0),k+(t&4?n[2]:0));for(let d=0;d<3;d++){bend.push(Math.round(v.d[d]*1e4));shine.push(v.n?Math.round(127*v.n[d]):0);if(v.n)sum[d]+=v.n[d]}}
  const l=Math.hypot(...sum)||1;B.box(zone,[x0+(i+n[0]/2)*g,(j+n[1]/2)*g,(k+n[2]/2-half)*g],n.map(v=>v*g),color,coat,0,sum.map(v=>+(v/l).toFixed(3)))
  Object.assign(B.blocks.at(-1),{c:bend,cn:shine})}
}

// Everything with a body: from the hatchback to the double decker.
// s: the measurements every vehicle has. o: what makes this one different.
export function body(B,s,o){
 const g=o.g??.03,l=s.l,w=s.w,belt=s.belt,roof=s.roof,box=!!o.box,ground=o.ground??.2,nose=o.nose??belt-.17,boot=o.boot??belt+.01,arch=o.arch??.055
 const hood=o.hood??.45,deck=soft(line(o.deck??[[-l-.2,boot-.05],[-l+.05,boot-.02],[-l+.22,boot],[s.tail,belt+.02],[s.screen,belt+.02],[mix(s.screen,l,hood),mix(belt,nose,.30)],[l-.13,nose],[l,nose-.09]]),o.ease??.07)
 const crown=o.crown??.025,roofline=o.cabin===false?null:o.cabin??[[s.tail,belt],[s.back-.02,roof-.075],[mix(s.back,s.peak,.18),roof-.02],[mix(s.back,s.peak,.55),roof],[mix(s.back,s.peak,.86),roof-crown],[s.peak+.04,roof-.085],[s.screen,belt]],
  // The cabin ends where its line does. In front of it the bonnet falls away.
  over=roofline&&soft(line(roofline),o.ease??.06),cabin=x=>over&&x>=roofline[0][0]&&x<=roofline.at(-1)[0]+.02?over(x):-1
 const under=line([[-l,ground+.12],[-l+.28,ground+.02],[l-.3,ground],[l,ground+.09]])
 const lean=o.lean??.07,front=y=>l-lean*sq(ramp(y,.5,Math.max(.9,o.leanTop??.9)))-.05*sq(ramp(-y,-.42,-.24)),rear=y=>-l+(o.leanBack??.05)*sq(ramp(y,.55,Math.max(1,o.leanTop??1)))+.05*sq(ramp(-y,-.42,-.24))
 const R={f:s.radius,r:s.radiusBack??s.radius},wells=[[s.front,R.f],[-s.rear,R.r]].filter(q=>q[0]!==null&&Number.isFinite(q[0]))
 const taper=o.taper??.14,taperBack=o.taperBack??taper*.8,pow=o.pow??7,corner=o.corner??0,tumble=o.tumble??.34,flare=o.flare??.022,round=o.round??.10
 const half=(x,y)=>{const e=Math.abs(x)/l,end=l-Math.abs(x);let v=w-.012-(x>0?taper:taperBack)*Math.pow(e,pow)
  if(corner&&end<corner)v-=corner-Math.sqrt(Math.max(0,corner*corner-sq(corner-Math.max(0,end))))
  if(o.narrow)v-=o.narrow[1]*ramp(x,o.narrow[0],o.narrow[0]+.12)
  if(y>belt)v-=(box?0:.03)+(y-belt)*tumble+round*Math.pow(ramp(y,roof-.22,roof),3)
  else{v-=(o.tuck??.05)*sq(ramp(-y,-.45,-.2))+(box?0:.03*sq(ramp(y,belt-.09,belt+.01)))+(o.crease??.016)*ramp(y,belt*.77,belt*.81)+(o.sculpt??(box?0:.016))*Math.exp(-sq((y-belt*.50)/(belt*.15)))
   for(const [c,r] of wells){const d=Math.hypot(x-c,y-r)-r-arch;if(d<.09)v+=flare*(1-ramp(Math.abs(d-.02),.015,.07))}}
  return v}
 // How deep a point is under each side of the outline, and under them all with
 // the edges between them rounded off.
 const table=f=>{const lo=-l-.4,h=.004,v=[];for(let x=lo;x<=l+.4;x+=h)v.push(f(x));return x=>{const t=clamp((x-lo)/h,0,v.length-1.001),i=Math.floor(t);return mix(v[i],v[i+1],t-i)}}
 const smin=(a,b,k)=>{const h=Math.max(k-Math.abs(a-b),0)/k;return Math.min(a,b)-h*h*k/4},edgeR=o.edge??(box?.05:.055)
 const c0=roofline?.[0][0],c1=roofline&&roofline.at(-1)[0]+.02,cab=x=>!over?-9:x<c0?over(c0)-3*(c0-x):x>c1?over(c1)-3*(x-c1):over(x)
 const crest=table(x=>-smin(-deck(x),-cab(x),.03)),floor=table(under),lean1=(f,v,e=.008)=>Math.hypot(1,(f(v+e)-f(v-e))/(2*e))
 const outline=(x,y)=>{if(o.hollow?.(x,y))return -1
  let d=(crest(x)-y)/Math.min(4,lean1(crest,x));d=smin(d,(front(y)-x)/lean1(front,y),edgeR);d=smin(d,(x-rear(y))/lean1(rear,y),edgeR);return smin(d,(y-floor(x))/Math.min(3,lean1(floor,x)),.03)}
 // Seen from above, the nose, screens and tail are bowed. bent() is where a
 // point out to the side would be on the middle line.
 const bow=o.bow??(box?.07:.17),swell=x=>{const t=ramp(Math.abs(x),.30*l,.72*l);return bow*t*t*(3-2*t)*Math.sign(x)*(x<0?o.bowBack??.7:1)},bent=(x,a)=>bow?x+swell(x)*a*a:x,unbent=(u,a)=>{let x=u;for(let k=0;k<4;k++)x=u-swell(x)*a*a;return x}
 // Low cars have wings that rise over the wheels.
 const wing=o.wing,raise=(x,a)=>{if(!wing)return 0;const t=ramp(a,w-.52,w-.24);if(!t)return 0;let v=0;wing.forEach((h,i)=>{if(h&&wells[i])v+=h*Math.exp(-sq((x-wells[i][0])/.42))});return v*t*t*(3-2*t)}
 const column=(x,y)=>{const q=outline(x,y),h=half(x,y),e=.008;return {in:q,half:h,rise:Math.hypot(1,(half(x+e,y)-half(x-e,y))/(2*e),(half(x,y+e)-half(x,y-e))/(2*e))}}
 const deep=(q,a)=>smin(q.in,(q.half-a)/Math.min(4,q.rise),edgeR),dist=(x,y,z)=>{const a=Math.abs(z),q=column(x,y);if(bow||wing)q.in=outline(bent(x,a),y-raise(x,a));return deep(q,a)},inside=(x,y)=>outline(x,y)>0
 const inner=Math.min(w-.30,s.track-.17),gap=(x,y,a,z)=>{if(a>inner)for(const [c,r] of wells)if(Math.hypot(x-c,y-r)<r+arch&&y<r+r+arch+.2)return true;return !!o.cut?.(x,y,a,z)}
 // Where the outside is, for things fixed to it.
 const edge=(y,a,dir)=>{let x=dir>0?l+.02:-l-.02;while(Math.abs(x)>.05&&!(dist(x,y,a)>0))x-=dir*.02;let i=x,j=x+dir*.02;for(let k=0;k<7;k++){const m=(i+j)/2;if(dist(m,y,a)>0)i=m;else j=m}return i}
 const slope=[];const fx=(y,dir=1)=>{const k=dir+':'+Math.round(y*500);return slope[k]??=edge(y,.2,dir)}
 const split=o.split??s.seat-.486,topY=roof-(o.rail??.085),sill=belt+(o.sill??.03),pillar=o.pillar??.085,behind=o.pillarBack??.13
 const panes=o.panes?o.panes({belt,roof,split,fx,topY,sill,l}):[
  {zone:14,y0:sill,y1:topY,x0:()=>split+.04,x1:y=>fx(y)-pillar-.03},...(s.back<split-.35?[{zone:12,y0:sill,y1:topY,x0:y=>fx(y,-1)+behind,x1:()=>split-.04}]:[])]
 const screen=o.screen===false?null:{y0:o.screen?.y0??sill,y1:o.screen?.y1??roof-.095,rim:o.screen?.rim??.075},back=o.glassBack===false?null:{y0:o.glassBack?.y0??sill+.01,y1:o.glassBack?.y1??roof-.115,rim:o.glassBack?.rim??.10}
 const seen=(q,x,y,a,dir)=>{if(!q||y<q.y0||y>q.y1||a>half(x,y)-q.rim)return false;const f=fx(y,dir),t=Math.abs(fx(y+g,dir)-fx(y-g,dir))/2;return Math.abs(x-f)<2.1*g+t*1.6}
 const cladding=o.cladding,doors=o.doors??[s.screen-.09,split,-1e9],paints=o.paints??[]
 const zoneAt=(x,y,a,z,v)=>{
  if(y>belt+.005&&!(o.sideZone&&x<split)&&!(o.nose1&&x>s.screen))return 7
  if(x>doors[0])return y>deck(x)-2.2*g&&a<v-.09&&x<l-.16?8:9
  if(x<(o.tailZone??-l+.13)||!box&&x<-s.rear-R.r-arch-.02)return 0
  return at(x>split?4:2,z)}
 const look=(x0,y,a,z,v)=>{
  const x=bent(x0,a)
  for(const p of panes){const sx=p.side;if((sx===undefined||sx===Math.sign(z))&&y>p.y0&&y<p.y1&&x0>p.x0(y)&&x0<p.x1(y)&&a>v-1.7*g)return null}
  if(seen(screen,x,y,a,1)||seen(o.screen2,x,y,a,1)||seen(back,x,y,a,-1)||seen(o.back2,x,y,a,-1))return null
  if(o.hide?.(x,y,a,z,v))return null
  const zone=zoneAt(x0,y,a,z,v)
  // Nobody sees the underside of the bonnet or the floor of the cabin.
  if(y<ground+.14&&a<v-.12&&Math.abs(x)<l-.2)return null
  for(const p of paints)if(p.at(x,y,a,z,v,zone))return [p.zone??zone,p.color,p.coat??C.plain]
  if(cladding&&y<belt){if(y<ground+.13)return [zone,cladding,C.plain];for(const [c,r] of wells)if(a>v-2*g&&Math.hypot(x0-c,y-r)<r+arch+.05)return [zone,cladding,C.plain]}
  if(y<ground+(o.skirt??.07)&&!cladding)return [zone,DARK,C.plain]
  if(o.pillarInk!==false&&!box&&y>sill&&y<topY&&Math.abs(x-split)<.06&&a>v-2.2*g)return [zone,SEAM,C.plain]
  if(zone===7&&o.roofInk&&y>roof-(o.roofFrom??.12))return [zone,o.roofInk,C.paint]
  return [zone,PAINT,C.paint]}
 skin(B,{g,rearX:-l,frontX:l,wide:w+.03+Math.max(0,flare),high:roof,flat:wing?-1:bow?.30*l:9,column,deep,dist,half,gap,look})
 // Glass. Screens lean with the body and side panes follow its slope inwards.
 const quad=(zone,y0,y1,x,z,thick,across,from=0,to=1)=>{const P=[];for(let k=0;k<8;k++){const Y=k&2?y1:y0,X=k&1,Z=k>>2,w=z(Y)*(2*(Z?to:from)-1);P.push(across?[unbent(x(Y),Math.abs(w))+(X?thick/2:-thick/2),Y,w]:[x(Y,X),Y,z(x(Y,X),Y)+(Z?thick/2:-thick/2)])}B.hex(zone,P,GLASS,C.glass)}
 for(const [q,dir,zone] of [[screen,1,11],[o.screen2,1,11],[back,-1,10],[o.back2,-1,10]]){if(!q)continue;const a=q.y0-.012,b=q.y1+.012,n=Math.max(1,Math.round((b-a)/(box?.16:.08)));const m=bow?6:1;for(let j=0;j<n;j++)for(let i=0;i<m;i++)quad(q.zone??zone,mix(a,b,j/n),mix(a,b,(j+1)/n),y=>fx(y,dir)-dir*.020,y=>half(fx(y,dir)-dir*.03,y)-q.rim+.03,.012,true,i/m,(i+1)/m)}
 for(const p of panes)for(const e of p.side?[p.side]:[-1,1]){const a=p.y0-.010,b=p.y1+.010,n=Math.max(1,Math.round((b-a)/(box?.3:.09)));for(let j=0;j<n;j++){const y0=mix(a,b,j/n),y1=mix(a,b,(j+1)/n),A=y=>p.x0(y)-.012,Bx=y=>p.x1(y)+.012,long=Math.max(Bx(y0)-A(y0),Bx(y1)-A(y1));if(long<.05)continue;const m=Math.max(1,Math.round(long/.7))
   for(let t=0;t<m;t++)quad(at(p.zone,e),y0,y1,(y,X)=>mix(A(y),Math.max(A(y)+.004,Bx(y)),(t+X)/m),(x,y)=>e*(half(x,y)-.016),.012)}}
 const T={g,l,w,belt,roof,half,inside,edge,fx,split,sill,topY,deck,cabin,ground,wells,arch,nose,boot,under,front,rear}
 // Pieces that wrap round the nose (dir 1) or the tail (-1). t goes from the
 // middle, 0, round the corner, about .55, to the side of the body, 1. rows run
 // from the bottom up: [height, from, to].
 const around=(dir,y,t)=>{const f=t*Math.PI/2,ux=Math.cos(f)*dir,uz=Math.sin(f),cx=dir*(l-(o.pivot??.75));let a=0,b=2.4;for(let k=0;k<15;k++){const m=(a+b)/2;if(dist(cx+ux*m,y,uz*m)>0)a=m;else b=m}return [cx+ux*a,y,uz*a,ux,uz]}
 T.around=around
 T.face=(zone,dir,rows,color,coat,{out=.003,thick=.016,both=true,n}={})=>{out=out*1.4+.0055
  rows=rows.flatMap((r,i)=>{const q=rows[i+1];if(!q)return [r];const c=Math.max(1,Math.ceil((q[0]-r[0])/.055-.01));return [...Array(c)].map((_,k)=>r.map((v,d)=>mix(v,q[d],k/c)))})
  for(const e of both?[1,-1]:[1])for(let r=0;r<rows.length-1;r++){const A=rows[r],Q=rows[r+1],far=Math.max(A[2],Q[2]),long=Math.max(A[2]-A[1],Q[2]-Q[1]),m=n??Math.max(1,Math.ceil(long/(far<.42?.09:long>.5?.05:.034)-.01))
   for(let j=0;j<m;j++){const P=[],N=[];for(let k=0;k<8;k++){const R=k&2?Q:A,side=(k>>2)===(e>0?1:0)?1:0,t=mix(R[1],R[2],(j+side)/m),q=around(dir,R[0],t),far=(k&1)===(dir>0?1:0)?out:out-thick,s=facing(q[0],q[1],q[2]);P.push([q[0]+q[3]*far,q[1],e*(q[2]+q[4]*far)]);N.push([s[0],s[1],e*s[2]])}
    B.hex(zone,P,color,coat,N)}}}
 const facing=(x,y,z)=>{const e=.012,a=dist(x-e,y,z)-dist(x+e,y,z),b=dist(x,y-e,z)-dist(x,y+e,z),c=dist(x,y,z-e)-dist(x,y,z+e),q=Math.hypot(a,b,c)||1;return [a/q,b/q,c/q]}
 // A round lamp set in the nose or tail.
 T.lamp=(zone,dir,y,t,r,color,coat,{out=.004,bezel,ring=.012}={})=>{const q=around(dir,y,t);for(const e of [1,-1]){const x=q[0]+dir*(out*1.4+.0055),z=e*q[2];if(bezel)B.disc(zone,x-dir*.004,y,z,r+ring,.024,'x',bezel,C.metal,r*.22);B.disc(zone,x,y,z,r,.026,'x',color,coat,r*.22)}}
 // A thin line over the bonnet or roof, through points [forward, right].
 const height=(x,a)=>{let lo=ground+.2,hi=roof+.1;for(let k=0;k<14;k++){const m=(lo+hi)/2;if(dist(x,m,a)>0)lo=m;else hi=m}return lo}
 T.height=height
 T.over=(zone,pts,wide,color,coat,{out=.002,thick=.010}={})=>{for(const e of [1,-1])for(let i=0;i<pts.length-1;i++){const [a,b]=pts[i][0]<pts[i+1][0]?[pts[i],pts[i+1]]:[pts[i+1],pts[i]],n=Math.max(1,Math.round((b[0]-a[0])/.16));for(let j=0;j<n;j++){const P=[];for(let k=0;k<8;k++){const t=(j+(k&1))/n,x=mix(a[0],b[0],t),z=mix(a[1],b[1],t)+(k>>2?wide/2:-wide/2);P.push([x,height(x,Math.abs(z))+out-(k&2?0:thick),z])}
    if(e<0)for(let k=0;k<4;k++){const h=P[k];P[k]=[P[k+4][0],P[k+4][1],-P[k+4][2]];P[k+4]=[h[0],h[1],-h[2]]}B.hex(zone,P,color,coat)}}}
 // An upright on the side, between two heights, leaning if its ends differ.
 T.post=(x0,x1,y0,y1,zone,wide,color,coat,{out=.002,thick=.02}={})=>{const n=Math.max(1,Math.round((y1-y0)/.14));for(const e of [1,-1])for(let j=0;j<n;j++){const P=[];for(let k=0;k<8;k++){const u=(j+(k>>1&1))/n,X=mix(x0,x1,u)+(k&1?wide/2:-wide/2),Y=mix(y0,y1,u);P.push([X,Y,e*(half(X,Y)+out)+((k>>2)?thick/2:-thick/2)])}B.hex(at(zone,e),P,color,coat)}}
 // Door gaps follow the side of the body, broken where a wheel is.
 T.seam=(x,y0,y1,zone)=>{for(const e of [-1,1]){const n=Math.max(1,Math.ceil((y1-y0)/.07)),clear=y=>!wells.some(([c,r])=>Math.hypot(x-c,y-r)<r+arch+.02)
   for(let j=0;j<n;j++){const a=mix(y0,y1,j/n),b=mix(y0,y1,(j+1)/n);if(!clear(a)||!clear(b))continue;const P=[];for(let k=0;k<8;k++){const Y=k&2?b:a;P.push([x+(k&1?.004:-.004),Y,e*(half(x,Y)+.0015)+(k&4?.006:-.006)])}B.hex(typeof zone==='number'?zone:at(zone[0],e),P,SEAM,C.plain)}}}
 T.strip=(x0,x1,y,h,zone,color,coat,out=.004,thick=.016)=>{for(const e of [-1,1]){const n=Math.max(1,Math.ceil((x1-x0)/(box?.6:.22)));for(let k=0;k<n;k++){const a=mix(x0,x1,k/n),b=mix(x0,x1,(k+1)/n),P=[];for(let c=0;c<8;c++){const X=c&1?b:a,Y=y+(c&2?h/2:-h/2);P.push([X,Y,e*(half(X,Y)+out)+(c&4?thick/2:-thick/2)])}
   B.hex(typeof zone==='function'?at(zone((a+b)/2),e):at(zone,e),P,color,coat)}}}
 T.handle=(x,y,zone,color=CHROME)=>{const coat=color===PAINT?C.paint:color===SEAM?C.plain:C.metal;for(const e of [-1,1]){const z=half(x,y);B.box(at(zone,e),[x,y,e*(z-.002)],[.17,.042,.012],SEAM);B.loft(at(zone,e),[[x-.085,y,e*(z+.012),.014,.012],[x-.05,y,e*(z+.026),.020,.014],[x+.05,y,e*(z+.026),.020,.014],[x+.085,y,e*(z+.012),.014,.012]],color,coat)}}
 T.mirror=(x,y,{h=.12,out=.09,color=PAINT}={})=>{for(const e of [-1,1]){const z=half(x,Math.min(y,belt))-.01,c=e*(z+out),q=color===PAINT?C.paint:C.plain;B.tube(at(4,e),[x+.03,y-h*.42,e*z],[x+.01,y-h*.30,c],.034,SEAM,C.plain)
  B.loft(at(4,e),[[x-.045,y,c,h,.165],[x+.005,y,c,h*1.02,.170],[x+.045,y-.004,c-e*.006,h*.80,.135],[x+.072,y-.008,c-e*.014,h*.45,.075]],color,q);B.box(at(4,e),[x-.048,y,c],[.008,h-.022,.142],CHROME,C.metal)}}
 T.plate=(y,{back=true,fore=true,z=0}={})=>{for(const dir of [1,-1]){if(dir>0?!fore:!back)continue;const x=edge(y,.2,dir)+dir*.012;B.box(dir>0?9:0,[x,y,z],[.018,.115,.50],dir>0?WHITE:'#f4b525');for(let k=0;k<7;k++)if(k!==4)B.box(dir>0?9:0,[x+dir*.011,y,z+(k-3)*.062],[.006,.062,k%3===1?.018:.036],SEAM)}}
 T.wipers=(n=2)=>{const y0=(screen?.y0??belt)+.004,at=(z,y)=>[edge(y,Math.abs(z),1)+.012,y,z];for(const e of n>1?[0,1]:[0]){const z=n>1?-.58+e*.62:-.3,a=at(z,y0),b=at(z+.52,y0+.05);B.tube(8,a,at(z+.24,y0+.045),.016,SEAM,C.plain);B.tube(8,at(z+.02,y0+.018),b,.012,SEAM,C.plain)}}
 // Glass laid over the lamps would hide them, so a lamp is part of the skin.
 return T
}
