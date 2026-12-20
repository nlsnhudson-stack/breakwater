// Bake the authored London fleet. Coordinates stay in model space; the
// native renderer uses a small palette for moving and detached components.
const fs = require('fs');
const writeChairs=require('./chair_indices.cjs');
const add=(a,b)=>a.map((x,i)=>x+b[i]);
function rotate(q,[x,y,z]){
 const [i,j,k,w]=q;
 let a=2*(j*z-k*y),b=2*(k*x-i*z),c=2*(i*y-j*x);
 return [x+w*a+j*c-k*b,y+w*b+k*a-i*c,z+w*c+i*b-j*a];
}
const out=[], text=n=>Buffer.from(n,'base64');
function vec(b,i){return [0,4,8].map(x=>b.readFloatLE(i+x));}
const ints=(...a)=>Buffer.from(Uint32Array.from(a).buffer);
const floats=(...a)=>Buffer.from(Float32Array.from(a).buffer);
const models=Array.from({length:7},(_,i)=>require('./assets/data/plane'+i+'.json'));
models.push(sovereign(models[3]));
const labels=[];
out.push(ints(0x34465742,models.length));
for(let id=0;id<models.length;id++){
 const m=models[id],n=m.nodes,s=m.spec;
 const bones=[],probes=[],geoms=[],ixLists=[[],[],[],[]];
 const roots=new Map(),joints=new Map();
 function tr(i,p=[0,0,0],normal=false){
  for(;i>=0;i=n[i].parent) {
   if(m.surfaces.every(s=>s.id!==i))p=rotate(n[i].q,p);
   if(!normal)p=add(n[i].p,p);
  }
  return p;
 }
 for(let i=0;i<6;i++){
  const part=m.parts[i];
  if(part){
   roots.set(part.id,i);
   for(let p of part.probes)probes.push(Buffer.concat([floats(...p),ints(i)]));
  }
  bones.push(Buffer.concat([floats(...(part?tr(part.id):[0,0,0]),0,0,0,0,0,0,0),ints(i,0)]));
 }
 let nv=0,ni=0;
 for(let i=0;i<n.length;i++){
  const v=n[i];let root=i;
  while(n[root].parent>=0)root=n[root].parent;
  if(root===m.ids.stairs||root===m.ids.vestibule)continue;
  const body=roots.get(root)||0, wheel=m.wheels.find(x=>x.id===i),surface=m.surfaces.find(x=>x.id===i),fan=i===m.ids.rotor||v.name==='Fan';
  if(wheel||surface||fan){
   const b=surface||{axis:fan?[0,0,1]:[1,0,0],pitch:0,roll:0,yaw:0,flap:0};
   joints.set(i,bones.length);
   bones.push(Buffer.concat([floats(...tr(i),...b.axis,b.pitch,b.roll,b.yaw,b.flap),ints(body,wheel?1:fan?2:3)]));
  }
  if(!v.v)continue;
  let bone=body;
  for(let j=i;j>=0;j=n[j].parent)if(joints.has(j)){bone=joints.get(j);break;}
  const p=text(v.v),normal=text(v.n),colors=text(v.c),ix=text(v.i),count=p.length/12;
  const data=Buffer.alloc(count*32);
  const mat=v.name==='Outboard turbine'?5:v.name==='Outboard nacelle'?6:i===m.ids.beacon?4:v.mat==='lamp'?3:v.mat==='cabin'?2:i===m.ids.skin?1:0;
  for(let j=0;j<count;j++){
   const off=j*32;
   const pos=tr(i,vec(p,j*12)),dir=tr(i,vec(normal,j*12),true);
   for(let k=0;k<3;k++){data.writeFloatLE(pos[k],off+k*4);data.writeFloatLE(dir[k],off+12+k*4);}
   const [r,g,b]=vec(colors,j*16).map(x=>Math.round(255*Math.min(1,Math.max(0,x))));
   data.writeUInt32LE((r<<16)|(g<<8)|b,off+24);data.writeUInt32LE(bone|(mat<<8),off+28);
  }
  for(let j=0;j<ix.length;j+=4){
   const a=ix.readUInt32LE(j);if(a>=count)throw Error('mesh index');
   ix.writeUInt32LE(nv+a,j);
  }
    // Hold back passenger furniture during exterior views. The cockpit uses
  // its own coaming and instrument mesh with the forward skin hidden.
  let group=0;
  for(let j=i;j>=0;j=n[j].parent){
   if(j===m.ids.skin||j===m.ids.door||(id===0&&n[j].name==='engine'))group=1;
   if(j===m.ids.panel)group=2;
   if(j===m.ids.interior)group=3;
  }
  labels.push({id,i,start:nv,count,name:v.name||v.mat||"Body"});nv+=count;ni+=ix.length/4;geoms.push(data);ixLists[group].push(ix);
 }
 const indices=ixLists.map(list=>Buffer.concat(list)),sections=indices.map(b=>b.length/4);console.log(s.name,nv,ni/3,bones.length,probes.length,sections.map(a=>a/3));
 out.push(ints(nv,ni,bones.length,probes.length),floats(s.r,s.ground,s.rate,s.gearX,s.gearZ,s.impact,...m.cockpit),ints(...sections),...bones,...probes,...geoms,...indices);
}
if(!Buffer.concat(out).equals(fs.readFileSync('run/planes.bin')))throw Error('Plane source differs');fs.writeFileSync('../assets/nodes.json',JSON.stringify(labels));process.exit(0);
fs.writeFileSync('run/planes.bin',Buffer.concat(out));


// Source London airport ground service and both scheduled jets share this kit.
const jet=require('./assets/data/services.json').jet;
const lit=x=>Number.isInteger(x)?String(x):String(x)+'f';
const stock=jet.map(([x,y,z,w,h,d,colour,gear])=>
 ' {{'+[x,y,z].map(lit)+'},{'+[w/2,h/2,d/2].map(lit)+'},0x'+colour.toString(16)+','+gear+'},');
fs.writeFileSync('airport_stock.inc','// Generated from services.json by planes.cjs\n'+stock.join('\n')+'\n');

// Map each curved exterior face to its closest authored airport collision row.
// Removing a source box removes the corresponding triangles in both passes.
const file=fs.readFileSync('run/planes.bin');
let offset=8;
for(let k=0;k<=2;k++){
 const [vertices,indices,bones,probes]=[0,4,8,12].map(j=>file.readUInt32LE(offset+j));
 const base=offset+68, start=base+bones*48+probes*20, faces=start+vertices*32;
 const outer=file.readUInt32LE(offset+52)+file.readUInt32LE(offset+56);
 if(k===2){
  const mapping=[],centres=[];
  for(let i=0;i<outer;i+=3){
   let x=0,y=0,z=0,wheel=false;
   for(let n=0;n<3;n++){
    const loc=start+file.readUInt32LE(faces+(i+n)*4)*32;
    const group=file.readUInt32LE(loc+28)&255;
    wheel=file.readUInt32LE(base+group*48+44)===1;
    const hinge=file.readFloatLE(base+group*48);
    x+=file.readFloatLE(loc)*1.063-(wheel?Math.sign(hinge)*1.295:0);
    y+=(file.readFloatLE(loc+4)+3.42)*1.273;
    z+=file.readFloatLE(loc+8)*.984+(wheel?(hinge?.29:-2.75):0);
   }
   x/=3;y/=3;z/=3;
   let closest=1e8,slot=0;
   for(let j=0;j<jet.length;j++){
    const b=jet[j]; if(wheel!==!!b[7])continue;
    let d=0;
    for(let axis=0;axis<3;axis++){
     const v=Math.abs([x,y,z][axis]-b[axis]);
     const h=Math.max(0,v-b[axis+3]/2);
     d+=h*h+.004*v*v;
    }
    if(d<closest){slot=j;closest=d;}
   }
   mapping.push(slot);centres.push([x,y,z,wheel]);
  }
  const used=jet.map(()=>0);
  for(const row of mapping)used[row]++;
  for(let j=0;j<jet.length;j++)if(!used[j]){
   let best=Infinity,slot=-1;const b=jet[j];
   for(let i=0;i<mapping.length;i++){
    if(used[mapping[i]]<2||centres[i][3]!==!!b[7])continue;
    const d=(centres[i][0]-b[0])**2+(centres[i][1]-b[1])**2+(centres[i][2]-b[2])**2;
    if(d<best){slot=i;best=d;}
   }
   if(slot<0)throw Error('unmapped airport collider');
   used[mapping[slot]]--;mapping[slot]=j;used[j]++;
  }
  let output='// Generated by planes.cjs. One airport collision row per exterior face.\n';
  for(let i=0;i<mapping.length;i+=24)output+=mapping.slice(i,i+24).join(',')+',\n';
  fs.writeFileSync('airport_faces.inc',output);
  console.log('Gatwick',mapping.length,'mapped faces', new Set(mapping).size,'active source bins');
 }
 offset=faces+indices*4;
}

// A separate pressurised double-decker shell and cabin. The moving hardware
// reuses London's widebody tooling. Never modify the seven imported meshes.
function sovereign(source){
 const m=structuredClone(source),n=m.nodes;
 Object.assign(m.spec,{name:'Sovereign 800',span:79.5,length:78.48,r:4.15,ground:6.336,
  rate:.515,gearX:7.65,gearZ:4.38,impact:4.85,speed:126});
 const ink=0x06293e,sea=0x00b5ad,gold=0xffc35b,white=0xf6f5ee,glass=0x132e40;
 const fin=m.parts[1].id+3,wingMark=m.parts[3].id+1;
 const paint=new Map([[0x152d55,ink],[0xe3ac56,gold],[0xf5f6f3,white],[0xe5e9ed,sea]]);
 const encoded=b=>b.toString('base64');
 const scaled=([x,y,z])=>[x*1.25,y*1.2,z*1.2];
 m.cockpit=scaled(m.cockpit);
 for(const part of m.parts)part.probes=part.probes.map(([x,y,z,r])=>[...scaled([x,y,z]),r*1.2]);
 for(const [i,node] of n.entries()){
  node.p=scaled(node.p);
  if(i<m.parts[0].id||i===m.ids.skin||i===m.ids.door||i===m.ids.beacon){delete node.v;continue;}
  if(!node.v)continue;
  const p=text(node.v),normal=text(node.n),c=text(node.c);
  // The source registration is a set of separate painted triangles on the
  // fin and starboard upper skin. Retain the underlying metal and cap.
  if(i===fin||i===wingMark){
   const old=text(node.i),keep=[];
   for(let j=0;j<old.length;j+=12){
    const first=old.readUInt32LE(j);
    const colour=vec(c,first*16).reduce((a,v)=>a*256+Math.round(v*255),0);
    const [x,y]=vec(p,first*12);
    if(i===fin?(colour===0xfff6e2||colour===0xe3ac56&&y<8.8):(colour===0x152333&&x<6))continue;
    keep.push(first,old.readUInt32LE(j+4),old.readUInt32LE(j+8));
   }
   node.i=encoded(ints(...keep));
  }
  for(let j=0;j<p.length/12;j++){
   const off=j*12;
   const colour=vec(c,j*16).reduce((a,v)=>a*256+Math.round(v*255),0);
   const col=colour===0x152d55&&(i===fin||node.parent===m.parts[4].id||node.parent===m.parts[5].id)?0x007672:paint.get(colour);
   const norm=vec(normal,off);norm[0]*=.96;
   const d=Math.hypot(...norm)||1;
   for(let k=0;k<3;k++){
    const t=off+k*4;
    p.writeFloatLE(p.readFloatLE(t)*(k?1.2:1.25),t);
    normal.writeFloatLE(norm[k]/d,t);
    if(col)c.writeFloatLE(((col>>(16-8*k))&255)/255,j*16+4*k);
   }
  }
  Object.assign(node,{v:encoded(p),n:encoded(normal),c:encoded(c)});
 }
 // The outboard nacelles are structurally mounted to the outer wing.
 // They bend, clip and detach with the actual section that carries them.
 for(const side of [-1,1]){
  const wing=m.parts[side<0?2:3].id,engine=m.parts[side<0?4:5].id;
  const origin=[26.1*side,-1.65,.12];
  m.parts[side<0?2:3].probes.unshift(...[-2.37,.03,2.43].map(z=>[origin[0],origin[1],z,2.27]));
  for(let i=1;i<=2;i++){
   const node=structuredClone(n[engine+i]);
   node.parent=wing;node.p=origin.map((v,j)=>v-n[wing].p[j]);
   node.name=i===1?'Outboard turbine':'Outboard nacelle';n.push(node);
  }
 }
 m.parts[0].probes=[[0,-.54,-37.15,2.03],[0,-.24,-34.65,3.21]];
 for(let z=-31.4;z<21;z+=3.2)m.parts[0].probes.push([0,0,z,4.27]);
 for(let j=0;j<4;j++)m.parts[0].probes.push([0,.28+j*.48,23+j*2.46,3.87-j*.58]);
 const newNode=(name,mat='cabin',parent=m.ids.interior)=>({parent,p:[0,0,0],q:[0,0,0,1],name,mat});
 let pos=[],normals=[],colours=[],indices=[];
 function flush(node){
  Object.assign(node,{v:encoded(floats(...pos)),n:encoded(floats(...normals)),c:encoded(floats(...colours)),i:encoded(ints(...indices))});
  if(node.parent===m.ids.interior)n.push(node);
  pos=[];normals=[];colours=[];indices=[];
 }
 function quad(a,b,c,d,colour,normal){
  const i=pos.length/3;
  let x=b.map((v,j)=>v-a[j]),y=c.map((v,j)=>v-a[j]);
  let z=x.map((_,j)=>x[(j+1)%3]*y[(j+2)%3]-x[(j+2)%3]*y[(j+1)%3]);
  const len=Math.hypot(...z)||1;
  z=z.map(v=>v/len);
  for(const [j,p] of [a,b,c,d].entries()){
   pos.push(...p);normals.push(...(normal?normal[j]:z));
   colours.push((colour>>16)/255,((colour>>8)&255)/255,(colour&255)/255,1);
  }
  indices.push(i,i+1,i+2,i+2,i+3,i);
 }
 function box(x,y,z,w,h,d,c){
  const centre=[x,y,z],size=[w*.5,h*.5,d*.5];
  for(let axis=0;axis<3;axis++)for(let sign of [-1,1]){
   const p=(s,t)=>centre.map((v,j)=>v+size[j]*[sign,s,t][(j+3-axis)%3]);
   quad(p(-1,-1),p(1,-1),p(1,1),p(-1,1),c);
  }
 }
 // Rounded nose, deep elliptical pressure barrel, rising tapered tailcone.
 const stations=[[-39.24,.015,-.72],[-39,.27,-.72],[-38.4,.45,-.65],[-37.25,.62,-.49],
  [-35.6,.79,-.29],[-34,.90,-.14],[-32,.974,-.05],[-30,1,0],[-24,1,0],[-14,1,0],
  [0,1,0],[10,1,0],[16,1,0],[19,1,0],[21,.978,.08],[24,.905,.34],[27,.786,.79],
  [30,.638,1.27],[33,.46,1.81],[36,.258,2.33],[38.6,.055,2.76],[39.22,.01,2.84]];
 const angle=j=>Math.PI*j/32;
 function section(i,j){
  const [z,r,o]=stations[i];return [4.15*r*Math.cos(angle(j)),o+4.43*r*Math.sin(angle(j)),z];
 }
 function normal(i,j){
  const a=stations[Math.max(i-1,0)],b=stations[Math.min(i+1,stations.length-1)];
  const v=[Math.cos(angle(j)),Math.sin(angle(j))*.937,-(4.15*(b[1]-a[1])+(b[2]-a[2])*Math.sin(angle(j)))/(b[0]-a[0])];
  const d=Math.hypot(...v);return v.map(t=>t/d);
 }
 for(let i=0;i<stations.length-1;i++)for(let j=0;j<64;j++){
  const y=Math.sin(angle(j+.5)),z=stations[i][0];
  let colour=y<-.57?ink:y<-.38?sea:white;
  if(z>=30)colour=z>=33?ink:sea;
  if(z>=-37.25&&z<-32&&y>.35&&y<.81&&Math.abs(Math.cos(angle(j+.5)))<.87)
   colour=(j%5===3)?0x83939a:glass;
  quad(section(i,j),section(i,j+1),section(i+1,j+1),section(i+1,j),colour,
       [normal(i,j),normal(i,j+1),normal(i+1,j+1),normal(i+1,j)]);
 }
 flush(n[m.ids.skin]);
 function sidePoint(s,y,z,offset){return [s*(4.15*Math.sqrt(1-(y/4.43)**2)+offset),y,z];}
 function pane(s,y,z,w,h,delta,col){
  const p=(x,v)=>sidePoint(s,y+h*v,z+x*w,delta);
  quad(p(-.65,-1),p(.65,-1),p(1,-.66),p(-1,-.66),col);
  quad(p(-1,-.66),p(1,-.66),p(1,.66),p(-1,.66),col);
  quad(p(-1,.66),p(1,.66),p(.65,1),p(-.65,1),col);
 }
 for(const side of [-1,1])for(const lower of [true,false]){
  const floor=lower?-2.4:.4;
  for(let i=0;i<42;i++){
   const z=-27.2+1.075*i;
   const door=i===0||i===14||i===28||i===41;
   if(door){
    for(let j=0;j<10;j++){
     const p=(x,k)=>sidePoint(side,floor+.215*k,z+x,.018);
     quad(p(-.47,j),p(.47,j),p(.47,j+1),p(-.47,j+1),ink);
     const f=(x,k)=>sidePoint(side,floor+.215*k,z+x,.026);
     quad(f(-.426,j+.015),f(.426,j+.015),f(.426,j+1),f(-.426,j+1),j?white:gold);
    }
   }
   pane(side,floor+1.39,z,.245,.341,.039,0x83939a);
   pane(side,floor+1.39,z,.197,.292,.055,glass);
  }
 }
 // A gold-edged belt between the window rows follows the pressure barrel,
 // narrows at the radome and sweeps up into the tail. Use the same skin
 // material, damage mask and seam as the shell, including detached pieces.
 for(const side of [-1,1])for(let i=2;i<stations.length-2;i++){
  function belt(j,h){
   const [z,r,o]=stations[j],rise=Math.max(0,z-17);
   const width=Math.min(1,(z+38.4)/7.5,(38.6-z)/7.5);
   const y=.23+Math.min(2.71,rise*.159)+width*h;
   return [side*(4.15*Math.sqrt(1-(y/4.43)**2)*r+.018),o+y*r,z];
  }
  for(const [low,high,col] of [[-.7,-.54,gold],[-.54,-.25,ink],[-.25,.09,ink],[.09,.44,sea],[.44,.58,gold]])
   quad(belt(i,low),belt(i+1,low),belt(i+1,high),belt(i,high),col);
 }
 // Skin and windows use material=1 for both in-cabin and cockpit visibility.
 function appendShell(node){
  const base=text(node.v).length/12;
  for(let i=0;i<indices.length;i++)indices[i]+=base;
  for(let [key,buf] of [['v',pos],['n',normals],['c',colours],['i',indices]])
   node[key]=encoded(Buffer.concat([text(node[key]),key==='i'?ints(...buf):floats(...buf)]));
  pos=[];normals=[];colours=[];indices=[];
 }
 appendShell(n[m.ids.skin]);
 // The gold crown is projected onto both sides of the curved vertical
 // stabiliser. Follow the actual surface even where the fin tapers.
 const plate=n[fin],skin=text(plate.v),faces=text(plate.i);
 function crestPoint(side,y,z){
  let x=0;
  for(let i=0;i<faces.length;i+=12){
   const ia=faces.readUInt32LE(i);
   if(ia>=278)continue; // stabiliser, before the decal and tailplane groups
   const a=vec(skin,ia*12),b=vec(skin,faces.readUInt32LE(i+4)*12),d=vec(skin,faces.readUInt32LE(i+8)*12);
   const by=b[1]-a[1],bz=b[2]-a[2],dy=d[1]-a[1],dz=d[2]-a[2],det=by*dz-bz*dy;
   if(Math.abs(det)<1e-8)continue;
   const u=((y-a[1])*dz-(z-a[2])*dy)/det,v=((z-a[2])*by-(y-a[1])*bz)/det;
   if(u>=-.0001&&v>=-.0001&&u+v<=1.0001)x=Math.max(x,a[0]+(b[0]-a[0])*u+(d[0]-a[0])*v);
  }
  if(x<=0)throw Error('Crest extends outside tail');
  return [side*(x+.021),y,z];
 }
 for(const side of [-1,1]){
  // Sweep each tooth back with the fin. Narrow strips conform to the foil.
  const at=(y,t)=>crestPoint(side,y,(y-6)*.51-.55+t);
  const band=(low,high,w0,w1,col)=>{
   for(let j=-8;j<8;j++)quad(at(low,w0*j/8),at(low,w0*(j+1)/8),
     at(high,w1*(j+1)/8),at(high,w1*j/8),col);
  };
  band(2.94,3.29,2.02,2.13,white);
  band(3.56,4.14,2.15,2.27,gold);
  band(4.35,5.64,2.28,2.51,gold);
  for(const [l,r,left,right] of [[-2.51,-1.27,8.38,5.84],[-1.27,0,5.84,9.55],[0,1.27,9.55,5.84],[1.27,2.51,5.84,8.38]]){
   for(let i=0;i<5;i++){
    const top=t=>at(left+(right-left)*t,l+(r-l)*t);
    quad(at(5.64,l+(r-l)*i/5),at(5.64,l+(r-l)*(i+1)/5),top((i+1)/5),top(i/5),gold);
   }
  }
 }
 appendShell(plate);
 box(0,4.47,-2,.22,.14,.25,0xff300e);flush(n[m.ids.beacon]);
 const linen=0xeee8db,brushed=0x8caaae;
 for(const upper of [false,true]){
  const floor=upper?.4:-2.4,chair=upper?0x6d3547:0x1f3f70;
  for(const [z0,z1,well] of [[-30,10,false],[10,15,true],[15,18.85,false]]){
   const z=(z0+z1)/2,w=z1-z0;
   for(let side of [-1,1]){
    const start=upper&&well?.67:0,end=!upper&&well?.67:0;
    box(side*(3.18+start)*.5,floor-.065,z,3.18-start,.13,w,0x253950);
    const topWidth=upper?2.96:3.18;
    box(side*(topWidth+end)*.5,floor+2.63,z,topWidth-end,.1,w,linen);
    box(side*.98,floor+2.56,z,.085,.05,w,0x478399);
    if(!upper||!well)box(side*.52,floor+.008,z,.035,.012,w,gold);
    box(side*(upper?2.69:2.77),floor+2.32,z,upper?.6:.76,.5,w,linen);
    box(side*2.37,floor+2.23,z,.045,.035,w,brushed);
   }
  }
  box(0,floor+1.3,18.82,6.34,2.6,.18,linen);
  box(0,floor+1.3,-29.98,6.34,2.6,.18,upper?ink:linen);
  for(let s of [-1,1]){
   box(3.21*s,floor+.49,-5.6,.13,.98,48.84,linen);
   const highWall=upper?3.02:3.21;
   box(highWall*s,floor+2.22,-5.6,.13,.74,48.84,linen);
   if(upper)box(3.12*s,floor+1.89,-5.6,.24,.08,48.84,linen);
   box(3.21*s,floor+1.41,-28.41,.13,.86,3.32,linen);
   box(3.21*s,floor+1.41,17.99,.13,.86,1.7,linen);
   box(3.12*s,floor+.97,-5.6,.16,.066,48.84,brushed);
   for(let i=0;i<42;i++){
    const z=-27.2+1.075*i;
    box(3.21*s,floor+1.41,z-.5375,.13,.86,.57,linen);
    box(2.35*s,floor+2.34,z,.06,.07,.23,brushed);
   }
  }
  // The upper aisle continues around the stairwell on the right. Light
  // strips and paired chevrons lead around the opening to the landing.
  if(upper){
   for(let x of [.76,2.06])box(x,.419,12.5,.034,.018,6.0,sea);
   for(let z of [9.45,15.55])box(1.41,.418,z,1.34,.014,.038,gold);
   for(let z of [8.86,10.8,12.5,14.2,16.14])for(let s of [-1,1])
    quad([1.42,.43,z-.26],[1.42+.26*s,.43,z+.06],[1.42+.26*s,.43,z+.16],[1.42,.43,z-.16],gold);
   for(let s of [-1,1]){
    box(s*.677,.905,12.5,.042,.989,5,brushed);
    box(s*.677,1.42,12.5,.068,.055,5,sea);
   }
  }
  flush(newNode('Cabin liner'));
  for(let row=0;row<41;row++){
   if(row%14===0||row===40)continue;
   let z=-27.2+row*1.075;
   for(let side of [-1,1])for(let j=0;j<(upper?3:4);j++){
    if(upper&&side>0&&j<2&&z>7.6&&z<17.9)continue;
    const w=upper?.8:.607,x=side*(.70+(j+.5)*w),y=floor;
    box(x,y+.24,z,w*.54,.48,.31,0x344852);
    box(x,y+.5,z,w*.92,.16,.54,chair);
    box(x,y+.85,z+.222,w*.91,.75,.14,chair);
    box(x,y+1.16,z+.197,w*.83,.26,.19,0xc3bdaf);
    box(x,y+.88,z+.3,w*.61,.27,.028,0x07131b);
    for(const s of [-1,1])box(x+s*w*.46,y+.68,z,.054,.085,.55,brushed);
    flush(newNode('Passenger seat '+row));
   }
  }
 }
 for(let step=0;step<16;step++){
  const h=-2.4+(step+1)*.175,z=10+(step+.5)*.3125;
  box(0,h-.092,z,1.34,.184,.313,ink);
  box(0,h,z-.136,1.34,.014,.032,gold);
  for(const s of [-1,1]){
   box(.65*s,h+.49,z,.037,.98,.037,brushed);
   const a=h+.89,b=h+1.065;
   const edge=(x,y,t)=>[s*.65+x,y,z+t*.15625];
   quad(edge(-.035,a,-1),edge(.035,a,-1),edge(.035,b,1),edge(-.035,b,1),sea);
   quad(edge(-.035,a,-1),edge(-.035,a-.05,-1),edge(-.035,b-.05,1),edge(-.035,b,1),brushed);
  }
 }
 flush(newNode('Aft stairway'));
 return m;
}
