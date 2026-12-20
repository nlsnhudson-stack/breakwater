import {bounds,xyz} from './model.mjs'
import {presets} from './craft.mjs'
// One adaptive occupancy grid per displayed selection. The floor and glass do not occlude.
export function occupancy(rows,cut=Infinity,n=112){
 const {lo,s}=bounds(rows)
 const step=Math.max(...s,.05)/(n-4),origin=lo.map(x=>x-step*2)
 const data=new Uint8Array(n*n*n)
 for(let b of rows){
 if(b.mat===5||b.p[1]-b.s[1]/2>=cut)continue
 let start=xyz(i=>Math.max(0,Math.round((b.p[i]-.5*b.s[i]-origin[i])/step)))
 let stop=xyz(i=>Math.min(n,Math.max(start[i]+1,Math.round((Math.min(i===1?cut:Infinity,b.p[i]+.5*b.s[i])-origin[i])/step))))
 for(let z=start[2];z<stop[2];z++)for(let y=start[1];y<stop[1];y++){
 const a=n*(y+n*z);data.fill(255,a+start[0],a+stop[0])
 }
 }
 return {data,n,origin,step}
}
export function gridTexture(T,grid){
 const texture=new T.Data3DTexture(grid.data,grid.n,grid.n,grid.n)
 texture.format=T.RedFormat;texture.type=T.UnsignedByteType;texture.minFilter=texture.magFilter=T.LinearFilter;texture.unpackAlignment=1;texture.needsUpdate=true
 return texture
}
export function shade(T,m,block,grid,texture){
 const finish=presets[block.finish],wear=block.wear||0,grain=block.mat===6
 if(finish){m.roughness=finish[2];m.metalness=finish[3]}
 if(!finish&&!grid)return
 m.customProgramCacheKey=()=>['studio05',!!grid,grain,!!finish].join('/')
 m.onBeforeCompile=shader=>{
 shader.vertexShader='varying vec3 vSceneP; varying vec3 vSceneN;\n'+shader.vertexShader.replace('#include <project_vertex>',`
 #include <project_vertex>
 vSceneP=(modelMatrix*instanceMatrix*vec4(transformed,1.)).xyz;
 vSceneN=normalize(mat3(modelMatrix*instanceMatrix)*objectNormal);`)
 const hdr=`varying vec3 vSceneP;varying vec3 vSceneN;uniform float ageing;
 uniform vec3 corner;uniform float cell;uniform float span;uniform highp sampler3D solidField;
 float field(vec3 p){
  vec3 q=(p-corner)/span;
  if(any(lessThan(q,vec3(0.)))||any(greaterThan(q,vec3(1.))))return 0.;
  return texture(solidField,q).r;
 }
 float visibility(){
  vec3 n=normalize(vSceneN),u=normalize(cross(n,abs(n.y)>.98?vec3(1,0,0):vec3(0,1,0))),v=cross(n,u);
  vec3 start=vSceneP+n*cell*1.35;
  float amt=0.;
  for(int i=0;i<8;i++){
   float t=0.785398*float(i);
   vec3 ray=normalize(n*.62+u*cos(t)+v*sin(t))*cell;
   float shadow=max(field(start+ray*1.6),max(.81*field(start+ray*3.),max(.62*field(start+ray*5.),.41*field(start+ray*8.))));
   amt+=shadow;
  }
  return 1.-amt*.099;
 }`
 shader.fragmentShader=hdr+'\n'+shader.fragmentShader
 shader.uniforms.ageing={value:wear}
 if(grid){
 shader.uniforms.solidField={value:texture};shader.uniforms.corner={value:new T.Vector3(...grid.origin)};shader.uniforms.cell={value:grid.step};shader.uniforms.span={value:grid.step*grid.n}
 shader.fragmentShader=shader.fragmentShader.replace('#include <aomap_fragment>',`#include <aomap_fragment>
 float vis=visibility();reflectedLight.indirectDiffuse*=vis;reflectedLight.indirectSpecular*=vis;reflectedLight.directDiffuse*=mix(.75,1.,vis);`)
 }
 if(finish)shader.fragmentShader=shader.fragmentShader.replace('#include <color_fragment>',`#include <color_fragment>
 vec3 q=vSceneP;
 float wave=sin(q.x*10.+q.z*3.6)*.65+sin(q.y*8.+q.z*7.9);
 float grainBand=sin((q.y+q.z)*471.+wave*3.7);
 float spots=sin(q.x*29.+wave)*sin(q.z*61.+q.y*17.)+sin(q.y*91.+q.z*46.+wave);
 diffuseColor.rgb*=1.+ageing*(${grain?'grainBand*.19+sin(q.x*7.+wave)*.06':'spots*.118'});`)
 }
}
