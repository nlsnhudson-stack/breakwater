// Things that stand outside towns and in gardens: trees, gates, graves, sheds,
// fences and goals. Each is a master like any other object.
import {recipe,slope,hash} from './bell-frame.mjs'
import {tint,recipes as bell} from './bell-recipes.mjs'
import {plantTree,bush,treeKinds} from './plants.mjs'
const brick=3,metal=4,pane=5,wood=6,lit=7,leaf=8,lamp=32775
const oak=0x8a6b47,iron=0x25333b,steel=0x89969d,stone=0xa9a597,brass=0xd5a456,chalk=0xefe9d8,ember=0xffdb99
const both=fn=>{fn(-1);fn(1)},roll=(s,k,n)=>hash(s*131+k*17+5)%n
const repeat=(w,pitch,fn)=>{const n=Math.max(1,Math.round(w/pitch));for(let i=0;i<n;i++)fn((i+.5)*w/n-w/2,i,n)}
const gate=recipe('field gate',false,(f,{w=3.9}={})=>{
 const c=0xa39a86,r=w/2;both(s=>{f.b(s*(r+.12),-.4,0,.2,1.75,.2,tint(c,-20),wood);f.b(s*(r+.12),1.35,0,.23,.05,.23,tint(c,-6),wood)})
 both(s=>f.b(s*(r-.05),.18,0,.09,1.08,.08,c,wood));for(const [i,y] of [.2,.42,.64,.88,1.16].entries())f.b(0,y,0,w-.16,.09,.045,tint(c,i%2?6:0),wood);f.b(0,.2,.034,.08,1.02,.03,c,wood)
 for(let i=0;i<9;i++){const u=(i+.5)/9;f.b(-r+.2+(w/2-.25)*u,.26+.8*u,-.035,w/19+.02,.14,.03,tint(c,-6),wood)}
 both(s=>f.b(-r+.12,.7+s*.46,-.05,.4,.05,.03,iron,metal));f.b(r-.14,.94,-.06,.16,.05,.06,steel,metal)
})
const grave=recipe('gravestone',false,(f,{seed=1}={})=>{
 const c=tint([0xa09d92,0x8d9087,0xb0aa9a,0x74787a][seed%4],roll(seed,1,14)-7),k=seed%6,w=.62+.05*roll(seed,2,4)
 f.b(0,-.2,.05,w+.16,.28,.34,tint(c,-12));f.b(0,.08,1.15,w+.02,.03,1.75,0x64784a,1)
 if(k===4){f.b(0,.08,0,.42,.2,.32,c);f.b(0,.28,0,.17,1.15,.14,c);f.b(0,.95,0,.62,.16,.13,c)}
 else if(k===5){f.b(0,.08,.9,w+.2,.5,1.6,c);f.b(0,.58,.9,w+.34,.1,1.76,tint(c,10))}
 else{const h=.72+.06*roll(seed,3,5);f.b(0,.08,0,w,h,.12,c);f.b(0,.08+h,0,w*(k%2?.7:.82),.09,.12,tint(c,4));f.b(0,.17+h,0,w*(k%2?.36:.5),.06,.12,tint(c,6));for(let i=0;i<4;i++)f.b((roll(seed,i+5,3)-1)*.03,.08+h*.75-i*.11,-.064,w*(.62-.08*(i%3)),.028,.012,tint(c,-46));f.b(0,.08+h*.86,-.066,.14,.1,.016,tint(c,-26))}
 if(k<4&&roll(seed,9,3)){f.b(.16,.08,-.2,.14,.16,.14,0x5d7a80,metal);for(let i=0;i<4;i++)f.b(.12+.05*(i%3),.24+.04*(i%2),-.2+.05*(i%2),.08,.08,.08,[0xe7d45a,0xd95b66,0xf3efe4,0xb573b8][(seed+i)%4],wood)}
})
const shed=recipe('garden shed',false,(f,{c=0x7d6a4c,w=1.9,d=2.3}={})=>{
 const h=1.85,r=w/2;f.b(0,-.12,d/2,w+.14,.2,d+.14,0x9a968b);both(s=>repeat(d,.38,(z,i,n)=>f.b(s*(r-.03),.08,d/2+z,.06,h,d/n-.012,tint(c,(i%3)*5-5),wood)));repeat(w,.38,(x,i,n)=>f.b(x,.08,d-.03,w/n-.012,h,.06,tint(c,(i%3)*5-5),wood))
 f.b(-r+.24,.08,.03,.48,h,.06,c,wood);f.b(r-.24,.08,.03,.48,h,.06,c,wood);f.b(0,1.83,.03,w-.96,h-1.75,.06,c,wood)
 f.leaf(0,.03,w-1,{way:false,face:.03},L=>{L.b(0,.1,0,w-1.02,1.72,.045,tint(c,12),wood);for(const y of [.3,1.45])L.b(0,y,-.035,w-1.1,.11,.025,tint(c,-8),wood);L.b(.32,.9,-.05,.06,.14,.04,iron,metal)})
 f.b(r+.004,.95,d*.5,.03,.62,.86,chalk,wood);f.b(r+.012,1,d*.5,.03,.52,.76,0x92bbc0,pane)
 for(let i=0;i<5;i++)both(s=>f.b(s*(r+.1-(i+.5)*(r+.1)/5),h+.08+i*.1,d/2,(r+.1)/5+.05,.11,d+.24,tint(0x4d5550,i*3),wood));for(let i=0;i<4;i++)for(const z of [.03,d-.03])f.b(0,h+.08+i*.1,z,w-.1-i*.42,.1,.05,tint(c,4),wood)
 f.b(-.55,.08,d-.5,.7,.75,.5,oak,wood);f.b(.5,.08,d-.25,.07,1.3,.07,oak,wood);f.b(.5,.08,d-.25,.24,.28,.04,steel,metal);f.b(-.6,.83,d-.5,.24,.22,.24,0xa8623d,brick)
})
const veg=recipe('vegetables',false,(f,{seed=1}={})=>{
 const k=seed%5;if(k===0)for(let i=0;i<4;i++){f.b(-.6+.4*i,0,0,.32,.2,.32,tint(0x5d8a4b,i*5),leaf);f.b(-.6+.4*i,.1,0,.16,.14,.16,0x9fbf78,leaf)}
 else if(k===1){for(let i=0;i<5;i++){f.b(-.7+.35*i,0,0,.03,1.7,.03,0xb99a63,wood);f.b(-.7+.35*i,.1,0,.24,1.35,.24,tint(0x4d7a3a,i*4),leaf);f.b(-.7+.35*i,.7+.1*(i%3),-.13,.05,.05,.05,0xd8452f,wood)}f.b(0,1.62,0,1.5,.03,.03,0xb99a63,wood)}
 else if(k===2)for(let i=0;i<6;i++)f.b(-.7+.28*i,0,.05*(i%2),.12,.36,.12,tint(0x6b9a4a,i*4),leaf)
 else if(k===3)for(let i=0;i<4;i++){f.b(-.6+.4*i,0,0,.36,.4,.36,tint(0x4a6d38,i*3),leaf);f.b(-.6+.4*i,.4,0,.06,.05,.06,0xeee6f2,wood)}
 else{f.b(0,0,0,1.5,.16,.55,0x577a3f,leaf);f.b(-.3,.02,-.12,.42,.32,.4,0xd9772b,wood);f.b(.45,.02,.08,.34,.26,.34,0xe08a35,wood)}
})
const goal=recipe('goal posts',false,f=>{
 both(s=>{f.b(s*3.66,-.3,0,.12,2.74,.12,chalk,metal);f.b(s*3.66,2.3,.45,.05,.05,.9,chalk,metal);f.b(s*3.66,0,.95,.05,2.3,.05,0xc9c9c2,metal)});f.b(0,2.44,0,7.44,.12,.12,chalk,metal)
 for(let i=0;i<=24;i++)f.b(-3.66+i*.305,0,.97,.012,2.3,.012,0xe9e9e2,metal);for(let i=1;i<9;i++)f.b(0,i*.27,.97,7.32,.012,.012,0xe9e9e2,metal)
})
const O=(group,label,draw,options={},x={})=>({group,label,draw,options,place:'centre',...x})
const trees=Object.fromEntries(Object.keys(treeKinds).map(k=>['tree '+k,O('Trees',/tree|pine|willow|poplar|birch/i.test(k)?k:k+' tree',(f,o)=>plantTree(f,{kind:k,seed:o.seed??1,size:o.size??1}),{size:1},{range:{size:[.4,1.6,.05]}})]))
export const outdoor={...trees,reeds:O('Trees','Reeds',(f,{seed=1})=>{const n=9;for(let i=0;i<n;i++){const a=2.4*i+seed,r=.16*Math.sqrt(i)*1.5,h=1.1+.1*roll(seed,i,8);f.b(r*Math.cos(a)*1.6,-.48,r*Math.sin(a),.05,h+.5,.05,tint(0x7d8a4a,roll(seed,i+20,20)-10),wood);if(i%2)f.b(r*Math.cos(a)*1.6,h-.05,r*Math.sin(a),.08,.24,.08,0x6b4a30,wood)}f.b(0,-.4,0,1.3,1.15,.8,0x72853f,leaf);f.b(.5,-.4,.15,.8,.95,.7,0x7f9048,leaf)}),bush:O('Trees','Bush',(f,o)=>bush(f,o),{size:1},{range:{size:[.4,1.8,.05]}}),
 fieldGate:O('Country','Field gate',gate,{w:3.9},{range:{w:[1,4.5,.1]}}),gravestone:O('Church','Gravestone',grave),shed:O('Garden','Garden shed',shed,{w:1.9,d:2.3},{range:{w:[1.4,3.2,.1],d:[1.6,3.6,.1]}}),
 vegetables:O('Garden','Vegetable row',veg),goal:O('Park','Goal',goal)}
export {both,repeat,roll,O}
