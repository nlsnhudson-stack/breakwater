// Turns a short description of a vehicle into a body made of small blocks.
// The body is a smooth shape filled in on a grid. Matching neighbours are then
// joined, so a flat door costs one block and only the curves cost more. Each
// block remembers which way the smooth surface faced, which is what the engine
// uses to light the paint. Axes: forward, up, right. This file reads no files.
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
export function bench(){
 const blocks=[]
 const B={blocks,
  box(zone,p,s,color=PAINT,coat=color===PAINT?C.paint:C.plain,rake=0,n){if(s.every(v=>v>.0015))blocks.push({p,s,zone,color,coat,mat:coat===C.glass?5:4,rake,...(n?{n}:{})})},
  text(zone,str,x,y,z,size,color,side=0,coat=side?C.plain:C.glow,back=false){
   const w=str.length;for(let c=0;c<w;c++){const bits=rows[str[c]];if(!bits)continue
    for(let r=0;r<5;r++)for(let a=0;a<3;){if(!(+bits[r]>>(2-a)&1)){a++;continue}let e=a;while(e<2&&+bits[r]>>(1-e)&1)e++
     const off=(c*4+(a+e)/2-2*w+.5)*size,len=(e-a+1)*size;B.box(zone,[x+(side?side*off:0),y+(2-r)*size,z+(side?0:back?off:-off)],side?[len,size,.012]:[.012,size,len],color,coat);a=e+1}}},
  // A flat round thing facing sideways or forwards, in rows.
  disc(zone,x,y,z,r,thick,face,color,coat,g=.03,hole=0){const n=Math.max(3,Math.round(2*r/g)),h=2*r/n
   for(let j=0;j<n;j++){const v=(j+.5)*h-r,w=Math.sqrt(Math.max(0,r*r-v*v)),i=Math.abs(v)<hole?Math.sqrt(hole*hole-v*v):0
    const put=(c,len)=>B.box(zone,face==='x'?[x,y+v,z+c]:[x+c,y+v,z],face==='x'?[thick,h,len]:[len,h,thick],color,coat)
    if(i)for(const e of [-1,1])put(e*(w+i)/2,w-i);else put(0,2*w)}},
  tube(zone,a,b,w,color,coat,g=.04){const d=b.map((v,i)=>v-a[i]),L=Math.hypot(...d),main=d.map(Math.abs).indexOf(Math.max(...d.map(Math.abs))),rest=Math.hypot(...d.filter((v,i)=>i!==main)),n=rest<.004?1:Math.max(2,Math.round(L/Math.max(g*.7,g*Math.abs(d[main])/rest*.5)))
   for(let k=0;k<n;k++){const p=a.map((v,i)=>v+d[i]*(k+.5)/n),s=d.map(v=>Math.max(w,Math.abs(v)/n));B.box(zone,p,s.map((v,i)=>i===main?Math.abs(d[i])/n+.002:w),color,coat)}},
  // One wheel. Tyre, rim and pattern, all turning together.
  wheel(zone,x,z,r,width,{style='five',g=.028,rim=.66,hub=CHROME,spoke='#aeb9c2'}={}){
   const s=zone&1?1:-1,n=Math.round(2*r/g),h=2*r/n,out=z+s*width/2,R=r*rim,L=R-.028;let hold=null
   const chord=(q,v)=>Math.abs(v)<q?Math.sqrt(q*q-v*v):0
   const flush=()=>{if(hold)for(const t of hold.list)B.box(zone,[x,r+(hold.a+hold.b)/2,t[0]],[2*hold.w,hold.b-hold.a,t[1]],TYRE,C.plain)}
   // Rows of nearly the same length become one.
   for(let j=0;j<n;j++){const v=(j+.5)*h-r,w=chord(r,v);if(w<.02)continue
    if(hold&&Math.abs(hold.w-w)<.007){hold.b=v+h/2;hold.w=Math.max(hold.w,w)}else{flush();hold={a:v-h/2,b:v+h/2,w,list:[[z,width-.03]]}}}
   flush()
   const m=Math.round(2*(r-.02)/g),q=2*(r-.02)/m;for(let j=0;j<m;j++){const v=(j+.5)*q-(r-.02),w=chord(r-.02,v),i=chord(R,v);if(w<.02)continue
    if(i)for(const e of [-1,1])B.box(zone,[x+e*(w+i)/2,r+v,out-s*.014],[w-i,q,.028],TYRE,C.plain);else B.box(zone,[x,r+v,out-s*.014],[2*w,q,.028],TYRE,C.plain)}
   const k=Math.max(5,Math.round(2*R/g)),y=2*R/k
   for(let j=0;j<k;j++){const v=(j+.5)*y-R,a=chord(R,v),b=chord(L,v);if(!a)continue
    if(b)for(const e of [-1,1])B.box(zone,[x+e*(a+b)/2,r+v,out],[a-b,y,.022],hub,C.metal);else B.box(zone,[x,r+v,out],[2*a,y,.022],hub,C.metal)
    if(!b)continue
    B.box(zone,[x,r+v,out-s*.013],[2*b,y,.010],style==='steel'||style==='bus'?spoke:SEAM,style==='steel'||style==='bus'?C.metal:C.plain)
    if(style==='steel'||style==='bus')continue
    const arms=style==='five'?5:style==='star'?7:style==='wire'?12:style==='six'?6:5,wide=style==='wire'?.009:style==='star'?.018:style==='six'?.03:.027
    let run=null;const step=y/2;for(let t=-b;t<=b+1e-6;t+=step){const A=Math.atan2(v,t),d=Math.hypot(v,t);let near=9;for(let f=0;f<arms;f++)near=Math.min(near,Math.abs(((A-Math.PI/2-f*2*Math.PI/arms+9*Math.PI)%(2*Math.PI))-Math.PI))
     const on=d<R*.24||near<1.57&&Math.sin(near)*d<wide;if(on&&run===null)run=t
     if(run!==null&&(!on||t+step>b+1e-6)){B.box(zone,[x+(run+t)/2,r+v,out-s*.003],[Math.max(t-run,step),y,.018],spoke,C.metal);run=null}}}
   if(style==='bus'||style==='steel'){
    B.disc(zone,x,r,out-s*.004,R*.42,.03,'z',hub,C.metal,g);const nuts=style==='bus'?8:4;for(let f=0;f<nuts;f++){const a=(f+.5)*2*Math.PI/nuts;B.box(zone,[x+Math.cos(a)*R*.64,r+Math.sin(a)*R*.64,out-s*.004],[R*.14,R*.14,.014],SEAM,C.plain)}}
   B.box(zone,[x,r,out+s*.012],[R*.22,R*.22,.014],style==='bus'?STEEL:SEAM,C.metal)
  },
  seat(x,y,z,w,cloth,{bench=false}={}){const Z=1,side=[-1,1]
   B.box(Z,[x,y,z],[.50,.10,w-.06],cloth);B.box(Z,[x+.02,y+.06,z],[.42,.035,w-.17],cloth)
   if(!bench)for(const s of side)B.box(Z,[x+.01,y+.05,z+s*(w/2-.045)],[.46,.10,.07],cloth)
   for(let k=0;k<4;k++){const X=x-.225-.026*k,Y=y+.115+.135*k,ww=w-(k===3?.10:.03);B.box(Z,[X,Y,z],[.115,.137,ww],cloth);if(!bench&&k<3)for(const s of side)B.box(Z,[X+.065,Y,z+s*(w/2-.055)],[.05,.137,.06],cloth)}
   if(!bench){for(const s of side)B.box(Z,[x-.315,y+.61,z+s*.07],[.018,.07,.018],CHROME,C.metal);B.box(Z,[x-.32,y+.69,z],[.085,.13,.25],cloth)}},
  steering(x,y,z,r=.165){const n=14;for(let k=0;k<n;k++){const a=2*Math.PI*k/n,v=Math.sin(a)*r;B.box(1,[x-v*.32,y+v,z+Math.cos(a)*r],[.032,.036+.042*Math.abs(Math.cos(a)),.036+.042*Math.abs(Math.sin(a))],SEAM)}
   B.box(1,[x,y,z],[.03,.045,2*r-.02],DARK);B.box(1,[x+.025,y-.07,z],[.028,.13,.04],DARK);B.box(1,[x-.01,y,z],[.04,.085,.10],DARK);B.box(1,[x+.12,y-.01,z],[.2,.055,.06],SEAM)}
 }
 return B
}

const at=(zone,s)=>zone+(s>0?1:0)
// The skin of a body. See the vehicles below for what goes in.
function skin(B,o){
 const g=o.g,x0=o.rearX-.08,x1=o.frontX+.08,yTop=o.high+.08,W=Math.ceil((x1-x0)/g),H=Math.ceil(yTop/g),half=Math.ceil((o.wide+.1)/g),D=2*half
 const X=i=>x0+(i+.5)*g,Y=j=>(j+.5)*g,Z=k=>(k-half+.5)*g,id=(i,j,k)=>(i*H+j)*D+k,fill=new Uint8Array(W*H*D),reach=new Float32Array(W*H)
 for(let i=0;i<W;i++)for(let j=0;j<H;j++){const x=X(i),y=Y(j);if(!o.inside(x,y))continue;const w=o.half(x,y);reach[i*H+j]=w
  for(let k=0;k<D;k++){const z=Z(k),a=Math.abs(z);if(a<w&&!o.gap(x,y,a,z))fill[id(i,j,k)]=1}}
 const get=(i,j,k)=>i>=0&&j>=0&&k>=0&&i<W&&j<H&&k<D?fill[id(i,j,k)]:0
 const kinds=[],names=new Map(),cell=new Int16Array(W*H*D).fill(-1),nx=new Map()
 for(let i=0;i<W;i++)for(let j=0;j<H;j++){if(!reach[i*H+j])continue;for(let k=0;k<D;k++){if(!fill[id(i,j,k)])continue
  let edge=false;for(let a=-1;a<2&&!edge;a++)for(let b=-1;b<2&&!edge;b++)for(let c=-1;c<2;c++)if((a!==0)+(b!==0)+(c!==0)<3&&!get(i+a,j+b,k+c)){edge=true;break}
  if(!edge)continue
  const z=Z(k),q=o.look(X(i),Y(j),Math.abs(z),z,reach[i*H+j]);if(!q)continue
  const name=q.join();let n=names.get(name);if(n===undefined){n=kinds.push(q)-1;names.set(name,n)}cell[id(i,j,k)]=n
  let u=0,v=0,w=0;for(let a=-3;a<4;a++)for(let b=-3;b<4;b++)for(let c=-3;c<4;c++)if(a*a+b*b+c*c<11&&!get(i+a,j+b,k+c)){u+=a;v+=b;w+=c}
  const l=Math.hypot(u,v,w)||1;nx.set(id(i,j,k),[u/l,v/l,w/l])}}
 const used=new Uint8Array(W*H*D),lim=[W,H,D]
 for(let i=0;i<W;i++)for(let j=0;j<H;j++)for(let k=0;k<D;k++){const c=id(i,j,k),kind=cell[c];if(kind<0||used[c])continue
  const s=nx.get(c),n=[1,1,1],from=[i,j,k],axis=s.map(Math.abs),order=axis[2]>.7?[0,1,2]:axis[1]>.7?[2,0,1]:[2,1,0]
  const ok=(a,b,e)=>{const q=id(a,b,e);if(cell[q]!==kind||used[q])return false;const m=nx.get(q);return m[0]*s[0]+m[1]*s[1]+m[2]*s[2]>.87}
  for(const d of order)while(from[d]+n[d]<lim[d]){const m=[...n];m[d]=1;let good=true
   for(let a=0;a<m[0]&&good;a++)for(let b=0;b<m[1]&&good;b++)for(let e=0;e<m[2];e++){const q=[i+a,j+b,k+e];q[d]+=n[d];if(!ok(...q)){good=false;break}}
   if(!good)break;n[d]++}
  let sum=[0,0,0];for(let a=0;a<n[0];a++)for(let b=0;b<n[1];b++)for(let e=0;e<n[2];e++){const q=id(i+a,j+b,k+e);used[q]=1;const m=nx.get(q);for(let t=0;t<3;t++)sum[t]+=m[t]}
  const l=Math.hypot(...sum)||1,[zone,color,coat]=kinds[kind]
  B.box(zone,[x0+(i+n[0]/2)*g,(j+n[1]/2)*g,(k+n[2]/2-half)*g],n.map(v=>v*g),color,coat,0,sum.map(v=>+(v/l).toFixed(3)))}
}

// Everything with a body: from the hatchback to the double decker.
// s: the measurements every vehicle has. o: what makes this one different.
export function body(B,s,o){
 const g=o.g??.025,l=s.l,w=s.w,belt=s.belt,roof=s.roof,box=!!o.box,ground=o.ground??.2,nose=o.nose??belt-.17,boot=o.boot??belt+.01,arch=o.arch??.055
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
  if(y>belt)v-=(box?0:.03)+(y-belt)*tumble+round*Math.pow(ramp(y,roof-.22,roof),3)
  else{v-=(o.tuck??.05)*sq(ramp(-y,-.45,-.2))+(box?0:.03*sq(ramp(y,belt-.09,belt+.01)))+(y>belt*.74?o.crease??g:0)
   for(const [c,r] of wells){const d=Math.hypot(x-c,y-r)-r-arch;if(d<.09)v+=flare*(1-ramp(Math.abs(d-.02),.015,.07))}}
  return v}
 const inside=(x,y)=>y>under(x)&&x<front(y)&&x>rear(y)&&(y<deck(x)||y<cabin(x))&&!(o.hollow?.(x,y))
 const inner=Math.min(w-.30,s.track-.17),gap=(x,y,a,z)=>{if(a>inner)for(const [c,r] of wells)if(Math.hypot(x-c,y-r)<r+arch&&y<r+r+arch+.2)return true;return !!o.cut?.(x,y,a,z)}
 // Where the outside is, for things fixed to it.
 const edge=(y,a,dir)=>{let x=dir>0?l+.02:-l-.02;while(Math.abs(x)>.05&&!(inside(x,y)&&half(x,y)>a))x-=dir*.008;return x}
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
 const look=(x,y,a,z,v)=>{
  for(const p of panes){const sx=p.side;if((sx===undefined||sx===Math.sign(z))&&y>p.y0&&y<p.y1&&x>p.x0(y)&&x<p.x1(y)&&a>v-1.7*g)return null}
  if(seen(screen,x,y,a,1)||seen(back,x,y,a,-1))return null
  if(o.hide?.(x,y,a,z,v))return null
  const zone=zoneAt(x,y,a,z,v)
  // Nobody sees the underside of the bonnet or the floor of the cabin.
  if(y<ground+.14&&a<v-.12&&Math.abs(x)<l-.2)return null
  for(const p of paints)if(p.at(x,y,a,z,v,zone))return [p.zone??zone,p.color,p.coat??C.plain]
  if(cladding&&y<belt){if(y<ground+.13)return [zone,cladding,C.plain];for(const [c,r] of wells)if(a>v-2*g&&Math.hypot(x-c,y-r)<r+arch+.06)return [zone,cladding,C.plain]}
  if(y<ground+(o.skirt??.07)&&!cladding)return [zone,DARK,C.plain]
  if(o.pillarInk!==false&&!box&&y>sill&&y<topY&&Math.abs(x-split)<.06&&a>v-2.2*g)return [zone,SEAM,C.plain]
  if(zone===7&&o.roofInk&&y>roof-(o.roofFrom??.12))return [zone,o.roofInk,C.paint]
  return [zone,PAINT,C.paint]}
 skin(B,{g,rearX:-l,frontX:l,wide:w+.03+Math.max(0,flare),high:roof,inside,half,gap,look})
 // Glass. Screens lean with the body and side panes follow its slope inwards.
 const strip=.05
 for(const [q,dir,zone] of [[screen,1,11],[back,-1,10]]){if(!q)continue;const n=Math.max(1,Math.round((q.y1-q.y0+.02)/strip)),h=(q.y1-q.y0+.02)/n
  for(let j=0;j<n;j++){const y=q.y0-.01+(j+.5)*h,a=fx(y-h/2,dir),b=fx(y+h/2,dir),r=clamp((b-a)/h,-3,3);B.box(zone,[(a+b)/2-dir*.022,y,0],[.02,h,2*(half((a+b)/2-dir*.03,y)-q.rim)+.05],GLASS,C.glass,r)}}
 for(const p of panes)for(const e of p.side?[p.side]:[-1,1]){const n=Math.max(1,Math.round((p.y1-p.y0)/(box?.12:strip))),h=(p.y1-p.y0+.015)/n
  for(let j=0;j<n;j++){const y=p.y0-.0075+(j+.5)*h,a=p.x0(y)-.015,b=p.x1(y)+.015;if(b-a<.05)continue;const m=b-a>1.1&&!box?2:1;for(let t=0;t<m;t++){const u=a+(b-a)*t/m,v=a+(b-a)*(t+1)/m;B.box(at(p.zone,e),[(u+v)/2,y,e*(half((u+v)/2,y)-.6*g)],[v-u,h,.018],GLASS,C.glass)}}}
 const T={g,l,w,belt,roof,half,inside,edge,fx,split,sill,topY,deck,cabin,ground,wells,arch,nose,boot,under,front,rear}
 // Door gaps follow the side of the body, broken where a wheel is.
 T.seam=(x,y0,y1,zone)=>{for(const e of [-1,1]){let run=null;const h=.02,flush=()=>{if(run)B.box(typeof zone==='number'?zone:at(zone[0],e),[x,(run.a+run.b)/2,e*(run.z-.002)],[.010,run.b-run.a,.012],SEAM);run=null}
   for(let y=y0;y<y1-1e-6;y+=h){const m=y+h/2,z=half(x,m);if(wells.some(([c,r])=>Math.hypot(x-c,m-r)<r+arch+.03)){flush();continue}if(run&&Math.abs(run.z-z)<.004)run.b=y+h;else{flush();run={a:y,b:y+h,z}}}flush()}}
 T.strip=(x0,x1,y,h,zone,color,coat,out=.004,thick=.016)=>{for(const e of [-1,1]){const n=Math.max(1,Math.ceil((x1-x0)/(box?9:.5)));for(let k=0;k<n;k++){const a=mix(x0,x1,k/n),b=mix(x0,x1,(k+1)/n),m=(a+b)/2;B.box(typeof zone==='function'?at(zone(m),e):at(zone,e),[m,y,e*(half(m,y)+out)],[b-a,h,thick],color,coat)}}}
 T.handle=(x,y,zone,color=CHROME)=>{for(const e of [-1,1]){const z=half(x,y);B.box(at(zone,e),[x,y,e*(z+.006)],[.18,.035,.02],SEAM);B.box(at(zone,e),[x,y+.004,e*(z+.024)],[.155,.018,.012],color,color===PAINT?C.paint:C.metal)}}
 T.mirror=(x,y,{h=.12,out=.09,color=PAINT}={})=>{for(const e of [-1,1]){const z=half(x,Math.min(y,belt));B.box(at(4,e),[x,y-h*.35,e*(z+.02)],[.05,.03,.10],SEAM);const c=e*(z+out);B.box(at(4,e),[x,y,c],[.09,h,.15],color);B.box(at(4,e),[x+.055,y,c],[.03,h-.035,.12],color);B.box(at(4,e),[x-.049,y,c],[.008,h-.025,.125],CHROME,C.metal)}}
 T.plate=(y,{back=true,fore=true,z=0}={})=>{for(const dir of [1,-1]){if(dir>0?!fore:!back)continue;const x=edge(y,.2,dir)+dir*.012;B.box(dir>0?9:0,[x,y,z],[.018,.115,.50],dir>0?WHITE:'#f4b525');for(let k=0;k<7;k++)if(k!==4)B.box(dir>0?9:0,[x+dir*.011,y,z+(k-3)*.062],[.006,.062,k%3===1?.018:.036],SEAM)}}
 T.wipers=(n=2)=>{for(const e of n>1?[-1,1]:[0]){const y=(screen?.y0??belt)+.015,x=fx(y)+.012;for(let k=0;k<4;k++)B.box(8,[x-.012*k+.02,y+.012*k,e*.34+k*.11-.2],[.022,.016,.12],SEAM)}}
 // Glass laid over the lamps would hide them, so a lamp is part of the skin.
 return T
}
