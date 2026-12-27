// Run with electron . --smoke --faces-only in the isolated Studio profile.
import {archive} from '../face-panel.mjs'
export async function checkFacePanel({capture,sleep}){
 const $=id=>document.getElementById(id)
 const need=(ok,what)=>{if(!ok)throw Error('Faces — '+what)}
 const until=async f=>{for(let i=0;i<1100&&!f();i++)await sleep(100);need(f(),$('body').textContent.slice(0,160))}
 const backup=localStorage.getItem(archive)
 try{
  $('faces').click()
  await until(()=>document.querySelectorAll('[data-emotion]').length===8)
  await capture('Faces-Normal')
  const canvases=[...document.querySelectorAll('.fc-pair canvas')]
  need(canvases.length===2,'missing comparison')
  const read=()=>document.querySelectorAll('.fc-pair canvas')[1].toDataURL()
  const original=canvases[0].toDataURL()
  need(original!==read(),'identical faces')
  const poses=new Set()
  for(const b of document.querySelectorAll('[data-emotion]')){
   b.click()
   const bytes=read()
   need(!poses.has(bytes),'repeated '+b.textContent);poses.add(bytes)
   if(['Fear','Hurt'].includes(b.textContent))await capture('Faces-'+b.textContent)
  }
  $('fc-pose').click()
  const control=$('fc-sliders').querySelector('input')
  control.value=28;control.oninput()
  const edited=read()
  $('fc-title').value='QA head';$('fc-save').click()
  $('close').click();await sleep(100)
  need(!$('modal').classList.contains('portraits'),'modal left behind')
  $('faces').click();await until(()=>$('fc-design')?.options.length>6)
  const menu=$('fc-design')
  menu.value='@0';menu.onchange()
  document.querySelector('[data-emotion=Laugh]').click()
  $('fc-pose').click()
  need($('fc-sliders').querySelector('input').value==='28','mouth slider did not reload')
  need(read()===edited,'saved expression did not reload')
  $('fc-play').click();await sleep(490)
  need(read()!==edited,'reaction did not move')
  await sleep(760)
  need(read()===edited,'reaction did not finish')
  $('close').click()
 }finally{
  if(backup==null)localStorage.removeItem(archive)
  else localStorage.setItem(archive,backup)
 }
}
