// What fills a town between its buildings: the forecourt, the market, the
// playground, the memorial, signs, and what people keep in their gardens.
// Like every object these stand on y 0 and face the front (-z).
import {recipe,slope,hash} from './bell-frame.mjs'
import {tint,recipes as bell,accent} from './bell-recipes.mjs'
import {both,repeat,roll,O} from './outdoors.mjs'
import {brandOf} from './brands.mjs'
const brick=3,metal=4,pane=5,wood=6,lit=7,leaf=8,lamp=32775
const oak=0x8a6b47,iron=0x25333b,steel=0x89969d,stone=0xb9b1a0,brass=0xd5a456,chalk=0xefe9d8,ember=0xffdb99,ink=0x18232a,pale=0xe6e8e6
const words=(f,t,x,y,z,h,c,max)=>{const s=(t||'').toUpperCase();if(s)f.text(s,x,y,z,Math.min(h,max/(s.length*6*.95)*7),c,.95,wood)}
const flowers=(f,x,y,z,w,d,seed)=>{f.b(x,y,z,w,.13,d,0x4d6f3c,leaf);repeat(w,.17,(u,i)=>f.b(x+u,y+.1,z+(i%3-1)*d*.28,.075,.09,.075,[0xd8455a,0xf0c93e,0xf3efe4,0x9a5fb0,0xe88436][(seed+i)%5],wood))}

const pump=recipe('petrol pump',false,(f,{title='Shell'}={})=>{
 const B=brandOf(title)??{band:0x2f6fa5,ink:chalk};f.b(0,-.1,0,1.5,.28,4.6,0xb6b2a6);f.b(0,.06,0,1.54,.1,4.64,0xe0c12f);for(const z of [-2.05,2.05])for(const x of [-.55,.55]){f.b(x,.1,z,.12,.95,.12,0xe0c12f,metal);f.b(x,1.05,z,.14,.05,.14,ink,metal)}
 for(const z of [-.95,.95]){const a=f.sub(0,.17,z,1);a.b(0,0,0,.95,1.5,.55,pale,metal);a.b(0,0,0,.98,.22,.58,ink,metal);a.b(0,1.5,0,1.02,.34,.62,B.band,metal)
  both(s=>{const q=a.sub(0,0,0,s>0?2:0);q.b(0,1.02,-.29,.6,.34,.03,ink,metal);q.b(-.1,1.17,-.31,.32,.12,.01,0x9fd6c0,lit);q.b(-.1,1.06,-.31,.32,.07,.01,0x9fd6c0,lit);words(q,title,0,1.58,-.32,.17,B.ink,.8);for(let i=0;i<3;i++){const x=-.3+i*.3,c=[0x2f8a4a,ink,0xd4a92f][i];q.b(x,.52,-.31,.13,.3,.08,c,metal);q.b(x,.42,-.35,.05,.14,.05,iron,metal);q.b(x+.03,.24,-.32,.035,.3,.035,ink,wood)}})}
 f.b(0,.17,0,.34,.85,.34,0x3f7a48,metal);f.b(0,1.02,0,.38,.08,.38,ink,metal)
})
const canopy=recipe('forecourt canopy',false,(f,{w=17,d=10,title='Shell'}={})=>{
 const B=brandOf(title)??{band:0x2f6fa5,ink:chalk,trim:chalk},h=4.9,n=Math.max(2,Math.round(w/8.5)),step=w/n
 for(let i=0;i<n;i++)for(const z of [-d*.27,d*.27]){const x=(i+.5)*step-w/2;f.b(x,-.4,z,.34,h+.42,.34,pale,metal);f.b(x,0,z,.42,.9,.42,B.band,metal)}
 const m=Math.ceil(w/4);for(let i=0;i<m;i++)f.b((i+.5)*w/m-w/2,h,0,w/m-.004,.22,d-.1,0xdfe2e0,metal)
 for(const [t,l,o] of [[0,w,d/2],[2,w,d/2],[1,d,w/2],[3,d,w/2]]){const a=f.sub(0,0,0,t);const W=l+(t%2?0:.16);a.b(0,h-.12,-o,W,.62,.16,B.band,metal);a.b(0,h-.16,-o-.02,W+.03,.09,.2,B.trim??B.ink,metal);a.b(0,h+.47,-o-.02,W+.03,.06,.2,pale,metal);words(a,title,0,h+.04,-o-.1,.32,B.ink,l*.4)}
 repeat(w,3.4,x=>{for(const z of [-d*.27,d*.27]){f.b(x,h-.04,z,1.1,.05,.5,pale,metal);f.b(x,h-.075,z,1,.04,.4,ember,lamp)}})
})
const totem=recipe('price sign',false,(f,{title='Shell'}={})=>{
 const B=brandOf(title)??{band:0x2f6fa5,ink:chalk};f.b(0,-.4,0,1.9,.5,.6,0xa39e92);f.b(0,.1,0,1.7,5.2,.32,pale,metal);both(s=>{const a=f.sub(0,0,0,s>0?2:0);a.b(0,4,-.17,1.62,1.22,.05,B.band,metal);words(a,title,0,4.42,-.21,.38,B.ink,1.45)
  for(let i=0;i<3;i++){a.b(0,3.1-i*.82,-.17,1.5,.7,.04,ink,metal);a.b(-.42,3.36-i*.82,-.2,.5,.2,.02,[0x2f8a4a,0x4a5155,0xd4a92f][i],metal);a.text(['1429','1489','1569'][i],.3,3.28-i*.82,-.21,.36,0xffd060,.8,lit)}})
})
const trolleys=recipe('trolley shelter',false,f=>{
 for(const x of [-1.1,1.1])for(const z of [-2.2,0,2.2])f.b(x,-.2,z,.07,2.3,.07,steel,metal);f.b(0,2.1,0,2.5,.05,4.7,0xb9d3d6,pane);both(s=>{f.b(s*1.1,2.06,0,.08,.07,4.6,steel,metal);f.b(s*1.12,.35,0,.03,1.2,4.4,0xa9cdd4,pane)})
 for(let i=0;i<7;i++){const a=f.sub(-.45,0,-1.7+i*.42);a.b(0,.42,0,.55,.42,.5,0xb8c0c2,metal);a.b(0,.98,.28,.56,.05,.05,0xb3262a,metal);a.b(0,.12,0,.5,.04,.7,steel,metal);both(s=>{a.b(s*.24,.12,.24,.03,.88,.03,steel,metal);a.b(s*.22,0,.28,.05,.12,.12,ink,metal)})}
})
const memorial=recipe('war memorial',false,f=>{
 for(let i=0;i<3;i++)f.b(0,-.3+(i?.3+i*.2-.2:0),0,4.4-i*.9,i?.22:.32,4.4-i*.9,tint(stone,i*5-6));f.b(0,.42,0,1.5,1.5,1.5,stone);f.b(0,1.92,0,1.72,.16,1.72,tint(stone,8));f.b(0,.42,0,1.66,.2,1.66,tint(stone,-8))
 slope(f,0,2.08,0,.95,3.6,.95,.58,.58,tint(stone,4));f.b(0,5.68,0,.72,.12,.72,tint(stone,10));f.b(0,5.8,0,.24,1.5,.24,stone);f.b(0,6.55,0,.95,.24,.24,stone)
 for(let t=0;t<4;t++){const a=f.sub(0,0,0,t);a.b(0,.7,-.77,1.05,.95,.04,0x4b4a3e,metal);for(let i=0;i<7;i++)a.b(0,.8+i*.11,-.795,.8-.1*(i%3),.035,.015,brass,metal)}
 for(const [x,z] of [[-.5,-1.1],[.35,-1.15],[0,-1.3]]){for(let i=0;i<8;i++){const t=i*Math.PI/4;f.b(x+Math.cos(t)*.2,.32,z+Math.sin(t)*.2,.14,.09,.14,i%2?0xc62d2f:0xd8433c,wood)}}
})
const stall=recipe('market stall',false,(f,{seed=1}={})=>{
 const a=[0xc0392f,0x2f6f4a,0x2b5c96,0xd59a2b][seed%4],w=3;for(const x of [-w/2,w/2])for(const [z,h] of [[-.95,2.1],[.95,2.5]])f.b(x,-.05,z,.06,h+.05,.06,steel,metal)
 for(let i=0;i<10;i++){const x=(i+.5)*w/10-w/2,c=i%2?chalk:a;for(let k=0;k<5;k++)f.b(x*1.06,2.5-k*.095,.95-k*.5,w/10*1.06,.1,.52,c,wood);f.b(x*1.06,1.92,-1.3,w/10*1.06,.22,.03,c,wood)}
 f.b(0,.78,0,w-.1,.05,1.5,oak,wood);f.b(0,.05,-.72,w-.1,.73,.03,tint(a,-10),wood);both(s=>f.b(s*(w/2-.2),0,.3,.06,.78,1.1,oak,wood))
 for(let i=0;i<5;i++)for(let k=0;k<2;k++){const x=(i+.5)*(w-.2)/5-w/2+.1,z=-.38+k*.66,c=[0xd84a3a,0xe8a02e,0x6fa345,0x8a4f8f,0xe7d358,0xc77a45][(seed*3+i+k*2)%6];f.b(x,.83,z,.5,.14,.56,0xb8935a,wood);for(let q=0;q<6;q++)f.b(x-.15+.15*(q%3),.93,z-.12+.24*(q>>1&1),.12,.12,.13,tint(c,(q*7)%13-6),wood)}
 f.b(w/2-.35,.83,.62,.3,.25,.25,steel,metal);f.b(0,2.2,.3,.16,.18,.16,ember,lamp)
})
const swings=recipe('swings',false,f=>{const c=0x2f6fa5;both(s=>{for(const z of [-.9,.9])for(let i=0;i<5;i++)f.b(s*2.1,i*.46,z*(1-i/5.2),.08,.5,.24,c,metal)});f.b(0,2.3,0,4.3,.1,.1,c,metal);for(const [x,y] of [[-1.3,.45],[0,.45],[1.3,.45]]){both(s=>f.b(x+s*.22,y,0,.02,1.86,.02,steel,metal));f.b(x,y,0,.5,.05,.22,ink,wood)}f.b(0,-.06,0,5,.1,3.6,0x7a4a38)})
const slide=recipe('slide',false,f=>{const c=0xd8452f;f.b(0,-.06,-.6,2,.1,6,0x7a4a38);both(s=>{for(const z of [1,1.8])f.b(s*.36,0,z,.07,z>1.5?2.7:2.7,.07,0xe0b02f,metal);f.b(s*.36,2.6,1.4,.06,.06,.86,0xe0b02f,metal)});f.b(0,1.72,1.4,.76,.08,.88,oak,wood)
 for(let i=0;i<7;i++)f.b(0,.2+i*.23,2.1-i*.03,.7,.05,.12,0xe0b02f,metal);for(let i=0;i<10;i++){const y=1.66-i*.16;f.b(0,y,.85-i*.32,.56,.06,.34,steel,metal);both(s=>f.b(s*.31,y,.85-i*.32,.05,.26,.34,c,metal))}f.b(0,0,-1.6,.5,.3,.08,steel,metal)})
const frame=recipe('climbing frame',false,f=>{f.b(0,-.06,0,4.6,.1,4.6,0x7a4a38);for(const x of [-1.5,0,1.5])for(const z of [-1.5,0,1.5])f.b(x,0,z,.07,x||z?1.7:2.5,.07,[0xd8452f,0x2f6fa5,0xe0b02f][Math.round(x+z+3)%3],metal);for(const y of [.6,1.15,1.68]){for(const z of [-1.5,0,1.5])f.b(0,y,z,3.05,.05,.05,0x4d9a5a,metal);for(const x of [-1.5,0,1.5])f.b(x,y,0,.05,.05,3.05,0x4d9a5a,metal)}})
const washing=recipe('washing line',false,(f,{seed=1}={})=>{both(s=>{f.b(s*2.4,-.2,0,.07,2.2,.07,0xb7bdba,metal);f.b(s*2.4,1.95,0,.06,.05,.9,0xb7bdba,metal)});for(const z of [-.4,.4]){f.b(0,1.98,z,4.8,.012,.012,chalk,wood);let x=-2.1,i=0;while(x<1.9){const w=.35+.3*roll(seed,i+(z>0?20:0),3),h=.4+.2*roll(seed,i+7,4);if(roll(seed,i+31,4))f.b(x+w/2,1.98-h,z,w,h,.03,[0xf0efe8,0xb8433a,0x3f6fae,0xd9a63c,0x6f8f6a,0xe3c4c9][roll(seed,i*3+1,6)],wood);x+=w+.12;i++}}})
const garage=recipe('garage',false,(f,{c=0x9c5a45,seed=1}={})=>{
 const w=3.1,d=5.6,h=2.45,k=[0x2f5a4a,0x35506e,0xe6e4dc,0x7a2f33,0x59606a][seed%5];f.b(0,-.2,d/2,w,.24,d,0xa09b90);both(s=>f.b(s*(w/2-.11),.04,d/2,.22,h,d-.02,c,brick));f.b(0,.04,d-.11,w-.44,h,.22,c,brick);f.b(0,2.2,.11,w-.44,h-2.16,.22,c,brick)
 for(let i=0;i<4;i++)f.b(0,.05+i*.535,.14,w-.5,.525,.05,tint(k,i%2*6),metal);for(let i=0;i<9;i++)f.b((i-4)*.28,.06,.108,.03,2.1,.02,tint(k,-14),metal);f.b(0,.95,.09,.2,.07,.05,steel,metal)
 f.b(0,h+.04,d/2,w+.14,.13,d+.14,0x4a4d4c);both(s=>f.b(s*(w/2+.04),h+.02,d/2,.07,.2,d+.16,chalk,wood));f.b(0,h+.02,-.04,w+.1,.2,.06,chalk,wood);f.b(-w/2+.5,.04,d-.6,.5,1.6,.45,oak,wood);f.b(w/2-.55,.04,d-.7,.5,.4,.6,0xb8623d,wood)
})
const nameplate=recipe('street name',false,(f,{title='High Street'}={})=>{const w=Math.min(2.2,.3+title.length*.095);both(s=>f.b(s*(w/2-.12),-.2,.03,.07,.85,.05,iron,metal));f.b(0,.4,0,w,.32,.03,chalk,metal);f.b(0,.38,.004,w+.05,.36,.02,ink,metal);both(s=>{const a=f.sub(0,0,0,s>0?0:2);if(s>0)words(a,title,0,.5,-.02,.13,ink,w-.14)})})
const finger=recipe('signpost',false,(f,{title='Church'}={})=>{f.b(0,-.4,0,.12,3.3,.12,iron,metal);f.b(0,2.9,0,.2,.14,.2,iron,metal);f.b(0,3.04,0,.12,.12,.12,brass,metal);const w=Math.min(1.9,.4+title.length*.1);f.b(w/2+.05,2.35,0,w,.26,.05,0x1f4a3a,metal);f.b(w+.1,2.4,0,.12,.16,.05,0x1f4a3a,metal);both(s=>words(f.sub(w/2+.05,0,0,s>0?0:2),title,0,2.42,-.035,.13,chalk,w-.16));f.b(-.55,2,0,.9,.24,.05,0x1f4a3a,metal);f.b(0,.9,0,.17,.05,.17,iron,metal)})
const planter=recipe('planter',false,(f,{seed=1}={})=>{f.b(0,0,0,1.5,.5,.8,0x9d978a);f.b(0,.46,0,1.56,.07,.86,0xb4ad9e);f.b(0,.5,0,1.36,.05,.66,0x4f3c2d,1);flowers(f,0,.55,0,1.3,.6,seed);f.b(0,.55,0,.3,.5,.3,0x47663a,leaf)})
const bollard=recipe('bollard',false,f=>{f.b(0,-.2,0,.16,1.05,.16,iron,metal);f.b(0,.85,0,.21,.07,.21,iron,metal);f.b(0,.92,0,.13,.08,.13,iron,metal);f.b(0,.62,0,.17,.06,.17,0xe9e6da,metal)})
const picnic=recipe('picnic table',false,f=>{for(let i=0;i<4;i++)f.b(0,.72,-.3+i*.2,1.8,.045,.18,tint(oak,i%2*6),wood);both(s=>{f.b(0,.43,s*.75,1.8,.05,.26,oak,wood);for(const z of [-.6,.6])f.b(s*.65,0,z*.6,.08,.74,.1,tint(oak,-14),wood);f.b(s*.65,.38,0,.07,.09,1.7,tint(oak,-14),wood)})})
const greenhouse=recipe('greenhouse',false,(f,{seed=1}={})=>{const w=1.95,d=2.6;f.b(0,-.12,d/2,w+.1,.24,d+.1,0x9a968b);both(s=>{f.b(s*w/2,.12,d/2,.02,1.45,d-.04,0xa9cdd4,pane);for(const z of [.02,d/2,d-.02])f.b(s*w/2,.12,z,.05,1.5,.05,0x4d7a5a,metal);for(let i=0;i<4;i++)f.b(s*(w/2-(i+.5)*w/8),1.62+i*.15,d/2,w/8+.02,.02,d,0xa9cdd4,pane);f.b(s*.55,.12,d/2,.6,.65,d-.3,oak,wood);for(let i=0;i<4;i++){f.b(s*.55,.77,.4+i*.6,.25,.2,.25,0xb0603a,brick);f.b(s*.55,.95,.4+i*.6,.3,.35,.3,tint(0x4f7a3c,i*5),leaf)}});f.b(0,2.2,d/2,.05,.05,d+.04,0x4d7a5a,metal);f.b(0,.12,d,w,1.9,.02,0xa9cdd4,pane)})
const fountain=recipe('fountain',false,f=>{for(let t=0;t<4;t++){const a=f.sub(0,0,0,t);a.b(0,-.1,-1.85,3.1,.7,.35,stone);a.b(1.55,-.1,-1.55,.7,.7,.7,tint(stone,-5));a.b(0,.58,-1.85,3.2,.08,.45,tint(stone,8))}f.b(0,.0,0,3.4,.38,3.4,0x5f97a6,pane);f.b(0,-.1,0,3.6,.14,3.6,0x7d8a86);f.b(0,.04,0,.7,1.1,.7,stone);f.b(0,1.14,0,1.7,.2,1.7,tint(stone,6));f.b(0,1.32,0,1.4,.03,1.4,0x7fb3c0,pane);f.b(0,1.34,0,.3,.7,.3,stone);f.b(0,2.04,0,.6,.14,.6,tint(stone,8));for(let t=0;t<4;t++)f.sub(0,0,0,t).b(0,.4,-.78,.12,.78,.06,0xbfe0e6,pane)})
const bandstand=recipe('bandstand',false,f=>{const g=0x2c5a4c;f.b(0,-.2,0,6.4,.75,4.6,0x9c5a45,brick);f.b(0,-.2,0,4.6,.75,6.4,0x9c5a45,brick);f.b(0,.55,0,6.6,.1,4.7,stone);f.b(0,.55,0,4.7,.1,6.6,stone);for(let t=0;t<4;t++){const a=f.sub(0,0,0,t);both(s=>{a.b(s*2.1,.65,-3,.12,2.7,.12,g,metal);a.b(s*2.1,3.15,-3,.4,.16,.2,g,metal)});a.b(0,3.3,-3.02,4.5,.18,.14,g,metal);if(t)repeat(4,.3,x=>a.b(x,.65,-3,.03,.85,.03,g,metal));if(t)a.b(0,1.5,-3,4.2,.05,.06,g,metal)}for(let i=0;i<3;i++)f.b(0,-.2,-3.4-i*.3,1.8,.6-i*.18,.32,stone)
 for(let i=0;i<6;i++){const a=7.4*(1-i/6),b=Math.max(.3,7.4*(1-(i+1)/6));slope(f,0,3.48+i*.3,0,a,.3,a*.74,b,b*.74,tint(0x567a6c,i%2*6),metal);slope(f,0,3.48+i*.3,0,a*.74,.3,a,b*.74,b,tint(0x567a6c,i%2*6),metal)}f.b(0,5.28,0,.1,.7,.1,brass,metal);f.b(0,3.2,0,.4,.1,.4,ember,lamp)})
const lych=recipe('lych gate',false,f=>{both(s=>{f.b(s*1.35,-.3,.0,.5,1.1,2.1,0xa9a08c);for(const z of [-.85,.85])f.b(s*1.35,.8,z,.16,1.6,.16,oak,wood);f.b(s*1.35,2.4,0,.18,.18,2.3,oak,wood)});for(const z of [-.85,.85])f.b(0,2.45,z,2.9,.18,.16,oak,wood);for(let i=0;i<6;i++)both(s=>f.b(s*(1.9-(i+.5)*.315),2.5+i*.23,0,.36,.25,3,tint(0x7a4a38,i%2*7),brick));f.b(0,3.85,0,.24,.12,3.05,0x6a3f30,brick);both(s=>{for(let i=0;i<5;i++)f.b(s*(.14+i*.22),.1,-.1,.05,1.05,.04,tint(oak,8),wood);f.b(s*.58,.35,-.06,1.08,.08,.04,oak,wood);f.b(s*.58,.95,-.06,1.08,.08,.04,oak,wood)})})
const notice=recipe('notice board',false,(f,{title='Parish News'}={})=>{both(s=>f.b(s*.7,-.3,.04,.1,2.3,.1,oak,wood));f.b(0,.85,.02,1.4,.95,.08,oak,wood);f.b(0,.92,-.03,1.26,.72,.02,0x3d5f4a,wood);for(let i=0;i<5;i++)f.b(-.45+.23*i,1+.16*(i%2),-.045,.19,.28+.06*(i%3),.01,[chalk,0xf1dc8a,0xe9e3d3,0xd9e4ea,0xf0c8b8][i],wood);words(f,title,0,1.7,-.03,.1,chalk,1.3);slope(f,0,1.95,0,1.7,.2,.4,1.7,.05,0x4d545b)})

export const town={
 petrolPump:O('Forecourt','Petrol pumps',pump,{title:'Shell'}),petrolCanopy:O('Forecourt','Forecourt canopy',canopy,{w:17,d:10,title:'Shell'},{range:{w:[8,30,.5],d:[6,16,.5]}}),priceSign:O('Forecourt','Price sign',totem,{title:'Shell'}),trolleys:O('Shop','Trolley shelter',trolleys),
 memorial:O('Square','War memorial',memorial),stall:O('Square','Market stall',stall),fountain:O('Square','Fountain',fountain),planter:O('Square','Planter',planter),bollard:O('Street','Bollard',bollard),
 streetName:O('Street','Street name',nameplate,{title:'High Street'}),signpost:O('Street','Signpost',finger,{title:'Church'}),notice:O('Street','Notice board',notice,{title:'Parish News'}),
 swings:O('Park','Swings',swings),slide:O('Park','Slide',slide),climbing:O('Park','Climbing frame',frame),picnic:O('Park','Picnic table',picnic),bandstand:O('Park','Bandstand',bandstand),
 washing:O('Garden','Washing line',washing),garage:O('Garden','Garage',garage,{c:0x9c5a45},{colour:true}),greenhouse:O('Garden','Greenhouse',greenhouse),flowerBed:O('Garden','Flower bed',(f,o)=>{f.b(0,-.05,0,2.4,.13,.7,0x5a4130,1);flowers(f,0,.06,0,2.2,.55,o.seed??1)}),lychGate:O('Church','Lych gate',lych)
}
