// The game's own people, drawn in Studio: the same bodies, clothes and joints,
// read from the file the game reads. Used by the Moves page.
import {uniforms,sculpt,paint} from './face-rig.mjs'
import * as K from './skeleton.mjs'
import {dress,seedOf} from './people/looks.mjs'
const slots=['Skin','Hair','Top','Bottom','Shoe','Trim','White','Eye','Under','Prop','Sole','Hat','Screen','Brow','Foil']
const bits={Stripes:1,Check:2,Denim:4,Tape:64,FireTape:1024,Patches:8192}
export function readPeople(buf){
 const v=new DataView(buf),u=i=>v.getUint32(i,true);if(u(0)!==0x4b4c4f46||u(4)!==2)throw Error('The people file is from another version')
 const nv=u(12),ni=u(16),levels=u(20),n=u(24),nb=u(28);let o=32;const names=[];for(let i=0;i<n;i++,o+=16)names.push(new TextDecoder().decode(new Uint8Array(buf,o,16)).replace(/\0.*$/s,''))
 const rest=[0,1].map(()=>Array.from({length:nb},()=>{const p=[0,4,8].map(k=>v.getFloat32(o+k,true));o+=12;return p})),parts=[0,1].map(()=>Array.from({length:levels},()=>names.map(()=>{const r=[u(o),u(o+4)];o+=8;return r})))
 return {names,rest,parts,verts:new Uint8Array(buf,o,nv*20),index:new Uint32Array(buf.slice(o+nv*20,o+nv*20+ni*4))}
}
const VS=`#version 300 es
layout(location=0) in vec3 xyz;layout(location=1) in vec2 folded;layout(location=2) in uvec4 code;layout(location=3) in vec4 extra;
uniform vec4 joint[72];uniform mat4 view;uniform vec4 shape;uniform vec4 face;uniform bool shadow;
${uniforms}
uniform int cut;out float seamWeight;out vec3 pos,nrm,q;out float ao;flat out uint slot;
void main(){vec3 p=xyz/16000.,n=vec3(folded.x,1.-abs(folded.x)-abs(folded.y),folded.y);if(n.y<0.)n.xz=(1.-abs(n.zx))*vec2(n.x<0.?-1.:1.,n.z<0.?-1.:1.);q=p;uint s=code.w;
 if(shape.y>0.)p.x+=shape.y*exp(-pow((p.y-1.06)/.13,2.))*smoothstep(-.02,.09,p.x)*.55*(1.-smoothstep(.17,.21,abs(p.z)));
 ${sculpt} if(p.y>1.49&&p.x>-.03&&(s<2u||s==13u)){float side=abs(p.z);if(s==13u)p.y+=face.z*.024-face.w*(side-.045)*.62;else{float low=smoothstep(1.594,1.556,p.y)*smoothstep(.030,.066,p.x)*smoothstep(1.492,1.510,p.y);p.y-=face.x*.036*low;}}
 mat3x4 m=mat3x4(0.);vec3 w=vec3(1.-extra.x-extra.y,extra.x,extra.y);for(int i=0;i<3;i++){int b=int(code[i])*3;m+=mat3x4(joint[b],joint[b+1],joint[b+2])*w[i];}
 seamWeight=1.;
 if(cut!=0){
  uint first=uint(abs(cut));float part=0.;
  for(int j=0;j<3;j++)if(code[j]==first||code[j]==first+2u||code[j]==first+4u)part+=w[j];
  seamWeight=cut>0?.5-part:part-.5;
 }
 pos=vec4(p,1.)*m;nrm=vec4(n,0.)*m;if(shadow){pos-=vec3(.55,1.,-.35)*pos.y;pos.y=.003;}ao=extra.z;slot=s;gl_Position=view*vec4(pos,1.);}`
const FS=`#version 300 es
precision highp float;in float seamWeight;in vec3 pos,nrm,q;in float ao;flat in uint slot;uniform vec3 colour[16];uniform vec4 face,mood;uniform vec3 eye;uniform uint wear;uniform bool shadow;uniform float ghost,woman;uniform vec4 injury;out vec4 o;
${uniforms}
float h(vec3 p){p=fract(p*vec3(.1031,.11369,.13787));p+=dot(p,p.yzx+19.19);return fract((p.x+p.y)*p.z);}
void main(){if(seamWeight<0.)discard;if(shadow){o=vec4(0.,0.,0.,.30);return;}vec3 n=normalize(nrm),v=normalize(eye-pos),a=colour[slot];if(!gl_FrontFacing)n=-n;float side=abs(q.z),shine=0.;
 ${paint} {
 if(slot==0u&&q.y>1.50&&side<.18&&q.x>.045){a*=mix(vec3(1.),vec3(1.1,.7,.66),.35*exp(-pow((side-.072)/.026,2.)-pow((q.y-1.634)/.022,2.)));float w=.038+.010*max(0.,face.y),k=1.-pow(q.z/w,2.),y0=1.585+face.y*.0165*(1.-k-.42);
  if(k>0.){float up=y0+face.x*.0065*k,lo=y0-face.x*.04*sqrt(k);if(q.y<up&&q.y>lo&&face.x>.03)a=q.y>up-.0098&&face.x>.12?vec3(.8,.77,.7):vec3(.06,.01,.014);else if(abs(q.y-y0)<.0026&&face.x<.1)a*=vec3(.3,.16,.15);}}
 if(slot==7u){float g=q.z<0.?-1.:1.;vec2 e=vec2(q.z-g*.0445-mood.x*.0145,q.y-1.7-mood.y*.012);float r=length(e);a=r<.0074?vec3(.01):r<.0145?colour[7]*1.3:vec3(.8,.79,.77);if(length(e-vec2(.005,.0062))<.0036)a=vec3(1.4);shine=.5;}
 }
 bool body=side<.19;float along=body?1.44-q.y:dot(vec2(q.y-1.42,side-.176),vec2(-.913,.408));
 if(slot==2u){if((wear&1u)!=0u&&fract(along*10.+.2)<.42)a=colour[5];if((wear&1024u)!=0u&&(body?min(min(abs(q.y-1.06),abs(q.y-.86)),abs(q.y-1.27))<.03:abs(along-.36)<.03))a=vec3(.64,.72,.06);}
 if(slot==8u&&(wear&64u)!=0u&&(min(abs(q.y-1.005),abs(q.y-1.125))<.026||(q.y>1.125&&abs(side-.098)<.026)))a=vec3(.68,.70,.72);
 if(slot==3u&&(wear&1088u)!=0u&&(wear&8192u)==0u&&abs(q.y-.26)<.027)a=vec3(.66,.68,.70);
 if(slot==14u){vec3 c=floor(q*55.);n=normalize(n+(vec3(h(c),h(c+7.),h(c+13.))-.5)*1.1);vec3 r=reflect(-v,n);a=mix(vec3(.75,.62,.30),vec3(.80,.84,.88),step(.0,r.y))*(.35+.9*pow(max(0.,r.y*.5+.5),2.));shine=1.;}
 if(injury.w!=0.&&(slot==0u||slot==2u||slot==3u||slot==8u)){
  float radius=distance(q,injury.xyz)+h(floor(q*245.))*.006;
  a=mix(a,a*vec3(.43,.08,.045)+vec3(.095,.003,.003),1.-smoothstep(.48,1.,radius/abs(injury.w)));
  if(injury.w>0.)a=mix(a,vec3(.025,.001,.001),1.-smoothstep(.007,.017,radius));
 }
 if(seamWeight<.44){
  float edge=seamWeight+.08*(h(floor(q*165.))-.5);
  a=mix(mix(vec3(.085,.003,.004),a*vec3(.46,.08,.06),smoothstep(.02,.18,edge)),a,smoothstep(.18,.42,edge));
 }
 vec3 l=normalize(vec3(.55,1.,-.35));float d=dot(n,l),lit=slot==0u?max(0.,(d+.25)/1.25):max(0.,d);vec3 c=a*(lit*vec3(1.06,1.,.9)*1.05+mix(vec3(.24,.21,.20),vec3(.50,.58,.68),.5+.5*n.y)*mix(ao,1.,.25));
 c+=pow(max(0.,dot(n,normalize(l+v))),mix(18.,90.,shine))*(.04+shine*.6);c+=pow(1.-max(0.,dot(n,v)),3.)*.10*vec3(.7,.85,1.);o=vec4(pow(min(c,vec3(1.)),vec3(1./2.2)),ghost);}`
const lineVS=`#version 300 es
layout(location=0) in vec3 p;layout(location=1) in vec4 c;uniform mat4 view;out vec4 k;void main(){k=c;gl_Position=view*vec4(p,1.);gl_PointSize=11.;}`,lineFS=`#version 300 es
precision mediump float;in vec4 k;uniform bool dots;out vec4 o;void main(){if(dots){float r=length(gl_PointCoord-.5);if(r>.5)discard;o=r>.34?vec4(0.05,.09,.12,1.):k;}else o=k;}`
const lin=c=>[c>>16&255,c>>8&255,c&255].map(v=>(v/255)**2.2)
const times=(a,b)=>{const r=new Float32Array(16);for(let i=0;i<4;i++)for(let j=0;j<4;j++)for(let k=0;k<4;k++)r[j*4+i]+=a[k*4+i]*b[j*4+k];return r}
export function figureStage(canvas,buf){
 const gl=canvas.getContext('webgl2',{antialias:true,preserveDrawingBuffer:true,alpha:false,stencil:true});if(!gl)throw Error('This computer cannot draw people here')
 const data=readPeople(buf),make=(a,b)=>{const p=gl.createProgram();for(const [t,s] of [[gl.VERTEX_SHADER,a],[gl.FRAGMENT_SHADER,b]]){const h=gl.createShader(t);gl.shaderSource(h,s);gl.compileShader(h);if(!gl.getShaderParameter(h,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(h));gl.attachShader(p,h)}gl.linkProgram(p);if(!gl.getProgramParameter(p,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(p));const u=new Map();p.at=n=>{if(!u.has(n))u.set(n,gl.getUniformLocation(p,n));return u.get(n)};return p}
 const people=make(VS,FS),pen=make(lineVS,lineFS),vao=gl.createVertexArray(),lines=gl.createVertexArray(),ink=gl.createBuffer()
 gl.bindVertexArray(vao);gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ARRAY_BUFFER,data.verts,gl.STATIC_DRAW);gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,data.index,gl.STATIC_DRAW)
 gl.vertexAttribPointer(0,3,gl.SHORT,false,20,0);gl.vertexAttribPointer(1,2,gl.SHORT,true,20,8);gl.vertexAttribIPointer(2,4,gl.UNSIGNED_BYTE,20,12);gl.vertexAttribPointer(3,4,gl.UNSIGNED_BYTE,true,20,16);for(let i=0;i<4;i++)gl.enableVertexAttribArray(i)
 gl.bindVertexArray(lines);gl.bindBuffer(gl.ARRAY_BUFFER,ink);gl.vertexAttribPointer(0,3,gl.FLOAT,false,28,0);gl.vertexAttribPointer(1,4,gl.FLOAT,false,28,12);gl.enableVertexAttribArray(0);gl.enableVertexAttribArray(1)
 const looks=new Map(),look=(job,n)=>{const k=job+n;if(!looks.has(k))looks.set(k,dress(seedOf(n),job));return looks.get(k)}
 let cam,view
 function aim({yaw,pitch,far,at,flat},W,H){
  const f=[-Math.cos(yaw)*Math.cos(pitch),-Math.sin(pitch),-Math.sin(yaw)*Math.cos(pitch)],r=K.norm([-f[2],0,f[0]]),u=[r[1]*f[2]-r[2]*f[1],r[2]*f[0]-r[0]*f[2],r[0]*f[1]-r[1]*f[0]],e=K.sub(at,K.mul(f,far)),t=.36,z0=.05,z1=60,s=t*far
  const V=new Float32Array([r[0],u[0],-f[0],0,r[1],u[1],-f[1],0,r[2],u[2],-f[2],0,-K.dot(r,e),-K.dot(u,e),K.dot(f,e),1])
  const P=flat?new Float32Array([H/W/s,0,0,0,0,1/s,0,0,0,0,-2/z1,0,0,0,-1,1]):new Float32Array([H/W/t,0,0,0,0,1/t,0,0,0,0,(z1+z0)/(z0-z1),-1,0,0,2*z1*z0/(z0-z1),0])
  view=times(P,V);cam={e,f,r,u,W,H,per:s*2/H}
 }
 const project=p=>{const q=[0,1,2,3].map(i=>view[i]*p[0]+view[4+i]*p[1]+view[8+i]*p[2]+view[12+i]);return [(q[0]/q[3]*.5+.5)*cam.W,(.5-q[1]/q[3]*.5)*cam.H]}
 function figure({stance,job='civilian',seed=0,at=[0,0,0],yaw=0,extra=[],drop=[],ghost=1,lying,design,fit,injury,cut=0}){
  const base=look(job,seed)
  const ref=fit?{...base,tall:fit.tall||base.tall,girth:fit.girth||base.girth,belly:fit.girth?Math.max(0,fit.girth-1)*(base.woman?.24:.62):base.belly,colour:{...base.colour,...fit.colours}}:base
  const l=design?{...ref,across:1+.13*design.width,high:1+.09*design.height,colour:{...ref.colour,...design.colours}}:ref
  const w=l.woman?1:0,R=data.rest[w],g=K.place(R,stance,l),c=Math.cos(yaw),n=Math.sin(yaw),spin=p=>[p[0]*c-p[2]*n,p[1],p[0]*n+p[2]*c],M=new Float32Array(288)
  const lay=lying?p=>[p[1]*-1,p[0],p[2]]:p=>p,world=p=>K.add(spin(lay(p)),at)
  g.at.forEach((p,b)=>{const m=g.drawn[b].map(a=>spin(lay(a))),o=K.sub(world(p),K.turn(m,R[b]));for(let i=0;i<3;i++)M.set([m[0][i],m[1][i],m[2][i],o[i]],b*12+i*4)})
  gl.useProgram(people)
  const d=design
  gl.uniform4fv(people.at('injury'),job==='child'||!injury?[0,0,0,0]:injury)
  gl.uniform4f(people.at('expressionA'),stance.lids,stance.twistFace??0,stance.clench??0,d?1:0)
  if(d){
   gl.uniform4f(people.at('profileA'),d.jaw,d.chin,d.nose,d.cheek)
   gl.uniform4f(people.at('profileB'),d.brows,d.eye,d.freckles,d.beard)
  }
  gl.uniform4fv(people.at('joint'),M);gl.uniform4f(people.at('shape'),l.girth,l.belly,w,1);gl.uniform4f(people.at('face'),stance.mouth,K.clamp(stance.smile+(d?0:.2)*(1-min1(Math.abs(stance.smile)*1.3+stance.mouth)),-1,1),stance.brow,stance.slant);gl.uniform4f(people.at('mood'),stance.gaze,stance.above,0,0)
  const col=new Float32Array(48);slots.forEach((k,i)=>col.set(lin(l.colour[k]??0xb9bcc0),i*3));gl.uniform3fv(people.at('colour'),col);let bitsOn=0;for(const k in bits)if(l.wear.has(k))bitsOn|=bits[k];gl.uniform1ui(people.at('wear'),bitsOn);gl.uniform1f(people.at('ghost'),ghost)
  const kit=new Set(l.kit);extra.forEach(k=>kit.add(k));drop.forEach(k=>kit.delete(k));if(extra.length)['Phone','Cup','MedBag','Shopping'].forEach(k=>extra.includes(k)||kit.delete(k))
  if(design){
   kit.delete(ref.locks)
   if(design.hair)kit.add(design.hair)
   if(design.specs)kit.add('Specs');else kit.delete('Specs')
  }
  if(job==='child'||!injury||injury[3]<=0)cut=0
  gl.uniform1i(people.at('cut'),cut)
  draw([...kit],w,ghost)
  if(cut){
   const offset=spin([.08,-.08,cut%2?-.23:.23])
   for(let b=0;b<24;b++)for(let i=0;i<3;i++)M[b*12+i*4+3]+=offset[i]
   gl.uniform4fv(people.at('joint'),M)
   gl.uniform1i(people.at('cut'),-cut)
   draw([...kit],w,ghost)
   gl.uniform1i(people.at('cut'),0)
  }
  return {world,g,woman:w,tall:l.tall}
 }
 const min1=x=>Math.min(1,x)
 function draw(list,w,ghost=1,shades=true){
  gl.bindVertexArray(vao);gl.uniformMatrix4fv(people.at('view'),false,view);gl.uniform3fv(people.at('eye'),cam.e);const go=()=>{for(const k of list){const i=data.names.indexOf(k);if(i<0)continue;const [first,count]=data.parts[w][0][i];if(count)gl.drawElements(gl.TRIANGLES,count,gl.UNSIGNED_INT,first*4)}}
  if(ghost<1){gl.enable(gl.BLEND);gl.uniform1i(people.at('shadow'),0);go();gl.disable(gl.BLEND);return}
  gl.uniform1i(people.at('shadow'),0);go()
  if(shades){gl.uniform1i(people.at('shadow'),1);gl.enable(gl.BLEND);gl.enable(gl.STENCIL_TEST);gl.stencilFunc(gl.EQUAL,0,255);gl.stencilOp(gl.KEEP,gl.KEEP,gl.INCR);gl.depthMask(false);go();gl.depthMask(true);gl.disable(gl.BLEND);gl.disable(gl.STENCIL_TEST)}
 }
 // A thing by itself: x, y and z are its own axes.
 function thing(name,at,axes,colours){
  gl.useProgram(people);gl.uniform4f(people.at('injury'),0,0,0,0);gl.uniform4f(people.at('expressionA'),0,0,0,0);const M=new Float32Array(288);for(let b=0;b<24;b++)for(let i=0;i<3;i++)M.set([axes[0][i],axes[1][i],axes[2][i],at[i]],b*12+i*4);gl.uniform4fv(people.at('joint'),M);gl.uniform4f(people.at('shape'),1,0,0,1);const col=new Float32Array(48).fill(.4);for(const [k,v] of Object.entries(colours))col.set(lin(v),slots.indexOf(k)*3);gl.uniform3fv(people.at('colour'),col);gl.uniform1ui(people.at('wear'),0);gl.uniform1f(people.at('ghost'),1);draw([name],0)
 }
 function ink_(list,mode,dots=false){if(!list.length)return;gl.useProgram(pen);gl.bindVertexArray(lines);gl.bindBuffer(gl.ARRAY_BUFFER,ink);gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(list.flat()),gl.DYNAMIC_DRAW);gl.uniformMatrix4fv(pen.at('view'),false,view);gl.uniform1i(pen.at('dots'),dots);gl.enable(gl.BLEND);gl.drawArrays(mode,0,list.length);gl.disable(gl.BLEND)}
 return {data,project,cam:()=>cam,
  begin(c){
   const s=Math.min(2,devicePixelRatio||1),W=Math.max(2,Math.round(canvas.clientWidth*s)),H=Math.max(2,Math.round(canvas.clientHeight*s));if(canvas.width!==W||canvas.height!==H){canvas.width=W;canvas.height=H}
   aim(c,canvas.clientWidth||2,canvas.clientHeight||2);gl.viewport(0,0,W,H);gl.clearColor(.115,.145,.170,1);gl.enable(gl.DEPTH_TEST);gl.blendFunc(gl.SRC_ALPHA,gl.ONE_MINUS_SRC_ALPHA);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT|gl.STENCIL_BUFFER_BIT)
   if(c.portrait)return
   const g=[],k=c.slide??0;for(let i=-8;i<=8;i++){const x=i*.5-(k%.5),a=i%2||k?.10:.20;g.push([x,0,-4,.6,.8,.85,a],[x,0,4,.6,.8,.85,a],[-4,0,i*.5,.6,.8,.85,i%2?.10:.20],[4,0,i*.5,.6,.8,.85,i%2?.10:.20])}ink_(g,gl.LINES)
  },
  figure,thing,
  marks(list){gl.disable(gl.DEPTH_TEST);ink_(list.map(m=>[...m.p,...m.c]),gl.POINTS,true);gl.enable(gl.DEPTH_TEST)},
  path(list,c){ink_(list.slice(1).flatMap((p,i)=>[[...list[i],...c],[...p,...c]]),gl.LINES)},
  close(){gl.getExtension('WEBGL_lose_context')?.loseContext()}}
}
