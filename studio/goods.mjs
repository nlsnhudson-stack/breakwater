// Loose goods that warehouses, docks and factories are full of.
import {recipe,hash} from './bell-frame.mjs'
import {tint} from './bell-recipes.mjs'
const metal=4,pane=5,wood=6,lamp=32775,iron=0x25333b,steel=0x89969d,chalk=0xefe9d8,ink=0x18232a
const both=fn=>{fn(-1);fn(1)},roll=(s,k,n)=>hash(s*131+k*17+5)%n,repeat=(w,pitch,fn)=>{const n=Math.max(1,Math.round(w/pitch));for(let i=0;i<n;i++)fn((i+.5)*w/n-w/2,i,n)}
export const crate=recipe('crate',true,(f,w,h,c)=>{f.b(0,0,0,w,h,w,c,wood);both(s=>{f.b(0,h*.5-.05,s*(w/2+.012),w,.1,.024,tint(c,-14),wood);f.b(s*(w/2-.05),0,0,.1,h,w+.04,tint(c,-10),wood)});f.b(0,h-.03,0,w+.03,.04,w+.03,tint(c,8),wood)})
export const barrel=recipe('barrel',true,(f,c=0x7a5232)=>{f.b(0,0,0,.52,.9,.4,c,wood);f.b(0,0,0,.4,.9,.52,c,wood);for(const y of [.14,.66])for(const [a,b] of [[.55,.43],[.43,.55]])f.b(0,y,0,a,.05,b,iron,metal)})
export const pallet=recipe('loaded pallet',true,(f,seed=1,h=1.1)=>{
 for(const x of [-.5,0,.5])f.b(x,0,0,.1,.1,1,0xa07c4f,wood);for(let i=0;i<5;i++)f.b(0,.1,-.44+i*.22,1.2,.025,.14,0xb58d5c,wood)
 const k=roll(seed,1,4),c=[0xb98d58,0xc9a874,0x9fb3b8,0xa8743c][roll(seed,2,4)]
 if(k===3){for(let i=0;i<4;i++){f.b((i%2-.5)*.58,.125,((i>>1)-.5)*.5,.5,h*.8,.44,[0x2f6fa5,0x3f7a48,0xb3452f][roll(seed,3,3)],metal);f.b((i%2-.5)*.58,.125+h*.4,((i>>1)-.5)*.5,.53,.05,.47,ink,metal)}return}
 const n=Math.max(1,Math.round(h/.4));for(let j=0;j<n;j++)for(const x of [-.29,.29])f.b(x,.125+j*h/n,0,.57,h/n-.012,.96,tint(c,((j+(x>0))%3)*7),wood);if(k===1)f.b(0,.13,0,1.17,h-.02,.98,0xc3d3d6,pane)
})
export const forklift=recipe('forklift',true,(f,c=0xe0a526)=>{
 f.b(0,.22,.2,1,.5,1.5,c,metal);f.b(0,.72,.72,1,.35,.5,ink,metal);f.b(0,.72,.1,.5,.12,.5,ink,wood);f.b(0,.8,.36,.5,.5,.1,ink,wood);both(s=>{f.b(s*.46,.72,-.42,.06,1.3,.06,ink,metal);f.b(s*.46,.95,.86,.06,1.08,.06,ink,metal);for(const z of [-.42,.72])f.b(s*.48,0,z,.2,.46,.46,0x1b1d1e,wood);f.b(s*.3,.05,-.6,.1,2.1,.1,steel,metal);f.b(s*.24,.1,-1.15,.12,.05,1,steel,metal)})
 f.b(0,2.02,.22,1.02,.06,1.4,ink,metal);for(const y of [.4,1.9])f.b(0,y,-.66,.7,.08,.08,steel,metal);f.b(0,2.08,.7,.14,.14,.14,0xe88b1f,lamp);f.b(0,.7,-.24,.08,.34,.08,ink,metal);f.b(0,1.02,-.24,.36,.04,.3,ink,metal)
})
export const box20=recipe('shipping container',true,(f,L,seed,c)=>{
 c??=[0x9c3a2e,0x2f5f8a,0x3f7a56,0xb8742c,0x7d8488,0x8a3d5a,0x23566a,0xc2a13a][roll(seed,1,8)];const h=2.55,w=2.42
 f.b(0,.1,0,L-.14,h-.16,w-.14,c,metal);both(s=>{f.b(0,0,s*(w/2-.07),L,.16,.14,tint(c,-16),metal);f.b(0,h-.14,s*(w/2-.07),L,.14,.14,tint(c,-12),metal);both(q=>f.b(q*(L/2-.07),0,s*(w/2-.07),.16,h,.16,tint(c,-20),metal));repeat(L-.4,.62,x=>f.b(x,.16,s*(w/2-.045),.3,h-.32,.05,tint(c,6),metal))})
 for(const x of [-.86,-.3,.3,.86])f.b(-L/2+.05,.12,x,.05,h-.26,.05,steel,metal);f.b(-L/2+.055,.16,0,.05,h-.32,.03,ink,metal)
 const t=['HARBOUR','NORTHSEA','ALBION','MERIDIAN','ORION','ATLAS'][roll(seed,2,6)];if(L>5)both(s=>f.sub(0,0,0,s>0?2:0).text(t,0,1.1,-w/2-.012,.62,chalk,1.1))
})
