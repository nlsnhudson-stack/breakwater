// Each physical material keeps its engine ID. Hull coatings use structural steel.
// Field tuples are label, initial, min, max, unit. Colours use sRGB hex.
const percent=(label,value)=>[label,value,0,100,'%']
export const surfaces={
 Brick:{mat:3,fields:{
  mortar:['Mortar thickness',10,1,25,'mm'],joint:['Mortar colour','#b9afa0'],
  width:['Brick width',215,80,450,'mm'],height:['Brick height',65,35,180,'mm'],
  weathering:percent('Weathering',22)}},
 Concrete:{mat:0,fields:{staining:percent('Staining',21),cracking:percent('Cracking',15),variation:percent('Surface variation',48)}},
 Steel:{mat:4,fields:{rust:percent('Rust',8),scratches:percent('Scratches',24),paint:percent('Paint coverage',94),gloss:percent('Gloss',55)}},
 Wood:{mat:6,fields:{grain:percent('Grain',64),planks:['Plank width',145,40,500,'mm'],ageing:percent('Ageing',18)}},
 Glass:{mat:5,fields:{transparency:percent('Transparency',63),reflections:percent('Reflections',55)}},
 'Ship hull':{mat:4,fields:{welds:percent('Weld lines',64),corrosion:percent('Corrosion',22),waterline:percent('Waterline staining',55),level:['Waterline height',0,-2000,2000,'cm']}}
}
export function surface(kind,values={}){
 if(!Object.hasOwn(surfaces,kind))throw Error('Unknown workshop material')
 const {fields}=surfaces[kind],result={kind}
 for(const key of Object.keys(values))if(key!=='kind'&&!Object.hasOwn(fields,key))throw Error('Unknown surface setting '+key)
 for(const [key,[label,initial,min,max]] of Object.entries(fields)){
  const v=values[key]===undefined?initial:values[key]
  if(typeof initial==='string'?!/^#[0-9a-f]{6}$/i.test(v):!Number.isFinite(v)||v<min||v>max)throw Error('Invalid '+label.toLowerCase())
  result[key]=v
 }
 return result
}
export function applySurface(block,cmd){
 if(cmd.surface===null){delete block.surface;return}
 const s=surface(cmd.surface?.kind,cmd.surface)
 block.mat=surfaces[s.kind].mat
 if(cmd.color!==undefined)block.color=cmd.color
 delete block.finish
 block.surface=s
}
export function validateSurface(b){
 const s=surface(b.surface?.kind,b.surface)
 if(surfaces[s.kind].mat!==b.mat)throw Error('Workshop material mismatch')
}
