// Railway and Underground buildings, and what stands on their platforms.
import {recipe} from './bell-frame.mjs'
import {tint,accent} from './bell-recipes.mjs'
import {lightGlass} from './facades.mjs'
import {brandOf} from './brands.mjs'
import {parts} from './civic.mjs'
import {both,roll,repeat} from './stone.mjs'
import {seats,machine} from './blocks.mjs'
import {O} from './outdoors.mjs'
import {board} from './airport.mjs'
const {floorTiles,strip,sign,put}=parts
const brick=3,metal=4,pane=5,wood=6,lit=7,lamp=32775,post=256,steel=0x89969d,ink=0x18232a,ember=0xffdb99,chalk=0xefe9d8,navy=0x1b3f8f,red=0xd0252b,dark=0x26312d
// A tall window with a round head, in a wall that runs along x. Outside is -z.
function arched(W,x,w,H,{C,door,seed=0}){
 const g=w-1.5,sill=door?0:1.1,top=H-2.1,r=g/2,shade=k=>tint(C.wall,(k*7+seed*3)%8);both(s=>{W.b(x+s*(w/2-.375),0,.3,.75,H,.6,shade(s+2),brick|post);W.b(x+s*(g/2+.05),0,-.06,.18,top,.16,C.stone)})
 if(!door){W.b(x,0,.3,g,sill,.6,shade(1),brick);W.b(x,sill-.12,-.06,g+.3,.16,.3,C.stone)}
 const n=6;for(let k=0;k<n;k++){const y=k*r/n,half=Math.sqrt(Math.max(0,r*r-((k+.5)*r/n)**2)),out=g/2-half;if(out>.03)both(s=>W.b(x+s*(half+out/2),top+y,.3,out,r/n+.002,.6,shade(k),brick));const a=half,b=Math.sqrt(Math.max(0,r*r-((k+1.5)*r/n)**2))||0;both(s=>W.b(x+s*(half+.1),top+y,-.06,.24+Math.max(0,a-b)*.5,r/n+.002,.16,C.stone));W.b(x,top+y,.34,2*half,r/n+.002,.05,lightGlass((seed+k)%3?0:7),pane)}
 W.b(x,top+r,.3,g,Math.max(.05,H-top-r),.6,shade(4),brick);W.b(x,top+r-.1,-.12,.4,.55,.26,C.stone)
 if(door){W.b(x,3.2,.34,g,top-3.2,.05,lightGlass(0),pane);W.b(x,3.05,.3,g,.18,.3,C.frame,metal);both(s=>W.b(x+s*(g/2-.35),0,.34,.7,3.05,.05,lightGlass(0),pane))}else{W.b(x,sill,.34,g,top-sill,.05,lightGlass(seed%4?0:8),pane);for(const y of [sill+(top-sill)*.36,sill+(top-sill)*.72,top])W.b(x,y,.32,g,.09,.12,C.frame,metal)}
 for(const s of door?[-1,1]:[-1,0,1])W.b(x+s*g*(door?.36:.25),door?3.2:sill,.32,.08,top-(door?3.2:sill)+(s&&!door?r*.7:r*.6),.12,C.frame,metal)
}
function grand(f,{w,seed,C,interior,title}){
 const d=30,H=8.4,F=f.owner(0,0),U=f.owner(0,1).sub(0,H,0),R=f.owner(0,2).sub(0,H+4.2,0),n=Math.round(w/4.6),q=w/n,name=title||'Albion Central',doors=i=>[0.5,-0.5,1.5,-1.5].includes(i-(n-1)/2)||(n%2&&Math.abs(i-(n-1)/2)<=1)
 for(let i=0;i<n;i++)for(let k=0;k<3;k++)F.b((i+.5)*q-w/2,-.18,k*10+5,q,.18,10,0xb1a998)
 // Front and back alike, so people walk straight through to the trains.
 for(const [z,t] of [[0,0],[d,2]]){const W=F.sub(0,0,z,t),V=U.sub(0,0,z,t);for(let i=0;i<n;i++){const x=(i+.5)*q-w/2;arched(W,x,q,H,{C,door:doors(i),seed:i+seed+t});W.b(x,0,-.08,q,.5,.18,doors(i)?0:C.stone);both(s=>{V.b(x+s*q/4,0,.3,q/2-1,4.2,.6,tint(C.wall,(i%3)*3),brick)});for(const s of [-1,0,1])V.b(x+s*q/2*(s?1:0),0,.3,s?.52:1,s?4.2:.9,.6,tint(C.wall,4),brick|post)
    V.b(x,.9,.34,1,2.2,.05,lightGlass((i*3+seed)%4?0:9),pane);V.b(x,3.1,.3,1,1.1,.6,tint(C.wall,2),brick);V.b(x,.8,-.06,1.3,.14,.24,C.stone);V.b(x,3.1,-.06,1.3,.2,.2,C.stone);V.b(x,2,.32,1,.07,.1,C.frame,metal)}
   V.b(0,-.25,-.12,w+.3,.35,.5,C.stone);V.b(0,3.95,-.2,w+.5,.35,.7,C.stone)}
 both(s=>{const W=F.sub(s*w/2,0,d/2,s>0?3:1),V=U.sub(s*w/2,0,d/2,s>0?3:1);for(let i=0;i<6;i++){arched(W,(i-2.5)*(d-1.3)/6,(d-1.3)/6,H,{C,seed:i*5+seed});V.b((i-2.5)*(d-1.3)/6,0,.3,(d-1.3)/6,4.2,.6,tint(C.wall,(i%3)*3),brick|post)}V.b(0,3.95,-.2,d,.35,.7,C.stone)})
 // The long slate roof in two pitches, with a glass ridge.
 const m=9;for(let i=0;i<m;i++)both(s=>{const u=(i+.5)/m,z=d/2+s*(1-u)*(d/2+.3),y=.15+u*6.4;for(let k=0;k<4;k++)R.b((k-1.5)*w/4,y,z,w/4+.002,.78,(d/2+.3)/m+.03,i>5&&i<8?0x9fc3c9:tint(0x55616a,((i+k)%3)*4),i>5&&i<8?pane:0)});R.b(0,6.9,d/2,w,.3,1.2,0x6f7a80,metal)
 for(let k=0;k<=8;k++){const x=k*(w-1.2)/8-w/2+.6;R.b(x,-.35,d/2,.24,.35,d-1.2,C.frame,metal);for(let i=-3;i<=3;i++)R.b(x,0,d/2+i*4,.14,Math.max(.2,6.2*(1-Math.abs(i)*4/(d/2))),.14,C.frame,metal)}
 for(const e of [-1,1])for(let i=0;i<m;i++){const u=i/m;R.b(e*(w/2-.3),0,d/2,.5,.01+6.4*(i+1)/m,(1-u)*d-1.2-(0),tint(C.wall,(i%2)*3),brick);break}
 for(const e of [-1,1])for(let i=0;i<8;i++)R.b(e*(w/2-.3),i*.8,d/2,.56,.82,d*(1-(i+.5)/8),tint(C.wall,(i%3)*3),brick)
 for(let k=0;k<4;k++){const x=(k-1.5)*w*.24;for(const s of [-1,1]){R.b(x,1.2,d/2+s*(d/2-2.4),1,4.4,1,tint(C.wall,6),brick);R.b(x,5.6,d/2+s*(d/2-2.4),1.2,.2,1.2,C.stone);for(const e of [-.25,.25])R.b(x+e,5.8,d/2+s*(d/2-2.4),.28,.55,.28,0xb5653f,brick)}}
 // A glass canopy along the front, on iron brackets.
 for(let i=0;i<n;i++){const x=(i+.5)*q-w/2;for(let k=0;k<4;k++)F.b(x,4.6+k*.13,-.5-k*.95,q-.05,.06,.97,0x9fc3c9,pane);F.b(x,4.72,-4,q,.55,.08,C.frame,metal);for(let k=0;k<6;k++)F.b(x+(k-2.5)*q/6,4.5,-4,.3,.24,.06,C.frame,metal)}for(let i=0;i<=n;i++){const x=Math.max(-w/2+.3,Math.min(w/2-.3,i*q-w/2));F.b(x,4.66,-2,.1,.2,4,C.frame,metal);F.b(x,0,-3.8,.18,4.7,.18,C.frame,metal|post);F.b(x,0,-3.8,.4,.5,.4,C.frame,metal)}
 R.b(0,.2,-.2,name.length*1.35+2.4,2,.3,C.stone);sign(R,name,0,.6,1.2,0x23364f,name.length*1.35+1,-.38)
 // The clock tower.
 const tx=w/2-4.2,tz=4.2,B=5;for(let l=0;l<5;l++){const K=f.owner(0,3+l).sub(tx,H+4.2+l*B,tz);for(let t=0;t<4;t++){const a=K.sub(0,0,0,t);a.b(0,0,-2.9,5.2,B,.6,tint(C.wall,l*2),brick|post);both(s=>a.b(s*2.95,0,-2.95,.7,B,.7,tint(C.wall,6),brick|post));a.b(0,B-.3,-3.3,6.9,.3,.4,C.stone);if(l<3)a.b(0,1,-3.22,.7,2.8,.08,0x59707c,pane);if(l===3){for(let j=0;j<11;j++){const y=(j-5)*.36,h=Math.sqrt(Math.max(.01,4-y*y));a.b(0,2.3+y,-3.28,2*h,.37,.1,ink,metal);a.b(0,2.3+y,-3.36,2*h-.4,.37,.05,0xfff6e0,lamp)}for(let k=0;k<12;k++)a.b(Math.sin(k*Math.PI/6)*1.55,2.36+Math.cos(k*Math.PI/6)*1.55,-3.42,.12,.22,.04,ink,metal);a.b(.05,2.45,-3.44,.13,1.35,.04,ink,metal);a.b(.45,2.42,-3.44,.95,.15,.04,ink,metal)}if(l===4)for(const s of [-1,0,1])a.b(s*1.4,.8,-3.24,.8,3.2,.1,dark,pane)}K.b(0,0,0,5.2,.2,5.2,0xa9a498)}
 {const K=f.owner(0,8).sub(tx,H+4.2+5*B,tz);for(let i=0;i<9;i++)K.b(0,i*.9,0,6.6*(1-i/9.5),.92,6.6*(1-i/9.5),tint(0x5f8f7c,(i%2)*5),metal);K.b(0,8,0,.16,3,.16,0xd9b23a,metal)}
 if(interior==='Empty')return
 recipe('interior',false,()=>{
  floorTiles(F,-w/2+.8,w/2-.8,.8,d-.8,0xd9d3c4,0x8f9a98,1.8)
  // Ticket office on one side, shops on the other, and a line of gates.
  const L=F.sub(-w/2+5,.013,d/2);L.b(0,0,0,.5,1.1,16,0x8a5f3a,wood);L.b(0,1.1,0,.7,.06,16,0xe4dfd2,wood);L.b(0,3,0,.6,1.1,16.4,navy,metal);{const g=L.sub(.31,0,0,1);sign(g,'Tickets',0,3.25,.6,chalk,8,-.02)}for(let i=0;i<5;i++){L.b(0,1.16,(i-2)*3.2,.05,1.84,3,0x9fc6cc,pane);L.b(-.9,0,(i-2)*3.2,.5,.9,.5,ink,wood);L.b(-.2,1.16,(i-2)*3.2+.6,.35,.35,.5,ink,wood);L.who('type',-.86,.94,(i-2)*3.2,1,{as:'railway',p:.9});for(let k=0;k<3;k++)L.who('wait',.95+k*.9,0,(i-2)*3.2+.08*k,3,{p:.65-.2*k})}
  ;['WHSmith','Pret','Costa','Upper Crust'].forEach((b,i)=>{const G=F.sub(w/2-5,.013,(i+.5)*6.6+2,3),c=brandOf(b)?.band??navy;G.b(0,0,-2.4,6.2,1.05,.6,tint(c,0),wood);G.b(0,1.05,-2.4,6.3,.05,.8,0xe4dfd2,wood);G.b(0,3,-2.5,6.4,.8,.2,c,metal);sign(G,b,0,3.18,.44,chalk,5.4,-2.62);both(s=>G.b(s*3.2,0,0,.12,3.8,5,0xd9d2c2,wood));G.b(0,0,2.4,6,2.4,.4,0x8a5f3a,wood);for(let k=0;k<9;k++)G.b((k-4)*.62,1.1+(k%3)*.42,2.16,.5,.32,.14,accent(seed+i*9+k),wood);G.b(0,1.1,-2.4,.9,.4,.4,0x9fc6cc,pane);G.who('serve',.9,0,-1.5,2,{as:'barista',p:.95});for(let k=0;k<2;k++)G.who('wait',.9,0,-3.5-k*.9,0,{p:.7-.25*k})});for(const s of [-1,1])F.who('guard',s*7,0,d-6.6,2,{as:'railway',p:.9});for(let i=0;i<4;i++)F.who('look',(i-1.5)*1.6,0,d-10-.5*(i%2),0,{p:.45})
  for(let i=0;i<9;i++){const x=(i-4)*1.35;F.b(x,.013,d-6,.32,1.05,1.7,0x9aa3a8,metal);F.b(x+.45,.5,d-6,.5,.5,.05,[0xd0252b,0x9fc6cc][i%4?1:0],pane);F.b(x,1.06,d-6.5,.2,.05,.3,i%3?0x3fa05a:red,lit)}
  for(const [x,z] of [[-8,9],[8,9],[-8,16],[8,16]])for(const t of [0,2])seats(F.sub(x,.013,z+(t?.45:-.45),t),5,0x2f5a6b)
  board(F.sub(0,3.4,d-6),9);both(s=>F.b(s*4.2,0,d-6,.16,3.5,.16,C.frame,metal));for(let i=0;i<3;i++)machine(F.sub(-w/2+12+i*1.3,.013,1.6,2),seed+i)
  const c=F.sub(0,.013,12.5);c.b(0,0,0,.8,.6,.8,dark,metal);c.b(0,.6,0,.22,3.2,.22,dark,metal);for(let t=0;t<4;t++){const a=c.sub(0,3.8,0,t);a.b(0,0,-.5,1,1,.1,0xfff6e0,lamp);a.b(.03,.5,-.57,.06,.36,.02,ink,metal);a.b(.14,.48,-.57,.28,.05,.02,ink,metal)}c.b(0,4.8,0,1.2,.16,1.2,dark,metal)
  for(let i=0;i<Math.round(w/9);i++)for(const z of [7,15,23]){const x=(i+.5)*9-Math.round(w/9)*4.5;U.b(x,-2.4,z,.06,6.2,.06,dark,metal);U.b(x,-2.7,z,1.1,.3,1.1,dark,metal);U.b(x,-2.85,z,.9,.16,.9,ember,lamp)}
  for(const [x,z] of [[-14,4],[14,4],[-14,25],[14,25]])put(F,'plant',x,z,0,{size:1})
 })()
}
// Iron and glass over the platforms, open at both ends. It stands on the ground.
function shed(f,{w,seed,C}){
 const big=w>44,d=big?104:88,lower=f.owner(0,0),mid=f.owner(0,1),R=f.owner(0,2).sub(0,14,0),n=big?13:11,q=d/n,rise=big?12.5:7.5,m=big?14:9
 for(let i=0;i<=n;i++){const z=Math.min(d-.3,Math.max(.3,i*q));both(s=>{const x=s*(w/2-.4);lower.b(x,-.3,z,1.1,1.6,1.1,0xa8a192,post);lower.b(x,1.3,z,.55,5.7,.55,C.iron,metal|post);mid.b(x,7,z,.5,7,.5,C.iron,metal|post);mid.b(x,12.6,z,.8,.3,.8,C.iron,metal);if(i<n){mid.b(x,13.4,z+q/2,.35,.6,q-.4,C.iron,metal);for(let k=0;k<4;k++)mid.b(x,11.6+k*.5,z+.4+k*.5,.2,.5,.55,C.iron,metal),mid.b(x,11.6+k*.5,z+q-.4-k*.5,.2,.5,.55,C.iron,metal)}})
  for(let k=0;k<m;k++)both(s=>{const a=k/m,b=(k+1)/m,X=t=>(1-t)*w/2,Y=t=>rise*Math.sqrt(Math.max(0,1-(1-t)**2)),y0=Y(a),y1=Y(b);R.b(s*(X(a)+X(b))/2,y0-.35,z,w/2/m+.04,y1-y0+.5,.34,C.iron,metal);if(i<n)R.b(s*(X(a)+X(b))/2,k<2?y0:y1-.04,z+q/2,w/2/m+(k<2?0:.05),k<2?y1-y0+.05:.12,q-.32,k===1||k===2||k>5?0x9fc3c9:tint(C.roof,(i+k)%2*5),k===1||k===2||k>5?pane:metal)
   if(i<n&&k>1){const dy=y1-y0;if(dy>.1)R.b(s*(X(a)+.0),y0-.02,z+q/2,.06,dy+.05,q-.32,C.roof,metal)}})
  if(i%2===0)R.b(0,rise-1.6,z,.08,1.2,.08,C.iron,metal);if(i<n){R.b(0,rise+.05,z+q/2,2.4,.4,q-.1,C.roof,metal);both(s=>{for(const x of big?[9,18]:[5.4]){const drop=big?rise*Math.sqrt(1-(x/(w/2))**2)-3.4:1.9,at=big?3:rise-2.4;R.b(s*x,at,z+q/2,.05,drop,.05,ink,metal);R.b(s*x,at-.2,z+q/2,.8,.24,.8,ember,lamp)}})}}
 // A glass screen in the arch at each end.
 for(const z of [.1,d-.1])for(let k=2;k<m;k++)both(s=>{const X=(1-(k+.5)/m)*w/2,y=rise*Math.sqrt(1-(1-k/m)**2);R.b(s*X,3.6,z,w/2/m-.05,Math.max(.1,y-3.9),.06,0x9fc3c9,pane);R.b(s*(X-w/4/m),3.4,z,.08,Math.max(.1,y-3.6),.12,C.iron,metal)});for(const z of [.1,d-.1])R.b(0,3.3,z,w*.78,.26,.2,C.iron,metal)
}
// A small country station: booking office, waiting room, and a canopy.
function country(f,{w,seed,C,interior,title}){
 const d=8.6,H=4.2,F=f.owner(0,0),R=f.owner(0,1).sub(0,H,0),n=Math.round(w/3),q=w/n,name=title||'Station';F.b(0,-.18,d/2,w,.18,d,0xb1a998)
 for(const [x,z,t,len,bays] of [[0,0,0,w,n],[0,d,2,w,n],[w/2,d/2,3,d-1,3],[-w/2,d/2,1,d-1,3]]){const W=F.sub(x,0,z,t),b=len/bays;for(let i=0;i<bays;i++){const X=(i+.5)*b-len/2,door=t%2===0&&i===bays>>1,c=k=>tint(C.wall,((i+k)%3)*3),g=door?1.7:1.2,s0=door?0:.9;both(s=>W.b(X+s*(b+g)/4,0,.2,(b-g)/2,H,.4,c(s+1),brick|post));if(s0)W.b(X,0,.2,g,s0,.4,c(2),brick);W.b(X,2.7,.2,g,H-2.7,.4,c(4),brick);W.b(X,2.62,-.04,g+.4,.26,.14,C.stone);if(s0){W.b(X,s0-.1,-.04,g+.3,.12,.2,C.stone);W.b(X,s0,.24,g,1.72,.05,lightGlass((i+seed+t)%3?0:7),pane);W.b(X,1.75,.22,g,.07,.1,chalk,wood);W.b(X,s0,.22,.07,1.72,.1,chalk,wood)}else both(s=>W.b(X+s*(g/2-.06),0,.2,.1,2.62,.3,C.frame,wood))}W.b(0,0,-.05,len,.4,.12,C.stone);for(let k=0;k<Math.round(len/1.1);k++)W.b((k+.5)*1.1-len/2,H-.3,-.06,.4,.2,.16,C.stone)}
 const m=7;for(let i=0;i<m;i++)both(s=>{const u=(i+.5)/m;R.b(0,u*3,d/2+s*(1-u)*(d/2+.4),w+.8,.5,(d/2+.4)/m+.03,tint(0x5c5149,(i%2)*6))});both(e=>{for(let i=0;i<6;i++)R.b(e*(w/2-.2),i*.48,d/2,.4,.5,d*(1-(i+.6)/6.4),tint(C.wall,(i%2)*4),brick);R.b(e*w*.3,1.4,d/2,.8,3.6,.8,tint(C.wall,5),brick);both(k=>R.b(e*w*.3+k*.2,5,d/2,.26,.5,.26,0xb5653f,brick))})
 // The canopy, with its wooden fringe, on both sides.
 for(const z of [-1.7,d+1.7]){F.b(0,3.35,z,w-.6,.12,3.4,0x6f7a80,metal);const e=z<0?z-1.7:z+1.7;F.b(0,3.1,e,w-.6,.36,.08,C.frame,wood);repeat(w-.6,.3,x=>F.b(x,2.9,e,.16,.2,.05,chalk,wood));for(let i=0;i<=n;i+=2)F.b(Math.max(-w/2+.6,Math.min(w/2-.6,i*q-w/2)),0,e+(z<0?.25:-.25),.14,3.4,.14,C.frame,metal|post)}
 sign(F,name,0,3.55,.55,chalk,w-3,-.06);if(interior==='Empty')return
 recipe('interior',false,()=>{floorTiles(F,-w/2+.5,w/2-.5,.5,d-.5,0x8a5f3a,0x7d5433,1.1);both(s=>F.b(s*w*.18,.013,d/2,.16,3.6,d-.9,0xd9d2c2,wood));F.b(-w*.33,.013,d*.45,w*.22,1.1,.6,0x6b4a2c,wood);F.b(-w*.33,1.11,d*.45,w*.24,.06,.75,0xe4dfd2,wood);F.who('serve',-w*.33,0,d*.45+.8,2,{as:'railway',p:.95});F.who('wait',-w*.33,0,d*.45-.85,0,{p:.6});seats(F.sub(w*.33,.013,d-1.6,0),4,0x7a3a3a);seats(F.sub(w*.33,.013,1.6,2),4,0x7a3a3a);machine(F.sub(1.5,.013,d*.5,1),seed);for(const x of [-w*.33,0,w*.33])strip(F,x,H-.1,d/2,1.2,.3)})()
}
// A bus station: one glazed hall. People walk in at the front and out to a
// lettered door for each bay along the back, under a wide flat roof.
function buses(f,{w,seed,C,interior,title}){
 const d=11,H=4.6,F=f.owner(0,0),R=f.owner(0,1).sub(0,H,0),n=Math.round(w/9),q=w/n,name=title||'Bus station'
 for(let i=0;i<n;i++)F.b((i+.5)*q-w/2,-.18,d/2,q,.18,d,0xb1a998)
 for(const [z,turn] of [[0,0],[d,2]]){const W=F.sub(0,0,z,turn);for(let i=0;i<n;i++){const X=(i+.5)*q-w/2,door=turn===2||i%2===(n>>1)%2,g=2.4,side=(q-g-.5)/2
   both(s=>{W.b(X+s*(q/2-.125),0,.2,.25,H,.4,C.frame,metal|post);const x=X+s*(g/2+side/2);W.b(x,0,.2,side,.7,.4,tint(C.wall,(i+turn)%3*4),brick);W.b(x,.7,-.02,side,.08,.5,C.stone);W.b(x,.78,.22,side,2.6,.05,lightGlass((i+seed)%3?0:7),pane);W.b(x,.78,.2,.08,2.6,.12,C.frame,metal);W.b(X+s*(g/2),0,.2,.14,3.4,.2,C.frame,metal)
    if(door)W.b(X+s*(g/2-.32),0,.26,.56,2.7,.05,lightGlass(0),pane)})
   if(!door){W.b(X,0,.2,g-.14,.7,.4,C.wall,brick);W.b(X,.78,.22,g-.14,2.6,.05,lightGlass(0),pane)}else W.b(X,2.7,.22,g-.14,.7,.05,lightGlass(0),pane)
   W.b(X,3.38,.2,q-.25,H-3.38,.4,C.frame,metal)
   // The letter of the bay hangs out over its door.
   if(turn){W.b(X,2.75,-.5,.1,.7,1,dark,metal);W.b(X,3.45,-1.2,1.5,.95,.12,0xf2c230,metal);for(const [k,o] of [[0,-.08],[2,.08]]){const G=W.sub(X,0,-1.2,k);sign(G,'ABCDEFGHI'[n-1-i],0,3.58,.66,ink,1.1,-.08)}W.b(X,3.4,-.6,.1,.1,1.2,dark,metal)}
  }}
 both(s=>{const W=F.sub(s*w/2,0,d/2,s>0?3:1);for(let i=0;i<3;i++){const x=(i-1)*(d-.8)/3,l=(d-.8)/3;W.b(x,0,.2,l,1.1,.4,tint(C.wall,i*4),brick);W.b(x,1.1,.22,l-.1,2.3,.05,lightGlass(i?0:7),pane);W.b(x,3.4,.2,l,H-3.4,.4,tint(C.wall,i*3),brick);both(e=>W.b(x+e*(l/2-.05),1.1,.2,.1,2.3,.2,C.frame,metal))}})
 for(let i=0;i<n;i++){const x=(i+.5)*q-w/2;R.b(x,0,d/2,q,.32,d+5,C.roof,metal);for(const z of [-2.5,d+2.5])R.b(x,-.12,z,q,.62,.16,C.band,metal);R.b(x,.32,d/2,q-2.4,.55,3,0x9fc3c9,pane);both(s=>R.b(x+s*(q/2-1.15),.32,d/2,.12,.6,3.1,C.frame,metal));R.b(x,.86,d/2,q-2.2,.08,3.2,C.frame,metal);for(const z of [-1.4,d+1.4])R.b(x,-.12,z,1.6,.12,.3,ember,lamp)}
 R.b(0,.5,-2.5,name.length*.95+1.6,1.35,.2,C.stone);sign(R,name,0,.78,.85,C.band,name.length*.95+.6,-2.63)
 // Painted bays behind the doors, and a kerb to stop at.
 for(let i=0;i<=n;i++)for(let k=0;k<5;k++)F.b(i*q-w/2,-.03,d+2.6+k*2.6,.16,.05,2,0xf0d36a,2);for(let i=0;i<n;i++)F.b((i+.5)*q-w/2,-.03,d+1.5,q-1.6,.17,.3,0xc9c4b8)
 if(interior==='Empty')return
 recipe('interior',false,()=>{floorTiles(F,-w/2+.5,w/2-.5,.5,d-.5,0xd9d3c4,0x9aa6a8,1.4)
  for(let i=0;i<n;i++){const x=(i+.5)*q-w/2;if(i&&i<n-1)for(const t of [0,2])seats(F.sub(x+q/2-(i===n-2?2.2:0),.013,d/2+(t?.45:-.45),t),5,0x2b56c8);strip(F,x,H-.1,d/2,2.4,.3)}
  const K=F.sub(-w/2+2.2,.013,d/2,3);both(s=>K.who('serve',s*1.5,0,.78,2,{as:'railway',p:.9}));for(let i=0;i<3;i++)K.who('wait',1.5+.1*i,0,-.9-.9*i,0,{p:.7-.2*i});K.who('wait',-1.5,0,-.9,0,{p:.5});K.b(0,0,0,6,1.05,.6,0x8a5f3a,wood);K.b(0,1.05,0,6.2,.05,.8,0xe4dfd2,wood);K.b(0,2.7,0,6.2,.7,.2,C.band,metal);both(s=>K.b(s*3,0,0,.12,3.4,.5,0xd9d2c2,wood));sign(K,'Tickets',0,2.84,.42,chalk,4,-.12)
  board(F.sub(0,2.7,d/2),7);both(s=>F.b(s*3.4,0,d/2,.14,2.8,.14,C.frame,metal));for(let i=0;i<3;i++)machine(F.sub(w/2-1,.013,d/2+(i-1)*1.3,1),seed+i);for(const s of [-1,1])put(F,'plant',s*(w/2-2),1.6,0,{size:1})})()
}
// The garage: brick, with tall doorways front and back so that nothing has to
// turn round inside, and a roof of north lights on iron columns.
function depot(f,{w,seed,C,interior,title}){
 const d=34,H=7,F=f.owner(0,0),R=f.owner(0,1).sub(0,H,0),n=Math.round(w/7),q=w/n,name=title||'Bus Depot'
 for(let i=0;i<n;i++)for(let k=0;k<3;k++)F.b((i+.5)*q-w/2,-.18,(k+.5)*d/3,q,.18,d/3,0x8d8a84)
 for(const [z,t] of [[0,0],[d,2]]){const W=F.sub(0,0,z,t);for(let i=0;i<n;i++){const x=(i+.5)*q-w/2,g=q-1.7,office=i===(t?0:n-1),c=k=>tint(C.wall,((i+k)%3)*4)
   both(s=>{W.b(x+s*(q/2-.425),0,.3,.85,H,.6,c(s+1),brick|post);W.b(x+s*(q/2-.425),0,-.06,.95,.7,.14,C.stone)});W.b(x,5.2,.3,g,H-5.2,.6,c(3),brick);W.b(x,5,-.04,g+.5,.36,.2,C.stone)
   if(office){W.b(x,0,.3,g,1,.6,c(4),brick);W.b(x,3.4,.3,g,1.6,.6,c(5),brick);W.b(x,1,.34,g,2.4,.05,lightGlass(7),pane);for(const s of [-1,0,1])W.b(x+s*g*.3,1,.32,.08,2.4,.12,C.frame,metal)}
   else{both(s=>W.b(x+s*(g/2-.06),0,.35,.12,5,.3,C.frame,metal));for(let k=0;k<3;k++)W.b(x,4.55-k*.02,.5+k*.12,g-.2,.45,.1,tint(C.frame,k*8),metal);W.b(x,5.55,-.06,1.1,1.1,.1,0xf2c230,metal);sign(W,String(t?n-i:i+1),x,5.74,.72,ink,.9,-.13)}}
  W.b(0,H-.3,-.1,w+.2,.35,.5,C.stone)}
 both(s=>{const W=F.sub(s*w/2,0,d/2,s>0?3:1),l=(d-1.2)/6;for(let i=0;i<6;i++){const x=(i-2.5)*l,c=k=>tint(C.wall,((i+k)%3)*4);both(e=>W.b(x+e*(l/2-.8),0,.3,1.6,H,.6,c(e+1),brick|post));W.b(x,0,.3,l-3.2,2.2,.6,c(1),brick);W.b(x,5,.3,l-3.2,H-5,.6,c(2),brick);W.b(x,2.2,.34,l-3.2,2.8,.05,lightGlass((i+seed)%3?0:7),pane);W.b(x,2.05,-.04,l-2.9,.18,.2,C.stone);W.b(x,3.6,.32,l-3.2,.08,.12,C.frame,metal);W.b(x,2.2,.32,.08,2.8,.12,C.frame,metal)}})
 // Saw-tooth roof: a glass side to the north and a long slope behind it.
 const m=6,l=d/m;for(let k=0;k<m;k++)for(let i=0;i<n;i++){const x=(i+.5)*q-w/2,z=k*l;R.b(x,0,z+.2,q,2.6,.12,lightGlass(0),pane);R.b(x+q/2-.06,0,z+.2,.12,2.6,.2,C.frame,metal);R.b(x,2.6,z+.25,q,.2,.5,C.frame,metal);for(let j=0;j<5;j++)R.b(x,2.35-j*.5,z+.4+(j+.5)*(l-.4)/5,q,.55,(l-.4)/5+.02,tint(C.roof,(i+j)%2*5),metal);both(e=>{if((e<0&&i===0)||(e>0&&i===n-1))for(let j=0;j<5;j++)R.b(e*(w/2-.15),0,z+.4+(j+.5)*(l-.4)/5,.3,2.4-j*.5,(l-.4)/5,tint(C.wall,j*2),brick)})}
 for(let k=1;k<m;k++){F.b(0,H-.35,k*l+.2,w-1.2,.35,.3,C.frame,metal);if(k%2===0)for(let i=1;i<n;i++)F.b(i*q-w/2,0,k*l+.2,.32,H-.35,.32,C.frame,metal|post)}
 R.b(0,1,-.12,name.length*1.05+2,1.9,.24,C.stone);sign(R,name,0,1.4,1.05,0x23364f,name.length*1.05+1,-.28)
 if(interior==='Empty')return
 recipe('interior',false,()=>{for(let i=0;i<n;i++)for(const z of [6,17,28]){const x=(i+.5)*q-w/2;strip(F,x,H-.5,z,2.2,.3)}for(let i=1;i<n;i++)for(let z=3;z<d-3;z+=3)F.b(i*q-w/2,.013,z,.14,.012,1.8,0xf0d36a,2)
  both(s=>{for(let i=0;i<3;i++){F.b(s*(w/2-1.1),.013,8+i*8,.7,1,2.6,0x3b5a72,metal);F.b(s*(w/2-1.1),1.013,8+i*8,.8,.06,2.8,0x8a5f3a,wood);F.b(s*(w/2-1),1.073,7.4+i*8,.35,.3,.5,red,metal);F.who('cook',s*(w/2-1.95),0,8+i*8,s>0?1:3,{as:'worker',p:.55})}for(let i=0;i<3;i++)F.b(s*(w/2-1.2),.013,11.4+i*8,.62,.9,.62,[0x2b56c8,0xb58a2a,0x3b7a56][i],metal|post)})})()
}
export const railways={
 'Bus station':{width:[27,63],w:54,depth:11,floors:1,scheme:1,title:'Bus Station',note:'one glazed hall with a lettered door to each bay',draw:buses,C:{wall:0xb08a63,frame:0x2b343a,stone:0xe4dcc6,roof:0x7d888d,band:0x1b3f8f}},
 'Railway station':{width:[44,70],w:64,depth:30,floors:3,scheme:1,title:'Albion Central',note:'grand ticket hall, shops, gates and a clock tower',draw:grand,C:{wall:0xa4523c,frame:0x2c3a3c,stone:0xdccfae}},
 'Train shed':{width:[24,40],w:28,depth:88,floors:3,scheme:1,note:'iron and glass over the platforms',draw:shed,C:{wall:0x4d6a5f,iron:0x466355,roof:0x7b878a,stone:0xb9b5a8}},
 'Grand train shed':{width:[52,60],w:56,depth:104,floors:3,scheme:1,note:'one great arch of iron and glass over six tracks',draw:shed,C:{wall:0x4d6a5f,iron:0x466355,roof:0x7b878a,stone:0xb9b5a8}},
 'Bus depot':{width:[30,54],w:42,depth:34,floors:1,scheme:1,title:'Bus Depot',note:'a brick garage that buses drive right through',draw:depot,C:{wall:0x9f5c42,frame:0x26382f,stone:0xdccfae,roof:0x6b767c}},
 'Country station':{width:[15,27],w:18,depth:8.6,floors:1,scheme:1,title:'Ashworth',note:'booking office, waiting room and canopies',draw:country,C:{wall:0x9f5c42,frame:0x2f5d45,stone:0xdccfae}}
}
// ---- On the platforms and at street level
const name=recipe('station name',false,(f,{title='Albion Central',w=3.4}={})=>{both(s=>f.b(s*(w/2-.2),-.02,0,.09,2.3,.09,dark,metal));f.b(0,1.45,0,w,.72,.07,navy,metal);both(s=>{const g=f.sub(0,0,0,s>0?0:2);g.b(0,1.5,-.045,w-.1,.62,.02,chalk,wood);sign(g,title,0,1.64,.34,0x1b2f5c,w-.4,-.06)})})
const discRows=(f,r,hole,y,z,c,mat=0,step=.09)=>{const n=Math.round(2*r/step);for(let j=0;j<n;j++){const v=(j+.5)*step-r,a=Math.sqrt(Math.max(0,r*r-v*v)),b=Math.abs(v)<hole?Math.sqrt(hole*hole-v*v):0;if(b)both(s=>f.b(s*(a+b)/2,y+v-step/2,z,a-b,step+.001,.05,c,mat));else f.b(0,y+v-step/2,z,2*a,step+.001,.05,c,mat)}}
const roundel=recipe('station roundel',false,(f,{title='Bank',r=.62,metro=0}={})=>{if(metro){f.b(0,-r-.12,.04,3.4,2*r+.24,.04,chalk,metal);f.b(-1.05,-r,0,1.1,2*r,.05,0xf3c011,metal);f.text('M',-1.05,-.36,-.04,.8,0x16181b,1,metal);sign(f,title,.62,-.12,.24,0x16181b,2,-.005);return}f.b(0,-r-.12,.04,2*r+.9,2*r+.24,.04,chalk,metal);discRows(f,r,r*.62,0,-.01,red,metal);const w=Math.max(2*r+.5,title.length*.16+.3);f.b(0,-.15,-.05,w,.3,.05,navy,metal);sign(f,title,0,-.1,.2,0xffffff,w-.12,-.085)})
const totem=recipe('Underground sign',false,(f,{seed=1,metro=0}={})=>{f.b(0,-.05,0,.5,.3,.5,0x59646a,0);if(metro){f.b(0,.2,0,.3,3,.3,0x16181b,metal);f.b(0,3.2,0,1.5,1.5,1.5,0xf3c011,lit);for(let t=0;t<4;t++)f.sub(0,3.2,0,t).text('M',0,.28,-.78,.95,0x16181b,1.1,metal);f.b(0,4.7,0,1.6,.1,1.6,0x16181b,metal);return}f.b(0,.2,0,.16,3,.16,navy,metal);both(s=>{const g=f.sub(0,3.95,0,s>0?0:2);discRows(g,.72,.44,0,-.05,0xff3b36,lit,.12);g.b(0,-.17,-.1,1.9,.34,.06,0x2b56c8,lit);sign(g,'Underground',0,-.1,.2,0xffffff,1.7,-.14)});f.b(0,3.2,0,.1,1.5,.05,navy,metal)})
// Railings round three sides of the steps down, and a sign over the way in.
const steps=recipe('Underground entrance',false,(f,{len=7.5,title='Bank',line='Circle line',metro=0}={})=>{const w=3.9,c=metro?0x1d1f22:0x26382f;both(s=>{f.b(s*w/2,-.35,-len/2,.32,.75,len+.3,0xc9c1ae);const n=Math.round(len/.16);for(let i=0;i<n;i++)f.b(s*w/2,.4,-(i+.5)*len/n,.03,.72,.03,c,metal);f.b(s*w/2,1.1,-len/2,.07,.06,len,c,metal);for(const z of [0,-len/2,-len])f.b(s*w/2,.4,z,.14,.95,.14,c,metal)
  f.b(s*w/2,.4,.02,.18,2.5,.18,c,metal);f.b(s*w/2,2.9,.02,.42,.42,.42,0xfff2cc,lamp);f.b(s*w/2,3.32,.02,.5,.1,.5,c,metal)})
 f.b(0,-.35,-len,w+.3,.75,.32,0xc9c1ae);const m=Math.round(w/.16);for(let i=0;i<m;i++)f.b((i+.5)*w/m-w/2,.4,-len,.03,.72,.03,c,metal);f.b(0,1.1,-len,w,.06,.07,c,metal)
 f.b(0,2.45,.02,w-.2,.5,.1,metro?0xf3c011:navy,metal);both(s=>{const g=f.sub(0,0,.02,s>0?0:2);sign(g,metro?'Metro':'Underground',0,2.57,.27,metro?0x16181b:0xffffff,w-.5,-.07)});const g=f.sub(0,0,-len,2);g.b(0,1.25,.0,1.9,1.05,.06,chalk,wood);both(s=>g.b(s*.85,1.1,0,.07,.3,.07,c,metal));sign(g,title,0,1.7,.24,navy,1.7,-.05);sign(g,metro?'Metro':line,0,1.38,.16,0xb58a12,1.4,-.05)})
// A plan of the line on two legs, read from either side: the stops in order,
// with a ring where you are.
const lineMap=recipe('line map',false,(f,{title='Bank',line='Circle line',stops='Bank|Temple|Royal Park',metro=0}={})=>{const l=String(stops).split('|').slice(0,9),w=2.7,c=metro?0xd9a800:{'Circle line':0xe0a81c,'Docklands line':0x1f8a83,'Priory line':0x7a3f8f,'Western line':0xc23b32}[line]??0x2b56c8
 both(s=>f.b(s*(w/2-.08),0,0,.09,2.3,.09,dark,metal));f.b(0,.72,0,w,1.6,.06,metro?0x16181b:navy,metal);both(s=>{const g=f.sub(0,0,0,s>0?0:2);g.b(0,.78,-.04,w-.12,1.22,.02,chalk,wood);sign(g,line,0,2.07,.17,metro?0xf3c011:0xffffff,w-.4,-.04);g.b(-w/2+.3,.86,-.055,.07,1.06,.02,c,metal)
  l.forEach((n,i)=>{const y=1.84-i*(1.0/Math.max(1,l.length-1)),me=n===title;g.b(-w/2+.3,y-.055,-.065,me?.2:.13,me?.15:.09,.025,me?red:0x20262a,metal);const t=.09;sign(g,n,-w/2+.5+n.length*t*.4,y-.045,t,me?red:navy,1.9,-.055)})})})
const ticketMachines=recipe('ticket machines',true,(f,{seed=1,metro=0}={})=>{both(s=>{const g=f.sub(0,0,0,s>0?0:2);both(q=>{const x=q*.46;g.b(x,0,-.24,.84,1.85,.42,metro?0x2b2e33:0x2b4f86,metal);g.b(x,1.06,-.46,.56,.42,.03,0x9fe0ea,lit);g.b(x-.12,.72,-.46,.26,.2,.03,ink,metal);g.b(x+.2,.78,-.47,.14,.12,.04,0xc8cdd0,metal);g.b(x,.34,-.46,.4,.14,.04,ink,metal)});g.b(0,1.85,-.24,1.8,.3,.46,metro?0xf3c011:navy,metal);sign(g,'Tickets',0,1.91,.16,metro?0x16181b:0xffffff,1.5,-.48)})})
const gates=recipe('ticket gates',true,(f,{n=4}={})=>{for(let i=0;i<=n;i++){const x=(i-n/2)*.95;f.b(x,0,0,.26,1.05,1.6,0x9aa3a8,metal);f.b(x,1.05,-.45,.18,.05,.3,i%2?0x3fa05a:red,lit);if(i<n)f.b(x+.475,.35,.1,.7,.65,.05,0x9fc6cc,pane)}})
const shelter=recipe('platform shelter',true,(f,{w=6}={})=>{both(s=>{f.b(s*(w/2-.1),0,.6,.1,2.4,.1,dark,metal);f.b(s*(w/2-.1),0,-.6,.1,2.4,.1,dark,metal);f.b(s*(w/2-.1),.3,0,.05,1.9,1.1,0x9fc6cc,pane)});f.b(0,2.4,0,w+.4,.12,1.9,0x55616a,metal);f.b(0,.22,.6,w-.2,.08,.08,dark,metal);for(let i=0;i<4;i++)f.b((i-1.5)*(w-.2)/4,.3,.6,(w-.2)/4-.06,2.1,.05,0x9fc6cc,pane);f.b(0,.42,.3,w-.8,.07,.42,0x8a5f3a,wood);for(const x of [-w*.3,0,w*.3])f.b(x,0,.3,.08,.42,.3,dark,metal);strip(f,0,2.4,0,1.6,.2)})
const buffer=recipe('buffer stop',true,f=>{both(s=>{f.b(s*.72,0,.5,.18,1.5,.18,0x6b7278,metal);f.b(s*.72,.2,1.2,.16,.16,1.5,0x6b7278,metal);f.b(s*.8,.95,-.12,.34,.34,.5,ink,metal)});f.b(0,.85,.3,2.7,.55,.3,red,metal);for(let i=0;i<3;i++)f.b((i-1)*.9,.86,.14,.4,.53,.03,chalk,metal);f.b(0,1.4,.35,.25,.25,.2,0xff3b30,lamp)})
const signal=recipe('railway signal',false,(f,{seed=1}={})=>{f.b(0,-.1,0,.5,.3,.5,0x8d8a82);f.b(0,.2,0,.16,4.2,.16,0x8f979c,metal);f.b(0,4.2,-.1,.5,1.5,.2,ink,metal);[red,0xf2a71b,0x35c46a].forEach((c,i)=>f.b(0,4.32+i*.44,-.23,.26,.26,.07,i===seed%3?c:tint(c,-90),i===seed%3?lamp:0));f.b(0,4.1,.3,.7,.05,.6,0x8f979c,metal)})
const poster=recipe('platform posters',false,(f,{seed=1}={})=>{for(let i=0;i<3;i++){const x=(i-1)*1.5;f.b(x,.9,.02,1.2,1.7,.05,dark,metal);f.b(x,.96,-.02,1.08,1.58,.03,accent(seed*3+i),wood);f.b(x,1.1+roll(seed,i,3)*.2,-.045,.8,.5,.02,accent(seed*5+i+4),wood);f.b(x,2.05,-.045,.7,.18,.02,chalk,wood);f.b(x,1.0,-.045,.5,.06,.02,chalk,wood)}})
const G='Railway'
export const platformThings={stationName:O(G,'Station name',name,{title:'Albion Central',w:3.4},{range:{w:[2,6,.2]}}),roundel:O(G,'Station roundel',roundel,{title:'Bank',metro:0},{range:{metro:[0,1,1]}}),undergroundSign:O(G,'Underground sign',totem,{seed:1,metro:0},{range:{metro:[0,1,1]}}),undergroundEntrance:O(G,'Underground entrance',steps,{len:7.5,title:'Bank',line:'Circle line'},{range:{len:[6,12,.25],metro:[0,1,1]}}),
 lineMap:O(G,'Line map',lineMap,{title:'Bank',line:'Circle line',stops:'Bank|Temple|Royal Park',metro:0},{range:{metro:[0,1,1]}}),ticketMachines:O(G,'Ticket machines',ticketMachines,{seed:1,metro:0},{range:{metro:[0,1,1]}}),ticketGates:O(G,'Ticket gates',gates,{n:4},{range:{n:[2,8,1]}}),platformShelter:O(G,'Platform shelter',shelter,{w:6},{range:{w:[4,10,.5]}}),bufferStop:O(G,'Buffer stop',buffer),railSignal:O(G,'Railway signal',signal,{seed:1}),platformPosters:O(G,'Platform posters',poster,{seed:1})}
