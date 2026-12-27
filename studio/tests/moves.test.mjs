import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import path from 'node:path'
import os from 'node:os'
const dir=process.env.STUDIO_MOVES=fs.mkdtempSync(path.join(os.tmpdir(),'bw-moves-'));fs.cpSync('library/moves',dir,{recursive:true,filter:f=>!f.includes('history')})
const M=await import('../moves.mjs'),K=await import('../skeleton.mjs'),S=await import('../store.mjs'),[man,woman]=await K.skeletons()
test('every movement the game asks for is there and has no faults',()=>{
 const all=S.loadMoves(),names=all.map(m=>m.name);for(const n in M.used)assert.ok(names.includes(n),n)
 for(const m of all)for(const R of [man,woman])assert.deepEqual(M.faults(m,R).filter(f=>f.size>.075).map(f=>f.what),[],m.name)
})
test('feet stay where they are put down on a limp',()=>{
 const m=S.loadMoves().find(m=>m.name==='Limp');let slid=0,down=0;for(const [i,b] of [K.bone.ToeL,K.bone.ToeR].entries()){let last;for(let j=0;j<=200;j++){const t=j/200,p=M.numbers(m,t%1)["foot"+"LR"[i]+"p"],g=K.place(man,M.pose(M.numbers(m,t%1),man,m)),x=g.at[b][0]+t*m.ground,low=g.at[b][1]<.034&&p<.02;if(low&&last!==undefined){down++;slid=Math.max(slid,Math.abs(x-last))}last=low?x:undefined}}
 assert.ok(down>120);assert.ok(slid<.013,'slid '+slid)
})
test('a movement joins up and turning it round twice changes nothing',()=>{
 for(const m of S.loadMoves()){const a=M.numbers(m,0),b=M.numbers(m,.99999);if(m.kind==='loop'||m.kind==='walk')for(const k in a)assert.ok(Math.abs(a[k]-b[k])<.01,m.name+' '+k);const p=m.keys[0].pose;assert.deepEqual(M.mirrored(M.mirrored(p)),p)}
})
test('saved, copied, changed and removed with a copy kept',()=>{
 const m=structuredClone(S.loadMoves()[0]);m.name='Try out';S.saveMove(m,true);assert.throws(()=>S.saveMove(m,true),/already/);m.seconds=3;S.saveMove(m);assert.equal(S.loadMoves().find(x=>x.name==='Try out').seconds,3);S.removeMove('Try out');assert.ok(!S.loadMoves().some(x=>x.name==='Try out'));assert.ok(fs.readdirSync(path.join(dir,'history')).length>=2);assert.throws(()=>S.removeMove('Limp'),/needs/)
 assert.throws(()=>S.saveMove({...m,name:'../x'}),/name/);assert.throws(()=>S.saveMove({...m,keys:[]}),/key poses/)
})
test('the file for the game holds every pose',()=>{const all=S.loadMoves(),b=M.packMoves(all);assert.equal(b.toString('latin1',0,4),'MOVE');assert.equal(b.length,16+all.length*64+all.reduce((n,m)=>n+m.keys.length,0)*(8+M.width*4))})
