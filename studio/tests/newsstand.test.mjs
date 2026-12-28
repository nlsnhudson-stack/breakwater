import test from 'node:test'
import assert from 'node:assert/strict'
import {draw} from '../bell-frame.mjs'
import {city} from '../citythings.mjs'

test('newsstand side posters face out, clear of the wall and the steel backing',()=>{
 for(let seed=0;seed<15;seed++){
  const rows=draw(f=>city.newsstand.draw(f,{seed}))
  for(const sign of [-1,1]){
   const face=b=>sign*b.p[0]+b.s[0]/2
   const end=rows.find(b=>sign*b.p[0]>1 && b.s[1]===2.3)
   const board=rows.find(b=>sign*b.p[0]>1 && b.s[1]===1.56)
   const paper=rows.find(b=>sign*b.p[0]>1 && b.s[1]===1.48)
   assert.ok(face(board)>face(end)+.03)
   assert.ok(face(paper)>face(board)+.01)
   const print=rows.filter(b=>sign*b.p[0]>1.3 && b!==paper && b!==board)
   assert.ok(print.length>2 && print.every(b=>face(b)>face(paper)))
  }
 }
})
