import {bodyPaint} from './vehicles.mjs'
import {displayBlock} from './rig-space.mjs'
import {liveCanvas} from './live-canvas.mjs'
import {shade,gridTexture,occupancy} from './light.mjs'
import * as T from 'three'
import {TransformControls} from 'three/addons/controls/TransformControls.js'
import {OrbitControls} from 'three/addons/controls/OrbitControls.js'
import {bounds,palette,add,sub} from './model.mjs'
import {axesOf,endsOf} from './shipplates.mjs'
// Where a block stands, how large it is and which way it faces.
function placed(b){
 const m=new T.Matrix4().makeScale(...b.s);if(b.rake)m.elements[4]=b.rake*b.s[1]
 if(b.bent){const [f,u,r]=axesOf(b.bent);m.premultiply(new T.Matrix4().makeBasis(new T.Vector3(...f),new T.Vector3(...u),new T.Vector3(...r)))}
 return m.setPosition(...b.p)
}
export function viewport(el,choose,move){
 const gl=new T.WebGLRenderer({alpha:true,antialias:true,preserveDrawingBuffer:true})
 gl.setPixelRatio(Math.min(1.5,devicePixelRatio));gl.outputColorSpace=T.SRGBColorSpace;gl.shadowMap.enabled=true;gl.shadowMap.type=T.PCFShadowMap;gl.localClippingEnabled=true
 el.append(gl.domElement)
 const scene=new T.Scene(),hemi=new T.HemisphereLight(0xe5f4ff,0xc0a9a1,1.76),sun=new T.DirectionalLight(0xfff1dc,2.45),rim=new T.DirectionalLight(0xadc6ff,1.2)
 rim.position.set(-6,3,-4);scene.add(hemi,sun,rim,sun.target)
 sun.castShadow=true;sun.shadow.mapSize.set(2048,2048);sun.shadow.bias=-.0003
 const floor=new T.Mesh(new T.PlaneGeometry(1,1),new T.ShadowMaterial({opacity:.36}));floor.rotation.x=-Math.PI/2;floor.receiveShadow=true;scene.add(floor)
 let cam,controls,grid,doc,rows,meshes=[],selected=new Set(),hidden=new Set(),mode='Lit',slice=1,view='Orbit',showGrid=true,scale=1,preview=false
 let gizmo,drag=false,moving=false,scaling=false,step=.1,base,previewDoc,session=0
 const handles=new T.Scene()
 function present(){
 if(!cam)return
 if(el.classList.contains('nativeFrame')){
 scene.updateMatrixWorld()
 gl.render(handles,cam)
 }else{
 gl.render(scene,cam)
 if(moving){gl.autoClear=false;gl.clearDepth();gl.render(handles,cam);gl.autoClear=true}
 }
 }
 const pivot=new T.Group();scene.add(pivot)
 const canvas=gl.domElement,ray=new T.Raycaster(),clip=new T.Plane(new T.Vector3(0,-1,0),1000)
 const live=liveCanvas(el,present),solo=document.getElementById('solo'),vantage=document.getElementById('vantage')
 const native=()=>mode.startsWith('Native')
 function pose(){
 return {from:add(doc.origin,cam.position.toArray()),to:add(doc.origin,controls.target.toArray()),lens:Math.tan((cam.fov||40)*Math.PI/360)}
 }
 function render(){
 if(!cam||!doc)return
 // Something large is seen from far away. Without this its near and far sides
 // would show through one another.
 if(cam.isPerspectiveCamera){const near=Math.max(.002,Math.min(.5,cam.position.distanceTo(controls.target)*.005));if(Math.abs(near-cam.near)>near*.05){cam.near=near;cam.updateProjectionMatrix()}}
 present()
 if(!native()||el.closest('dialog')){live.off();return}
 const reason=doc.sails?'Draft · ship':!cam.isPerspectiveCamera?'Draft · elevation':slice<1?'Draft · section':hidden.size?'Draft · hidden parts':!doc.blocks.length?'Draft · empty':''
 solo.hidden=!!doc.scene||!doc.owner
 vantage.hidden=doc.owner!==63001
 if(reason){live.off(reason);return}
 const ratio=Math.min(1,3840/Math.max(canvas.width,canvas.height))
 const width=Math.round(canvas.width*ratio),height=Math.round(canvas.height*ratio)
 if(width<64||height<64)return
 const lens=pose()
 if(Math.hypot(lens.from[0]-lens.to[0],lens.from[2]-lens.to[2])<.0001){live.off('Draft · overhead');return}
 live.update(previewDoc||doc,cam,selected,{...lens,width,height,light:mode==='Native sunset'?1:mode==='Native night'?2:0,solo:doc.slot==null&&!doc.scene&&(!doc.owner||solo.classList.contains('on'))},session)
 }
 solo.onclick=()=>{solo.classList.toggle('on');render()}
 function aim(from,to,lens){
 cam.position.fromArray(sub(from,doc.origin));controls.target.fromArray(sub(to,doc.origin))
 cam.fov=2*Math.atan(lens)*180/Math.PI;cam.updateProjectionMatrix();controls.update();render()
 }
 vantage.onchange=()=>{
 const name=vantage.value
 if(!name)return
 vantage.value=''
 document.getElementById('view').value='Orbit';frame(doc.blocks,'Orbit')
 if(name==='Shopfront')aim([-20.6,4.25,4.65],[-24.5,5.25,-9.2],.525)
 if(name==='Brickwork')aim([-22.6,5.76,-5.4],[-24.7,5.29,-8.83],.49)
 if(name==='Bakery')aim([-24.45,1.78,-9.73],[-25.36,1.66,-15.5],.615)
 }
 function resize(){
 if(!cam)return
 const w=el.clientWidth,h=el.clientHeight,ratio=w/h
 gl.setSize(w,h)
 if(cam.isPerspectiveCamera)cam.aspect=ratio
 else{cam.left=-cam.top*ratio;cam.right=cam.top*ratio}
 cam.updateProjectionMatrix();render()
 }
 new ResizeObserver(resize).observe(el)
 function frame(bs=rows,v=view){
 view=v;const {c,s}=bounds(bs.length?bs:doc.blocks),size=Math.max(.15,...s),aspect=Math.min(1,el.clientWidth/el.clientHeight)
 let r=size*(doc.scene&&bs.length>25000?1.21:1.92)/aspect
 controls?.dispose();if(gizmo){handles.remove(gizmo.getHelper());gizmo.detach();gizmo.dispose();gizmo=null}
 const dirs={Front:[0,0,1],Right:[1,0,0],Left:[-1,0,0],Top:[0,1,.0001],Rear:[0,0,-1],Bottom:[0,-1,.0001]}
 if(dirs[v]){let h=size*.68/aspect;cam=new T.OrthographicCamera(-h,h,h,-h,.001,3000)}
 else cam=new T.PerspectiveCamera(v==='Walk'?67:40,1,.002,3000)
 cam.position.fromArray(c).addScaledVector(new T.Vector3(...(dirs[v]||(doc.scene&&bs.length>25000?[.41,.63,1]:[.62,.38,1]))).normalize(),r)
 controls=new OrbitControls(cam,canvas);controls.target.fromArray(c);controls.minDistance=.025;controls.maxDistance=1300;controls.zoomToCursor=true
 if(v==='Walk'){cam.position.set(c[0],bounds(bs).lo[1]+1.67,c[2]+s[2]/2+1.2);controls.target.copy(cam.position);controls.target.z-=1}
 if(dirs[v]){controls.enableRotate=false;controls.mouseButtons.LEFT=T.MOUSE.PAN}
 controls.update();controls.addEventListener('change',render)
 gizmo=new TransformControls(cam,canvas);gizmo.setSize(.72);handles.add(gizmo.getHelper());gizmo.addEventListener('change',render)
 let authorPivot,by
 gizmo.addEventListener('mouseDown',()=>{
  base=pivot.position.clone();drag=true;controls.enabled=false;by=null
  authorPivot=bounds(rows.filter(b=>selected.has(b.id))).c
 })
 gizmo.addEventListener('objectChange',()=>{
  if(!drag)return
  by=scaling?pivot.scale.toArray().map(x=>Math.max(.01,Math.min(100,x))):
   pivot.position.clone().sub(base).toArray().map(x=>Math.round(x/step)*step)
  const changes=new Map()
  const blocks=doc.blocks.map(b=>{
   if(!selected.has(b.id))return b
   const p=scaling?b.p.map((v,i)=>authorPivot[i]+(v-authorPivot[i])*by[i]):add(b.p,by)
   const s=scaling?b.s.map((v,i)=>v*by[i]):b.s
   const next={...b,p,s}
   changes.set(b.id,next)
   return next
  })
  previewDoc={...doc,blocks}
  for(const m of meshes)if(m.isInstancedMesh){
   for(let j=0;j<m.count;j++){
    let b=changes.get(m.userData.rows[j].id);if(!b)continue
    if(native())b=displayBlock(b,doc.slot)
    m.setMatrixAt(j,placed(b))
   }
   m.instanceMatrix.needsUpdate=true;m.boundingSphere=null
  }
  render()
 })
 gizmo.addEventListener('mouseUp',()=>{
  controls.enabled=true
  const final=by,resize=scaling
  queueMicrotask(()=>{
   previewDoc=null
   if(final&&final.some(v=>Math.abs(v-(resize?1:0))>.00001))move(final,resize)
   else draw(doc)
  })
  setTimeout(()=>drag=false,10)
 })
 if(native()&&v==='Orbit'&&bs===doc.blocks&&!solo.classList.contains('on')&&!el.closest('dialog')){
 if(doc.slot!=null){
 const angle=(doc.slot>=12&&doc.slot<20)?[.8,.47,-.94]:[.66,.38,1.02]
 const dist=size/Math.min(1,el.clientWidth/el.clientHeight/1.45)
 aim(add(c,angle.map(v=>v*dist)),c,(doc.slot>=12&&doc.slot<20)?.49:.37)
 }else if(doc.owner===63001)aim([-20.6,5.1,5.65],[-24.5,6.6,-10.4],Math.max(.5,.47/aspect))
 else if((doc.plot??doc.owner)>=63000&&(doc.plot??doc.owner)<63034){
 const centre=add(doc.origin,c)
 const plot=doc.plot??doc.owner,face=plot<63010?[0,1]:plot<=63020?[0,-1]:plot<=63026?[1,0]:plot<=63032?[-1,0]:[0,1]
 const distance=(face[0]?s[0]:s[2])/2+10
 const range=Math.max(s[1],(face[0]?s[2]:s[0])/aspect)
 aim([centre[0]+face[0]*distance+face[1]*1.35,centre[1]*.82,centre[2]+face[1]*distance-face[0]*1.35],centre,Math.min(1.35,.055*range))
 }else if(doc.scene)aim([-23.1,2.06,.32],[-2.8,3.08,-4.59],.46)
 }
 attach();resize()
 }
 function attach(){
 if(!gizmo)return
 let active=rows.filter(b=>selected.has(b.id))
 if(moving&&active.length){
 pivot.scale.set(1,1,1)
 pivot.position.fromArray(bounds(active.map(b=>native()?displayBlock(b,doc.slot):b)).c)
 gizmo.setMode(scaling?'scale':'translate');gizmo.attach(pivot)
 }
 else gizmo.detach()
 }
 let fieldTexture, generation=0
 function draw(d,sel=selected,hide=hidden,fit=false){
 previewDoc=null
 const stamp=++generation;doc=d;selected=sel;hidden=hide;rows=d.blocks.filter(b=>!hide.has(b.id))
 for(let m of meshes){scene.remove(m);m.geometry.dispose();m.material.dispose();m.dispose?.()}
 meshes=[]
 const box=bounds(d.blocks),{c,s,lo,hi}=box
 scale=Math.max(...s,.5);clip.constant=slice===1?999:lo[1]+slice*s[1]
 floor.position.set(c[0],lo[1]-.002,c[2]);floor.scale.setScalar(scale*8);floor.visible=showGrid
 if(grid){scene.remove(grid);grid.geometry.dispose();grid.material.dispose()}
 const gridSize=scale<5?10:scale<18?50:scale<60?150:500
 grid=new T.GridHelper(gridSize,100,0x8293a6,0x718499);grid.position.set(c[0],lo[1]-.001,c[2]);grid.material.transparent=true;grid.material.opacity=.24;grid.visible=showGrid;scene.add(grid)
 sun.target.position.fromArray(c);sun.position.fromArray(c).addScaledVector(new T.Vector3(1.6,mode==='Sunset'?.72:2.9,1.4),scale)
 sun.shadow.normalBias=.001*scale;Object.assign(sun.shadow.camera,{left:-scale,right:scale,bottom:-scale,top:scale,near:.01,far:6*scale});sun.shadow.camera.updateProjectionMatrix()
 sun.color.set(mode==='Sunset'?0xff9c58:mode==='Night'?0x799aff:0xfff1dc);hemi.intensity=mode==='Night'?.4:mode==='Sunset'?1:1.76
 if((d.slot>=12&&d.slot<20)){
 window.studio('air',d).then(({pos,colors,part,ix})=>{
 if(stamp!==generation)return
 const geo=new T.BufferGeometry(),shown=[];
 for(let i=0;i<part.length;i++)if(sel.has(d.blocks[part[i]].id))colors.set([.12,1,.56],3*i)
 for(let i=0;i<ix.length;i+=3)if(!hide.has(d.blocks[part[ix[i]]].id))shown.push(ix[i],ix[i+1],ix[i+2])
 geo.setAttribute('position',new T.BufferAttribute(pos,3));geo.setAttribute('color',new T.BufferAttribute(colors,3));geo.setIndex(shown);geo.computeVertexNormals()
 const m=new T.MeshStandardMaterial({vertexColors:true,side:T.DoubleSide,wireframe:mode==='Wireframe',transparent:mode==='X-ray',opacity:mode==='X-ray'?.25:1,clippingPlanes:[clip]})
 const item=new T.Mesh(geo,m);item.userData.part=part;item.castShadow=item.receiveShadow=true;scene.add(item);meshes.push(item);render()})
 }
 fieldTexture?.dispose()
 const field=mode==='Voxel AO'&&d.slot==null||mode==='Voxel AO'&&d.slot<12?occupancy(rows,clip.constant):null
 fieldTexture=field?gridTexture(T,field):null
 const groups=new Map()
 for(let b of (d.slot>=12&&d.slot<20)?[]:rows){
 const key=[b.taper||0,b.mat,b.rake||0,b.finish||0,b.wear||0,b.bent>>>28===4?b.bent:0].join('/')
 if(!groups.has(key))groups.set(key,[])
 groups.get(key).push(b)
 }
 for(const list of groups.values()){
 const {taper,mat,rake,bent}=list[0],narrows=bent>>>28===4,geo=new T.BoxGeometry(),a=geo.attributes.position
 if(narrows){const [aft,fore]=endsOf(bent);for(let j=0;j<a.count;j++)a.setZ(j,a.getZ(j)*(a.getX(j)<0?aft:fore));geo.computeVertexNormals()}
 if(taper||rake){for(let j=0;j<a.count;j++){
 let x=a.getX(j),z=a.getZ(j),y=a.getY(j)
 if(taper&&y>0){x*=((taper>>>16)&255)/255;z*=(taper>>>24)/255}
 a.setXYZ(j,x,y,z)}
 geo.computeVertexNormals()}
 const glass=mat===5,xray=mode==='X-ray',m=new T.MeshStandardMaterial({roughness:glass?.12:mat===4?.4:.78,metalness:mat===4?.22:0,transparent:glass||xray,opacity:xray?.23:glass?.39:1,depthWrite:!(xray||glass),wireframe:mode==='Wireframe',clippingPlanes:[clip]})
 shade(T,m,list[0],field,fieldTexture)
 let mesh=new T.InstancedMesh(geo,m,list.length)
 mesh.castShadow=!glass;mesh.receiveShadow=true;mesh.userData.rows=list
 list.forEach((b,j)=>{
 const displayed=native()?displayBlock(b,d.slot):b
 mesh.setMatrixAt(j,placed(displayed))
 let color=b.color==='#000000'&&(d.slot<8||d.slot>=20)?d.slot>=20?bodyPaint(d):['#242d39','#dc3040','#eeeeef','#33a1a5','#477bad','#d8ddd7','#f05b20','#637983'][d.slot]:b.color
 mesh.setColorAt(j,new T.Color(selected.has(b.id)?'#41ffcd':mode==='Material'?palette[mat]:color))
 })
 scene.add(mesh);meshes.push(mesh)
 }
 if(fit||!cam)frame();else {attach();render()}
 }
 let down
 canvas.addEventListener('pointerdown',e=>{down=[e.clientX,e.clientY]})
 canvas.addEventListener('pointerup',e=>{
 if(drag||e.button||!down||Math.hypot(e.clientX-down[0],e.clientY-down[1])>4)return
 ray.setFromCamera(new T.Vector2(2*e.offsetX/canvas.clientWidth-1,1-2*e.offsetY/canvas.clientHeight),cam)
 const hit=ray.intersectObjects(meshes).find(h=>h.point.y<=clip.constant)
 const pt=hit?.point||ray.ray.intersectPlane(new T.Plane(new T.Vector3(0,1,0),0),new T.Vector3())
 choose(hit?.object.userData.part?doc.blocks[hit.object.userData.part[hit.face.a]]:hit?.object.userData.rows[hit.instanceId],e.shiftKey,pt?.toArray(),hit?.face.normal.toArray()||[0,1,0])
 })
 function walk(k){
 if(view!=='Walk')return
 let f=cam.getWorldDirection(new T.Vector3()),off=k==='w'?f:k==='s'?f.negate():k==='a'||k==='d'?f.cross(cam.up).multiplyScalar(k==='a'?-1:1):new T.Vector3(0,k==='q'?-1:k==='e'?1:0,0)
 off.multiplyScalar(.24);cam.position.add(off);controls.target.add(off);controls.update();render()
 }
 function handlePoint(){
 const box=canvas.getBoundingClientRect(),p=pivot.position.clone()
 p.y+=p.distanceTo(cam.position)*1.9*Math.tan(cam.fov*Math.PI/360)*gizmo.size*.46/4
 p.project(cam)
 return {x:box.left+(p.x+1)*box.width/2,y:box.top+(1-p.y)*box.height/2}
 }
 return {draw,frame,walk,render,handlePoint,aim,ppm:()=>el.clientHeight*cam.zoom/(2*cam.top),preview(d){previewDoc=d;render()},settled:live.settled,initialMode(v){session++;slice=1;mode=v;solo.classList.remove('on')},gpuError:()=>gl.getContext().getError(),calibrate(ppm){if(!cam.isOrthographicCamera)throw Error('Choose an elevation');cam.zoom=2*cam.top*ppm/el.clientHeight;cam.updateProjectionMatrix();render()},move(v,n,resize=false){moving=v;scaling=resize;step=n;attach();render()},gridVisible(){return showGrid},grid(v){showGrid=v;grid.visible=floor.visible=v;render()},mode(v){mode=v;draw(doc)},slice(v){slice=v;draw(doc)},camera:pose,stats(){return gl.info.render}}
}
