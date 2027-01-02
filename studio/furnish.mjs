// Furniture and room layouts. Every object stands on y 0, faces -z and has its
// back at +z, so a layout can put any of them against any wall.
import {outdoor} from './outdoors.mjs'
import {town} from './townthings.mjs'
import {person} from './people/looks.mjs'
import {railThings} from './trains.mjs'
import {coast} from './coastthings.mjs'
import {farm} from './farmthings.mjs'
import {fair} from './fairthings.mjs'
import {rideThings} from './rides.mjs'
import {parkSets} from './parksets.mjs'
import {city} from './citythings.mjs'
import {grounds} from './cityworks.mjs'
import {airside} from './airport.mjs'
import {platformThings} from './stations.mjs'
import {clutter} from './streetthings.mjs'
import {frontage} from './frontage.mjs'
import {park} from './parkthings.mjs'
import {shipThings} from './shipthings.mjs'
import {shopping,trades,shopWall} from './shopkit.mjs'
import {recipe,hash,draw,Frame} from './bell-frame.mjs'
import {recipes as bell,tint,accent,woven,glazed,plastered,enamel,satin,leather} from './bell-recipes.mjs'
const metal=4,pane=5,wood=6,lit=7,lamp=32775
const iron=0x25333b,brass=0xd5a456,steel=0x89969d,oak=0xb78252,walnut=0x613626,chalk=0xefe9d8,white=0xe7e7df,ink=0x18232a,ember=0xffdb99,glass=0x92bcce,slate=0x454d55
const both=fn=>{fn(-1);fn(1)}
const times=(n,fn)=>{for(let i=0;i<n;i++)fn(i,(i+.5)/n-.5)}
const item=(name,fn)=>recipe(name,true,fn)
const flip=fn=>(f,o)=>fn(f.sub(0,0,0,2),o)

const drawers=(f,w,h,d,rows,cols,c,y=.07)=>{
 for(let j=0;j<rows;j++)times(cols,(i,u)=>{
  const H=(h-y-.03)/rows,x=u*w
  f.b(x,y+j*H,-d/2-.011,w/cols-.02,H-.016,.022,tint(c,10),wood);f.b(x,y+j*H+H*.55,-d/2-.035,Math.min(.14,w/cols*.4),.018,.028,brass,metal)
 })}
const wardrobe=item('wardrobe',(f,{w=1.1,c=oak})=>{
 f.b(0,.08,0,w,1.86,.56,c,wood);f.b(0,0,.02,w-.06,.08,.48,tint(c,-30),wood);f.b(0,1.94,-.01,w+.06,.06,.62,tint(c,14),wood)
 times(2,(i,u)=>{f.b(u*w,.42,-.29,w/2-.012,1.5,.026,tint(c,8),wood);both(s=>f.b(u*w,1.2+s*.36,-.308,w/2-.16,.6,.014,tint(c,-6),wood));f.b(u*w+(i?-1:1)*(w/4-.05),1.05,-.325,.022,.2,.03,brass,metal)})
 drawers(f,w,.42,.56,1,2,c,.09)
})
const chest=item('chest of drawers',(f,{w=.95,c=oak,seed=0})=>{
 f.b(0,.07,0,w,.86,.46,c,wood);both(s=>f.b(s*(w/2-.05),0,0,.06,.07,.42,tint(c,-24),wood));f.b(0,.93,-.01,w+.05,.035,.51,tint(c,16),wood)
 drawers(f,w,.93,.46,4,1,c)
 f.b(w*.27,.965,.02,.12,.02,.12,brass,metal);f.b(w*.27,.985,.02,.03,.17,.03,brass,metal);f.b(w*.27,1.14,.02,.2,.15,.2,0xe3c99a|woven,wood)
 f.b(-w*.2,.965,.08,.24,.3,.03,walnut,wood);f.b(-w*.2,.985,.062,.19,.25,.012,accent(seed),wood)
})
const bedside=item('bedside table',(f,{c=walnut,seed=0})=>{
 both(s=>both(q=>f.b(s*.18,0,q*.15,.04,.5,.04,c,wood)));f.b(0,.26,0,.42,.22,.36,c,wood);f.b(0,.5,0,.46,.03,.4,tint(c,18),wood);drawers(f,.42,.5,.36,1,1,c,.27)
 f.b(0,.08,0,.38,.02,.32,c,wood);f.b(.04,.1,0,.2,.035,.15,accent(seed),wood);f.b(.03,.135,.01,.18,.03,.14,accent(seed+1),wood)
 f.b(.07,.53,.04,.12,.018,.12,brass,metal);f.b(.07,.548,.04,.025,.2,.025,brass,metal);f.b(.07,.72,.04,.2,.02,.2,ember,lamp);f.b(.07,.74,.04,.22,.15,.22,0xe0b377|woven,wood)
 f.b(-.12,.53,-.05,.07,.1,.07,glass,pane)
})
const bed=item('bed',(f,{w=1.45,seed=0})=>{
 const c=accent(seed+3)
 both(s=>both(q=>f.b(s*(w/2-.05),0,q*.92,.07,.2,.07,walnut,wood)))
 f.b(0,.16,0,w,.14,1.98,walnut,wood);f.b(0,.3,0,w-.04,.2,1.94,white|woven);f.b(0,.42,-.28,w+.07,.14,1.42,c|woven,wood);f.b(0,.56,.32,w+.05,.035,.28,chalk|woven,wood)
 f.b(0,.563,-.72,w+.09,.03,.46,tint(c,-30)|woven,wood);times(5,(i,u)=>f.b(u*w*.95,.594,-.72,.05,.006,.45,tint(c,40)|woven,wood))
 times(w>1.2?2:1,(i,u)=>{f.b(u*w*.96,.5,.72,w>1.2?w/2-.1:w-.16,.13,.4,chalk|woven,wood);f.b(u*w*.96,.6,.63,w>1.2?w/2-.2:w-.3,.12,.24,tint(c,22)|woven,wood)})
 f.b(0,.2,1.02,w+.06,.86,.05,walnut,wood);times(3,(i,u)=>f.b(u*w,.55,.99,w/3-.07,.42,.02,tint(walnut,16),wood));f.b(0,1.06,1.02,w+.12,.05,.08,tint(walnut,20),wood);f.b(0,.16,-1.01,w+.04,.34,.04,walnut,wood)
})
const tv=item('television',(f,{w=1.5,c=oak})=>{
 f.b(0,.06,0,w,.42,.4,c,wood);both(s=>f.b(s*w*.4,0,0,.06,.06,.34,ink,wood));f.b(0,.48,0,w+.04,.03,.43,tint(c,16),wood)
 f.b(0,.12,-.2,.52,.3,.03,ink,wood);f.b(0,.16,-.215,.44,.06,.05,iron,metal);f.b(.16,.18,-.243,.02,.012,.01,0x7de39a,lit);f.b(0,.3,-.21,.36,.05,.06,slate,metal)
 both(s=>{f.b(s*w*.34,.1,-.205,w*.3,.34,.022,tint(c,10),wood);f.b(s*w*.22,.24,-.225,.02,.08,.02,brass,metal)})
 f.b(0,.51,.03,.36,.02,.2,ink,metal);f.b(0,.53,.06,.09,.07,.05,ink,metal);f.b(0,.59,.05,1.14,.66,.045,ink,metal);f.b(0,.615,.024,1.09,.61,.012,0x385375,23)
 both(s=>f.b(s*(w*.5-.13),.51,.04,.13,.24,.15,ink,wood))
})
const coffee=item('coffee table',(f,{c=walnut,seed=0})=>{
 both(s=>both(q=>f.b(s*.5,0,q*.24,.055,.36,.055,c,wood)));f.b(0,.12,0,1,.025,.5,c,wood);f.b(0,.36,0,1.16,.045,.62,tint(c,14),wood)
 f.b(-.25,.405,.05,.3,.03,.22,accent(seed),wood);f.b(-.24,.435,.04,.26,.022,.19,accent(seed+4),wood);bell.mug(f.sub(.22,.405,-.12),0x5897a0);f.b(.3,.405,.12,.15,.022,.05,ink,wood)
 f.b(0,.145,0,.34,.05,.26,accent(seed+7),wood)
})
const dining=item('dining table',(f,{seats=4,c=oak})=>{
 const n=seats/2,w=n*.66+.2
 both(s=>both(q=>f.b(s*(w/2-.07),0,q*.34,.075,.7,.075,c,wood)));both(s=>f.b(0,.6,s*.35,w-.16,.09,.03,tint(c,-12),wood));f.b(0,.7,0,w,.045,.86,tint(c,10),wood)
 f.b(0,.745,0,w-.1,.006,.3,0x9b4a3f,wood)
 times(n,(i,u)=>both(s=>{const x=u*(w-.2);bell.seat(f.sub(x,0,s*.62,s<0?0:2),tint(c,-20));f.b(x,.745,s*.27,.25,.014,.24,white);f.b(x,.759,s*.27,.17,.012,.16,tint(white,-14));both(q=>f.b(x+q*.16,.745,s*.27,.016,.01,.18,steel,metal));f.b(x+.2,.745,s*.12,.06,.12,.06,glass,pane)}))
 bell.pot(f.sub(0,.751,0),.17,0x2f5e63,3)
})
const counter=item('kitchen units',(f,{w=2.4,c=0x4b6b62,seed=0})=>{
 const n=Math.max(3,Math.round(w/.6)),u=w/n,top=0xd9cfbb
 f.b(0,0,.03,w,.1,.5,ink,wood);f.b(0,.1,0,w,.76,.56,c,wood);f.b(0,.86,-.015,w+.01,.045,.63,top)
 const sink=n>>1
 times(n,(i,q)=>{const x=q*w
  if(i===0){f.b(x,.14,-.295,u-.03,.62,.035,ink,metal);f.b(x,.24,-.318,u-.14,.38,.012,0x2c3b41,pane);f.b(x,.69,-.33,u-.12,.02,.03,steel,metal);times(4,(k,r)=>f.b(x+r*(u-.12),.79,-.305,.04,.04,.04,steel,metal));f.b(x,.905,-.02,u-.06,.014,.5,ink,metal);both(a=>both(b=>{f.b(x+a*u*.22,.919,-.02+b*.13,.17,.012,.17,iron,metal);f.b(x+a*u*.22,.931,-.02+b*.13,.05,.008,.05,steel,metal)}))
   f.b(x+u*.2,.939,.11,.17,.1,.17,0xb1462f,metal);f.b(x+u*.2,1.039,.11,.18,.015,.18,0xc65b41,metal);f.b(x+u*.2,1.054,.11,.035,.03,.035,ink,wood)}
  else if(i===1&&n>3)drawers(f.sub(x,0,0),u,.86,.56,4,1,c,.12)
  else{f.b(x,.12,-.291,u-.014,.7,.022,tint(c,12),wood);f.b(x,.2,-.305,u-.14,.54,.012,tint(c,-6),wood);f.b(x+u*.36,.62,-.32,.02,.13,.028,brass,metal)}
  if(i===sink){f.b(x,.906,-.02,u-.05,.012,.44,steel,metal);f.b(x,.91,-.02,u-.16,.012,.33,slate,metal);f.b(x,.918,.18,.04,.24,.04,steel,metal);f.b(x,1.14,.09,.035,.035,.2,steel,metal);f.b(x,1.09,.0,.03,.06,.03,steel,metal)}
  // Wall cupboards, with an extractor over the hob and open shelves at the sink.
  if(i===0){f.b(x,1.55,.1,u-.04,.08,.42,steel,metal);f.b(x,1.63,.18,.24,.62,.24,steel,metal);f.b(x,1.535,.04,.2,.016,.12,ember,lamp);f.b(x,1.38,.27,u*.6,.3,.026,steel,metal)}
  else if(i===sink){for(let k=0;k<2;k++){f.b(x,1.48+k*.34,.17,u-.02,.028,.24,oak,wood);times(4,(m,r)=>k?f.b(x+r*(u-.1),1.848,.17,.09,.12+.03*(m%3),.1,accent(seed+m),wood):bell.mug(f.sub(x+r*(u-.12),1.508,.16),accent(seed+m*3)))}}
  else{f.b(x,1.42,.12,u-.008,.72,.33,c,wood);f.b(x,1.435,-.056,u-.02,.69,.022,tint(c,12),wood);f.b(x,1.5,-.07,u-.15,.55,.012,tint(c,-6),wood);f.b(x+u*.36,1.5,-.085,.02,.13,.028,brass,metal)}
 })
 // Metro tiles between the worktop and cupboards.
 for(let k=0;k<4;k++){const m=Math.max(4,Math.round(w/.3));times(m,(i,q)=>f.b(q*w,.91+k*.125,.272,w/m-.006,k===3?.135:.119,.016,tint(0xe6e1d2,((i*7+k*3)%4)*3-6)|enamel))}
 const x=w/2-.2;f.b(x,.905,.08,.16,.2,.16,0xc9462f,metal);f.b(x-.1,.99,.08,.06,.025,.04,ink,wood);f.b(x,1.105,.08,.1,.025,.1,ink,wood)
 f.b(x-.34,.905,.1,.26,.17,.17,steel,metal);both(s=>f.b(x-.34+s*.05,1.075,.1,.03,.014,.13,ink,wood))
})
const fridge=item('fridge freezer',(f,{c=white,seed=0})=>{
 f.b(0,.03,0,.6,1.78,.6,c,metal);f.b(0,0,.02,.54,.03,.5,ink,metal);f.b(0,.06,-.315,.59,.6,.03,tint(c,6),metal);f.b(0,.68,-.315,.59,1.11,.03,tint(c,6),metal);both(s=>f.b(-.24,.68+s*.3,-.345,.025,.3,.035,steel,metal))
 times(5,(i,u)=>f.b(u*.34+.05,1.2+.11*(i*3%4),-.334,.075,.08,.01,accent(seed+i),wood));f.b(.1,1.05,-.334,.15,.12,.008,chalk,wood)
 f.b(.08,1.81,.05,.32,.14,.24,oak,wood)
})
const washer=item('washing machine',(f)=>{
 f.b(0,0,0,.6,.85,.56,white,metal);f.b(0,.7,-.285,.59,.13,.02,tint(white,-10),metal);for(let i=0;i<7;i++){const t=(i+.5)/7*2-1,q=Math.sqrt(1-t*t);f.b(0,.38+t*.19-.027,-.29,q*.4,.056,.03,steel,metal);f.b(0,.38+t*.14-.02,-.307,q*.28,.042,.02,0x31434d,pane)}
 f.b(.2,.74,-.3,.07,.07,.03,steel,metal);f.b(-.18,.74,-.297,.17,.06,.012,ink,lit);f.b(.02,.85,.0,.62,.03,.58,oak,wood);f.b(-.1,.88,.08,.3,.2,.26,0xd8c49b,wood);f.b(-.1,1.06,.08,.26,.05,.22,0x7d95a0,wood)
})
const bath=item('bath',(f)=>{
 f.b(0,0,0,1.7,.07,.7,white|enamel);both(s=>{f.b(0,.07,s*.325,1.7,.47,.05,white|enamel);f.b(s*.82,.07,0,.06,.47,.6,white|enamel)});f.b(0,.04,-.36,1.68,.46,.02,0xd9d5c9,wood);f.b(0,.07,0,1.58,.03,.6,tint(white,-8)|enamel);f.b(0,.3,0,1.58,.015,.6,0x9cc3cd,pane)
 both(s=>{f.b(.82,.54,s*.09,.05,.09,.04,steel,metal);f.b(.82,.63,s*.09,.07,.02,.07,steel,metal)});f.b(.82,.54,0,.05,.09,.05,steel,metal);f.b(.74,.6,0,.17,.03,.05,steel,metal)
 f.b(.82,.54,.3,.03,1.45,.03,steel,metal);f.b(.7,1.98,.3,.26,.03,.03,steel,metal);f.b(.6,1.94,.3,.17,.03,.17,steel,metal)
 f.b(.35,.54,-.33,.9,1.45,.014,0xb5d2d8,pane);f.b(-.09,.54,-.33,.03,1.45,.03,steel,metal)
 for(let k=0;k<9;k++)times(6,(i,u)=>f.b(u*1.7,.56+k*.16,.355,.278,.154,.012,tint(k===6?0x3b7280:0xe3e6df,((i*5+k*3)%4)*3-5)|enamel))
 times(3,(i,u)=>f.b(-.6+i*.09,.54,.32,.055,.16+.02*i,.05,accent(i+4),wood))
})
const toilet=item('toilet',(f)=>{
 f.b(0,0,.02,.24,.36,.4,white|enamel);f.b(0,.2,-.1,.36,.2,.46,white|enamel);f.b(0,.4,-.1,.38,.025,.48,tint(white,-14),wood);f.b(0,.425,-.09,.36,.022,.44,tint(white,8),wood);f.b(0,.4,.24,.42,.38,.18,white|enamel);f.b(0,.78,.24,.45,.03,.21,tint(white,6)|enamel);f.b(0,.81,.24,.05,.014,.05,steel,metal)
 f.b(.36,0,.3,.11,.02,.08,steel,metal);f.b(.36,.02,.3,.025,.6,.025,steel,metal);f.b(.36,.62,.27,.03,.03,.12,steel,metal);f.b(.36,.57,.2,.11,.1,.1,chalk,wood)
})
const basin=item('basin',(f)=>{
 f.b(0,0,.06,.62,.72,.38,0x41636b,wood);both(s=>{f.b(s*.155,.06,-.142,.29,.62,.022,tint(0x41636b,14),wood);f.b(s*.04,.42,-.165,.018,.12,.025,brass,metal)});f.b(0,.72,.03,.68,.1,.46,white|enamel);f.b(0,.821,.0,.46,.008,.28,tint(white,-16)|enamel);f.b(0,.82,.2,.04,.13,.04,steel,metal);f.b(0,.94,.13,.035,.03,.17,steel,metal)
 f.b(0,.8,.247,.56,.41,.016,0xdfe5e0|glazed);f.b(0,1.2,.24,.62,.76,.03,brass,metal);f.b(0,1.225,.222,.57,.71,.012,0xbfd5d6,metal);f.b(0,1.955,.21,.42,.07,.08,ember,lamp);f.b(-.27,.82,.16,.07,.1,.07,0x6f9aa0);both(s=>f.b(-.27+s*.013,.92,.16,.012,.07,.012,accent(s+3),wood))
})
const radiator=item('radiator',(f,{w=1})=>{
 f.b(0,.15,.01,w,.52,.025,white,metal);times(Math.round(w/.075),(i,u)=>f.b(u*w,.17,-.018,.045,.48,.035,chalk,metal));both(s=>{f.b(s*(w/2-.03),0,0,.02,.17,.02,steel,metal);f.b(s*(w/2-.03),.1,0,.045,.05,.045,white,metal)});f.b(0,.67,0,w+.02,.02,.09,white,metal)
})
const hooks=item('coat hooks',(f,{seed=0})=>{
 f.b(0,1.6,.0,1,.12,.03,oak,wood);times(5,(i,u)=>{f.b(u*.94,1.61,-.04,.025,.06,.06,brass,metal);if(i%5!==2)f.b(u*.94,.85+.1*(i%2),-.07,.19,.76-.1*(i%2),.12,accent(seed+i*3)|woven,wood)})
})
const shoes=item('shoe rack',(f,{seed=0})=>{both(s=>f.b(s*.4,0,0,.03,.46,.3,oak,wood));for(let k=0;k<2;k++){f.b(0,.1+k*.2,0,.8,.02,.28,oak,wood);times(4,(i,u)=>{both(s=>{f.b(u*.76+s*.04,.12+k*.2,-.01,.065,.06,.24,accent(seed+i+k*5),wood)})})}f.b(0,.44,0,.84,.03,.32,tint(oak,14),wood)})
const mirror=item('mirror',(f)=>{f.b(0,1.15,0,.6,.85,.03,brass,metal);f.b(0,1.19,-.018,.52,.77,.012,0xc6d8da,metal)})
const clock=item('wall clock',(f)=>{for(let i=0;i<7;i++){const t=(i+.5)/7*2-1,q=Math.sqrt(1-t*t);f.b(0,1.9+t*.15-.022,0,q*.32,.044,.03,ink,wood);f.b(0,1.9+t*.13-.019,-.017,q*.27,.038,.012,cream(),wood)}f.b(0,1.9,-.027,.012,.1,.008,ink,wood);f.b(.03,1.895,-.027,.07,.012,.008,ink,wood)})
function cream(){return 0xfff0ce}
const picture=item('picture',(f,{w=.8,h=.6,seed=0})=>{
 const c=accent(seed)
 f.b(0,1.45,0,w,h,.026,[walnut,ink,brass][seed%3],wood);f.b(0,1.485,-.016,w-.07,h-.07,.01,chalk,wood);f.b(0,1.45+h*.18,-.025,w*.74,h*.64,.01,tint(c,40),wood)
 times(6,(i,u)=>f.b(u*w*.74,1.45+h*.18,-.034,w*.74/6,h*(.12+.07*(hash(seed+i)%5)),.01,tint(c,i*7-20),wood));f.b(w*.2,1.45+h*.6,-.035,h*.12,h*.12,.01,cream(),wood)
})
const shelf=item('wall shelf',(f,{w=.9,seed=0})=>{f.b(0,1.45,-.03,w,.03,.22,oak,wood);both(s=>f.b(s*w*.36,1.36,.03,.025,.09,.1,iron,metal));bell.books(f.sub(-w*.14,1.48,-.02),7,.05,seed);bell.pot(f.sub(w*.36,1.48,-.03),.13,0x2f5e63,seed|1)})
const cot=item('cot',(f,{seed=0})=>{both(s=>both(q=>f.b(s*.62,0,q*.33,.05,.95,.05,chalk,wood)));f.b(0,.3,0,1.2,.05,.62,chalk,wood);f.b(0,.35,0,1.16,.1,.6,white|woven,wood);f.b(.1,.45,0,.86,.05,.6,accent(seed)|woven,wood);both(s=>{f.b(0,.88,s*.33,1.2,.04,.04,chalk,wood);times(11,(i,u)=>f.b(u*1.2,.34,s*.33,.02,.55,.02,chalk,wood))});both(s=>f.b(s*.62,.35,0,.03,.56,.62,tint(chalk,-10),wood));f.b(-.42,.45,.1,.14,.15,.12,0xb98a5c,wood);f.b(-.42,.6,.1,.11,.1,.1,0xc79a69,wood)})
const toys=item('toy box',(f,{seed=0})=>{f.b(0,0,0,.72,.36,.4,0x4f8791,wood);f.b(0,.36,.17,.74,.3,.04,tint(0x4f8791,16),wood);times(5,(i,u)=>f.b(u*.6,.34,-.03+.05*(i%2),.12,.12+.04*(i%3),.14,accent(seed+i*2),wood));times(4,(i)=>f.b(-.2+i*.13,0,-.42-.07*(i%2),.1,.1,.1,accent(seed+i),wood))})
const lampstand=item('floor lamp',(f,{seed=0})=>bell.standardLamp(f,[0xc79751,0x7f3f36,0x3e6557][seed%3]))
const piano=item('piano',(f)=>{f.b(0,0,.1,1.46,1.22,.36,0x3b2520,wood);f.b(0,1.22,.09,1.52,.04,.42,tint(0x3b2520,20),wood);f.b(0,.62,-.17,1.46,.1,.3,0x3b2520,wood);both(s=>f.b(s*.68,0,-.26,.08,.62,.08,0x3b2520,wood));times(24,(i,u)=>{f.b(u*1.3,.72,-.2,.05,.02,.2,white,wood);if(i%7%3!==2)f.b(u*1.3+.027,.74,-.16,.024,.018,.12,ink,wood)});f.b(0,.9,-.1,.5,.32,.02,cream(),wood);bell.seat(f.sub(0,0,-.72),walnut,false);both(s=>{f.b(s*.62,.86,-.1,.05,.03,.12,brass,metal);f.b(s*.62,.89,-.14,.03,.12,.03,cream(),wood)})})
const filing=item('filing cabinet',(f,{seed=0})=>{f.b(0,0,0,.48,1.32,.6,slate,metal);for(let k=0;k<4;k++){f.b(0,.04+k*.32,-.31,.45,.3,.025,tint(slate,14),metal);f.b(0,.2+k*.32,-.335,.15,.025,.03,steel,metal);f.b(0,.26+k*.32,-.326,.12,.045,.008,chalk,wood)}f.b(-.05,1.32,.03,.32,.2,.24,accent(seed),wood);bell.pot(f.sub(.14,1.32,-.12),.14,0x9c5934,seed|1)})
const workstation=item('office desk',(f,{seed=0})=>bell.desk(f,seed))
const cooler=item('water cooler',(f)=>{f.b(0,0,0,.34,.98,.34,white,metal);f.b(0,.62,-.18,.24,.2,.03,steel,metal);both(s=>f.b(s*.06,.74,-.2,.03,.05,.05,s<0?0x3c72b4:0xb8413a,wood));f.b(0,.98,0,.26,.36,.26,0x648db7,pane);f.b(0,1.34,0,.2,.04,.2,0x5d87b0,wood)})
const board=item('whiteboard',(f,{seed=0})=>{f.b(0,.95,0,1.8,1.05,.03,steel,metal);f.b(0,.98,-.018,1.73,.98,.01,chalk,wood);times(5,(i,u)=>f.b(-.3,1.1+i*.14,-.026,.5+.12*(hash(seed+i)%4),.018,.006,[0x2f5fa0,0xa83c33,ink][i%3],wood));times(4,(i,u)=>f.b(.45+i*.12,1.15,-.026,.07,.15+.1*(i%3),.006,accent(seed+i),wood));f.b(0,.93,-.05,.8,.02,.08,steel,metal)})
const meeting=item('meeting table',(f)=>{f.b(0,0,0,.7,.04,.5,ink,metal);f.b(0,.04,0,.12,.66,.3,steel,metal);f.b(0,.7,0,2.3,.05,1.05,0x9a7450,wood);times(3,(i,u)=>both(s=>{bell.seat(f.sub(u*2.1,0,s*.76,s<0?0:2),slate);f.b(u*2.1,.75,s*.3,.21,.012,.29,chalk,wood);f.b(u*2.1+.15,.75,s*.3,.014,.012,.14,ink,wood)}));f.b(0,.75,0,.2,.06,.2,ink,metal)})
const stools=item('bar stool',(f)=>bell.seat(f,0x90302e,false,.76))
const units=item('sideboard',(f,{w=1.5,c=walnut,seed=0})=>{f.b(0,.12,0,w,.66,.42,c,wood);both(s=>both(q=>f.b(s*(w/2-.08),0,q*.15,.045,.12,.045,tint(c,-20),wood)));f.b(0,.78,0,w+.04,.03,.46,tint(c,18),wood);times(3,(i,u)=>{if(i===1)drawers(f.sub(0,0,0),w/3,.78,.42,3,1,c,.15);else{f.b(u*w,.15,-.22,w/3-.02,.6,.02,tint(c,10),wood);f.b(u*w+(i?-1:1)*w*.12,.42,-.24,.018,.1,.025,brass,metal)}});bell.radio(f.sub(-w*.27,.81,.02));bell.pot(f.sub(w*.32,.81,.02),.2,0x2f5e63,seed|1);f.b(.02,.81,.08,.2,.26,.02,brass,metal);f.b(.02,.825,.066,.16,.22,.01,accent(seed),wood)})

// place: wall, corner, hang (on a wall above other things), centre, or face.
// ---- The Del Boy flats: a home bar, a period set and this week's stock ----
const bar=item('cocktail bar',(f,{w=1.7,seed=1})=>{
 // Buttoned leatherette front with a brass foot rail. Bottles stand on the back shelf.
 const red=0x7e302b|leather,z=-.42
 f.b(0,0,z,w,.98,.34,walnut|satin,wood);times(Math.round(w/.34),(i,u)=>{f.b(u*w,.14,z-.18,w/Math.round(w/.34)-.03,.74,.03,red,wood);for(const y of [.36,.62])f.b(u*w,y,z-.2,.03,.03,.014,brass,metal)})
 f.b(0,.98,z-.03,w+.12,.05,.48,0x3a211a|satin,wood);f.b(0,1.03,z-.255,w+.12,.014,.03,brass,metal);both(s=>f.b(s*(w/2-.12),0,z-.27,.03,.17,.03,brass,metal));f.b(0,.17,z-.27,w-.1,.03,.03,brass,metal)
 const B=f.sub(0,0,.12);B.b(0,0,0,w,.7,.24,walnut|satin,wood);both(s=>B.b(s*(w/2-.03),.7,.02,.06,1.18,.2,walnut|satin,wood));B.b(0,.7,.105,w-.12,1.18,.03,0xa9c4c8,metal)
 for(const y of [.7,1.12,1.5])if(y>.7)B.b(0,y-.03,.02,w-.12,.03,.17,walnut|satin,wood)
 B.b(0,1.88,.0,w+.04,.09,.26,0x3a211a|satin,wood);B.b(0,1.86,-.03,w-.2,.02,.08,ember,lit)
 const n=Math.floor((w-.24)/.134);bell.bottles(B.sub(0,.7,0),n,seed);bell.bottles(B.sub(0,1.12,0),n,seed+7);bell.bottles(B.sub(0,1.5,0),n,seed+19)
 // A pineapple ice bucket, soda syphon and three glasses.
 const T=f.sub(0,1.03,z);T.b(-w*.3,0,0,.15,.17,.15,0xc99a2e,wood);T.b(-w*.3,.17,0,.11,.05,.11,0xa67c22,wood);for(let i=0;i<3;i++)T.b(-w*.3+(i-1)*.03,.22,0,.022,.12+.03*(i%2),.022,0x4f7a3a,wood)
 T.b(w*.1,0,.05,.085,.2,.085,0x7fa3b0,pane);T.b(w*.1,.2,.05,.04,.07,.04,steel,metal);T.b(w*.1,.24,0,.025,.025,.09,steel,metal)
 for(let i=0;i<3;i++){T.b(w*.24+i*.09,0,-.06,.05,.012,.05,glass,pane);T.b(w*.24+i*.09,.012,-.06,.014,.07,.014,glass,pane);T.b(w*.24+i*.09,.082,-.06,.06,.05,.06,glass,pane)}
})
const retroTv=item('retro television',(f,{seed=1})=>{
 both(s=>both(q=>f.b(s*.36,0,q*.13,.04,.26,.04,walnut,wood)));f.b(0,.26,0,.92,.05,.42,walnut|satin,wood)
 f.b(0,.31,.01,.8,.56,.4,0x71452b|satin,wood);f.b(-.09,.36,-.2,.56,.46,.024,ink,wood);f.b(-.09,.385,-.216,.5,.41,.012,0x4f6b74,pane)
 f.b(.29,.35,-.198,.16,.48,.012,0xbcae8f,metal);for(const y of [.68,.56])f.b(.29,y,-.218,.07,.07,.03,brass,metal);for(let i=0;i<5;i++)f.b(.29,.39+i*.025,-.208,.11,.012,.012,ink,metal)
 f.b(0,.87,.02,.16,.035,.12,ink,wood);both(s=>slope3(f,s))
 f.b(-.28,.87,.04,.14,.02,.14,chalk,wood);f.b(-.28,.89,.04,.05,.13,.05,0xb5653b,wood)
})
const slope3=(f,s)=>{for(let i=0;i<7;i++)f.b(s*(.03+i*.032),.9+i*.052,.02,.034,.062,.012,steel,metal)}
const crates=item("this week's stock",(f,{seed=1})=>{
 // Brown boxes with tape and labels, stacked as they came out of the van.
 const box=(x,y,z,w,h,d,k)=>{const c=[0xb08a5c,0xa57f52,0xbb9668][k%3];f.b(x,y,z,w,h,d,c|plastered,wood);f.b(x,y+h,z,.07,.006,d,0xd8c79c|satin,wood);f.b(x,y+h*.35,z-d/2-.004,w*.5,h*.34,.008,[0xe9e3d3,0xc9342f,0x2f5f8f][k%3]|satin,wood);f.b(x,y+h*.45,z-d/2-.0095,w*.36,.03,.005,ink,wood)}
 box(-.24,0,0,.46,.4,.44,seed);box(.25,0,.02,.44,.34,.42,seed+1);box(-.2,.4+.006,.02,.42,.36,.4,seed+2);box(.25,.34+.006,.02,.38,.3,.36,seed);box(-.21,.766+.006,.02,.34,.28,.32,seed+1)
})
const beacon=recipe('beacon',true,f=>{
 f.b(0,0,0,.227,.31,.229,0x18232a,4);for(let j=0;j<7;j++)f.b(0,.31+j*.313,0,.106,.313,.107,j%2?0xefe9d8:0x18232a,4)
 f.b(0,2.501,0,.207,.082,.212,0x18232a,4);f.b(0,2.583,0,.3,.17,.3,0xffb737,32775);f.b(0,2.753,0,.2,.08,.2,0xffb737,7)
})
const O=(group,label,fn,o={},place='wall',x={})=>({group,label,draw:fn,options:o,place,...x})
export const objects={
 sofa:O('Living','Sofa',flip((f,o)=>bell.sofa(f,o.seats??3,o.c??accent((o.seed??0)+11))),{seats:3},'wall',{front:.7,range:{seats:[2,4,1]}}),
 armchair:O('Living','Armchair',flip((f,o)=>bell.sofa(f,1,o.c??accent((o.seed??0)+4))),{},'corner'),
 coffee:O('Living','Coffee table',coffee,{},'face'),
 bar:O('Living','Cocktail bar',bar,{w:1.7},'wall',{front:.6,range:{w:[1.2,2.4,.1]}}),retroTv:O('Living','Retro television',retroTv,{},'wall',{front:.6}),crates:O('Living','Stack of boxes',crates,{},'corner',{front:.2}),
 tv:O('Living','Television unit',tv,{w:1.5},'wall',{range:{w:[1.2,2.4,.1]}}),
 fireplace:O('Living','Fireplace',(f,o)=>bell.mantel(f,o.c??0x426a62),{},'wall',{front:.8}),
 bookcase:O('Living','Bookcase',(f,o)=>bell.bookcase(f,o.w??1,o.seed??1,o.levels??5),{w:1,levels:5},'wall',{range:{w:[.6,3,.1],levels:[2,6,1]}}),
 piano:O('Living','Upright piano',piano,{},'wall',{front:.95}),
 sideboard:O('Living','Sideboard',units,{w:1.5},'wall',{range:{w:[1,2.4,.1]}}),
 lamp:O('Living','Standard lamp',lampstand,{},'corner',{front:0}),
 plant:O('Living','House plant',(f,o)=>bell.pot(f,o.size??.42,o.c??0x9c5934,o.seed??1),{size:.42},'corner',{front:0,range:{size:[.15,.8,.05]}}),
 dining:O('Dining','Dining table and chairs',dining,{seats:4},'centre',{range:{seats:[2,8,2]}}),
 cafe:O('Dining','Cafe table for two',(f,o)=>bell.table(f,o.c??0xb78252),{},'centre'),
 bed:O('Bedroom','Bed',bed,{w:1.45},'wall',{front:.4,range:{w:[.9,1.8,.05]}}),
 bedside:O('Bedroom','Bedside table and lamp',bedside,{},'beside',{front:0}),
 wardrobe:O('Bedroom','Wardrobe',wardrobe,{w:1.1},'wall',{range:{w:[.8,2,.1]}}),
 chest:O('Bedroom','Chest of drawers',chest,{w:.95},'wall',{range:{w:[.6,1.4,.05]}}),
 cot:O('Bedroom','Cot',cot,{}),toys:O('Bedroom','Toy box',toys,{},'corner',{front:.3}),
 desk:O('Office','Desk with computer and chair',workstation,{},'wall',{front:.25}),
 units:O('Kitchen','Fitted kitchen',counter,{w:2.4},'wall',{front:.8,range:{w:[1.8,4.8,.1]}}),
 fridge:O('Kitchen','Fridge freezer',fridge,{},'corner'),washer:O('Kitchen','Washing machine',washer,{},'wall'),
 bath:O('Bathroom','Bath with shower',bath,{},'corner',{front:.05}),toilet:O('Bathroom','Toilet',toilet,{},'wall',{front:.5}),basin:O('Bathroom','Basin, cabinet and mirror',basin,{},'wall',{front:.42}),
 filing:O('Office','Filing cabinet',filing,{},'wall',{front:.4}),cooler:O('Office','Water cooler',cooler,{},'corner',{front:.3}),meeting:O('Office','Meeting table',meeting,{},'centre'),whiteboard:O('Office','Whiteboard',board,{},'hang'),
 hooks:O('Hall','Coat hooks',hooks,{},'hang'),shoes:O('Hall','Shoe rack',shoes,{},'wall',{front:.3}),mirror:O('Hall','Mirror',mirror,{},'hang'),
 radiator:O('Fittings','Radiator',radiator,{w:1},'window',{front:.1,range:{w:[.5,2,.1]}}),picture:O('Fittings','Framed picture',picture,{w:.8,h:.6},'hang',{range:{w:[.3,1.8,.1],h:[.3,1.2,.1]}}),
 clock:O('Fittings','Wall clock',clock,{},'hang'),shelf:O('Fittings','Wall shelf',shelf,{w:.9},'hang',{range:{w:[.5,1.6,.1]}}),
 till:O('Shop','Shop counter and till',(f,o)=>bell.till(f,o.w??2,o.c??0x20534e),{w:2},'centre',{range:{w:[1.4,4.5,.1]}}),
 shelves:O('Shop','Stocked shelves',(f,o)=>bell.provisions(f,o.seed??1,false,o.wide??9,o.levels??4),{wide:9,levels:4},'wall',{range:{wide:[4,14,1],levels:[2,5,1]}}),
 pharmacy:O('Shop','Pharmacy shelves',(f,o)=>bell.provisions(f,o.seed??1,true,o.wide??9,o.levels??4),{wide:9,levels:4},'wall',{range:{wide:[4,14,1],levels:[2,5,1]}}),
 stool:O('Shop','Bar stool',stools,{},'centre',{front:0}),
 phonebox:O('Street','Telephone box',f=>bell.phone(f),{},'centre'),postbox:O('Street','Post box',f=>bell.postBox(f),{},'centre'),
 bench:O('Street','Street bench',f=>bell.bench(f),{},'centre'),lantern:O('Street','Street lantern',f=>bell.lantern(f),{},'centre'),
 bins:O('Street','Wheelie bin',(f,o)=>bell.refuse(f,true,o.c??0x365444),{},'centre'),cycles:O('Street','Cycle stand',f=>bell.cycles(f),{},'centre'),
 shelter:O('Street','Bus shelter',f=>bell.shelter(f),{},'centre'),beacon:O('Street','Belisha beacon',beacon,{},'centre'),litter:O('Street','Litter bin',f=>bell.refuse(f,false,0),{},'centre'),tree:O('Street','Street tree',(f,o)=>bell.tree(f,o.seed??1,1),{},'centre')
}
Object.assign(objects,{person},railThings,outdoor,town,coast,farm,fair,city,grounds,airside,platformThings,clutter,park,shopping,frontage,shipThings,rideThings,parkSets)
const sizes=new Map()
export function extent(key,o={}){
 const def=objects[key];if(!def)throw Error('Unknown object '+key)
 const id=key+JSON.stringify({...o,seed:0,c:0,ink:0})
 if(!sizes.has(id)){
  const lo=[1e9,1e9,1e9],hi=[-1e9,-1e9,-1e9]
  for(const b of draw(f=>def.draw(f,{...def.options,...o})))for(let i=0;i<3;i++){lo[i]=Math.min(lo[i],b.p[i]-b.s[i]/2);hi[i]=Math.max(hi[i],b.p[i]+b.s[i]/2)}
  // Convert depth back to frontage space, where +z is the back.
  sizes.set(id,{x:[lo[0],hi[0]],y:[lo[1],hi[1]],z:[-hi[2],-lo[2]],w:hi[0]-lo[0],d:hi[2]-lo[2],h:hi[1]})
 }
 return sizes.get(id)
}

const R=(key,o,x={})=>({key,o,...x})
export const rooms={
 'Living room':{floor:0x9a7048,wall:0xd8d2c0,rug:true,list:[R('sofa',{seats:3}),R('tv',{},{opposite:0}),R('coffee',{},{face:0}),R('fireplace',{},{min:16}),R('armchair'),R('bookcase',{w:1.2}),R('lamp'),R('sideboard',{},{min:17}),R('plant'),R('armchair',{},{min:20}),R('picture',{w:1.1,h:.7}),R('radiator'),R('picture',{w:.6,h:.7}),R('clock'),R('piano',{},{min:22}),R('shelf')]},
 'Retro lounge':{floor:0x8a5f3c,wall:0xb98a4e,paper:[0xa65f34,0xd9a24e,0x6d3a22],rug:true,list:[R('bar',{w:1.7},{alt:[{w:1.3}]}),R('sofa',{seats:3,c:0xb37739},{alt:[{seats:2,c:0xb37739}]}),R('retroTv'),R('crates'),R('coffee',{},{face:1}),R('armchair',{c:0x6d2430}),R('crates'),R('lamp'),R('plant',{size:.4}),R('picture',{w:1.1,h:.7}),R('picture',{w:.6}),R('clock'),R('radiator',{w:.9})]},
 'Kitchen diner':{floor:0xb3aa98,wall:0xe3ddcc,tiles:true,list:[R('units',{w:3},{alt:[{w:2.4},{w:1.8}]}),R('fridge'),R('dining',{seats:4},{alt:[{seats:2}]}),R('washer'),R('sideboard',{},{min:13}),R('bookcase',{w:.8,levels:4},{min:12}),R('plant',{size:.35}),R('clock'),R('radiator',{w:.8}),R('picture',{w:.7}),R('shelf')]},
 Kitchen:{floor:0xb3aa98,wall:0xe3ddcc,tiles:true,list:[R('units',{w:3},{alt:[{w:2.4},{w:1.8}]}),R('fridge'),R('washer'),R('cafe',{},{min:9}),R('shelf'),R('clock'),R('radiator',{w:.6})]},
 'Dining room':{floor:0x8a5f3c,wall:0xc9d0c4,rug:true,list:[R('dining',{seats:6},{alt:[{seats:4},{seats:2}]}),R('sideboard'),R('fireplace',{},{min:15}),R('bookcase',{w:1}),R('plant'),R('lamp'),R('picture',{w:1.2,h:.8}),R('mirror'),R('radiator'),R('clock')]},
 Bedroom:{floor:0xa88660,wall:0xd5d9dc,rug:true,list:[R('bed',{w:1.45},{alt:[{w:.95}]}),R('bedside',{},{beside:0}),R('bedside',{},{beside:0,side:-1}),R('wardrobe'),R('chest'),R('desk',{},{min:13}),R('armchair',{},{min:14}),R('radiator',{w:.9}),R('picture',{w:.9}),R('mirror'),R('plant',{size:.35}),R('shelf'),R('bookcase',{w:.8,levels:3},{min:12})]},
 "Child's bedroom":{floor:0xb0906c,wall:0xcfdde0,rug:true,list:[R('bed',{w:.95}),R('bedside',{},{beside:0}),R('wardrobe',{w:.9}),R('toys'),R('chest',{w:.8}),R('desk',{},{min:9}),R('bookcase',{w:.8,levels:3}),R('picture',{w:.7}),R('picture',{w:.5}),R('radiator',{w:.7}),R('shelf')]},
 Nursery:{floor:0xb0906c,wall:0xe0dcc4,rug:true,list:[R('cot'),R('chest',{w:.9}),R('armchair'),R('toys'),R('lamp'),R('picture',{w:.6}),R('shelf'),R('radiator',{w:.7})]},
 Bathroom:{floor:0x5f6f74,wall:0xe6e6de,tiles:true,list:[R('bath'),R('toilet'),R('basin'),R('radiator',{w:.5}),R('washer',{},{min:7}),R('plant',{size:.22})]},
 Study:{floor:0x7c5638,wall:0xb9c2b2,rug:true,list:[R('desk'),R('bookcase',{w:1.6},{alt:[{w:1}]}),R('bookcase',{w:1}),R('armchair'),R('lamp'),R('filing'),R('plant'),R('picture',{w:.9}),R('radiator',{w:.8}),R('clock')]},
 Hall:{floor:0x8d8577,wall:0xd9cfb9,tiles:true,list:[R('hooks'),R('shoes'),R('mirror'),R('chest',{w:.8},{min:5}),R('plant',{size:.35}),R('picture',{w:.5}),R('radiator',{w:.6})]},
 Office:{floor:0x68737c,wall:0xdedfda,list:[R('desk'),R('desk'),R('desk',{},{min:14}),R('desk',{},{min:20}),R('filing'),R('filing'),R('meeting',{},{min:28}),R('whiteboard'),R('cooler'),R('plant',{size:.5}),R('bookcase',{w:1.4}),R('clock'),R('radiator',{w:1.2}),R('picture',{w:1})]},
 Cafe:{floor:0x9b7a55,wall:0xd6c7a8,list:[R('till',{w:2.4,c:0x6d2430},{wallish:true,alt:[{w:1.6,c:0x6d2430}]}),R('cafe'),R('cafe'),R('cafe'),R('cafe'),R('cafe',{},{min:26}),R('cafe',{},{min:32}),R('shelves',{wide:6}),R('plant',{size:.5}),R('lamp'),R('picture',{w:1.2}),R('picture',{w:.8}),R('clock')]},
 'Corner shop':{floor:0xb8b2a4,wall:0xe4e0d4,tiles:true,list:[R('till',{w:1.8},{wallish:true}),R('shelves',{wide:12,levels:5}),R('shelves',{wide:12,levels:5}),R('shelves',{wide:9,levels:5}),R('shelves',{wide:9,levels:4}),R('shelves',{wide:6,levels:4}),R('fridge'),R('clock')]}
}
Object.assign(rooms,trades)
export const materialsFor=o=>({floor:o.floor,wall:o.wall})

const overlap=(a,b,g=0)=>a.x0<b.x1-g&&a.x1>b.x0+g&&a.z0<b.z1-g&&a.z1>b.z0+g&&(a.y0??0)<(b.y1??9)-g&&(a.y1??9)>(b.y0??0)+g
// Wall 0 is the street side (z 0), then right (x w), back (z d) and left.
const turns=[2,1,0,3]
export const sides=['Front','Right','Back','Left']
// A bedroom without a bed is not a bedroom. If the first layout leaves out
// something the room is for, try other orders of the same furniture.
export function arrange(input){
 let best
 for(let shift=0;shift<160;shift++){
  const plan=attempt(input,shift),lacks=plan.lacks.length+(plan.reachable?0:10)
  if(!best||lacks<best.lacks.length+(best.reachable?0:10))best=plan
  if(!lacks)break
 }
 return best
}
const needs={'Living room':['sofa'],'Retro lounge':['sofa','bar'],'Kitchen diner':['units','fridge'],Kitchen:['units','fridge'],'Dining room':['dining'],Bedroom:['bed'],"Child's bedroom":['bed'],Nursery:['cot'],Bathroom:['bath','toilet','basin'],Study:['desk'],Office:['desk'],Cafe:['till','cafe'],'Corner shop':['till','shelves']}
for(const [k,v] of Object.entries(trades))needs[k]=[v.list[0].key]
function attempt({type,w,d,h=2.6,seed=1,brand,doors=[{side:2,at:null}],windows=[]},shift){
 const plan=rooms[type]
 if(!plan)throw Error('Unknown room type '+type)
 if(![w,d,h].every(Number.isFinite)||w<1.5||d<1.5||w>30||d>30||h<2.1||h>6)throw Error('Rooms need sides of 1.5 to 30 m and a height of 2.1 to 6 m')
 const len=s=>s%2?d:w
 const span=(v,wide)=>{const L=len(v.side),q=v.width??wide,at=v.at??L/2;return {...v,at:Math.min(L-q/2,Math.max(q/2,at)),width:q}}
 doors=doors.map(v=>span(v,.95));windows=windows.map(v=>({sill:.7,...span(v,1.1)}))
 const strip=(side,a,b,deep,y0=0,y1=h)=>side===0?{x0:a,x1:b,z0:0,z1:deep,y0,y1}:side===1?{x0:w-deep,x1:w,z0:a,z1:b,y0,y1}:side===2?{x0:a,x1:b,z0:d-deep,z1:d,y0,y1}:{x0:0,x1:deep,z0:a,z1:b,y0,y1}
 const keep=doors.map(v=>strip(v.side,v.at-v.width/2-.05,v.at+v.width/2+.05,v.deep??(v.open?.4:.85)))
 const panes=windows.map(v=>strip(v.side,v.at-v.width/2-.2,v.at+v.width/2+.2,.28,v.sill-.02,h))
 const placed=[],missing=[],lay=seed+shift*389
 const step=.1,nx=Math.ceil(w/step),nz=Math.ceil(d/step),reach=.27
 function reachable(all){
  const wall=new Uint8Array(nx*nz)
  for(let k=0;k<nz;k++)for(let i=0;i<nx;i++){const x=(i+.5)*step,z=(k+.5)*step;if(x<reach||z<reach||x>w-reach||z>d-reach)wall[k*nx+i]=1}
  for(const a of all){if(a.hung)continue;const b=a.box
   for(let k=Math.max(0,Math.floor((b.z0-reach)/step));k<Math.min(nz,(b.z1+reach)/step);k++)for(let i=Math.max(0,Math.floor((b.x0-reach)/step));i<Math.min(nx,(b.x1+reach)/step);i++)wall[k*nx+i]=1}
  const near=(b,p)=>{const out=[];for(let k=Math.max(0,Math.floor((b.z0-p)/step));k<Math.min(nz,(b.z1+p)/step);k++)for(let i=Math.max(0,Math.floor((b.x0-p)/step));i<Math.min(nx,(b.x1+p)/step);i++)out.push(k*nx+i);return out}
  const seen=new Uint8Array(nx*nz),todo=[]
  const starts=keep.length?near(keep[0],0):[...wall.keys()]
  for(const c of starts)if(!wall[c]){todo.push(c);seen[c]=1;break}
  if(!todo.length)return false
  while(todo.length){const c=todo.pop(),i=c%nx;for(const q of [i?c-1:-1,i<nx-1?c+1:-1,c-nx,c+nx])if(q>=0&&q<nx*nz&&!wall[q]&&!seen[q]){seen[q]=1;todo.push(q)}}
  if(!keep.every((b,i)=>doors[i].solid||near(b,0).some(c=>seen[c])))return false
  return all.every(a=>a.hung||a.free||near(a.box,.45).some(c=>seen[c]))
 }
 const put=(side,along,e)=>{
  // Centre of the object's own origin once its back is on this wall.
  const deep=e.d+(e.y[0]>.3?.002:.012),a=along-e.w/2,b=along+e.w/2,y0=e.y[0],y1=e.y[1]
  return {side,turn:turns[side],box:{...strip(side,a,b,deep),y0,y1}}
 }
 const origin=(c,e)=>{
  const cx=(c.box.x0+c.box.x1)/2,cz=(c.box.z0+c.box.z1)/2,mx=(e.x[0]+e.x[1])/2,mz=(e.z[0]+e.z[1])/2
  // Undo the object's own offset from its origin after turning it.
  const [ox,oz]=[[mx,mz],[mz,-mx],[-mx,-mz],[-mz,mx]][c.turn]
  return [cx-ox,cz-oz]
 }
 const clear=(c,front)=>{if(!front)return null;const b=c.box,f=front;return {y0:0,y1:1.8,...(c.turn===2?{x0:b.x0,x1:b.x1,z0:b.z1,z1:b.z1+f}:c.turn===0?{x0:b.x0,x1:b.x1,z0:b.z0-f,z1:b.z0}:c.turn===1?{x0:b.x0-f,x1:b.x0,z0:b.z0,z1:b.z1}:{x0:b.x1,x1:b.x1+f,z0:b.z0,z1:b.z1})}}
 const extra=plan.list.length,all=plan.more&&w*d>26?[...plan.list,...Array.from({length:Math.min(5,Math.max(1,Math.round(w*d/42)))},()=>plan.more).flat()]:plan.list // a big shop has more of everything
 for(const [index,entry] of all.entries()){
  if(entry.min&&w*d<entry.min)continue
  const def=objects[entry.key];let done=null
  // Later tries start from the small sizes, so one big item cannot crowd out the rest.
  const choices=[entry.o??{},...(entry.alt??[])];if(shift%3===2)choices.reverse()
  for(const extra of choices){
   const o={...def.options,...extra,seed:hash(seed*17+index*7)%997,...(brand&&def.tone&&extra.c===undefined?{c:brand.band,ink:brand.ink}:{})},e=extent(entry.key,o)
   if(e.h>h-.02)continue
   const hung=def.place==='hang',list=[],place=entry.wallish?'wall':def.place
   const mate=placed.find(p=>p.index===(entry.face??entry.beside??entry.opposite))
   const noise=k=>(hash(lay*911+index*53+k)%100)/100
   if(place==='centre'||place==='face'){
    for(let turn=0;turn<2;turn++){const W=turn?e.d:e.w,D=turn?e.w:e.d
     if(place==='face'){
      if(!mate)continue
      const b=mate.box,t=mate.turn,g=.42,side=t%2
      if((side===1)!==(turn===1))continue
      const cx=side?(t===1?b.x0-g-W/2:b.x1+g+W/2):(b.x0+b.x1)/2,cz=side?(b.z0+b.z1)/2:(t===0?b.z0-g-D/2:b.z1+g+D/2)
      list.push({turn,score:0,box:{x0:cx-W/2,x1:cx+W/2,z0:cz-D/2,z1:cz+D/2,y0:e.y[0],y1:e.y[1]}})
     }else for(let x=W/2+.3;x<=w-W/2-.3+1e-6;x+=.2)for(let z=D/2+.3;z<=d-D/2-.3+1e-6;z+=.2)list.push({turn,score:Math.hypot(x-w/2,z-d/2)*(placed.some(p=>p.centre)?.35:1)+noise(turn)*.4+placed.filter(p=>p.centre).reduce((n,p)=>n+3*Math.max(0,2.3-Math.hypot(x-(p.box.x0+p.box.x1)/2,z-(p.box.z0+p.box.z1)/2)),0),box:{x0:x-W/2,x1:x+W/2,z0:z-D/2,z1:z+D/2,y0:e.y[0],y1:e.y[1]}})
    }
   }else if(place==='beside'){
    if(!mate)continue
    const b=mate.box,s=(entry.side??1),t=mate.turn
    const along=t%2?(s>0?b.z1+e.w/2+.05:b.z0-e.w/2-.05):(s>0?b.x1+e.w/2+.05:b.x0-e.w/2-.05)
    if(along>e.w/2&&along<len(mate.side)-e.w/2)list.push({...put(mate.side,along,e),score:0})
   }else for(let side=0;side<4;side++){
    const L=len(side);if(e.w>L-.04)continue
    for(let a=e.w/2+.02;a<=L-e.w/2-.02+1e-6;a+=.1){
     const edge=Math.min(a-e.w/2,L-a-e.w/2),mid=Math.abs(a-L/2);let score=noise(side)*1.2
     if(place==='corner')score+=edge*2
     else if(place==='window'){const v=windows.find(v=>v.side===side);score+=v?Math.abs(a-v.at):4+edge}
     else if(hung)score+=mid*.6+noise(side+9)*2
     else score+=def.label==='Bed'||entry.key==='sofa'||entry.key==='fireplace'?mid*.5:edge*.35
     if(entry.opposite!=null&&mate)score+=side===(mate.side+2)%4?Math.abs(a-(side%2?(mate.box.z0+mate.box.z1)/2:(mate.box.x0+mate.box.x1)/2)):6
     if(shift)score+=noise(100+side*400+Math.round(a*10))*Math.min(6,2+shift*.2) // each retry strays further from the usual spots
     list.push({...put(side,a,e),score})
    }
   }
   list.sort((a,b)=>a.score-b.score)
   let tries=0
   for(const c of list){
    const b=c.box,front=place==='face'||place==='centre'?null:clear(c,def.front??.55)
    if(b.x0<-.001||b.z0<-.001||b.x1>w+.001||b.z1>d+.001)continue
    if(hung?doors.some(v=>overlap(b,strip(v.side,v.at-v.width/2-.1,v.at+v.width/2+.1,.2))):keep.some(k=>overlap(b,k)))continue
    if(panes.some(k=>overlap(b,k)))continue
    if(placed.some(p=>overlap(b,p.box,.004)||p.front&&!hung&&!(entry.face===p.index)&&overlap(b,p.front,.02)||front&&!hung&&!p.hung&&overlap(front,p.box,.02)))continue
    if(front&&(front.x0<-.05||front.z0<-.05||front.x1>w+.05||front.z1>d+.05))continue
    const next={key:entry.key,index,o,...c,front:hung?null:front,hung,centre:place==='centre',free:place==='beside'||place==='face'||def.front===0}
    if(!hung){if(++tries>40)break;if(!reachable([...placed,next]))continue}
    ;[next.x,next.z]=origin(c,e);done=next;break
   }
   if(done)break
  }
  if(done)placed.push(done);else if(index<extra)missing.push(objects[entry.key].label)
 }
 return {placed,missing,lacks:(needs[type]??[]).filter(k=>!placed.some(p=>p.key===k)),doors,windows,keep,reachable:reachable(placed)}
}

const finishRoom=recipe('room finishes',false,function(f,{type,w,d,h,seed,lining,brand},plan){
 const def=rooms[type],trim=0xe9e3d3
 // Skirting, coving and dado run around the room and stop at each opening.
 for(let side=0;side<4;side++){
  const L=side%2?d:w,[ox,oz]=[[w/2,0],[w,d/2],[w/2,d],[0,d/2]][side],W=f.sub(ox,0,oz,turns[side])
  // Along-wall position: this frame's x runs with or against the room axis.
  const dir=side===0||side===1?-1:1
  const cuts=plan.doors.filter(v=>v.side===side).map(v=>[dir*(v.at-L/2)-v.width/2-.07,dir*(v.at-L/2)+v.width/2+.07]).sort((a,b)=>a[0]-b[0])
  let at=-L/2
  const solid=side%2?[]:plan.doors.filter(v=>v.side===side&&v.open&&v.width>L-.2)
  for(const [a,b] of [...cuts,[L/2,L/2]]){
   if(a-at>.05&&!solid.length){const x=(at+a)/2,q=a-at;W.b(x,0,-.009,q,.13,.018,trim,wood);W.b(x,.13,-.006,q,.02,.012,tint(trim,-12),wood)
    if(def.tiles&&type==='Bathroom'&&lining!==false){W.b(x,.15,-.005,q,1.05,.01,0xdfe5e0|glazed);W.b(x,1.2,-.009,q,.035,.018,0x3b7280)}}
   // Patterned paper on the walls without windows, over the doors as well.
   if(def.paper&&!plan.windows.some(v=>v.side===side)&&!solid.length){
    const [base,light,dark]=def.paper,strip=(l,r,y)=>{const q=r-l,H=h-.1-y;if(q<.05)return;W.b((l+r)/2,y,-.003,q,H,.006,base|plastered,wood)
     for(let u=Math.ceil(l/.31)*.31;u<r-.09;u+=.31)if(u>l+.09){W.b(u,y,-.0045,.02,H,.009,light|plastered,wood);for(let k=0;y+.2+k*.42<h-.34;k++)W.b(u,y+.12+k*.42,-.0055,.15,.17,.011,(k+Math.round(u/.31))%2?light|plastered:dark|plastered,wood)}}
    strip(at,a,.15);if(b>a&&a>-L/2)strip(a,b,2.2)
   }
   at=Math.max(at,b)
  }
  if(!solid.length)W.b(0,h-.07,-.03,L,.07,.06,trim,wood);if(!solid.length)W.b(0,h-.1,-.014,L,.03,.028,tint(trim,-10),wood)
  for(const v of plan.doors.filter(v=>v.side===side&&!v.open)){
   const x=dir*(v.at-L/2);both(s=>W.b(x+s*(v.width/2+.035),0,-.014,.07,2.13,.028,trim,wood));W.b(x,2.1,-.014,v.width+.16,.08,.034,trim,wood)
   const sx=x+(v.width/2+.2);if(Math.abs(sx)<L/2-.06){W.b(sx,1.14,-.006,.085,.085,.012,0xf4f1e8,wood);W.b(sx,1.165,-.014,.018,.035,.01,0xd9d5c9,wood)}
  }
  // A shop has its colours, its name and its posters round the walls.
  if(def.window&&side&&!solid.length){const colours=brand??{band:0x35524a,ink:0xf0e6cf};shopWall(W,L,h,(x,wide,y0,y1)=>{if(Math.abs(x)+wide/2>L/2-.05||cuts.some(([a,b])=>x+wide/2>a-.08&&x-wide/2<b+.08)||plan.windows.some(v=>v.side===side&&Math.abs(dir*(v.at-L/2)-x)<(v.width+wide)/2+.1))return false;const c=dir*x+L/2;return !plan.placed.some(p=>{const b=p.box,[lo,hi,near]=side%2?[b.z0,b.z1,side===1?w-b.x1:b.x0]:[b.x0,b.x1,d-b.z1];return near<.5&&hi>c-wide/2-.04&&lo<c+wide/2+.04&&b.y1>y0&&b.y0<y1})},{name:'',...colours},seed+side*7,cuts)}
  if(side!==0)for(const s of [-1,1]){const x=s*L*.32;if(cuts.every(([a,b])=>x<a-.1||x>b+.1)){W.b(x,.28,-.006,.15,.085,.012,0xf4f1e8,wood);both(q=>W.b(x+q*.036,.31,-.0125,.022,.028,.004,0x55565a,wood))}}
 }
 if(def.tiles){
  const n=Math.max(2,Math.round(w/.45)),m=Math.max(2,Math.round(d/.45))
  for(let i=0;i<n;i++)for(let k=0;k<m;k++)f.b((i+.5)*w/n,.0,(k+.5)*d/m,w/n-.008,.012,d/m-.008,tint(def.floor,(i+k)%2?-20:12))
 }else{
  const n=Math.max(4,Math.round(w/.2))
  for(let i=0;i<n;i++)f.b((i+.5)*w/n,0,d/2,w/n-.006,.014,d-.02,tint(def.floor,(hash(seed+i*3)%5-2)*6),wood)
 }
 const cx=w/2,cz=d/2
 f.b(cx,h-.014,cz,w,.014,d,0xefece2|plastered)
 // A shop is lit by rows of tubes, a room by its pendant.
 if(def.bright){const n=Math.max(2,Math.round(w/2)),m=Math.max(2,Math.round(d/2.4));for(let i=0;i<n;i++)for(let k=0;k<m;k++){const x=(i+.5)*w/n,z=(k+.5)*d/m;f.b(x,h-.05,z,.22,.036,1.3,trim,metal);f.b(x,h-.062,z,.14,.014,1.2,0xf1f6f4,(i+k)%2?lit:lamp)}return}
 f.b(cx,h-.034,cz,.34,.022,.34,trim);f.b(cx,h-.049,cz,.2,.015,.2,tint(trim,-8));f.b(cx,h-.42,cz,.016,.38,.016,ink,metal)
 f.b(cx,h-.5,cz,.17,.09,.17,ember,lamp);f.b(cx,h-.47,cz,.34,.05,.34,accent(seed+2),metal);f.b(cx,h-.42,cz,.2,.05,.2,accent(seed+2),metal)
 // One more lamp for a long room, clear of the first.
 if(Math.max(w,d)>5.2)both(s=>f.b(cx+(w>d?s*w*.3:0),h-.03,cz+(w>d?0:s*d*.3),.12,.018,.12,ember,lamp))
})
export const furnished=recipe('furnished room',false,function(f,spec,plan){
 const def=rooms[spec.type]
 if(spec.finishes!==false)finishRoom(f,spec,plan)
 const y=spec.finishes===false?0:.013
 const rug=def.rug&&Math.min(spec.w,spec.d)>2.4
 if(rug){
  const mate=plan.placed[0],W=Math.min(2.3,spec.w-1.2),D=Math.min(1.7,spec.d-1.2),t=mate?.turn%2
  let x=spec.w/2,z=spec.d/2
  if(mate&&spec.type==='Living room'){const b=mate.box;x=Math.min(spec.w-1,Math.max(1,mate.turn===3?b.x1+.75:mate.turn===1?b.x0-.75:(b.x0+b.x1)/2));z=Math.min(spec.d-1,Math.max(1,mate.turn===2?b.z1+.75:mate.turn===0?b.z0-.75:(b.z0+b.z1)/2))}
  const a=t?Math.min(D,1.9):W,b=t?Math.min(W,spec.d-.5):D
  x=Math.min(spec.w-a/2-.1,Math.max(a/2+.1,x));z=Math.min(spec.d-b/2-.1,Math.max(b/2+.1,z))
  bell.carpet(f.sub(x,y,z),a,b,tint(accent(spec.seed+6),-16))
 }
 for(const p of plan.placed)objects[p.key].draw(f.sub(p.x,p.hung?0:y+(rug&&(p.key==='coffee'||p.key==='dining')?.025:0),p.z,p.turn),p.o)
})
