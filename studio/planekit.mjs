// The shaping kit for aircraft: bodies drawn through cross sections, wings with
// moving flaps, engines, wheels, painted letters and cabins. Lengths are metres,
// the nose points along -z, x is starboard and y is up. planes.mjs has the planes.
const {sin,cos,PI,hypot,abs,sqrt,min,max,floor,round,sign}=Math
export const clamp=(v,a,b)=>min(b,max(a,v)),mix=(a,b,t)=>a+(b-a)*t,smooth=(a,b,v)=>{const t=clamp((v-a)/(b-a),0,1);return t*t*(3-2*t)}
export const add=(a,b)=>[a[0]+b[0],a[1]+b[1],a[2]+b[2]],sub=(a,b)=>[a[0]-b[0],a[1]-b[1],a[2]-b[2]],mul=(a,k)=>[a[0]*k,a[1]*k,a[2]*k],cross=(a,b)=>[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]],norm=a=>{const l=hypot(...a)||1;return [a[0]/l,a[1]/l,a[2]/l]}
const lerp3=(a,b,t)=>[mix(a[0],b[0],t),mix(a[1],b[1],t),mix(a[2],b[2],t)]
// What the engine makes of a face. The number is kept with every corner.
export const F={paint:0,wing:1,skin:2,glass:3,pod:4,hot:5,metal:6,rubber:7,cloth:8,head:9,carpet:10,glow:11,panel:12,gear:13,screen:14,wood:15,leather:16,steel:17,vents:18,picture:19,lining:20}
// Which list a face goes in: outside, body skin, flight deck or cabin.
export const G={out:0,skin:1,deck:2,cabin:3}

export class Plane{
 constructor(t){this.t=t;this.v=[];this.n=[];this.c=[];this.tag=[];this.lists=[[],[],[],[]];this.names=[];this.bones=[];this.probes=[];this.seats=[];this.solids=[];this.now={bone:0,group:0,mat:0,fin:0}
  for(const p of t.parts)this.bones.push({p,axis:[0,0,0],k:[0,0,0,0],parent:this.bones.length,role:0})}
 joint(p,axis,k,parent,role){if(this.bones.length>=16)throw Error('Too many moving parts');this.bones.push({p,axis:norm(axis),k,parent,role});return this.bones.length-1}
 // Something people walk round, or stand on: a box between two corners.
 solid(...q){this.solids.push([min(q[0],q[3]),min(q[1],q[4]),min(q[2],q[5]),max(q[0],q[3]),max(q[1],q[4]),max(q[2],q[5])])}
 // Everything drawn inside fn belongs to one named piece.
 as(o,fn){const was=this.now;this.now={...was,...o};const start=this.lists[this.now.group].length;if(o.name)this.names.push({name:o.name,group:this.now.group,start,v:this.v.length/3});fn();if(o.name){const e=this.names.findLast(e=>e.name===o.name&&e.start===start);e.count=this.lists[this.now.group].length-start;e.verts=this.v.length/3-e.v}this.now=was}
 dot(p,n,c,fin){const s=this.now;this.v.push(...p);this.n.push(...n);this.c.push(c);this.tag.push((s.bone|s.mat<<8|(fin??s.fin)<<16)>>>0);return this.v.length/3-1}
 tri(a,b,c){this.lists[this.now.group].push(a,b,c)}
 face(pts,c,fin,n){n??=norm(cross(sub(pts[1],pts[0]),sub(pts[2],pts[0])));const i=pts.map(p=>this.dot(p,n,c,fin));for(let k=2;k<i.length;k++)this.tri(i[0],i[k-1],i[k])}
 // A curved sheet: at(i,j) for i 0..nu, j 0..nv. Colour by cell or one for all.
 sheet(nu,nv,at,c,fin,{flat=false}={}){
  const P=[];for(let i=0;i<=nu;i++){P.push([]);for(let j=0;j<=nv;j++)P[i].push(at(i,j))}
  const N=(i,j)=>{const a=P[max(0,i-1)][j],b=P[min(nu,i+1)][j],d=P[i][max(0,j-1)],e=P[i][min(nv,j+1)];let u=sub(b,a),w=sub(e,d);if(hypot(...u)<1e-7){const q=j<nv?j+1:j-1;u=sub(P[min(nu,i+1)][q],P[max(0,i-1)][q])}if(hypot(...w)<1e-7){const q=i<nu?i+1:i-1;w=sub(P[q][min(nv,j+1)],P[q][max(0,j-1)])}return norm(cross(u,w))}
  const fnc=typeof c==='function'
  if(flat||fnc){const seen=new Map();for(let i=0;i<nu;i++)for(let j=0;j<nv;j++){const k=fnc?c(i,j):c;if(k==null)continue
   if(flat){this.face([P[i][j],P[i+1][j],P[i+1][j+1],P[i][j+1]],k,fin);continue}
   const id=(a,b)=>{const key=a*8192+b+k*67108864;let r=seen.get(key);if(r===undefined)seen.set(key,r=this.dot(P[a][b],N(a,b),k,fin));return r},q=[id(i,j),id(i+1,j),id(i+1,j+1),id(i,j+1)];this.tri(q[0],q[1],q[2]);this.tri(q[2],q[3],q[0])}
   return}
  const id=P.map((r,i)=>r.map((p,j)=>this.dot(p,N(i,j),c,fin)));for(let i=0;i<nu;i++)for(let j=0;j<nv;j++){this.tri(id[i][j],id[i+1][j],id[i+1][j+1]);this.tri(id[i+1][j+1],id[i][j+1],id[i][j])}
 }
 box(x,y,z,w,h,d,c,fin){const p=[x,y,z],s=[w/2,h/2,d/2];for(let a=0;a<3;a++)for(const k of [-1,1]){const q=(u,v)=>{const o=[...p];o[a]+=s[a]*k;o[(a+1)%3]+=s[(a+1)%3]*u*k;o[(a+2)%3]+=s[(a+2)%3]*v;return o};this.face([q(-1,-1),q(1,-1),q(1,1),q(-1,1)],c,fin)}}
 // A box with its long edges rounded off, for cushions and lockers.
 soft(x,y,z,w,h,d,r,c,fin,axis=0,turn=0){const s=[w/2,h/2,d/2],a=axis,b=(a+1)%3,e=(a+2)%3,n=8,ring=[],ct=cos(turn),st=sin(turn);r=min(r,s[b]*.98,s[e]*.98)
  for(let k=0;k<n;k++){const q=floor(k/2),sb=[1,-1,-1,1][q],se=[1,1,-1,-1][q],first=k%2===0;const horiz=q%2===0?first:!first;ring.push(horiz?[sb*s[b],se*(s[e]-r)]:[sb*(s[b]-r),se*s[e]])}
  const P=(u,k)=>{const o=[0,0,0];o[a]=u*s[a];o[b]=ring[k%n][0];o[e]=ring[k%n][1];return [x+o[0],y+o[1]*ct-o[2]*st,z+o[1]*st+o[2]*ct]}
  for(let k=0;k<n;k++)this.face([P(-1,k),P(1,k),P(1,k+1),P(-1,k+1)],c,fin);for(const u of [-1,1])this.face(u>0?[...Array(n).keys()].map(k=>P(1,k)):[...Array(n).keys()].reverse().map(k=>P(-1,k)),c,fin)}
 tube(a,b,r,c,fin,{n=8,r2=r,cap=true}={}){const d=norm(sub(b,a)),x=norm(cross(d,abs(d[1])<.9?[0,1,0]:[0,0,1])),y=cross(d,x),at=(i,j)=>{const t=-2*PI*j/n,R=i?r2:r;return add(i?b:a,add(mul(x,R*cos(t)),mul(y,R*sin(t))))};this.sheet(1,n,at,c,fin);if(cap)for(const i of [0,1])this.face([...Array(n).keys()].map(j=>at(i,i?j:n-j)),c,fin)}
 // Turned round an axis through o, along x or z: rows are [along,radius,colour?,finish?].
 turned(o,axis,rows,c,fin,n=32,flip=1){const at=(i,j)=>{const t=2*PI*j/n*flip,[l,r]=rows[i];return axis==='z'?[o[0]+r*cos(t),o[1]+r*sin(t),o[2]+l]:[o[0]+l,o[1]+r*sin(t),o[2]+r*cos(t)]}
  let s=0;for(let i=1;i<=rows.length;i++)if(i===rows.length-1||rows[i]?.[2]!==undefined||rows[i]?.[3]!==undefined){const b=s;if(i>b)this.sheet(i-b,n,(u,j)=>at(b+u,j),rows[b][2]??c,rows[b][3]??fin);s=i;if(i===rows.length-1)break}}
}

// ---- A body drawn through sections [z, half width, top, bottom, square 2..4]
export function hull(rows){
 const z=rows.map(r=>r[0]),n=z.length,col=k=>{const y=rows.map(r=>r[k]??2),d=[],m=[];for(let i=0;i<n-1;i++)d.push((y[i+1]-y[i])/(z[i+1]-z[i]));for(let i=0;i<n;i++)m.push(i===0?d[0]:i===n-1?d[n-2]:d[i-1]*d[i]<=0?0:3*(z[i+1]-z[i-1])/((2*z[i+1]-z[i]-z[i-1])/d[i-1]+(z[i+1]+z[i]-2*z[i-1])/d[i]))
  return v=>{v=clamp(v,z[0],z[n-1]);let i=0;while(i<n-2&&v>z[i+1])i++;const h=z[i+1]-z[i],t=(v-z[i])/h,a=t*t*(3-2*t),b=t*(1-t)*(1-t),c=t*t*(t-1);return y[i]*(1-a)+y[i+1]*a+h*(b*m[i]+c*m[i+1])}}
 const W=col(1),T=col(2),B=col(3),E=col(4),mid=v=>(T(v)+B(v))/2
 const H={rows,z0:z[0],z1:z[n-1],W,T,B,mid,
  // Angle 0 is starboard, a quarter turn is the top.
  at(v,a,off=0){const e=2/E(v),c=cos(a),s=sin(a),p=[W(v)*sign(c)*abs(c)**e,mid(v)+(T(v)-B(v))/2*sign(s)*abs(s)**e,v];return off?add(p,mul(H.normal(v,a),off)):p},
  normal(v,a){const d=.01,u=sub(H.at(min(H.z1,v+d),a),H.at(max(H.z0,v-d),a)),w=sub(H.at(v,a+d),H.at(v,a-d));return norm(cross(w,u))},
  // The place on one side at a height.
  side(s,v,y,off=0){const h=(T(v)-B(v))/2,u=clamp((y-mid(v))/h,-.999,.999),a=Math.asin(sign(u)*abs(u)**(E(v)/2));return H.at(v,s>0?a:PI-a,off)}}
 return H
}
// The skin, in bands of colour. bands(z) gives [[top angle, colour]...] from the
// keel (-90) up to the crown (90), so an edge between two colours can sweep.
// cut(z,angle) is true where there is an opening, a windscreen for one.
export function drawHull(P,H,bands,{steps=6,zs,fin=F.skin,cut}={}){
 for(let k=0;k<zs.length-1;k++){const z0=zs[k][0],z1=zs[k+1][0],n=zs[k][1],B=bands(z0+1e-6,k),count=B.length
  for(const s of [-1,1])for(let b=0;b<count;b++){const at=(i,j)=>{const z=mix(z0,z1,i/n),L=bands(clamp(z,z0+1e-6,z1-1e-6),k),lo=b?L[b-1][0]:-90,hi=L[b][0];let a=mix(lo,hi,j/steps)*PI/180;if(s<0)a=PI-a;return H.at(z,a)};if(B[b][1]==null)continue
   const put=s>0?(i,j)=>at(i,steps-j):at,open=(i,j)=>{const z=mix(z0,z1,i/n),L=bands(clamp(z,z0+1e-6,z1-1e-6),k),J=s>0?steps-j:j;return cut(z,mix(b?L[b-1][0]:-90,L[b][0],J/steps))}
   if(!cut){P.sheet(n,steps,put,B[b][1],B[b][2]??fin);continue}
   const M=12,torn=new Set(),cells=[];for(let i=0;i<n;i++)for(let j=0;j<steps;j++){let hit=0;for(let u=0;u<=M;u++)for(let v=0;v<=M;v++)hit+=open(i+u/M,j+v/M);if(hit){torn.add(i*99+j);if(hit<(M+1)**2)cells.push([i,j])}}
   // Where a finely cut cell meets a plain one its edge is straight, as the plain one's is: no slits between them
   const has=(i,j)=>i>=0&&i<n&&j>=0&&j<steps&&torn.has(i*99+j),flat=(a,b,t)=>a.map((v,k)=>mix(v,b[k],t))
   for(const [i,j] of cells){const edge=(u,v)=>{if((v===0&&!has(i,j-1))||(v===M&&!has(i,j+1)))return flat(put(i,j+v/M),put(i+1,j+v/M),u/M);if((u===0&&!has(i-1,j))||(u===M&&!has(i+1,j)))return flat(put(i+u/M,j),put(i+u/M,j+1),v/M);return put(i+u/M,j+v/M)};P.sheet(M,M,edge,(u,v)=>open(i+(u+.5)/M,j+(v+.5)/M)?null:B[b][1],B[b][2]??fin)}
   P.sheet(n,steps,put,torn.size?(i,j)=>torn.has(i*99+j)?null:B[b][1]:B[b][1],B[b][2]??fin)}}
}
// A patch on the body between corners [z, y] on side s.
export function patch(P,H,s,q,c,fin,off=.012,nu=3,nv=3){const f=(i,j)=>{const u=i/nu,v=j/nv,z=mix(mix(q[0][0],q[1][0],u),mix(q[3][0],q[2][0],u),v),y=mix(mix(q[0][1],q[1][1],u),mix(q[3][1],q[2][1],u),v);return H.side(s,z,y,off)};P.sheet(nu,nv,s>0?(i,j)=>f(i,nv-j):f,c,fin)}
// The same with corners [z, angle in degrees], for windscreens near the crown.
export function pane(P,H,s,q,c,fin,off=.012,nu=4,nv=4){const f=(i,j)=>{const u=i/nu,v=j/nv,z=mix(mix(q[0][0],q[1][0],u),mix(q[3][0],q[2][0],u),v),a=mix(mix(q[0][1],q[1][1],u),mix(q[3][1],q[2][1],u),v)*PI/180;return H.at(z,s>0?a:PI-a,off)};P.sheet(nu,nv,s>0?(i,j)=>f(i,nv-j):f,c,fin)}
// A window with round corners: rim, seal and glass.
export function porthole(P,H,s,z,y,w,h,{rim=0xd8dee2,glass=0x132e40}={}){
 const oval=(k,off)=>[...Array(12).keys()].map(i=>{const t=2*PI*(i+.5)/12,e=.62,c=cos(t),d=sin(t);return H.side(s,z+w*k*sign(c)*abs(c)**e,y+h*k*sign(d)*abs(d)**e,off)})
 const put=(k,off,c,fin)=>{const o=oval(k,off);P.face(s>0?o.reverse():o,c,fin)};put(1.28,.009,rim,F.metal);put(1,.017,glass,F.glass)
}
// Letters are strokes. [width, stroke, stroke...], a stroke is a run of x,y.
const arc=(x,y,rx,ry,a,b,n=8)=>[...Array(n+1).keys()].flatMap(i=>{const t=(a+(b-a)*i/n)*PI/180;return [x+rx*cos(t),y+ry*sin(t)]})
const L={A:[.72,[0,0,.36,1,.72,0],[.13,.34,.59,.34]],B:[.62,[0,0,0,1,.34,1,...arc(.34,.76,.24,.24,90,-90),0,.52],[.34,.52,...arc(.36,.26,.26,.26,90,-90),0,0]],C:[.7,[...arc(.4,.5,.4,.5,48,312,14)]],D:[.68,[0,0,0,1,.26,1,...arc(.26,.5,.42,.5,90,-90,12),0,0]],E:[.54,[.54,0,0,0,0,1,.54,1],[0,.52,.46,.52]],F:[.52,[0,0,0,1,.52,1],[0,.52,.44,.52]],G:[.74,[...arc(.4,.5,.4,.5,48,350,14),.46,.44]],H:[.64,[0,0,0,1],[.64,0,.64,1],[0,.52,.64,.52]],I:[.06,[.03,0,.03,1]],J:[.42,[.42,1,.42,.26,...arc(.21,.24,.21,.24,0,-180)]],K:[.64,[0,0,0,1],[.62,1,0,.42],[.2,.6,.64,0]],L:[.5,[0,1,0,0,.5,0]],M:[.84,[0,0,0,1,.42,.2,.84,1,.84,0]],N:[.66,[0,0,0,1,.66,0,.66,1]],O:[.8,[...arc(.4,.5,.4,.5,90,450,20)]],P:[.58,[0,0,0,1,.32,1,...arc(.32,.73,.26,.27,90,-90),0,.46]],Q:[.8,[...arc(.4,.5,.4,.5,90,450,20)],[.5,.24,.8,-.04]],R:[.62,[0,0,0,1,.32,1,...arc(.32,.74,.26,.26,90,-90),0,.48],[.32,.48,.62,0]],S:[.6,[...arc(.3,.75,.27,.25,40,270,10),...arc(.3,.25,.29,.25,90,-140,10)]],T:[.66,[.33,0,.33,1],[0,1,.66,1]],U:[.64,[0,1,0,.32,...arc(.32,.32,.32,.32,180,360,10),.64,1]],V:[.7,[0,1,.35,0,.7,1]],W:[1,[0,1,.26,0,.5,.8,.74,0,1,1]],X:[.68,[0,0,.68,1],[0,1,.68,0]],Y:[.68,[0,1,.34,.48,.68,1],[.34,.48,.34,0]],Z:[.62,[0,1,.62,1,0,0,.62,0]],'-':[.4,[.05,.46,.35,.46]],' ':[.34],
 a:[.5,[.48,.62,.48,0],[...arc(.25,.31,.23,.31,0,360,14)]],e:[.52,[.03,.34,.5,.34,...arc(.26,.32,.24,.31,5,310,12)]],s:[.44,[...arc(.22,.47,.19,.16,35,270,8),...arc(.22,.16,.21,.155,90,-145,8)]],y:[.5,[0,.64,.26,.04],[.5,.64,.22,-.18,.04,-.26]],t:[.34,[.14,.9,.14,.16,...arc(.27,.16,.13,.15,180,290,5)],[0,.63,.32,.63]],
 0:[.6,[...arc(.3,.5,.3,.5,90,450,18)]],1:[.3,[0,.8,.22,1,.22,0]],2:[.56,[...arc(.28,.72,.27,.28,160,-30,8),0,0,.56,0]],3:[.56,[...arc(.27,.75,.25,.25,150,-90,8),...arc(.27,.26,.28,.26,90,-150,8)]],4:[.6,[.46,0,.46,1,0,.3,.6,.3]],5:[.56,[.5,1,.06,1,.04,.56,...arc(.27,.32,.28,.32,110,-150,10)]],6:[.58,[.46,.98,...arc(.29,.3,.28,.3,150,510,16)]],7:[.54,[0,1,.54,1,.18,0]],8:[.58,[...arc(.29,.75,.24,.25,90,450,14)],[...arc(.29,.26,.29,.26,90,450,14)]],9:[.58,[.12,.02,...arc(.29,.7,.28,.3,-30,330,16)]]}
export const wordWidth=(word,h,gap=.2)=>[...word].reduce((a,c)=>a+(L[c][0]+gap)*h,-gap*h)
// at(u,v) places a point u along and v up. c is one colour or (letter)=>colour.
export function letters(P,at,word,h,c,{thick=.13,gap=.2,fin=F.paint,slant=0}={}){
 let x=0;[...word].forEach((ch,k)=>{const g=L[ch];if(!g)throw Error('No letter '+ch);const t=thick*h/2,ink=typeof c==='function'?c(k):c
  for(const s of g.slice(1)){const p=[];for(let i=0;i<s.length;i+=2)p.push([x+(s[i]+slant*s[i+1])*h,s[i+1]*h]);const run=[p[0]];for(let i=1;i<p.length;i++){const d=hypot(p[i][0]-p[i-1][0],p[i][1]-p[i-1][1]);if(d<1e-5)continue;const n=max(1,round(d/(h*.24)));for(let j=1;j<=n;j++)run.push([mix(p[i-1][0],p[i][0],j/n),mix(p[i-1][1],p[i][1],j/n)])}
   const N=run.length,loop=hypot(run[0][0]-run[N-1][0],run[0][1]-run[N-1][1])<1e-4,dir=(a,b)=>{const d=hypot(b[0]-a[0],b[1]-a[1]);return [(b[0]-a[0])/d,(b[1]-a[1])/d]}
   const side=run.map((q,i)=>{const a=i?dir(run[i-1],q):loop?dir(run[N-2],q):dir(q,run[1]),b=i<N-1?dir(q,run[i+1]):loop?dir(q,run[1]):a,m=[-(a[1]+b[1]),a[0]+b[0]],l=hypot(...m)||1,k=min(2.4,2/l);const e=i===0&&!loop?-t*.6:i===N-1&&!loop?t*.6:0;return [q[0]+a[0]*e,q[1]+a[1]*e,m[0]/l*t*k,m[1]/l*t*k]})
   P.sheet(N-1,1,(i,j)=>{const q=side[i],k=j?1:-1;return at(q[0]+q[2]*k,q[1]+q[3]*k)},ink,fin)}
  x+=(g[0]+gap)*h});return x-gap*h
}
// Words along the body. They read from the nose on the port side and towards it on the other.
export function sideText(P,H,word,z,y,h,c,o={}){const w=wordWidth(word,h,o.gap)+(o.slant??0)*h;for(const s of o.sides??[-1,1])letters(P,(u,v)=>H.side(s,s<0?z+u:z+w-u,y+v,o.off??.02),word,h,c,o);return w}

// ---- Wings. rows are [span, y, front edge z, chord, thickness], root to tip.
const foil=(c,t,camber)=>{const y=5*t*(.2969*sqrt(c)-.126*c-.3516*c*c+.2843*c**3-.1036*c**4),m=camber*4*c*(1-c);return [m+y,m-y]}
export function wing(rows,side,{up=false,camber=.012}={}){
 const s0=rows[0][0],s1=rows.at(-1)[0],row=s=>{s=clamp(s,s0,s1);let i=0;while(i<rows.length-2&&s>rows[i+1][0])i++;const t=(s-rows[i][0])/(rows[i+1][0]-rows[i][0]);return rows[i].map((v,k)=>mix(v,rows[i+1][k],t))}
 // up is a fin: span goes up and thickness across.
 return {rows,side,up,s0,s1,row,at(s,c,top){const [,y,z,ch,t]=row(s),h=foil(clamp(c,0,1),t,up?0:camber)[top>0?0:1]*ch;return up?[(y||0)+h,s,z+c*ch]:[side*s,y+h,z+c*ch]},mid(s,c){const a=this.at(s,c,1),b=this.at(s,c,-1);return lerp3(a,b,.5)}}
}
const chordStep=(a,b,i,n)=>{const t=i/n;return a===0?b*t*t*(1.6-.6*t):mix(a,b,t)}
// Skin of a wing between two spans and two chords, closed at the back and ends.
export function skinWing(P,W,s0,s1,c0,c1,colour,{ns=6,nc=10,fin=F.wing,ends=[0,0],wall=0x3b444c,knots}={}){
 // knots(c) gives [span, colour] edges so that paint can sweep across a fin.
 const flip=W.up?1:-W.side
 for(const top of [1,-1]){if(!knots){const f=(i,j)=>W.at(mix(s0,s1,i/ns),chordStep(c0,c1,j,nc),top);P.sheet(ns,nc,flip*top<0?(i,j)=>f(ns-i,j):f,colour,fin)}
  else{const B=knots(c0,top);for(let b=0;b<B.length;b++){const f=(i,j)=>{const c=chordStep(c0,c1,j,nc),K=knots(c,top),lo=b?K[b-1][0]:s0,hi=K[b][0];return W.at(clamp(mix(lo,hi,i/ns),s0,s1),c,top)};P.sheet(ns,nc,flip*top<0?(i,j)=>f(ns-i,j):f,B[b][1],B[b][2]??fin)}}}
 const strip=(f,c)=>P.sheet(f.n,1,f,c,F.metal);if(c1<.999)strip(Object.assign((i,j)=>W.at(mix(s0,s1,i/ns),c1,j?1:-1),{n:ns}),wall);if(c0>.001)strip(Object.assign((i,j)=>W.at(mix(s0,s1,i/ns),c0,j?1:-1),{n:ns}),wall)
 ends.forEach((e,k)=>{if(e)strip(Object.assign((i,j)=>W.at(k?s1:s0,chordStep(c0,c1,i,nc),j?1:-1),{n:nc}),typeof e==='number'&&e>1?e:wall)})
}
// The hinge line of a flap or rudder.
export function hinge(W,s0,s1,c){const a=W.mid(s0,c),b=W.mid(s1,c);let d=sub(b,a);if(!W.up&&d[0]<0)d=mul(d,-1);return {p:a,axis:norm(d)}}
// Balls along a wing for collisions: two along the chord at each station.
export function wingProbes(P,W,part,r,step,from=W.s0){const L=W.s1-from,n=max(2,round(L/step));for(let i=0;i<=n;i++){const s=from+L*(i+.35)/(n+.7),ch=W.row(s)[3],m=max(2,min(6,round(ch/(r*5))));for(let k=0;k<m;k++)P.probes.push([W.mid(s,mix(.16,.84,k/(m-1))),r,part])}}

// ---- Engines, wheels and the small things on the outside
export function engine(P,o,k,{r,l,c,lip=0xd5dce0,band,blades=24,spin=7,core=.5,hub=.3}){
 P.as({bone:k,group:G.out,name:k===4?'Port engine':'Starboard engine'},()=>{
  P.turned(o,'z',[[-.5*l,.875*r,lip,F.metal],[-.512*l,.905*r],[-.5*l,.94*r],[-.465*l,.972*r],[-.43*l,.985*r,c,F.pod],[-.3*l,r],[-.05*l,1.0*r],[.12*l,.955*r],[.26*l,.86*r],[.36*l,.755*r]],c,F.pod,40)
  P.turned(o,'z',[[-.5*l,.875*r,lip,F.metal],[-.485*l,.845*r],[-.45*l,.832*r,0x8d979f,F.metal],[-.3*l,.85*r],[-.22*l,.86*r,0x2a3036,F.metal],[-.14*l,.86*r]],0x8d979f,F.metal,40,-1)
  P.turned(o,'z',[[-.14*l,.86*r,0x14181c,F.metal],[-.14*l,.05*r]],0x14181c,F.metal,24,-1)
  if(band)P.turned(o,'z',[[.1*l,.9675*r+.012],[.17*l,.925*r+.02]],band,F.pod,40)
  P.turned(o,'z',[[.36*l,.755*r],[.355*l,.7*r],[.3*l,core*1.1*r]],0x1b2025,F.metal,32,-1)
  P.turned(o,'z',[[.28*l,core*1.12*r],[.42*l,core*r],[.55*l,core*.8*r]],0x767f86,F.hot,32);P.turned(o,'z',[[.55*l,core*.8*r],[.5*l,core*.7*r],[.46*l,core*.35*r]],0x22262a,F.hot,24,-1)
  P.turned(o,'z',[[.44*l,core*.5*r],[.56*l,core*.42*r],[.68*l,core*.06*r]],0x8e8478,F.hot,20)
  for(const s of [-1,1]){P.tube(add(o,[s*r*.9,r*.42,-.18*l]),add(o,[s*r*.93,r*.42,-.02*l]),.022*r,0xb8c2c8,F.metal,{n:5});const a=s>0?.35:PI-.35,p=q=>add(o,[cos(a)*r*q,sin(a)*r*q,0]);P.sheet(3,1,(i,j)=>add(p(j?1.16-.1*i/3:.98),[0,.02*r,mix(-.34*l,-.12*l,i/3)]),c,F.pod)}
 })
 P.as({bone:k,mat:spin,group:G.out,name:k===4?'Port fan':'Starboard fan'},()=>{
  const z=-.235*l;P.turned(o,'z',[[z-.42*r,.012*r],[z-.36*r,.075*r],[z-.22*r,.165*r],[z-.03*r,.24*r],[z+.1*r,hub*r]],0x343c44,F.metal,20)
  P.sheet(14,1,(i,j)=>{const t=i/14*4.4,q=.05+i/14*.17,w=.035*(j?1:-.2);return add(o,[cos(t)*r*(q+w),sin(t)*r*(q+w),z-r*(.43-1.05*(q+w)**1.25)-.006])},0xf2f4f5,F.paint)
  for(let b=0;b<blades;b++){const t=2*PI*b/blades;P.sheet(4,2,(i,j)=>{const q=mix(hub*.82,.842,i/4),tw=mix(.28,1.12,i/4),w=mix(.075,.128,i/4)*(j-1)*(24/blades)**.6,a=t+w*sin(tw)/q*.9+.07*(i/4)**2;return add(o,[cos(a)*r*q,sin(a)*r*q,z+w*cos(tw)*r*1.35])},b%2?0x55616b:0x465059,F.metal)}
 })
}
// A pylon from a pod up to the wing.
export function pylon(P,k,o,W,s,{r,l,w,c,rise=.08}){P.as({bone:k,group:G.out},()=>{for(const q of [-1,1]){const f=(i,j)=>{const t=i/6,z=mix(o[2]-.3*l,o[2]+.62*l,t),ch=W.row(s),u=clamp((z-ch[2])/ch[3],0,1),lead=smooth(0,.35,t),top=z<ch[2]+.02*ch[3]?mix(o[1]+r*.96,W.at(s,.03,-1)[1]+rise*(1-0),smooth(o[2]-.3*l,ch[2]+.05*ch[3],z)):W.at(s,u,-1)[1]+.02,low=mix(o[1]+r*.8,o[1]+r*.35,t);return [o[0]+q*w*(.15+.85*sin(PI*min(1,t*1.15+.02)))*.5,mix(low,max(low+.02,top),j/2),z]};P.sheet(6,2,q>0?(i,j)=>f(6-i,j):f,c,F.pod)}})}
// Wheels on an axle: n across, rows fore and aft, with leg, braces and doors.
export function gear(P,p,{h,r,w,gap,axles=[0],n=2,parent=0,lean=0,door,doors=[-1,1],nose=false}){
 const b=P.joint(p,[1,0,0],[0,0,0,0],parent,1),y=-h+r,tyre=0x20262b
 P.as({bone:b,group:G.out,name:nose?'Nose gear':p[0]<0?'Port gear':'Starboard gear'},()=>{
  const foot=[p[0]+lean,y,p[2]],along=axles.length>1
  P.tube(p,lerp3(p,foot,.62),r*.17,0xd6dbdd,F.gear,{n:12});P.tube(lerp3(p,foot,.55),foot,r*.115,0xb9c3c8,F.metal,{n:12})
  P.tube(add(p,[0,-.05,-r*1.5]),lerp3(p,foot,.55),r*.075,0xc4cbce,F.gear);P.tube(add(p,[r*.6,-.05,r*.9]),lerp3(p,foot,.5),r*.055,0xaeb7bb,F.gear);P.tube(add(p,[-r*.6,-.05,r*.9]),lerp3(p,foot,.5),r*.055,0xaeb7bb,F.gear)
  const e=lerp3(p,foot,.6),d=add(foot,[0,r*.25,0]),q=add(lerp3(e,d,.5),[0,0,r*.55]);P.tube(e,q,r*.05,0x9aa4a9,F.gear);P.tube(q,d,r*.05,0x9aa4a9,F.gear)
  if(along)P.tube(add(foot,[0,0,min(...axles)-r*.2]),add(foot,[0,0,max(...axles)+r*.2]),r*.15,0xc7cdd0,F.gear,{n:10})
  for(const z of axles){const half=(n-1)/2*gap+w*.3;P.tube(add(foot,[-half,0,z]),add(foot,[half,0,z]),r*.1,0x8f999e,F.gear)
   for(let i=0;i<n;i++){const o=add(foot,[(i-(n-1)/2)*gap,0,z]),H=w/2;P.turned(o,'x',[[-H*.62,.62*r],[-H*.95,.72*r],[-H,.84*r],[-H*.72,.96*r],[-H*.3,r],[H*.3,r],[H*.72,.96*r],[H,.84*r],[H*.95,.72*r],[H*.62,.62*r]],tyre,F.rubber,24,-1)
    for(const s of [-1,1]){P.turned(o,'x',[[s*H*.6,.62*r,0xc3cacd,F.gear],[s*H*.5,.52*r],[s*H*.32,.48*r,0x79838a,F.gear],[s*H*.3,.24*r],[s*H*.66,.2*r,0xd3d9db,F.gear],[s*H*.72,.02*r]],0xb0b8bc,F.gear,18,s<0?1:-1);for(let k=0;k<6;k++){const a=k*PI/3;P.box(o[0]+s*H*.36,o[1]+.36*r*sin(a),o[2]+.36*r*cos(a),H*.1,.1*r,.1*r,0x454e54,F.gear)}}}}
  if(nose)for(const s of [-1,1])P.turned(add(lerp3(p,foot,.4),[s*r*.42,0,-r*.3]),'z',[[0,.02,0xfff6d8,F.glow],[-.02,r*.2,0xc9d0d3,F.metal],[r*.16,r*.16],[r*.2,.01]],0xc9d0d3,F.metal,12)
  if(door)for(const s of doors){const [dw,dh,dl]=door,x=p[0]+s*(nose?dw:lean?0:dw);P.sheet(3,1,(i,j)=>[x+s*(j?.06*dh:0),p[1]-.02-(j?dh:0),p[2]+mix(-dl/2,dl/2,i/3)],P.t.belly??0xd9dfe2,F.paint);P.tube([x,p[1]-dh*.5,p[2]],lerp3(p,foot,.3),r*.035,0x9aa4a9,F.gear,{n:5})}
 });return b
}
// A strip wound round the body, following its shape: rows of [z, angle low, angle high].
export function ribbon(P,H,s,rows,c,{off=.014,fin=F.paint,n=2}={}){const f=(i,j)=>{const [z,a,b]=rows[i],t=mix(a,b,j/n)*PI/180;return H.at(z,s>0?t:PI-t,off)};P.sheet(rows.length-1,n,s>0?(i,j)=>f(i,n-j):f,c,fin)}
// A thin line round a door or hatch, corners [z,y].
export function outline(P,H,s,z0,y0,z1,y1,c=0x7d878d,t=.018,off=.013){for(const q of [[z0,y0,z1,y0+t],[z0,y1-t,z1,y1],[z0,y0,z0+t,y1],[z1-t,y0,z1,y1]]){const n=q[3]-q[1]>.4?8:3;patch(P,H,s,[[q[0],q[1]],[q[2],q[1]],[q[2],q[3]],[q[0],q[3]]],c,F.metal,off,2,n)}}
// The balls that stand for the body when something touches it.
export function bodyProbes(P,H,step,squash=1){for(let z=H.z0+step*.4;z<H.z1;z+=step){const r=max(.06,min(H.W(z),(H.T(z)-H.B(z))/2)*squash);P.probes.push([[0,H.mid(z),z],r,0])}}
