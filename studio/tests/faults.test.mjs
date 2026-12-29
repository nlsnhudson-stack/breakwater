import test from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import path from 'node:path'
import os from 'node:os'
import * as F from '../tools/faults.mjs'
const place=()=>F.places(fs.mkdtempSync(path.join(os.tmpdir(),'bw-faults-')))
const report=(x)=>`time: 2026-12-27 21:40:05\nmap: British map 1234abcd\nasked by: player 1\nplayer 1: on foot at 10.00 2.00 30.00, yaw 0\ncamera: 10.00 2.00 30.00  20.00 2.00 30.00  0.615\nlooking at: ${x}.00 2.00 30.00, 8.0 m away, row 5, building 7\nEnd of the log:\nC:\\Users\\Someone\\x.log\n\nsaved game: yes\n`
const press=(game,name,x)=>{const d=path.join(game,name);fs.mkdirSync(d,{recursive:true});fs.writeFileSync(path.join(d,'report.txt'),report(x));fs.writeFileSync(path.join(d,'game.bin'),'save');const t=Buffer.alloc(18+16*3*4);t.writeUInt16LE(16,12);t.writeUInt16LE(4,14);t[18]=200;fs.writeFileSync(path.join(d,'picture.tga'),t)}
const how={by:'Codex',cause:'The wall had no far side',fix:'Gave the wall a far side',check:'--map-walk passes'}
test('a press in the game becomes a numbered fault, once',async()=>{
 const p=place();press(p.game,'2026-12-27_21-40-05',18);const [f]=await F.takeIn(p);assert.equal(f.id,'F001');assert.deepEqual(f.at,[18,2,30]);assert.equal(f.doing,'on foot');assert.ok(f.saved);assert.equal(f.camera.length,7)
 for(const n of ['report.txt','picture.png','game.bin'])assert.ok(fs.existsSync(path.join(p.list,'F001',n)),n);assert.ok(!fs.readFileSync(path.join(p.list,'F001/report.txt'),'utf8').includes('Someone'))
 assert.equal((await F.takeIn(p)).length,0);assert.equal(fs.readdirSync(p.game).length,0)
})
test('the screenshot description stays with the fault after a fix',async()=>{
 const p=place(),note='The café sign floats above the roof'
 press(p.game,'a',18)
 fs.appendFileSync(path.join(p.game,'a/report.txt'),'\nPlayer note: '+note+'\n')
 const [f]=await F.takeIn(p)
 assert.deepEqual(f.words,[note])
 assert.equal(f.saved,true)
 F.solve(p.list,f.id,how)
 assert.equal(F.find(p.list,'café')[0].state,'solved')
 assert.ok(fs.readFileSync(path.join(p.list,'FAULTS.md'),'utf8').includes(note))
})
test('one the game is still writing is left alone',async()=>{const p=place(),d=path.join(p.game,'x');fs.mkdirSync(d,{recursive:true});fs.writeFileSync(path.join(d,'report.partial'),'time');assert.equal((await F.takeIn(p)).length,0);assert.ok(fs.existsSync(path.join(d,'report.partial')))})
test('solving needs the cause, the fix and the check, and then it is closed to everybody',()=>{
 const {list}=place(),f=F.add(list,'Cars drive through the wreck');for(const k of Object.keys(how))assert.throws(()=>F.solve(list,f.id,{...how,[k]:undefined}),/needs/)
 F.solve(list,'1',how);assert.throws(()=>F.take(list,f.id,'Claude'),/is solved/);assert.throws(()=>F.solve(list,f.id,how),/already/)
 const text=fs.readFileSync(path.join(list,'FAULTS.md'),'utf8');for(const v of Object.values(how))assert.ok(text.includes(v),v);assert.match(text,/Open: 0/);assert.equal(F.find(list,'far side').length,1)
 assert.throws(()=>F.reopen(list,f.id),/--why/);F.reopen(list,f.id,'a lorry did it');assert.match(fs.readFileSync(path.join(list,'FAULTS.md'),'utf8'),/came back: Gave the wall/)
})
test('two agents do not work on the same one',()=>{const {list}=place(),f=F.add(list,'x y z');F.take(list,f.id,'Codex');F.take(list,f.id,'Codex');assert.throws(()=>F.take(list,f.id,'Claude'),/Codex has been/)})
test('a new fault where one was solved points to it',async()=>{
 const p=place();press(p.game,'a',18);await F.takeIn(p);F.solve(p.list,'F001',how);press(p.game,'b',30);press(p.game,'c',900);const [near,far]=await F.takeIn(p);assert.deepEqual(near.maybe,['F001']);assert.deepEqual(far.maybe,[]);assert.equal(F.get(p.list,'F001').state,'solved')
})
