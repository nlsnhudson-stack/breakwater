// What people bring into a cabin and what is not bolted down there. Each is drawn
// about its own middle, lying or standing the way it is used, and the engine
// throws it about: native/cabin_things.inc. The order here is the order there.
import {Plane,F,G} from './planekit.mjs'
import {PIC,picture,tone} from './cabins.mjs'
const {sin,cos,PI,abs,min,max}=Math
const bag=(P,c)=>{ // a small case on wheels, handle up
 P.soft(0,.02,0,.35,.50,.20,.035,c,F.panel,1);for(let k=-3;k<4;k++)P.soft(k*.044,.03,0,.016,.44,.214,.006,tone(c,.82),F.panel,1);P.box(0,.02,0,.356,.012,.206,0x1d2226,F.rubber)
 for(const s of [-1,1]){P.soft(s*.15,-.215,0,.055,.05,.21,.015,0x23282d,F.rubber,1);for(const e of [-1,1]){P.tube([s*.135-.012,-.25,e*.075],[s*.135+.012,-.25,e*.075],.024,0x15191c,F.rubber,{n:8});}P.tube([s*.075,.26,.085],[s*.075,.285,.085],.007,0xaab3b8,F.metal,{n:5})}
 P.soft(0,.288,.085,.17,.018,.022,.006,0x23282d,F.rubber,0);P.soft(0,.275,-.02,.13,.014,.03,.005,0x23282d,F.rubber,0);P.box(.09,.12,-.109,.09,.06,.003,0xc8ccca,F.metal)}
const pack=(P,c)=>{P.soft(0,0,0,.30,.40,.17,.05,c,F.cloth,1);P.soft(0,-.07,-.10,.24,.20,.06,.025,tone(c,.85),F.cloth,1);P.box(0,.005,-.128,.20,.008,.004,0xc3cacd,F.metal);P.box(0,.10,-.088,.25,.008,.005,0x20262b,F.rubber)
 for(const s of [-1,1])for(let k=0;k<5;k++){const a=k/5*PI,b=(k+1)/5*PI,p=t=>[s*.085,.16*cos(t),.08+.055*sin(t)];P.tube(p(a),p(b),.014,tone(c,.6),F.cloth,{n:5,cap:false})}
 for(let k=0;k<4;k++){const p=t=>[.035*cos(t),.20+.04*sin(t),.03];P.tube(p(k/4*PI),p((k+1)/4*PI),.007,tone(c,.6),F.cloth,{n:5,cap:false})}}
const drawers=(P,s)=>{ // one end of the trolley
 const z=s*.40;P.box(0,.02,z+s*.002,.27,.84,.006,0x20262b,F.rubber);for(let k=0;k<4;k++){const y=-.31+k*.205;P.soft(0,y+.02,z+s*.010,.262,.19,.014,.005,k===3?0xd9dedf:0xc2c9cc,F.steel,1);P.soft(0,y+.075,z+s*.022,.11,.018,.012,.005,0x4a545b,F.metal,0)}
 P.soft(.09,.43,z+s*.02,.07,.03,.02,.006,0xc8202c,F.panel,0);P.soft(-.09,.43,z+s*.02,.07,.03,.02,.006,0x2f9a4c,F.panel,0)
 const f=[[-.045,-.36],[.045,-.36],[.045,-.30],[-.045,-.30]].map(([x,y])=>[s*x,y,z+s*.0185]);picture(P,f,PIC.label)}
const things=[
 ['magazine',P=>{for(const s of [-1,1])P.sheet(4,1,(i,j)=>[s*(.002+i*.026),.006*sin(i/4*PI)+s*.0,(j-.5)*.28],0xf2f1ec,F.panel);for(let i=0;i<4;i++){const y=k=>.006*sin(k/4*PI)+.0025,x=k=>.002+k*.026;if(i===1)picture(P,[[-x(3),y(3),.12],[-x(1),y(1),.12],[-x(1),y(1),-.12],[-x(3),y(3),-.12]],PIC.cover+3)}picture(P,[[.008,-.003,.135],[.104,-.003,.135],[.104,-.003,-.135],[.008,-.003,-.135]].reverse(),PIC.cover+5)}],
 ['paper',P=>P.sheet(4,4,(i,j)=>[(i/4-.5)*.21,.012*sin(i/4*PI*1.3+j*.5)-.004,(j/4-.5)*.297],0xf7f7f3,F.panel)],
 ['cup',P=>{P.turned([0,0,0],'z',[[.045,0,0x4a2a16,F.panel],[.045,.033],[.05,.036,0xf4f4f0,F.panel],[.05,.038],[-.05,.026],[-.05,0]],0xf4f4f0,F.panel,10);P.turned([0,0,0],'z',[[.02,.0355],[-.012,.0315]],0x2f6fb0,F.panel,10)}],
 ['bottle',P=>{P.turned([0,0,0],'z',[[.105,0,0x2f7fd0,F.panel],[.105,.014],[.085,.014,0xcfe4ee,F.panel],[.07,.014],[.04,.031],[-.09,.031],[-.1,.024],[-.1,0]],0xcfe4ee,F.panel,10);P.turned([0,0,0],'z',[[.02,.0318],[-.05,.0318]],0x3f8fd8,F.panel,10)}],
 ['tablet',P=>{P.soft(0,0,0,.075,.009,.152,.003,0x1b1f23,F.panel,2);P.box(0,.0048,0,.068,.0006,.142,0x7fb2dd,F.glow)}],
 ['blanket',P=>{P.sheet(8,6,(i,j)=>[(i/8-.5)*.62,.03*sin(i*1.1+j*.6)+.018*cos(j*1.7),(j/6-.5)*.5],0x46618c,F.cloth);P.sheet(8,1,(i,j)=>[(i/8-.5)*.62,.03*sin(i*1.1+3.4)+.018*cos(9.6)+.002,.21+.02*j],0xd9dfe6,F.cloth)}],
 ['pillow',P=>{for(const s of [-1,1])P.sheet(8,6,(i,j)=>{const u=i/4-1,v=j/3-1;return [u*.19*(1-.06*v*v),s*.055*Math.sqrt(max(0,(1-u**4)*(1-v**4))),(s*v)*.13*(1-.06*u*u)]},0xeef0ee,F.cloth)}],
 ['red case',P=>bag(P,0x9c2f34)],['blue case',P=>bag(P,0x2c4a6e)],['grey case',P=>bag(P,0x4a5157)],
 ['green pack',P=>pack(P,0x3f6a55)],['yellow pack',P=>pack(P,0xc79a35)],
 ['hand bag',P=>{P.soft(0,-.04,0,.28,.20,.11,.03,0x7a4a2c,F.leather,1);P.soft(0,.0,-.058,.27,.11,.012,.005,0x65391f,F.leather,1);P.box(0,-.045,-.068,.035,.03,.006,0xd8b968,F.metal);for(const z of [-.03,.03])for(let k=0;k<6;k++){const p=t=>[.085*cos(t),.055+.085*sin(t),z];P.tube(p(k/6*PI),p((k+1)/6*PI),.007,0x65391f,F.leather,{n:5,cap:false})}}],
 ['trolley',P=>{P.soft(0,.03,0,.29,.90,.79,.014,0xb7bfc3,F.steel,1);for(const s of [-1,1]){drawers(P,s);P.tube([-.11,.47,s*.37],[.11,.47,s*.37],.010,0x4a545b,F.metal,{n:6});for(const e of [-1,1]){P.tube([e*.115-.014,-.465,s*.31],[e*.115+.014,-.465,s*.31],.045,0x15191c,F.rubber,{n:10});P.box(e*.115,-.43,s*.31,.045,.03,.06,0x6d777d,F.metal)}}
   P.box(0,.488,0,.27,.012,.72,0xe4e8e8,F.panel);for(const s of [-1,1]){P.box(s*.138,.503,0,.008,.03,.74,0x8d979d,F.metal);P.box(0,.503,s*.362,.27,.03,.008,0x8d979d,F.metal)}}],
 ['mask',P=>{P.turned([0,0,0],'z',[[.032,.020],[.030,.036],[-.012,.033],[-.026,.022],[-.030,.0]],0xf0b820,F.panel,12);P.turned([0,0,0],'z',[[.028,0],[.030,.034]],0xd49a10,F.panel,12);P.tube([0,0,-.03],[0,0,-.052],.012,0xeef2f2,F.panel,{n:8});for(let k=0;k<5;k++){const p=t=>[.036*cos(t),.0,.03+.05*sin(t)];P.tube(p(k/5*PI),p((k+1)/5*PI),.003,0xf4f4f0,F.rubber,{n:4,cap:false})}}],
 ['mask bag',P=>{P.sheet(6,8,(i,j)=>{const u=i/6,r=.004+.026*sin(min(1,u*1.15)*PI*.86),t=j/8*2*PI;return [r*1.25*cos(t),-.065+.13*(1-u),r*.7*sin(t)]},0xe3edf0,F.panel)}],
 // A locker that has come open: a dark hole over the shut door, and the door up. For the side with plus x.
 ['locker',P=>{const top=[.04,.215],mid=[-.018,-.0],low=[.03,-.165],w=.49;P.face([[low[0],low[1],-w],[mid[0],mid[1],-w],[mid[0],mid[1],w],[low[0],low[1],w]],0x23282c,F.panel);P.face([[mid[0],mid[1],-w],[top[0],top[1],-w],[top[0],top[1],w],[mid[0],mid[1],w]],0x191d20,F.panel);P.box(.02,-.165,0,.05,.012,2*w,0xcfd3d2,F.metal)
   const leaf=(u,v)=>{const a=-.35;const l=.40*v,b=.05*sin(v*PI);return [top[0]-l*cos(a)-b*sin(a)*0,top[1]+l*sin(a)*-1*.25+b,(u-.5)*2*w]};P.sheet(1,5,(i,j)=>leaf(i,j/5),0xf0f0ec,F.panel);P.sheet(1,5,(i,j)=>{const p=leaf(1-i,j/5);return [p[0],p[1]-.012,p[2]]},0xc9cdcc,F.panel);P.box(leaf(.5,.94)[0],leaf(.5,.94)[1]-.016,0,.03,.01,.15,0x3a4248,F.metal)}]]
export function packThings(){
 const P=new Plane({parts:[0]}),from=[];P.as({mat:2,group:G.cabin},()=>{for(const [name,make] of things){from.push(P.lists[G.cabin].length);const a=P.v.length;make(P);if(P.v.length===a)throw Error('Nothing drawn for '+name)}});from.push(P.lists[G.cabin].length)
 const nv=P.v.length/3,L=P.lists[G.cabin],u=(...a)=>Buffer.from(Uint32Array.from(a).buffer),half=[]
 for(let k=0;k<things.length;k++){const h=[0,0,0];for(let i=from[k];i<from[k+1];i++)for(let e=0;e<3;e++)h[e]=max(h[e],abs(P.v[L[i]*3+e]));half.push(...h)}
 const v=Buffer.alloc(nv*32),f=new Float32Array(v.buffer,v.byteOffset,nv*8),q=new Uint32Array(v.buffer,v.byteOffset,nv*8);for(let i=0;i<nv;i++){for(let k=0;k<3;k++){f[i*8+k]=P.v[i*3+k];f[i*8+3+k]=P.n[i*3+k]}q[i*8+6]=P.c[i];q[i*8+7]=P.tag[i]}
 return Buffer.concat([u(0x474e4854,things.length,nv,L.length,...from),Buffer.from(Float32Array.from(half).buffer),v,Buffer.from(Uint32Array.from(L).buffer)])
}
