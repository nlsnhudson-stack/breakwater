import * as T from 'three'
import {OrbitControls} from 'three/addons/controls/OrbitControls.js'
// Body, mane and foot of each coat, as near as a plain finish gets to the game's.
const paint=[['#71482b','#15120f','#3b332c'],['#8b5531','#7a4c2e','#4a3d33'],['#a9abac','#b0b0ae','#55504a'],['#242020','#171515','#2e2925'],['#b48a58','#d2c5ab','#55493c'],['#d8d3ca','#2b2725','#4a3d33'],['#5a3b2c','#4b3226','#3d332b']]
const fitted={3:'#0d0806',5:'#4a2a19',6:'#2c3a5c',7:'#aeb1b5'}
export async function horsePanel(root,api){
 const [sheet,bytes]=await Promise.all([api('horse'),api('horse-preview')]),{horse,coats,limits}=sheet
 const dialog=root.closest('dialog');dialog.classList.add('workbench')
 root.innerHTML=`<section><div class="tools"><button>Side</button><button>Front</button><button>Head</button></div>
 <div class="preview"></div><small>Drag to orbit · Wheel to zoom · Dapples, patches and hair are finer in the game</small></section>
 <section class="settings"><div class="fields"></div><p role="status"></p><button class="accent wide">Save horse</button></section>`
 const [side,front,head,save]=root.querySelectorAll('button'),fields=root.querySelector('.fields'),status=root.querySelector('p'),area=root.querySelector('.preview')
 const scene=new T.Scene(),camera=new T.PerspectiveCamera(32,1,.05,60),renderer=new T.WebGLRenderer({antialias:true})
 renderer.setPixelRatio(Math.min(2,devicePixelRatio));renderer.setClearColor(0x151e25);area.append(renderer.domElement)
 const controls=new OrbitControls(camera,renderer.domElement),light=new T.DirectionalLight(0xfff3df,2.6);light.position.set(4,7,5);scene.add(light,new T.HemisphereLight(0xe5f2ff,0x6c6a64,1.7))
 const render=()=>renderer.render(scene,camera);controls.addEventListener('change',render)
 const resize=new ResizeObserver(()=>{const w=area.clientWidth,h=area.clientHeight;if(!w||!h)return;camera.aspect=w/h;camera.updateProjectionMatrix();renderer.setSize(w,h);render()});resize.observe(area)
 // horse.bin: see studio/horse/bake.mjs
 const d=new DataView(bytes.buffer,bytes.byteOffset,bytes.byteLength),u=i=>d.getUint32(i,true),nv=u(12),table=32+32*12+12,verts=table+72,index=verts+nv*20
 const group=new T.Group();scene.add(group)
 const meshes=[0,1,2].map(set=>{
  const first=u(table+set*24),count=u(table+set*24+4),pos=new Float32Array(count*3),col=new Float32Array(count*3),slot=new Uint8Array(count)
  for(let i=0;i<count;i++){const v=verts+20*u(index+4*(first+i));slot[i]=d.getUint8(v+15);for(let j=0;j<3;j++)pos[i*3+j]=slot[i]===8?0:d.getInt16(v+2*j,true)/10000}
  const g=new T.BufferGeometry();g.setAttribute('position',new T.BufferAttribute(pos,3));g.setAttribute('color',new T.BufferAttribute(col,3));g.computeVertexNormals()
  const m=new T.Mesh(g,new T.MeshStandardMaterial({vertexColors:true,roughness:.6,side:T.DoubleSide}));group.add(m);return{m,g,slot,col}})
 function dress(){const p=paint[horse.coat],c=new T.Color();for(const {g,slot,col} of meshes){for(let i=0;i<slot.length;i++){const s=slot[i];c.set(s===0?p[0]:s===1||s===9?p[1]:s===2?p[2]:fitted[s]??'#888888').toArray(col,i*3)}g.attributes.color.needsUpdate=true}meshes[1].m.visible=meshes[2].m.visible=horse.tack;render()}
 dialog.addEventListener('close',()=>{resize.disconnect();for(const {m,g} of meshes){g.dispose();m.material.dispose()}controls.dispose();renderer.dispose();dialog.classList.remove('workbench')},{once:true})
 const view=(p,t)=>{camera.position.fromArray(p);controls.target.fromArray(t);controls.update();render()}
 side.onclick=()=>view([.2,1.5,5.6],[.2,1.05,0]);front.onclick=()=>view([4.9,1.9,2.2],[.2,1.05,0]);head.onclick=()=>view([2.5,1.9,1.5],[1.1,1.65,0])
 const changed=()=>{status.textContent='Unsaved changes'}
 const row=(title,input)=>{const l=document.createElement('label');l.textContent=title;l.append(input);fields.append(l)},heading=s=>{const h=document.createElement('h3');h.textContent=s;fields.append(h)}
 const number=(title,key,step)=>{const i=document.createElement('input'),[min,max]=limits[key];Object.assign(i,{type:'number',min,max,step,value:horse[key]});i.oninput=()=>{if(i.value&&i.validity.valid){horse[key]=+i.value;changed()}};row(title,i)}
 heading('The horse you start on');const pick=document.createElement('select');coats.forEach(n=>pick.add(new Option(n)));pick.selectedIndex=horse.coat;pick.onchange=()=>{horse.coat=pick.selectedIndex;changed();dress()};pick.ariaLabel='Coat';fields.append(pick)
 const tack=document.createElement('input');tack.type='checkbox';tack.checked=horse.tack;tack.onchange=()=>{horse.tack=tack.checked;changed();dress()};row('Saddle and bridle',tack)
 heading('Every horse · metres a second');number('Walk','walk',.1);number('Trot','trot',.1);number('Gallop','gallop',.5)
 heading('Jump and headbutt');number('Jump height · metres','jump',.05);number('Headbutt strength','strength',.1)
 save.onclick=async()=>{try{if([...fields.querySelectorAll('input[type=number]')].some(f=>!f.value||!f.reportValidity()))throw Error('Check the numbers');await api('save-horse',horse);status.textContent='Saved. Restart the game to use the changes.'}catch(e){status.textContent=e.message}}
 dress();side.click()
}
