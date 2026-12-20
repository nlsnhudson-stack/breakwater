import {shade,gridTexture,occupancy} from './light.mjs'
import * as T from 'three'
import {TransformControls} from 'three/addons/controls/TransformControls.js'
import {OrbitControls} from 'three/addons/controls/OrbitControls.js'
import {bounds,palette,add,sub} from './model.mjs'
export function viewport(el,choose,move){
 const gl=new T.WebGLRenderer({alpha:true,antialias:true,preserveDrawingBuffer:true})
 gl.setPixelRatio(Math.min(1.5,devicePixelRatio));gl.outputColorSpace=T.SRGBColorSpace;gl.shadowMap.enabled=true;gl.shadowMap.type=T.PCFShadowMap;gl.localClippingEnabled=true
 el.append(gl.domElement)
 const scene=new T.Scene(),hemi=new T.HemisphereLight(0xe5f4ff,0xc0a9a1,1.76),sun=new T.DirectionalLight(0xfff1dc,2.45),rim=new T.DirectionalLight(0xadc6ff,1.2)
 rim.position.set(-6,3,-4);scene.add(hemi,sun,rim,sun.target)
 sun.castShadow=true;sun.shadow.mapSize.set(2048,2048);sun.shadow.bias=-.0003
 const floor=new T.Mesh(new T.PlaneGeometry(1,1),new T.ShadowMaterial({opacity:.36}));floor.rotation.x=-Math.PI/2;floor.receiveShadow=true;scene.add(floor)
 let cam,controls,grid,doc,rows,meshes=[],selected=new Set(),hidden=new Set(),mode='Lit',slice=1,view='Orbit',showGrid=true,scale=1,preview=false
 let gizmo,drag=false,moving=false,step=.1,base
 const pivot=new T.Group();scene.add(pivot)
 const canvas=gl.domElement,ray=new T.Raycaster(),clip=new T.Plane(new T.Vector3(0,-1,0),1000)
 function render(){if(cam)gl.render(scene,cam)}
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
 controls?.dispose();if(gizmo){scene.remove(gizmo.getHelper());gizmo.detach();gizmo.dispose();gizmo=null}
 const dirs={Front:[0,0,1],Right:[1,0,0],Left:[-1,0,0],Top:[0,1,.0001],Rear:[0,0,-1],Bottom:[0,-1,.0001]}
 if(dirs[v]){let h=size*.68/aspect;cam=new T.OrthographicCamera(-h,h,h,-h,.001,3000)}
 else cam=new T.PerspectiveCamera(v==='Walk'?67:40,1,.002,3000)
 cam.position.fromArray(c).addScaledVector(new T.Vector3(...(dirs[v]||(doc.scene&&bs.length>25000?[.41,.63,1]:[.62,.38,1]))).normalize(),r)
 controls=new OrbitControls(cam,canvas);controls.target.fromArray(c);controls.minDistance=.025;controls.maxDistance=1300;controls.zoomToCursor=true
 if(v==='Walk'){cam.position.set(c[0],bounds(bs).lo[1]+1.67,c[2]+s[2]/2+1.2);controls.target.copy(cam.position);controls.target.z-=1}
 if(dirs[v]){controls.enableRotate=false;controls.mouseButtons.LEFT=T.MOUSE.PAN}
 controls.update();controls.addEventListener('change',render)
 gizmo=new TransformControls(cam,canvas);gizmo.setSize(.72);scene.add(gizmo.getHelper());gizmo.addEventListener('change',render)
 gizmo.addEventListener('mouseDown',()=>{base=pivot.position.clone();drag=true;controls.enabled=false})
 gizmo.addEventListener('objectChange',()=>{
  if(!drag)return
  const delta=pivot.position.clone().sub(base)
  for(let m of meshes)if(m.isInstancedMesh){
   for(let j=0;j<m.count;j++){const b=m.userData.rows[j];if(!selected.has(b.id))continue
    const a=new T.Matrix4();m.getMatrixAt(j,a);a.setPosition(...add(b.p,delta.toArray()));m.setMatrixAt(j,a)}
   m.instanceMatrix.needsUpdate=true;m.boundingSphere=null
  }
  render()
 })
 gizmo.addEventListener('mouseUp',()=>{
  controls.enabled=true
  const delta=pivot.position.clone().sub(base).toArray().map(x=>Math.round(x/step)*step)
  queueMicrotask(()=>{if(delta.some(v=>Math.abs(v)>.00001))move(delta);else draw(doc)})
  setTimeout(()=>drag=false,10)
 })
 attach();resize()
 }
 function attach(){
 if(!gizmo)return
 let active=rows.filter(b=>selected.has(b.id))
 if(moving&&active.length){pivot.position.fromArray(bounds(active).c);gizmo.attach(pivot)}
 else gizmo.detach()
 }
 let fieldTexture, generation=0
 function draw(d,sel=selected,hide=hidden,fit=false){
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
 if(d.slot>=12){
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
 for(let b of d.slot>=12?[]:rows){
 const key=[b.taper||0,b.mat,b.rake||0,b.finish||0,b.wear||0].join('/')
 if(!groups.has(key))groups.set(key,[])
 groups.get(key).push(b)
 }
 for(const list of groups.values()){
 const {taper,mat,rake}=list[0],geo=new T.BoxGeometry(),a=geo.attributes.position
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
 const matrix=new T.Matrix4().makeScale(...b.s);if(b.rake)matrix.elements[4]=b.rake*b.s[1]
 matrix.setPosition(...b.p);mesh.setMatrixAt(j,matrix)
 let color=b.color==='#000000'&&d.slot<8?['#242d39','#dc3040','#eeeeef','#33a1a5','#477bad','#d8ddd7','#f05b20','#637983'][d.slot]:b.color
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
 return {draw,frame,walk,render,gpuError:()=>gl.getContext().getError(),calibrate(ppm){if(!cam.isOrthographicCamera)throw Error('Choose an elevation');cam.zoom=2*cam.top*ppm/el.clientHeight;cam.updateProjectionMatrix();render()},move(v,n){moving=v;step=n;attach();render()},grid(v){showGrid=v;grid.visible=floor.visible=v;render()},mode(v){mode=v;draw(doc)},slice(v){slice=v;draw(doc)},camera(){return {from:add(doc.origin,cam.position.toArray()),to:add(doc.origin,controls.target.toArray()),lens:Math.tan((cam.fov||40)*Math.PI/360)}},stats(){return gl.info.render}}
}
