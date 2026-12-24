import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import {construct,defaults,flats,styles,originals} from '../construct.mjs'
import {project,transact} from '../model.mjs'
import {swung,doorGroups,hang} from '../doors.mjs'
import {learn,masterOf,newMaster,openMaster,masterFrom,fold,unfold,specOf,ownKeys,outdated} from '../masters.mjs'
import {buildOn,compile,streetPack,loadBell} from '../store.mjs'
const box=(p,s=[1,1,1],o={})=>({op:'add',p,s,color:'#aa5533',mat:3,part:'Block',...o})
const sorted=d=>d.blocks.map(b=>JSON.stringify([b.p.map(v=>Math.round(v*1e4)),b.s.map(v=>Math.round(v*1e4)),b.mat,b.color,b.part,b.instance,b.door?.id])).sort()
const cottage=()=>transact(project(),[{op:'construct',spec:defaults('Building','Cottage'),p:[0,0,0],turn:0}]).doc
const clash=(a,b,by)=>[0,1,2].every(i=>(a.s[i]+b.s[i])/2-Math.abs(a.p[i]-b.p[i])>by)
const table=pack=>{
 const n=pack.readUInt32LE();let o=4+44*n;assert.equal(pack.readUInt32LE(o),0x524f4f44)
 const doors=pack.readUInt32LE(o+4),pairs=pack.readUInt32LE(o+8);o+=12;assert.equal(pack.length,o+32*doors+8*pairs)
 return {n,doors:Array.from({length:doors},(_,i)=>({swing:pack.readFloatLE(o+32*i+12),first:pack.readInt32LE(o+32*i+16),count:pack.readInt32LE(o+32*i+20),shut:pack.readInt32LE(o+32*i+24),owner:pack.readInt32LE(o+32*i+28)})),
  pairs:Array.from({length:pairs},(_,i)=>[pack.readInt32LE(o+32*doors+8*i),pack.readInt32LE(o+32*doors+8*i+4)]),
  row:i=>[0,1,2,3,4,5].map(k=>pack.readFloatLE(4+36*i+4*k))}
}

test('every door is clear of furniture and walls both ways round',()=>{
 for(const style of Object.keys(styles).filter(s=>!originals.includes(s))){
  const {blocks,doors}=construct(defaults('Building',style)),groups=doorGroups(blocks),fixed=blocks.filter(b=>!b.door)
  assert.ok(doors.doors>0&&doors.left===0,style)
  for(const list of groups.values())for(const rows of [list,list.map(swung)]){
   const leaf=rows.reduce((a,b)=>b.s[0]*b.s[1]*b.s[2]>a.s[0]*a.s[1]*a.s[2]?b:a)
   assert.ok(!fixed.some(b=>Math.max(...b.s)>.12&&clash(b,leaf,.035)),style+' '+leaf.part)
  }
 }
})
test('a door turned twice comes back to where it was',()=>{
 for(const b of construct(defaults('Building','Cottage')).blocks.filter(b=>b.door)){
  const back=swung(swung(b));assert.equal(back.door.shut,b.door.shut)
  for(let i=0;i<3;i++)assert.ok(Math.abs(back.p[i]-b.p[i])<1e-6&&Math.abs(back.s[i]-b.s[i])<1e-9)
 }
})
test('the engine file holds each door open and shut',()=>{
 const d=buildOn(63023,defaults('Building','Victorian terrace')),plain=compile(d),t=table(streetPack(d)),mine=t.doors.filter(q=>q.owner===63057)
 assert.equal(mine.length,doorGroups(d.blocks).size);assert.ok(t.doors.length>mine.length,'Bell Street doors work too')
 assert.equal(t.n,plain.readUInt32LE()+t.pairs.length)
 for(const q of t.doors)for(const [shut,open] of t.pairs.slice(q.first,q.first+q.count)){
  assert.ok(shut<t.n&&open<t.n&&shut!==open);const a=t.row(shut),b=t.row(open);assert.ok(Math.abs(a[1]-b[1])<1e-5)
  const flat=Math.abs(q.swing)<1.5;assert.ok(Math.abs(a[3]-b[flat?5:3])<1e-5)
 }
})
test('Bell Street opens with twenty working front doors',()=>{
 assert.equal(table(streetPack(loadBell(63000))).doors.length,20)
})
test('hinges survive copying, turning, mirroring and cutting',()=>{
 let d=cottage();const key=Object.keys(d.recipes)[0],n=doorGroups(d.blocks).size,where={instances:[key]}
 for(const op of [{op:'rotate',where,turns:1},{op:'mirror',where,axis:0},{op:'copy',where,by:[20,0,0]}]){
  const next=transact(d,[op]).doc;assert.ok(doorGroups(next.blocks).size>=n,op.op)
  for(const list of doorGroups(next.blocks).values())for(const b of list){const back=swung(swung(b));assert.ok(back.p.every((v,i)=>Math.abs(v-b.p[i])<1e-6),op.op)}
 }
})

test('a change to a master reaches every copy and leaves their own settings alone',()=>{
 learn([newMaster('Home',cottage(),{instance:Object.keys(cottage().recipes)[0]})])
 let d=project()
 for(const x of [0,30])d=transact(d,[{op:'construct',master:'Home',p:[x,0,0],turn:0}]).doc
 const [a,b]=Object.keys(d.recipes);assert.equal(d.blocks.filter(q=>q.instance===a).length,d.blocks.filter(q=>q.instance===b).length)
 const schemes=ownKeys(specOf(d.recipes[b])).includes('scheme')
 assert.ok(schemes);d=transact(d,[{op:'rebuild',instance:b,own:{scheme:2}}]).doc;assert.equal(specOf(d.recipes[b]).scheme,2)
 const mark=d.blocks.find(q=>q.instance===a&&q.part.length),saved=JSON.parse(JSON.stringify(fold(transact(d,[box([40,1,0])]).doc)))
 assert.equal(saved.folded.length,2);assert.equal(saved.blocks.length,1);assert.ok(JSON.stringify(saved).length<2500);assert.ok(mark)
 // A shelf goes into the master.
 const m=openMaster('Home'),edited=transact(m,[box([0,1.5,-3],[.9,.1,.2],{part:'New shelf',color:'#123456'})]).doc
 const next=masterFrom(edited);assert.equal(next.revision,2);assert.equal(next.edits.made.length,1);assert.equal(next.edits.gone.length,0)
 learn([next]);assert.equal(outdated(saved),2)
 const back=unfold(saved),shelves=back.blocks.filter(q=>q.part==='New shelf')
 assert.equal(shelves.length,2);assert.deepEqual(shelves.map(q=>Math.round(q.p[0])).sort((x,y)=>x-y),[0,30]);assert.equal(specOf(back.recipes[b]).scheme,2)
 assert.equal(outdated(fold(back)),0)
})
test('a project with several towers saves in a few kilobytes and opens the same',()=>{
 const tower=transact(project(),[{op:'construct',spec:defaults('Building',flats),p:[0,0,0],turn:0}]).doc
 learn([newMaster('Flats',tower,{instance:Object.keys(tower.recipes)[0]})])
 let d=project()
 for(let i=0;i<4;i++)d=transact(d,[{op:'construct',master:'Flats',own:{floors:[16,12,14,10][i]},p:[i*40,0,0],turn:i%2}]).doc
 const cut=d.blocks.find(b=>b.mat===6&&!b.door);d=transact(d,[{op:'delete',where:{ids:[cut.id]}}]).doc
 const text=JSON.stringify(fold(d));assert.ok(d.blocks.length>150000);assert.ok(text.length<6000,'saved in '+text.length)
 assert.deepEqual(sorted(unfold(JSON.parse(text))),sorted(d))
})
test('hand edits to one copy stay with that copy',()=>{
 learn([newMaster('Home',cottage(),{instance:Object.keys(cottage().recipes)[0]})])
 let d=transact(project(),[{op:'construct',master:'Home',p:[5,0,5],turn:1}]).doc;const key=Object.keys(d.recipes)[0]
 const gone=d.blocks.find(b=>b.mat===3);d=transact(d,[{op:'delete',where:{ids:[gone.id]}}]).doc
 const saved=JSON.parse(JSON.stringify(fold(d)));assert.equal(saved.recipes[key].edits.gone.length,1)
 assert.deepEqual(sorted(unfold(saved)),sorted(d))
})
test('any blocks can become a master, and a lost master does no harm',()=>{
 const d=transact(project(),[box([3,1,3]),box([4,2,3],[.5,.5,.5])]).doc
 const m=newMaster('Planter',d,{ids:d.blocks.map(b=>b.id)});learn([m]);assert.equal(m.edits.made.length,2)
 const e=transact(project(),[{op:'construct',master:'Planter',p:[0,0,0],turn:0}]).doc;assert.equal(e.blocks.length,2)
 const saved=JSON.parse(JSON.stringify(fold(e)));assert.equal(saved.blocks.length,0)
 assert.equal(unfold(saved).blocks.length,2)
 assert.throws(()=>newMaster('../bad',d,{ids:d.blocks.map(b=>b.id)}));assert.throws(()=>newMaster('Empty',d,{ids:[]}))
 assert.throws(()=>transact(project(),[{op:'construct',master:'Nobody',p:[0,0,0],turn:0}]))
})
test('an unlinked copy keeps its blocks and stops following the master',()=>{
 learn([newMaster('Home',cottage(),{instance:Object.keys(cottage().recipes)[0]})])
 let d=transact(project(),[{op:'construct',master:'Home',p:[0,0,0],turn:0}]).doc;const key=Object.keys(d.recipes)[0],n=d.blocks.length
 d=transact(d,[{op:'unlink',instance:key}]).doc;assert.ok(!d.recipes[key].master);assert.equal(d.blocks.length,n);assert.equal(fold(d),d)
})
test('an edit leaves the version before it untouched',()=>{
 const d=cottage(),before=JSON.stringify(d),key=Object.keys(d.recipes)[0]
 for(const op of [{op:'move',where:{instances:[key]},by:[1,0,0]},{op:'rotate',where:{instances:[key]},turns:1},{op:'delete',where:{ids:[d.blocks[0].id]}},{op:'paint',where:{instances:[key]},color:'#ffffff'}]){
  try{transact(d,[op])}catch(e){assert.match(op.op,/paint/,e.message)}
  assert.equal(JSON.stringify(d)===before,true,op.op)
 }
})
