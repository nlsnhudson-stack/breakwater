import * as T from 'three'
import {OrbitControls} from 'three/addons/controls/OrbitControls.js'

export async function weaponPanel(root,api){
 const [list,meshes]=await Promise.all([api('weapons'),api('weapon-preview')])
 const dialog=root.closest('dialog')
 dialog.classList.add('workbench')
 root.innerHTML=`<section><div class="tools"><select aria-label="Weapon"><option>Machine gun</option><option>Anti-aircraft gun</option><option>Rocket launcher</option><option>Guided missile</option></select><button>Side</button><button>Behind</button><button>Sight</button></div>
 <div class="preview"></div><small>Drag to orbit · Wheel to zoom · Orange marks the aiming point</small></section>
 <section class="settings"><div class="fields"></div><p role="status"></p><button class="accent wide">Save weapons</button></section>`
 const [side,back,aim,save]=root.querySelectorAll('button'),pick=root.querySelector('select'),fields=root.querySelector('.fields'),status=root.querySelector('p'),area=root.querySelector('.preview')
 const scene=new T.Scene(),camera=new T.PerspectiveCamera(40,1,.05,800),renderer=new T.WebGLRenderer({antialias:true})
 renderer.setPixelRatio(Math.min(2,devicePixelRatio));area.append(renderer.domElement)
 renderer.setClearColor(0x151e25)
 const controls=new OrbitControls(camera,renderer.domElement)
 const light=new T.DirectionalLight(0xfff3df,2.7)
 light.position.set(50,90,35);scene.add(light,new T.HemisphereLight(0xe5f2ff,0x878a95,1.85))
 const group=new T.Group();scene.add(group)
 let design,selected=0,body,base,marker
 const render=()=>renderer.render(scene,camera)
 controls.addEventListener('change',render)
 const resize=new ResizeObserver(()=>{
  const w=area.clientWidth,h=area.clientHeight
  if(!w||!h)return
  camera.aspect=w/h;camera.updateProjectionMatrix();renderer.setSize(w,h);render()
 })
 resize.observe(area)
 function clear(){for(const m of [...group.children]){m.geometry.dispose();m.material.dispose();group.remove(m)}}
 dialog.addEventListener('close',()=>{resize.disconnect();clear();controls.dispose();renderer.dispose();dialog.classList.remove('workbench')},{once:true})
 function view(position,target=[0,3,-20],fov=40){
  camera.position.fromArray(position);controls.target.fromArray(target);camera.fov=fov;camera.updateProjectionMatrix()
  marker.visible=fov===40;controls.update();render()
 }
 side.onclick=()=>{
  base.computeBoundingBox()
  const bounds=base.boundingBox,centre=bounds.getCenter(new T.Vector3()),size=bounds.getSize(new T.Vector3())
  const distance=1.65*Math.max(size.y,size.z/(area.clientWidth/Math.max(1,area.clientHeight)))
  view([distance,centre.y+5,centre.z],centre.toArray())
 }
 back.onclick=()=>view([0,15,102],[0,8,-12])
 aim.onclick=()=>{const [x,y,z]=design.sight;view([x,y,z+12],[x,y,z-5],60/design.zoom)}
 function refresh(){
  clear()
  const data=new DataView(meshes[pick.selectedIndex].buffer),n=data.byteLength/36
  const pos=new Float32Array(n*3),colors=new Float32Array(n*3),colour=new T.Color()
  for(let i=0;i<n;i++){
   for(let j=0;j<3;j++)pos[i*3+j]=data.getFloat32(36*i+j*4,true)
   colour.set(data.getUint32(i*36+32,true)===1&&design.paint!=='#000000'?design.paint:data.getUint32(i*36+28,true)).toArray(colors,i*3)
  }
  base=new T.BufferGeometry()
  base.setAttribute('position',new T.BufferAttribute(pos,3));base.setAttribute('color',new T.BufferAttribute(colors,3));base.computeVertexNormals()
  body=new T.Mesh(base,new T.MeshStandardMaterial({vertexColors:true,side:T.DoubleSide}));group.add(body)
  design.parts.forEach((p,i)=>{
   const m=new T.Mesh(new T.BoxGeometry(...p.size),new T.MeshStandardMaterial({color:p.colour,metalness:[.45,.1,.6,0,0][p.material],emissive:i===selected?0x281804:0}))
   m.position.fromArray(p.at);group.add(m)
  })
  marker=new T.Mesh(new T.SphereGeometry(.72),new T.MeshBasicMaterial({color:0xff8844,depthTest:false}))
  marker.renderOrder=5;marker.position.fromArray(design.sight);group.add(marker);render()
 }
 function draw(){
  design=list[pick.selectedIndex];fields.replaceChildren()
  function field(title,values,key,min,max,step=.1){
   const label=document.createElement('label'),input=document.createElement('input')
   label.textContent=title;input.type=min===undefined?'color':'number'
   if(min!==undefined)Object.assign(input,{min,max,step})
   input.value=values[key]
   input.oninput=()=>{if(!input.value||!input.validity.valid)return;values[key]=min===undefined?input.value:+input.value;status.textContent='Unsaved changes';refresh()}
   label.append(input);fields.append(label)
  }
  function title(s){const h=document.createElement('h3');h.textContent=s;fields.append(h)}
  function select(labels,index,change){const s=document.createElement('select');labels.forEach(v=>s.add(new Option(v)));s.selectedIndex=index;s.onchange=()=>change(s.selectedIndex);fields.append(s)}
  function button(text,fn){const b=document.createElement('button');b.textContent=text;b.onclick=fn;fields.append(b);return b}
  const vector=(names,v,min)=>names.forEach((s,i)=>field(s,v,i,min,110,.01))
  title('Sight · cm');vector(['Right','Up','Back'],design.sight,-110)
  field('Magnification',design,'zoom',1,6);field('Paint',design,'paint')
  title('Fitted parts · cm')
  const parts=design.parts,p=parts[selected]
  if(p){
   select(parts.map((_,i)=>'Part '+(i+1)),selected,i=>{selected=i;draw()})
   select(['Gunmetal','Paint','Steel','Wood','Rubber'],p.material,i=>{p.material=i;status.textContent='Unsaved changes';refresh()})
   vector(['Right','Up','Back'],p.at,-110);vector(['Width','Height','Length'],p.size,.05);field('Finish',p,'colour')
   button('Remove',()=>{parts.splice(selected,1);selected=0;status.textContent='Unsaved changes';draw()})
  }
  button('Add part',()=>{selected=parts.length;parts.push({at:[0,5,-10],size:[3,2,6],material:0,colour:'#525961'});status.textContent='Unsaved changes';draw()}).disabled=parts.length>=12
  refresh()
 }
 pick.onchange=()=>{selected=0;draw();side.click()}
 save.onclick=async()=>{try{
  if([...fields.querySelectorAll('input')].some(f=>!f.value||!f.reportValidity()))throw Error('Check the measurements')
  await api('save-weapons',list);status.textContent='Saved. Restart the game to use the changes.'
 }catch(e){status.textContent=e.message}}
 pick.onchange()
}
