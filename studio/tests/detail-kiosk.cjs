const fs=require('fs'), [entry]=JSON.parse(fs.readFileSync('tests/kiosk.json'))
const ops=entry.operations
const box=(label,x,y,z,w,h,d,color='#141e25')=>ops.push({op:'add',p:[x,y,z],s:[w,h,d],color,mat:7,part:'Payphone / '+label})
const digits=['abcdef','bc','abdeg','abcdg','bcfg','acdfg','acdefg','abc','abcdefg','abcdfg']
const segments={a:[0,1],b:[1,.5],c:[1,-.5],d:[0,-1],e:[-1,-.5],f:[-1,.5],g:[0,0]}
function digit(number,x,y,z,sc,c){
 for(const key of digits[number]){
 const [dx,dy]=segments[key]
 box('Digits',x+dx*sc*.65,y+dy*sc,z,sc*(dx?.34:1.52),sc*(dx?1.15:.32),.005,c)
 }}
for(let i=0;i<12;i++){
 let x=-.012+i%3*.054,y=1.465-Math.floor(i/3)*.051
 if(i<9||i===10)digit(i<9?i+1:0,x,y,-.1685,.0087)
 else{for(let k of (i===9?[0]:[-1,1])){
 box('Symbols',x+k*.004,y,-.1685,.0032,.019,.005)
 box('Symbols',x,y+k*.004,-.1685,.019,.0032,.005)}}
}
ops[0].mat=7;ops[0].color='#152f32'
for(let k=0;k<4;k++)digit(0,.009+.027*k,1.57,-.185,.013,'#b3efb6')
for(let y of [1.575,1.565])box('Display',.049,y,-.185,.005,.005,.005,'#b3efb6')
for(let i=0;i<6;i++)box('Display',-.039+i*.0047,1.561+i*.001,-.185,.003,.01+i*.002,.005,'#8ad89b')
for(let j of [-1,1])for(let i of [-1,1])box('Fasteners',.202*j,1.414+i*.284,-.203,.015,.015,.012,'#9aadb3')
const pts=[[-.178,1.195,-.164],[-.181,1.103,-.133],[-.186,.947,-.141],[-.15,.902,-.151],[-.104,.914,-.158],[-.084,.953,-.168],[-.084,1.125,-.213]]
ops.push({op:'path',points:pts,s:[.017,.017,.017],step:.013,color:'#172228',mat:7,part:'Payphone / cord'})
entry.tests[0].camera={from:[-8.267,1.54,-4.834],to:[-8.325,1.49,-5.468],lens:.76}
entry.tests.push({mode:'input --studio-local'})
fs.writeFileSync('tests/phone.json',JSON.stringify([entry],null,2))
