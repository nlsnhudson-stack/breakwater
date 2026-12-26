// The ship designer's drawing board. A ship is drawn with a Yard: hull plates,
// decks with holes for stairs, walls with doors, rooms that flood, furniture
// from the object library. `finish` turns it into the block of data the engine
// loads (native/own_ships.inc). No files and no engine in here.
//
// X runs forward, Y up from the design waterline, Z to starboard. Boxes are
// given by their middle in X and Z and by their underside in Y.
import {objects} from './furnish.mjs'
import {draw,hash,clamp} from './bell-frame.mjs'
export const M={stone:0,soil:1,tar:2,brick:3,metal:4,glass:5,wood:6,lit:7,leaf:8,lamp:32775}
export const C={white:0xf2f0e8,cream:0xe9dfc7,warm:0xefe4d0,grey:0x8b959b,dark:0x39444c,ink:0x1b242b,steel:0xaab4b8,teak:0xb98352,oak:0xa8794c,walnut:0x5f3b27,brass:0xd2a552,navy:0x1c3350,red:0x9b3a30,glass:0x86aebc,lamp:0xffe2ae,cool:0xf3f6ff,safety:0xe8702a,green:0x3f7a5c,black:0x14191d}
// Finishes, added to a colour: cloth, deep pile, glaze and plaster.
export const S={woven:0x10000000,pile:0x20000000,glazed:0x30000000,plaster:0x40000000}
export const shade=(c,n)=>[16,8,0].reduce((v,k)=>v|clamp((c>>k&255)+n,0,255)<<k,c&0x70000000)
export const pick=(list,n)=>list[(hash(n)>>>4)%list.length]
export const rnd=(n,k=0)=>(hash(n*131+k*7919+17)>>>0)/4294967296
const angle=(axis,r)=>((axis<<28)|((Math.round(clamp(r,-3.15,3.15)*1024)+4096)<<15))>>>0
// Turned about the line fore and aft (`roll`), up and down (`yaw`) or across (`tilt`).
export const tilt=(m,r)=>(m|angle(1,r))>>>0,yaw=(m,r)=>(m|angle(2,r))>>>0,roll=(m,r)=>(m|angle(3,r))>>>0
export const taper=(m,aft,fore)=>{const wide=Math.max(aft,fore),q=wide>0?Math.floor(clamp(Math.abs(aft-fore)/wide*255,0,254)):0;return q?(m|0x40000000|(aft<fore?0x01000000:0)|q<<16)>>>0:m}
// A plate of the hull's side, by how far it runs outwards for each metre forward
// and each metre up. The engine draws, cuts and walks on exactly this shape.
export const slant=(m,ahead,up)=>{const q=v=>Math.round(clamp(v,-1.99,1.99)*256)+512;return ((m&255)|0x50000000|q(ahead)<<18|q(up)<<8)>>>0}
export const slope=m=>[((m>>>18&1023)-512)/256,((m>>>8&1023)-512)/256]
export const always=255,doorStyles=['Cabin','Glass','Watertight','White','Lift','Panelled']
export const shipLimits={plates:400000,rooms:1000,storeys:16,doors:1400,leaves:1500,wells:40,solids:4000,flights:120,posts:6000,hatches:16}
// What the people aboard do. A post belongs to one of these.
export const jobs={guest:0,steward:1,chef:2,officer:3,engineer:4,nurse:5,performer:6,sailor:7}
const library=new Map()
// While `fn` draws a ship, `change` may put other plates in place of its own.
let rework,called
export function reworked(change,name,fn){const was=[rework,called];rework=change;called=name;try{return fn()}finally{[rework,called]=was}}
export class Yard{
 constructor(form){
  this.form=form;this.plates=[];this.rooms=[];this.storeys=[];this.doors=[];this.leaves=[];this.wells=[];this.storeyed=0;this.holes=[];this.slabs=[];this.hatches=[];this.basins=[];this.stops=[];this.solids=[];this.lamps=[];this.tags=0;this.flights=[];this.gates=[];this.engines=0;this.posts=[];this.job=0;this.own=false
 }
 // Everything drawn by `fn` is indoors: the engine leaves it out from afar.
 inside(fn){const t=this.tags;this.tags|=8;try{fn()}finally{this.tags=t}}
 // A place for somebody to be. They face starboard, forward, port or aft for a
 // turn of 0, 1, 2 or 3. `seat` is how high they sit: nothing for standing.
 post(x,y,z,turn=0,{job=this.job,seat}={}){this.posts.push({x,y:seat===undefined?y:y+seat-.5,z,code:(turn&3)|job<<4|(seat!==undefined?256:0)|(this.own?512:0)});return this}
 // Everybody drawn by `fn` does this job. `own` is for a room of somebody's own.
 as(job,fn,own=this.own){const t=[this.job,this.own];this.job=job;this.own=own;try{fn()}finally{[this.job,this.own]=t}}
 outside(fn){const t=this.tags;this.tags&=~8;try{fn()}finally{this.tags=t}}
 b(x,y,z,l,h,w,rgb,mat=M.metal,tags=0){
  if(!(l>0&&h>0&&w>0)||![x,y,z,l,h,w].every(Number.isFinite))throw Error(`A part of this ship has no size (${[x,y,z,l,h,w].map(v=>+(+v).toFixed(2)).join(', ')})`)
  this.plates.push({x,y:y+h/2,z,l,h,w,rgb:rgb&0x70ffffff,mat,tags:this.tags|tags});return this
 }
 // A box by its corners.
 c(x0,x1,y0,y1,z0,z1,rgb,mat,tags){return this.b((x0+x1)/2,y0,(z0+z1)/2,x1-x0,y1-y0,z1-z0,rgb,mat,tags)}
 // An object from Studio's library. Its front faces starboard, forward, port or
 // aft for a turn of 0, 1, 2 or 3.
 put(kind,x,y,z,turn=0,options={}){
  const key=kind+JSON.stringify(options);let rows=library.get(key)
  if(!rows){const def=objects[kind];if(!def)throw Error('There is no object called '+kind);rows=draw(f=>def.draw(f,{seed:7,...def.options,...options})).map(b=>({p:b.p,s:b.s,rgb:b.rgb&0xffffff|(b.skin??0)<<28,mat:b.mat|(b.lamp&&b.mat===7?32768:0)}));library.set(key,rows)}
  for(const b of rows){
   let [a,c]=[b.p[0],b.p[2]],[l,w]=[b.s[0],b.s[2]];for(let i=0;i<(turn&3);i++){[a,c]=[c,-a];[l,w]=[w,l]}
   this.b(x+a,y+b.p[1]-b.s[1]/2,z+c,l,b.s[1],w,b.rgb,b.mat)
  }
  return this
 }
 // Raised letters, read from starboard, forward, port or aft.
 sign(word,x,y,z,height,rgb,turn=0,mat=M.lit){
  for(const b of draw(f=>f.text(word.toUpperCase(),0,0,0,height,rgb,.82,mat&255))){
   let [a,c]=[b.p[0],b.p[2]],[l,w]=[b.s[0],b.s[2]];for(let i=0;i<(turn&3);i++){[a,c]=[c,-a];[l,w]=[w,l]}
   this.b(x+a,y+b.p[1]-b.s[1]/2,z+c,l,b.s[1],w,rgb,mat)
  }
  return this
 }
 // A name along both bows, each letter standing on the plating behind it.
 title(word,x,y,size,rgb,{out=.05}={}){
  const {at}=this.form,step=size*1.19,w=size*.56
  for(const s of [-1,1])[...word].forEach((c,i)=>{if(c===' ')return;const u=x+s*(i-(word.length-1)/2)*step;this.sign(c,u,y,s*(Math.max(at(u-w,y+size),at(u+w,y+size))+out),size,rgb,s>0?0:2,M.metal)})
  return this
 }
 // A view along one side: `a` along the ship, `d` away from a wall at z in the
 // direction s. Facing 0 looks away from the wall, 2 towards it, 1 forward, 3 aft.
 side(x,y,z,s,flip=1){
  const Y=this,turn=q=>q===1||q===3?(flip>0?q:4-q):s>0?q:(q+2)&3
  return {b:(a,h,d,l,t,w,rgb,mat,tags)=>(Y.b(x+flip*a,y+h,z+s*d,l,t,w,rgb,mat,tags)),put:(kind,a,h,d,q=0,o)=>Y.put(kind,x+flip*a,y+h,z+s*d,turn(q),o),sign:(t,a,h,d,size,rgb,q=0,mat)=>Y.sign(t,x+flip*a,y+h,z+s*d,size,rgb,turn(q),mat),x:a=>x+flip*a,z:d=>z+s*d,Y,s,flip,y}
 }
 // ---- Decks. The top of the floor is at y. Holes are cut when the ship is finished.
 deck(x0,x1,z0,z1,y,t,rgb,mat=M.metal,tags=0){this.slabs.push({x0,x1,z0,z1,y,t,rgb,mat,tags:this.tags|tags});return this}
 hole(x0,x1,z0,z1,y){this.holes.push({x0,x1,z0,z1,y});return this}
 // A light in the ceiling below the deck at y. Left out where that deck is cut away.
 lamp(x,z,l,w,y,rgb=C.lamp,drop=.34){this.lamps.push({x,z,l,w,y,rgb,drop});return this}
 lights(x0,x1,z0,z1,y,{every=3.2,size=[.9,.32],rgb=C.lamp,drop=.34}={}){const n=Math.max(1,Math.round((x1-x0)/every)),m=Math.max(1,Math.round((z1-z0)/every));for(let i=0;i<n;i++)for(let j=0;j<m;j++)this.lamp(x0+(x1-x0)*(i+.5)/n,z0+(z1-z0)*(j+.5)/m,size[0],size[1],y,rgb,drop);return this}
 // A wall along the ship (z the same at both ends) or across it, with openings:
 // {at, w, h, sill, glass, rgb}. `at` is an X or Z position.
 wall(x0,z0,x1,z1,y,h,t,rgb,mat=M.wood,openings=[],tags=0){
  if(mat===M.wood&&!(rgb&0x70000000)&&(rgb>>16&255)>0xb8)rgb|=S.plaster
  const along=z0===z1,p=along?Math.min(x0,x1):Math.min(z0,z1),q=along?Math.max(x0,x1):Math.max(z0,z1),fixed=along?z0:x0
  const piece=(a,b,lo,hi,c=rgb,m=mat,thick=t,g=tags)=>{if(b-a>.004&&hi-lo>.004)along?this.c(a,b,y+lo,y+hi,fixed-thick/2,fixed+thick/2,c,m,g):this.c(fixed-thick/2,fixed+thick/2,y+lo,y+hi,a,b,c,m,g)}
  let at=p
  for(const o of openings.filter(o=>o.at+o.w/2>p&&o.at-o.w/2<q).sort((a,b)=>a.at-b.at)){
   const a=Math.max(p,o.at-o.w/2),b=Math.min(q,o.at+o.w/2),s=o.sill??0;if(a<at-.001)throw Error('Two openings in one wall overlap')
   piece(at,a,0,h);piece(a,b,0,s);piece(a,b,s+o.h,h)
   if(o.glass){piece(a,b,s,s+o.h,o.rgb??C.glass,M.glass,.05,0);if(o.frame!==false){const f=o.frame??shade(rgb,-34),e=.05;piece(a,a+e,s,s+o.h,f,M.metal,t+.03,0);piece(b-e,b,s,s+o.h,f,M.metal,t+.03,0);piece(a+e,b-e,s,s+e,f,M.metal,t+.05,0);piece(a+e,b-e,s+o.h-e,s+o.h,f,M.metal,t+.03,0);if(o.w>2.4)for(let i=1,n=Math.round(o.w/1.4);i<n;i++){const u=a+(b-a)*i/n;piece(u-.03,u+.03,s+e,s+o.h-e,f,M.metal,t+.02,0)}}}
   else if(o.trim){const f=o.trim,e=.07;piece(a-e,a,s,s+o.h+e,f,M.wood,t+.05,0);piece(b,b+e,s,s+o.h+e,f,M.wood,t+.05,0);piece(a,b,s+o.h,s+o.h+e,f,M.wood,t+.05,0)}
   at=b
  }
  piece(at,q,0,h);return this
 }
 // ---- Rooms. The engine floods these one by one.
 room(name,x0,x1,z0,z1,y,h,storey=true){const i=this.rooms.push({name,x0,x1,z0,z1,y,h})-1;if(storey){const s=this.storeys.find(s=>Math.abs(s.y-y)<.01);if(s){s.x0=Math.min(s.x0,x0);s.x1=Math.max(s.x1,x1);s.z0=Math.min(s.z0,z0);s.z1=Math.max(s.z1,z1)}else this.storeys.push({x0,x1,z0,z1,y,h})}return i}
 // A door that holds water back until it is opened or gives way. `other` is the
 // room beyond, or -1 for the open air. Style 255 is an opening with no door.
 door(room,other,x,z,w,style=1,h=2.1,y){const r=this.rooms[room];if(!r)throw Error('A door needs a room');this.doors.push({room,other,x,y:y??r.y,z,w,h,style});return this}
 // A small room with its own door off a passage: a cabin, a shop, a store.
 cell(name,hall,x0,x1,z0,z1,y,h,door){const i=this.room(name,Math.min(x0,x1),Math.max(x0,x1),Math.min(z0,z1),Math.max(z0,z1),y,h);if(door)this.door(i,hall,door.x,door.z,door.w,door.style??0,door.h??2.03);return i}
 // ---- Compartments. The hull below its main deck is divided by the bulkheads in
 // `form.walls` and by the wall down the middle. Each part floods by itself.
 compartment(x,z){let k=0;while(k<this.form.walls.length&&x>=this.form.walls[k])k++;return 2*k+(z>=0?1:0)}
 // A steel door through one of those walls, at x and z with its sill at y. It holds
 // until the water on one side stands far above the other.
 gate(x,z,y,w=1,{h=2.05,style=2}={}){const across=this.form.walls.some(v=>Math.abs(v-x)<.02),a=across?this.compartment(x-.1,z):this.compartment(x,-.1),b=across?this.compartment(x+.1,z):this.compartment(x,.1);if(!across&&Math.abs(z)>.02)throw Error('A watertight door belongs in a wall between two compartments');this.gates.push({room:a,other:b,x,y,z,w,h,style:style|(across?256:0),across});return this}
 // The inside of a swimming pool. The game fills it with water that moves.
 basin(x0,x1,y0,y1,z0,z1){this.basins.push([x0,y0,z0,x1,y1,z1]);return this}
 // Where the engines stand. The ship loses power as the water reaches them.
 machinery(...at){for(const [x,z] of at)this.engines|=1<<this.compartment(x,z);return this}
 // An inner door that lets water by, for places a hold's own level covers.
 leaf(x,y,z,w,style=0,across=false,h=2.03){this.leaves.push({x,y,z,w,h,style:style|(across?256:0)});return this}
 // Where the walk around the ship stops, in order. The last is the bridge.
 stop(name,x,y,z,yaw=0,pitch=-.08){this.stops.push({name,x,y,z,yaw,pitch});return this}
 // ---- Stairs. One straight flight along the ship from y0 to y1 with its foot at
 // x and its head towards `dir`. Cuts the hole above and rails it round.
 flight(x,z,y0,y1,dir,w,{rgb=C.steel,tread=C.teak,rail=C.brass,going=.27,mat=M.metal,open=false,guard=true,hatch}={}){
  const n=Math.max(3,Math.ceil((y1-y0)/.19)),rise=(y1-y0)/n,run=(n-1)*going,head=x+dir*run
  for(let i=1;i<n;i++){const u=x+dir*(i-.5)*going,top=y0+i*rise;this.b(u,open?top-.05:top-rise-.02,z,going+.02,open?.05:rise+.02,w,tread,tread===rgb?mat:M.wood);this.b(u-dir*going*.45,top+.001,z,.04,.012,w-.04,rail,M.metal)}
  const slope=Math.atan2(rise,going)*dir,long=Math.hypot(run,y1-y0-rise)
  for(const s of [-1,1]){
   this.b(x+dir*run/2,(y0+y1)/2-.2,z+s*(w/2+.02),long+.2,.24,.05,rgb,tilt(M.metal,slope));this.b(x+dir*run/2,(y0+y1)/2+.86,z+s*(w/2+.02),long,.06,.06,rail,tilt(M.metal,slope))
   for(let i=1;i<n;i+=3){const u=x+dir*(i-.5)*going;this.b(u,y0+i*rise,z+s*(w/2+.02),.035,.9,.035,rgb)}
  }
  this.flights.push([x-dir*.35,y0,z,head+dir*.3,y1,z,w])
  // Two metres of headroom under the edge of the deck above.
  const from=x+dir*Math.max(0,(y1-y0-2.35)/rise-1)*going,a=Math.min(from,head),b=Math.max(from,head);this.hole(a,b,z-w/2-.05,z+w/2+.05,y1)
  if(hatch!==undefined)this.hatches[hatch]={x:(a+b)/2,y:y1,z,w:Math.min(w,1.6)};else this.wells.push({x:(a+b)/2,y:y1,z,w:w+.1,l:b-a})
  // With another flight straight above, its treads cover the end of the opening where they are low.
  if(guard){for(const s of [-1,1])this.rail(a,z+s*(w/2+.09),b,z+s*(w/2+.09),y1,rail,rgb);if(guard!=='sides'||Math.abs(from-x)/going*rise>1.25)this.rail(from-dir*.04,z-w/2-.09,from-dir*.04,z+w/2+.09,y1,rail,rgb)}
  return {head,from,foot:x,n,run}
 }
 rail(x0,z0,x1,z1,y,top=C.teak,rgb=C.white,{h=1.02,glass=false,bars=2,every=1.6,topMat}={}){
  const along=Math.abs(x1-x0)>=Math.abs(z1-z0),L=along?Math.abs(x1-x0):Math.abs(z1-z0);if(L<.05)return this
  const put=(u,dy,l,t,w,c,m)=>along?this.b(Math.min(x0,x1)+u,y+dy,z0,l,t,w,c,m):this.b(x0,y+dy,Math.min(z0,z1)+u,w,t,l,c,m),n=Math.max(1,Math.round(L/every))
  for(let i=0;i<=n;i++)put(clamp(L*i/n,.03,L-.03),0,.05,h,.05,rgb,M.metal)
  put(L/2,h,L,.055,.085,top,topMat??(top===C.teak?M.wood:M.metal))
  if(glass)put(L/2,.09,L-.04,h-.14,.02,C.glass,M.glass);else for(let i=1;i<=bars;i++)put(L/2,h*i/(bars+1),L,.03,.03,rgb,M.metal)
  return this
 }
 // One plate between four points on a curved side, `s` being the side of the ship.
 // The points are half-widths: aft low, fore low, aft high, fore high. Plates that
 // share an edge meet along it, with no gap to see or fall through.
 skin(a,b,y0,y1,[al,fl,ah,fh],s,t,rgb,mat=M.metal,tag=0,lap=.006){
  const L=b-a,H=y1-y0,mid=(al+fl+ah+fh)/4,m=slant(mat,s*((fl+fh)-(al+ah))/2/L,s*((ah+fh)-(al+fl))/2/H),[kx,ky]=slope(m)
  let n=Math.hypot(kx,ky,1);const r=[-kx/n,-ky/n,1/n];n=Math.hypot(1,kx);const f=[1/n,0,kx/n],u=[r[1]*f[2]-r[2]*f[1],r[2]*f[0]-r[0]*f[2],r[0]*f[1]-r[1]*f[0]]
  if(Math.abs(kx)>1.99||Math.abs(ky)>1.99)throw Error('The side of this hull is too steep at '+((a+b)/2).toFixed(1)+', '+((y0+y1)/2).toFixed(1)+' ('+kx.toFixed(2)+', '+ky.toFixed(2)+')')
  let l=0,h=0;for(const i of [-1,1])for(const j of [-1,1]){const p=[i*L/2,j*H/2,kx*i*L/2+ky*j*H/2];l=Math.max(l,Math.abs(p[0]*f[0]+p[1]*f[1]+p[2]*f[2]));h=Math.max(h,Math.abs(p[0]*u[0]+p[1]*u[1]+p[2]*u[2]))}
  // The outer face lies on the line of the hull, the thickness inside it.
  const k=-s*t/2;this.plates.push({x:(a+b)/2+r[0]*k,y:(y0+y1)/2+r[1]*k,z:s*mid+r[2]*k,l:2*l+lap,h:2*h+lap,w:t,rgb:rgb&0x70ffffff,mat:m,tags:this.tags|tag});return this
 }
 // ---- The hull. `form.at(x,y)` is half its width.
 hull({colour,boot=C.black,under=0x8e3a30,deckRgb=0x9c6b45,deckMat=M.wood,step=4,fine=1,rows,ribs=true,top,spine=true,shell:T=.13,floor=.22,band=[.35,.8]}){
  const {half,draft,deck,fineFrom,at}=this.form,stations=[]
  for(let x=-half;x<half-.01;){const l=Math.min(half-x,Math.abs(x+step/2)>fineFrom?fine:step);stations.push([x,x+l]);x+=l}
  const ys=rows??[];if(!rows){const n=Math.max(3,Math.round((draft+deck)/1.25));for(let i=0;i<=n;i++)ys.push(-draft+(draft+deck)*i/n)}
  const paint=y=>y<band[0]?under:y<band[1]?boot:colour,shell=4
  const run=(a,b,y0,y1,tag,c)=>{
   const w=[at(a,y0),at(b,y0),at(a,y1),at(b,y1)].map(v=>Math.max(.03,v));if(Math.max(...w)<.06)return
   for(const s of [-1,1])this.skin(a,b,y0,y1,w,s,T,c,M.metal,tag)
  }
  for(const [a,b] of stations){
   for(let i=0;i<ys.length-1;i++)run(a,b,ys[i],ys[i+1],shell,paint((ys[i]+ys[i+1])/2))
   const w0=at(a,-draft),w1=at(b,-draft);if(Math.max(w0,w1)>.1)this.b((a+b)/2,-draft-.12,0,b-a,.14,2*Math.max(w0,w1),under,taper(M.metal,w0,w1),shell)
   // Frames and stringers, seen from inside the holds.
   if(ribs&&b-a>ribs*1.5-.01)this.inside(()=>{for(const s of [-1,1])for(let i=0;i<ys.length-1;i++){const y=(ys[i]+ys[i+1])/2,w=at((a+b)/2,y);this.b(a+.3,ys[i],s*(w-.3),.1,ys[i+1]-ys[i],.34,shade(C.steel,-28));if(i%2)this.b((a+b)/2,ys[i],s*(w-.24),b-a,.09,.22,shade(C.steel,-40))}})
   // Above the main deck the same side carries on up, without being part of the hold.
   if(top){const n=Math.max(1,Math.round((top.y-deck)/1.2));let w=at((a+b)/2,deck);for(let i=0;i<n;i++){const y0=deck+(top.y-deck)*i/n,y1=deck+(top.y-deck)*(i+1)/n;if(!top.skip?.(a,b,y0,y1))run(a,b,y0,y1,0,top.paint?.(y0,a)??colour)}}
  }
  this.floor(-half,half,deck,floor,deckRgb,deckMat,{inset:T*.6,step,fine,tag:shell});
  // Stem, transom and the bulkheads that divide the holds.
  for(const s of [-1,1]){const x=s*half;for(let i=0;i<ys.length-1;i++){const w=at(x-s*.05,(ys[i]+ys[i+1])/2);if(w>.12)this.b(x-s*T/2,ys[i],0,T,ys[i+1]-ys[i],2*w,paint((ys[i]+ys[i+1])/2),M.metal,shell)}}
  if(top&&top.stern!==false){const n=Math.max(1,Math.round((top.y-deck)/1.2));for(let i=0;i<n;i++){const y0=deck+(top.y-deck)*i/n,y1=deck+(top.y-deck)*(i+1)/n,w=at(-half+.05,(y0+y1)/2);if(w>.12&&!top.skip?.(-half,-half+fine,y0,y1))this.b(-half+T/2,y0,0,T,y1-y0,2*w,top.paint?.(y0,-half)??colour)}}
  this.divide=()=>this.bulkheads(ys,deck-floor,T,spine,stations)
  return this
 }
 // The walls between compartments, drawn last so that the doors in them are known.
 bulkheads(ys,lid,T,spine,stations){
  const {at,draft,walls}=this.form,grey=0xb9bfb4,trim=0xd2a23a
  for(let i=0;i<ys.length-1;i++){
   const y0=ys[i],y1=Math.min(lid,ys[i+1]);if(y1-y0<.05)continue
   for(const x of walls)for(const s of [-1,1]){
    const w=at(x,(y0+y1)/2)-T*.6;if(w<.06)continue;let list=[[0,w,y0,y1]]
    for(const g of this.gates)if(g.across&&Math.abs(g.x-x)<.02&&g.z*s>0)list=list.flatMap(q=>cut(q,Math.abs(g.z)-g.w/2,Math.abs(g.z)+g.w/2,g.y,g.y+g.h))
    for(const [a,b,c,d] of list)this.b(x,c,s*(a+b)/2,.084,d-c,b-a,grey,M.metal,2)
   }
  }
  // The wall down the middle. Small boats go without.
  if(spine)for(const [a,b] of stations)if(at((a+b)/2,0)>.3){
   let list=[[a,b,-draft+.02,lid]];for(const g of this.gates)if(!g.across)list=list.flatMap(q=>cut(q,g.x-g.w/2,g.x+g.w/2,g.y,g.y+g.h))
   for(const [p,q,c,d] of list)this.b((p+q)/2,c,0,q-p,d-c,.084,grey,M.metal,1)
  }
  this.inside(()=>{for(const g of this.gates){const put=(u,y,l,h)=>g.across?this.b(g.x,g.y+y,g.z+u,.2,h,l,trim):this.b(g.x+u,g.y+y,0,l,h,.2,trim);for(const s of [-1,1])put(s*(g.w/2+.05),0,.1,g.h+.1);put(0,g.h,g.w,.1);put(0,-.02,g.w,.03)}})
  return this
 }
 // A floor that follows the sides of the hull, between two places along it.
 platform(x0,x1,y,rgb,mat=M.metal,{t=.1,inset=.1,step=4}={}){return this.floor(x0,x1,y,t,rgb,mat,{inset,step})}
 // A whole deck, following the hull right to its sides so there is no gap to fall
 // through. `inset` is how far short of the outer face it stops.
 floor(x0,x1,y,t,rgb,mat=M.metal,{inset=.08,step=4,fine=1,tag=0,most=Infinity}={}){
  const {at,fineFrom}=this.form,w=x=>Math.max(.05,Math.min(most,at(x,y)-inset))
  for(let x=x0;x<x1-.01;){let l=Math.min(x1-x,Math.abs(x+step/2)>fineFrom?fine:step);if(l>fine&&Math.abs(w(x)-w(x+l))>.02)l=Math.min(fine,x1-x);const a=x,b=x+l,p=w(a),q=w(b)
   if(Math.abs(p-q)<.02)for(const [u,v] of [[-1,-.34],[-.34,.34],[.34,1]])this.deck(a,b,u*p,v*p,y,t,rgb,mat,tag)
   else this.slabs.push({x0:a,x1:b,z0:-Math.max(p,q),z1:Math.max(p,q),y,t,rgb,mat,tags:this.tags|tag,ends:[p,q]})
   x+=l}
  return this
 }
 // Panels along the inside of the hull, with a batten at each joint.
 lining(x0,x1,ys,rgb,mat=M.wood,{gap=.16,step=.5,batten=shade(rgb,-26)}={}){
  const n=Math.max(1,Math.round((x1-x0)/step))
  for(let i=0;i<n;i++)for(let k=0;k<ys.length-1;k++){const a=x0+(x1-x0)*i/n,b=x0+(x1-x0)*(i+1)/n,y=ys[k],p=this.form.at(a,y)-gap,q=this.form.at(b,y)-gap;if(p<.1||q<.1)continue
   for(const s of [-1,1]){this.b((a+b)/2,y,s*(p+q)/2,Math.hypot(b-a,q-p)+.01,ys[k+1]-y,.03,rgb,yaw(mat,-s*Math.atan2(q-p,b-a)));if(i%3===0)this.b(a,y,s*(p-.03),.07,ys[k+1]-y,.05,batten,mat);if(k){const o=(this.form.at(a,ys[k-1])+this.form.at(b,ys[k-1]))/2-gap,w=(p+q)/2;if(o>.1&&w-o>.02)this.b((a+b)/2,y-.02,s*(o+w)/2,b-a+.01,.03,w-o+.04,shade(rgb,8),mat)}}}
  return this
 }
 // A rail along both sides, following the edge of the deck at y.
 edge(x0,x1,y,{inset=.15,step=1.5,top=C.teak,rgb=C.white,h=1.02,bars=3,sides=[-1,1],skip}={}){
  const n=Math.max(1,Math.round((x1-x0)/step)),w=x=>this.form.at(clamp(x,-this.form.half,this.form.half),y)-inset
  for(let i=0;i<n;i++){const a=x0+(x1-x0)*i/n,b=x0+(x1-x0)*(i+1)/n,p=w(a),q=w(b);if(Math.max(p,q)<.15)continue
   for(const s of sides){if(skip?.((a+b)/2,s))continue;const t=-s*Math.atan2(q-p,b-a),l=Math.hypot(b-a,q-p)+.03,z=s*(p+q)/2;for(let k=1;k<=bars;k++)this.b((a+b)/2,y+h*k/(bars+1),z,l,.03,.03,rgb,yaw(M.metal,t));this.b((a+b)/2,y+h,z,l,.06,.09,top,yaw(top===C.teak?M.wood:M.metal,t));this.b(a,y,s*Math.max(.05,p),.05,h,.05,rgb)}}
  return this
 }
 // The solid side that stands up round a bow, `tall` giving its height along it.
 bulwark(x0,x1,y,tall,rgb,{cap=C.teak,step=1,t=.1}={}){
  const n=Math.max(1,Math.round((x1-x0)/step)),up=typeof tall==='function'?tall:()=>tall,{at}=this.form
  for(let i=0;i<n;i++){const a=x0+(x1-x0)*i/n,b=x0+(x1-x0)*(i+1)/n,h=Math.min(up(a),up(b)),p=Math.max(.05,at(a,y)),q=Math.max(.05,at(b,y));for(const s of [-1,1]){this.skin(a,b,y,y+h,[p,q,p+.08,q+.08],s,t,rgb);this.b((a+b)/2,y+h-.03,s*((p+q)/2+.04),Math.hypot(b-a,q-p)+.06,.1,t+.12,cap,yaw(cap===C.teak?M.wood:M.metal,-s*Math.atan2(q-p,b-a)))}}
  return this
 }
 // What the ship touches quays, bridges and other ships with.
 solid(x0,x1,y0,y1,z){this.solids.push([(x0+x1)/2,(y0+y1)/2,0,(x1-x0)/2,(y1-y0)/2,z]);return this}
 // ---- Everything the engine needs, as one block of data.
 finish(){
  const f=this.form;this.divide?.()
  for(const s of this.slabs){
   let list=[[s.x0,s.x1,s.z0,s.z1]]
   if(s.ends){
    if(!this.holes.some(h=>s.y<h.y+.06&&s.y>h.y-.62&&h.x1>s.x0&&h.x0<s.x1)){this.plates.push({x:(s.x0+s.x1)/2,y:s.y-s.t/2,z:0,l:s.x1-s.x0,h:s.t,w:s.z1-s.z0,rgb:s.rgb,mat:taper(s.mat,...s.ends),tags:s.tags});continue}
    const w=Math.min(...s.ends);list=[[s.x0,s.x1,-w,w]]
   }
   for(const h of this.holes)if(s.y<h.y+.06&&s.y>h.y-.62)list=list.flatMap(([a,b,c,d])=>{
    const x0=Math.max(a,h.x0),x1=Math.min(b,h.x1),z0=Math.max(c,h.z0),z1=Math.min(d,h.z1);if(x1-x0<.002||z1-z0<.002)return [[a,b,c,d]]
    return [[a,x0,c,d],[x1,b,c,d],[x0,x1,c,z0],[x0,x1,z1,d]].filter(([p,q,r,t])=>q-p>.01&&t-r>.01)
   })
   for(const [a,b,c,d] of list){const n=Math.max(1,Math.round((b-a)/9)),m=Math.max(1,Math.round((d-c)/9));for(let i=0;i<n;i++)for(let j=0;j<m;j++)this.plates.push({x:a+(b-a)*(i+.5)/n,y:s.y-s.t/2,z:c+(d-c)*(j+.5)/m,l:(b-a)/n,h:s.t,w:(d-c)/m,rgb:s.rgb,mat:s.mat,tags:s.tags})}
  }
  this.slabs=[]
  for(const l of this.lamps)if(!this.holes.some(h=>l.y<h.y+.06&&l.y>h.y-.62&&l.x+l.l/2>h.x0&&l.x-l.l/2<h.x1&&l.z+l.w/2>h.z0&&l.z-l.w/2<h.z1)){const t=this.tags;this.tags=8;this.b(l.x,l.y-l.drop-.03,l.z,l.l+.08,.035,l.w+.08,0xd9d6cc,M.metal);this.b(l.x,l.y-l.drop-.05,l.z,l.l,.03,l.w,l.rgb,M.lamp);this.tags=t}
  this.lamps=[];if(rework)this.plates=rework(this.plates)
  const cell=p=>[p.tags&8?1:0,Math.floor((p.y+40)/3.6),Math.floor((p.x+200)/8),Math.floor((p.z+100)/9)],key=p=>{const [a,b,c,d]=cell(p);return ((a*64+b)*64+c)*32+d}
  // Large plates go in groups of their own, so they do not stretch the others.
  const big=p=>Math.max(p.l,p.h,p.w)>10,rows=this.plates.map(p=>({p,k:key(p)+(big(p)?1e9:0)})).sort((a,b)=>a.k-b.k),chunks=[]
  let min=[0,0,0],max=[0,0,0];for(const {p} of rows){;[p.x,p.y,p.z].forEach((v,i)=>{const h=[p.l,p.h,p.w][i]/2;min[i]=Math.min(min[i],v-h);max[i]=Math.max(max[i],v+h)})}
  rows.forEach(({p,k},i)=>{let c=chunks.at(-1);if(!c||c.k!==k)chunks.push(c={k,first:i,count:0,inside:p.tags&8?1:0,lo:[1e9,1e9,1e9],hi:[-1e9,-1e9,-1e9]});c.count++;const r=(p.mat>>>28)&&(p.mat>>>28)<4?Math.hypot(p.l,p.h,p.w)/2:0;[p.x,p.y,p.z].forEach((v,j)=>{const h=r||[p.l,p.h,p.w][j]/2;c.lo[j]=Math.min(c.lo[j],v-h);c.hi[j]=Math.max(c.hi[j],v+h)})})
  // Rooms go in order of deck, so the engine can look at one deck at a time.
  {const order=this.rooms.map((_,i)=>i).sort((a,b)=>this.rooms[a].y-this.rooms[b].y||a-b),place=[];order.forEach((i,k)=>place[i]=k);this.rooms=order.map(i=>this.rooms[i]);for(const d of this.doors){d.room=place[d.room];if(d.other>=0)d.other=place[d.other]}}
  if(!this.solids.length)throw Error('This ship has no outline')
  while(this.stops.length&&this.stops.length<6)this.stops.unshift(this.stops[0]);if(this.stops.length!==6)throw Error('A ship needs six stops on the walk around it');this.hatches=this.hatches.filter(Boolean);if(this.hatches.length>shipLimits.hatches)throw Error('A ship has at most sixteen ways down to its holds');if(!(f.walls?.length>0&&f.walls.length<=7))throw Error('A hull needs one to seven bulkheads')
  const over=Object.entries({plates:rows.length,rooms:this.rooms.length,storeys:this.storeys.length,doors:this.doors.length,leaves:this.leaves.length,wells:this.wells.length,flights:this.flights.length,posts:this.posts.length,solids:this.solids.length}).find(([k,n])=>n>shipLimits[k]);if(over)throw Error(`This ship has ${over[1].toLocaleString('en-GB')} ${over[0]}. The most is ${shipLimits[over[0]].toLocaleString('en-GB')}`)
  const words=[],F=v=>words.push([1,v]),U=v=>words.push([0,v]),S=(t,n)=>{const b=Buffer.alloc(n);b.write(t.slice(0,n-1),'latin1');for(let i=0;i<n;i+=4)U(b.readUInt32LE(i))}
  const levels=[0,.08,.2,.4,.6,.8,1].map(k=>-f.draft+(f.draft+f.deck)*k),hold=[-f.half+.3,f.half-.3,-f.draft+.05,f.deck-.22,0,f.at(0,0)-.2]
  U(0x50494853);U(4);U(0);[rows.length,chunks.length,this.solids.length,this.rooms.length,this.storeys.length,this.doors.length,this.leaves.length,this.wells.length,this.flights.length|this.posts.length<<12].forEach(U);S(called??f.name,24)
  ;[f.walls.length,this.gates.length,this.hatches.length,this.engines].forEach(U)
  ;[f.tonnes,f.ahead,f.astern,f.thrust,f.turn,f.lag,f.draft,f.half,f.beam,f.height??max[1]+.1,f.bob??clamp(Math.sqrt(f.tonnes)*.075,.5,12),f.deck,f.centre,...hold].forEach(F)
  let volume=0;for(let i=0;i<60;i++)for(let j=0;j<8;j++)volume+=2*Math.max(0,f.at(-f.half+f.half*2*(i+.5)/60,-f.draft+(f.draft+f.deck)*(j+.5)/8))*(f.half/30)*((f.draft+f.deck)/8);F(volume)
  ;for(let i=0;i<7;i++)F(f.walls[i]??0)
  ;[...f.eye,...f.wheel].forEach(F);for(let i=0;i<16;i++){const h=this.hatches[i]??{x:0,y:0,z:0,w:0};[h.x,h.y,h.z,h.w].forEach(F)}
  if(this.basins.length>4)throw Error('A ship can have four pools');U(this.basins.length);for(let i=0;i<4;i++)(this.basins[i]??[0,0,0,0,0,0]).forEach(F)
  levels.forEach(F);for(const y of levels)for(let i=0;i<32;i++)F(Math.max(0,f.at((i/31*2-1)*f.half,y)))
  for(const s of this.stops){S(s.name,24);[s.x,s.y,s.z,s.yaw,s.pitch].forEach(F)}
  for(const {p} of rows){;[p.x,p.y,p.z,p.l/2,p.h/2,p.w/2].forEach(F);U(p.rgb);U(p.mat>>>0);U(p.tags)}
  for(const c of chunks){;[...c.lo,...c.hi].forEach(F);U(c.first);U(c.count);U(c.inside)}
  for(const s of this.solids)s.forEach(F)
  for(const r of [...this.rooms,...this.storeys]){;[r.x0,r.y,r.z0,r.x1,r.y+r.h,r.z1].forEach(F)}
  for(const d of this.doors){U(d.room);U(d.other>>>0);[d.x,d.y,d.z,d.h,d.w].forEach(F);U(d.style)}
  for(const d of this.gates){U(d.room);U(d.other);[d.x,d.y,d.z,d.h,d.w].forEach(F);U(d.style)}
  for(const l of this.leaves){;[l.x,l.y,l.z,l.w,l.h].forEach(F);U(l.style)}
  for(const w of this.wells)[w.x,w.y,w.z,w.w,w.l].forEach(F)
  for(const f of this.flights)f.forEach(F)
  for(const p of this.posts){[p.x,p.y,p.z].forEach(F);U(p.code)}
  const data=Buffer.alloc(words.length*4);words.forEach(([real,v],i)=>real?data.writeFloatLE(v,4*i):data.writeUInt32LE(v>>>0,4*i));data.writeUInt32LE(data.length,8)
  return {data,name:called??f.name,long:f.half*2,wide:f.beam*2,high:max[1],deep:-min[1],plates:rows.length,rooms:this.rooms.length,cabins:this.leaves.length,posts:this.posts.length,volume}
 }
}
// What is left of a panel (a..b by c..d) round an opening in it.
const cut=([a,b,c,d],p,q,u,v)=>{const x0=Math.max(a,p),x1=Math.min(b,q),y0=Math.max(c,u),y1=Math.min(d,v);return x1-x0<.002||y1-y0<.002?[[a,b,c,d]]:[[a,x0,c,d],[x1,b,c,d],[x0,x1,c,y0],[x0,x1,y1,d]].filter(([p,q,r,s])=>q-p>.004&&s-r>.004)}
// The outline of a hull: how full the bow and stern are, and how far the deck
// spreads beyond the waterline towards the bow, which it goes on doing up to `flare`.
export function hullForm({half,beam,draft,deck,bow=.5,stern=.82,bowPower=2,deckBow=.68,transom=.72,flat=.74,round=2.4,rake=.05,flare=deck,...rest}){
 const curve=(u,from,p)=>{const f=Math.max(0,(u-from)/(1-from));return 1-f**p}
 const at=(x,y)=>{
  const u=clamp(x/half,-1,1),t=clamp(y/flare,0,1),k=y<0?clamp((y+draft)/Math.min(draft,round),0,1):1,a=Math.max(0,(-u-stern)/(1-stern))
  const water=u>1-rake?curve(Math.min(1,u/(1-rake)),bow,bowPower):curve(u/(1-rake),bow,bowPower),wide=curve(u,deckBow,bowPower+.7),fore=Math.max(0,water)*(1-t**1.25)+Math.max(0,wide)*t**1.25
  // The stern lifts clear of the water below, and squares off above.
  const lift=y<0?a*clamp(-y/draft,0,1)*.75:0,aft=1-(1-transom)*a**2-lift
  return beam*Math.max(0,fore)*aft*(1-(1-flat)*(1-k)**2)
 }
 return {half,beam,draft,deck,flare,at,fineFrom:half*Math.min(bow,.6),...rest}
}
