// The Make tab for a ship: save it, make a new one from it, or go back.
import {ships} from './ships.mjs'
const el=(tag,t)=>{const e=document.createElement(tag);if(t!==undefined)e.textContent=t;return e}
export function shipPanel(root,{doc,chosen,save,create,reset,remove,paint,status}){
 const line=t=>root.append(el('p',t)),title=t=>root.append(el('h3',t)),size=ships[doc.sails]
 const button=(t,id,fn,main)=>{const b=el('button',t);b.className='wide'+(main?' accent':'');b.id=id;b.onclick=async()=>{try{await fn()}catch(e){status(e.message.replace(/^Error invoking.*?Error: /,''))}};root.append(b);return b}
 title(doc.base?doc.sails+'  /  Yours':doc.sails)
 line(doc.base?'Started as the '+doc.base.toLowerCase()+'. It is in the Ship tool of the map maker.':'Changes reach every '+doc.sails.toLowerCase()+' on every map once saved.')
 if(size)line(size.long+' m long, '+size.wide+' m wide. Its size in the water, rooms, doors, stairs and crew stay as they were made, so leave the ways through clear.')
 line('Paint, move, add and take away with the Build, Shape and Finish tabs. Plates that slope or curve with the hull can be moved, copied, painted or deleted.')
 button('Save for every map','shipSave',save,true)
 if(chosen.length){title('Selected blocks');const same=doc.blocks.filter(b=>b.color===chosen[0].color&&b.mat===chosen[0].mat).length;const c=el('input');c.type='color';c.id='shipPaint';c.value=chosen[0].color;c.onchange=()=>paint(chosen[0],c.value);const l=el('label','Paint everything of this colour   /   '+same.toLocaleString('en-GB')+' blocks');l.htmlFor=c.id;const r=el('div');r.className='row';r.append(l,c);root.append(r)}
 title('Your own ships')
 const name=el('input');name.id='shipName';name.maxLength=23;name.placeholder='Name for a new ship';root.append(name)
 button('Copy this one','shipCopy',()=>create(name.value));line('A new ship is yours alone. The '+(doc.base??doc.sails).toLowerCase()+' stays as it is. A map can have eight kinds of these ships.')
 title('Start again');button(doc.base?'Back to the '+doc.base.toLowerCase():'Put the original back','shipReset',reset)
 if(doc.base)button('Remove '+doc.sails,'shipRemove',remove)
}
