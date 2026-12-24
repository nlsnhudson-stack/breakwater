import {surfaces,surface,applySurface} from './workshop.mjs'

function element(tag,text){
 const node=document.createElement(tag)
 if(text!==undefined)node.textContent=text
 return node
}
export function workshopPanel(root,{doc,chosen,where,apply,preview,focus,native,selectMaterial}){
 const panel=element('div')
 panel.id='workshop'
 root.append(panel)
 const title=element('h3','Material Workshop')
 panel.append(title)
 if(!chosen.length){
  panel.append(element('p','Select a block in the viewport or a group in Components to edit its finish.'))
  return
 }
 const b=chosen[0]
 const heading=element('div')
 heading.className='row'
 const count=element('span',chosen.length.toLocaleString()+' selected')
 const focusBtn=element('button','Focus')
 focusBtn.onclick=focus
 heading.append(count,focusBtn)
 panel.append(heading)
 const pick=element('select')
 pick.id='surfaceKind';pick.setAttribute('aria-label','Workshop material')
 const kind=b.surface?.kind||(doc.slot>=8&&doc.slot<12&&b.mat===4?'Ship hull':Object.keys(surfaces).find(k=>surfaces[k].mat===b.mat))||'Steel'
 for(const name of Object.keys(surfaces))pick.append(new Option(name,name))
 pick.value=kind
 const fields=element('div')
 fields.className='surfaceFields'
 const mixed=chosen.some(x=>JSON.stringify(b.surface)!==JSON.stringify(x.surface)||x.mat!==b.mat)
 const multiColour=chosen.some(x=>b.color!==x.color)
 const note=element('p',mixed?'Mixed finishes. Editing applies the displayed finish to the selection.':multiColour?'Adjusting a slider preserves each part’s base colour.':'Drag for a live preview. Release to keep the change.')
 const draft=element('button','Return to native view')
 draft.className='wide'
 draft.onclick=native
 draft.id='surfaceNative'
 pick.onchange=()=>apply({op:'surface',where,surface:surface(pick.value)})
 panel.append(pick,draft,note,fields)
 const settings=surface(kind,b.surface||{})
 function control(key,label,initial,min,max,unit){
  const row=element('label'),caption=element('span',label),input=element('input'),output=element('output')
  const colour=typeof initial==='string'
  row.className=colour?'surfaceColour':'surfaceRange'
  input.id='surface-'+key;input.type=colour?'color':'range'
  input.setAttribute('aria-label',label)
  if(!colour){input.min=min;input.max=max;input.step=1}
  input.value=key==='color'?b.color:settings[key]
  function read(){
   output.textContent=colour?input.value.toUpperCase():input.value+(unit==='%'?'':' ')+unit
   const cmd={op:'surface',where,surface:{...settings}}
   if(key==='color')cmd.color=input.value
   else cmd.surface[key]=colour?input.value:input.valueAsNumber
   return cmd
  }
  read()
  if(multiColour&&key==='color')output.textContent='Mixed'
  input.oninput=()=>{
   const cmd=read()
   const ids=new Set(where.ids)
   const blocks=doc.blocks.map(block=>{
    if(!ids.has(block.id))return block
    const copy={...block};applySurface(copy,cmd);return copy
   })
   preview({...doc,blocks})
  }
  input.onchange=()=>{
   const keyboard=input.matches(':focus-visible')
   apply(read())
   if(keyboard)document.getElementById(input.id)?.focus({preventScroll:true})
  }
  row.append(caption,output,input)
  fields.append(row)
 }
 control('color',kind==='Glass'?'Tint':kind==='Steel'?'Paint colour':'Base colour',b.color)
 for(const [key,field] of Object.entries(surfaces[kind].fields))control(key,...field)
 const controls=element('div')
 controls.className='row'
 const reset=element('button','Defaults'),remove=element('button','Remove finish')
 reset.title='Use the default settings and retain base colours'
 reset.onclick=()=>apply({op:'surface',where,surface:surface(kind)})
 remove.disabled=!chosen.some(x=>x.surface)
 remove.title='Keep the material and base colour, and restore native shading'
 remove.onclick=()=>apply({op:'surface',where,surface:null})
 controls.append(reset,remove)
 panel.append(controls)
 const link=element('button','Select matching material')
 link.className='wide'
 link.onclick=()=>selectMaterial(b.mat)
 panel.append(link)
}
