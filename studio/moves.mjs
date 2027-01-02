// Movements: a few key poses on a line of time, and everything in between.
// A key says where the hips, hands and feet are, not what angle a joint has, so
// it still fits when the ground, the person or the thing they hold is different.
// The game does these same sums (native/moves.inc) from the file `packMoves` makes.
import * as K from './skeleton.mjs'
const {abs,min,max,sin,floor,round}=Math
// Every number of a key, in the order they are stored: name, what it is called, from, to, usual.
export const channels=[
 ['hip','Hip height',.18,.96,.9115],['lean','Lean forward',-1,1.75,.01],['twist','Twist',-1.2,1.2,0],['sway','Lean sideways',-.7,.7,0],['hips','Turn the hips',-.9,.9,0],['shift','Hips sideways',-.35,.35,0],
 ['yaw','Look left or right',-1.3,1.3,0],['nod','Look down',-.8,1,.04],['cock','Tilt the head',-.6,.6,0],
 ...['L','R'].flatMap(s=>[['foot'+s+'x','Forward',-.85,.85,0],['foot'+s+'y','Height',.03,1.05,.08],['foot'+s+'z','Out to the side',-.25,.6,.085],['foot'+s+'p','Heel or toe down',-1.6,.8,0],['foot'+s+'t','Bend the toes',0,1.1,0],['foot'+s+'o','Point outwards',-.4,1.1,.14]]),
 ...['L','R'].flatMap(s=>[['hand'+s+'x','Forward',-.55,1,.05],['hand'+s+'y','Height',-.1,2.1,.86],['hand'+s+'z','Out to the side',-.5,.8,.27],['hand'+s+'e','Elbow out',-1,2.2,.3],['hand'+s+'p','Turn the palm',-2,2.4,.35],['hand'+s+'c','Close the hand',0,1.6,.32],['hand'+s+'w','Bend the wrist',-1.1,1.1,0],['hand'+s+'s','Shoulder up',-.2,.6,0]]),
 ['mouth','Open the mouth',0,1,0],['smile','Smile or frown',-1,1,0],['brow','Raise the brows',-1,1,0],['slant','Worried or cross',-1,1,0],['gaze','Eyes sideways',-1,1,0],['above','Eyes up',-1,1,0],['lids','Close the eyes',0,1,0],
]
export const index=Object.fromEntries(channels.map((c,i)=>[c[0],i])),width=channels.length
export const usual=()=>Object.fromEntries(channels.map(c=>[c[0],c[4]]))
export const kinds={loop:'Goes round and round',walk:'Goes round as they walk',once:'Once, then holds',scrub:'Moved along by the game'}
export const parts={all:'The whole body',arms:'Arms, back and head',legs:'Legs and hips'}
// What can be in their hands or in front of them on the page.
export const props={none:'Nothing',saw:'Rescue saw',ladder:'Ladder',patient:'Somebody hurt',stretcher:'Stretcher',tape:'Tape',camera:'News camera',blanket:'Foil blanket',someone:'Somebody in front'}
// Movements the game asks for by name, and who uses them. They can be changed, not taken away.
export const used={'Cabin hold':'Reaching for a seat while losing balance','Cabin brace':'Bracing in a passenger seat','Cabin guide':'Crew directing evacuees','Cabin crawl':'Crawling through a damaged cabin','Panic run':'Fleeing from danger','Take cover':'Sheltering behind cover',Flinch:'Startled by a sudden threat','Brace for fall':'Losing footing','Limp':'Anyone with a hurt leg','Shove':'Police at the tape','Climb a ladder':'Firefighters and those they bring down','Use the saw':'Firefighters at the hull','Lift casualty':'Firefighter lifting and lowering','In rescuers arms':'Person supported by firefighter','Kneel and treat':'Paramedics',Hobble:'Short steps after a leg injury','Guard arm':'Protect a hurt arm','Catch breath':'After a long sprint','Duck and shield':'Startled by danger','Signal help':'Bystander beside a casualty',Juggle:'Clowns','Mascot wave':'Anybody in a big soft head','Sword fight':'Pirates, in pairs',Lasso:'Cowboys','Robot dance':'Spacemen','Play horn':'Buglers','Beat drum':'Drummers'}
export const limits={moves:120,keys:32}
const clean=(v,c)=>{v=Number(v);if(!Number.isFinite(v))throw Error('A key pose has a number missing: '+c[1]);return round(K.clamp(v,c[2],c[3])*1e4)/1e4}
// One contact per hand, in normalised movement time. Zero means no contact
// in the two spare words of the original movement record.
export function contactWord(c){
 if(!c)return 0
 const {start,end,strength,edge}=c
 if(![start,end,strength,edge].every(Number.isFinite)||start<0||end>1||end-start<.0099||strength<.1||strength>1||edge<0||edge>1)throw Error('Check the grip interval, strength and position')
 return (round(start*255)|round(end*255)<<8|round(strength*255)<<16|round(edge*255)<<24)>>>0
}
export function gripPins(m,t){
 const hand=[null,null]
 m.contacts?.forEach((c,i)=>{if(c&&t>=c.start&&t<c.end)hand[i]=[.32,1.08,(i?1:-1)*(.32+.22*c.edge)]})
 return {hand}
}
export function checkMove(m){
 if(!/^[A-Za-z][A-Za-z0-9 -]{0,22}$/.test(m?.name??''))throw Error('Use a name of up to 23 letters and numbers, starting with a letter')
 if(!kinds[m.kind]||!parts[m.part??'all']||!props[m.prop??'none'])throw Error('This movement was made by a newer Studio')
 if(!(m.seconds>=.1&&m.seconds<=20))throw Error('A movement lasts between a tenth of a second and 20 seconds')
 if(!Array.isArray(m.keys)||!m.keys.length||m.keys.length>limits.keys)throw Error('A movement has 1 to '+limits.keys+' key poses')
 const keys=m.keys.map(k=>({t:round(K.clamp(+k.t,0,m.kind==='loop'||m.kind==='walk'?.9999:1)*1e4)/1e4,soft:round(K.clamp(+(k.soft??1),0,1)*100)/100,...(k.note?{note:String(k.note).slice(0,40)}:{}),pose:Object.fromEntries(channels.map(c=>[c[0],clean(k.pose[c[0]]??c[4],c)]))})).sort((a,b)=>a.t-b.t)
 for(let i=1;i<keys.length;i++)if(keys[i].t-keys[i-1].t<.004)throw Error('Two key poses are at the same moment')
 const contacts=[0,1].map(i=>{
  const c=m.contacts?.[i];if(!c)return null
  contactWord(c)
  return {start:c.start,end:c.end,strength:c.strength,edge:c.edge}
 })
 return {...(contacts.some(Boolean)?{contacts}:{}),name:m.name,kind:m.kind,part:m.part??'all',prop:m.prop??'none',seconds:+m.seconds,...(m.kind==='walk'?{ground:K.clamp(+(m.ground??1),.1,6)}:{}),drag:K.clamp(+(m.drag??.35),0,1),pinned:[!!m.pinned?.[0],!!m.pinned?.[1]],keys}
}
const goesRound=m=>m.kind==='loop'||m.kind==='walk'
// One number at `t` (0 to 1): a curve through the keys that never overshoots where a key is firm.
function curve(m,name,t){
 const k=m.keys,n=k.length,round_=goesRound(m);if(n===1)return k[0].pose[name]
 if(round_)t-=floor(t);else t=K.clamp(t,0,1)
 let i=n-1;while(i>=0&&k[i].t>t)i--
 const at=j=>{const w=((j%n)+n)%n,turns=floor(j/n);return round_?[k[w].t+turns,k[w].pose[name],k[w].soft]:[k[K.clamp(j,0,n-1)].t,k[K.clamp(j,0,n-1)].pose[name],j<0||j>=n?0:k[j].soft]}
 if(!round_&&(i<0||i>=n-1))return k[i<0?0:n-1].pose[name]
 const a=at(i-1),b=at(i),c=at(i+1),d=at(i+2),h=c[0]-b[0]
 // How fast it is going through a key; nothing at all where it turns back, so nobody drifts past a pose.
 const slope=(p,q,r)=>{const u=q[0]-p[0],v=r[0]-q[0];if(u<=0||v<=0)return 0;const e=(q[1]-p[1])/u,f=(r[1]-q[1])/v;return e*f<=0?0:q[2]*3*(u+v)/((2*v+u)/e+(v+2*u)/f)}
 const s0=slope(a,b,c),s1=slope(b,c,d),w=(t-b[0])/h,w2=w*w,w3=w2*w
 return b[1]*(2*w3-3*w2+1)+s0*h*(w3-2*w2+w)+c[1]*(3*w2-2*w3)+s1*h*(w3-w2)
}
// Hands and head follow the body a moment late, which is most of what makes it look alive.
const late=channels.map(([n])=>/^hand/.test(n)?.055:['yaw','nod','cock'].includes(n)?.035:n==='twist'?.02:0)
export function numbers(m,t){const o={};channels.forEach(([n],i)=>{const hand=/^hand([LR])/.exec(n),held=hand&&m.pinned?.[hand[1]==='R'?1:0];o[n]=curve(m,n,late[i]&&!held?t-late[i]*m.drag/m.seconds:t)});return o}
// From those numbers to a pose. `pins` puts a hand or foot on something real, given over the ground.
export function pose(p,R,m={},pins={}){
 const s=K.stance();Object.assign(s,{sink:K.hipHigh-p.hip,lean:p.lean,twist:p.twist,sway:p.sway,hips:p.hips,shift:p.shift,yaw:p.yaw,nod:p.nod,cock:p.cock,mouth:p.mouth,smile:p.smile,brow:p.brow,slant:p.slant,gaze:p.gaze,above:p.above,lids:p.lids});
 ['L','R'].forEach((q,i)=>{
  const o=i?1:-1,f=pins.foot?.[i]??[p['foot'+q+'x'],p['foot'+q+'y'],p['foot'+q+'z']],down=max(.12,p.hip-f[1]),side=f[2]-.088-o*p.shift
  K.leg(s,i,f[0],p.hip-min(K.stretch+.005,Math.hypot(down,side)),p.hip,p['foot'+q+'p'],p['foot'+q+'t']);s.splay[i]=Math.atan2(side,down);s.out[i]=p['foot'+q+'o']
  const pin=pins.hand?.[i];let to=[p['hand'+q+'x'],p['hand'+q+'y'],p['hand'+q+'z']];if(pin)to=K.fromGround(R,s,i,pin);else if(m.pinned?.[i])to=K.fromGround(R,s,i,[to[0],to[1],o*to[2]])
  K.reach(s,i,to,p['hand'+q+'e'],p['hand'+q+'p'],p['hand'+q+'c']);s.wrist[i]=p['hand'+q+'w'];s.shrug[i]=p['hand'+q+'s']
 });return s
}
export const poseAt=(m,t,R,pins)=>pose(numbers(m,t),R,m,pins)
export function mirrored(p){
 const o={...p};for(const n of Object.keys(p)){const h=/^(hand|foot)([LR])(.)$/.exec(n);if(h)o[h[1]+(h[2]==='L'?'R':'L')+h[3]]=p[n]}
 for(const n of ['twist','sway','hips','shift','yaw','cock','gaze'])o[n]=p[n]===0?0:-p[n];return o
}
// What an animator would send back: feet that slide, joints that cannot, jumps.
export function faults(m,R){
 const out=new Map(),say=(what,t,size)=>{const w=out.get(what);if(!w||size>w.size)out.set(what,{what,t,size})},steps=Math.max(24,round(m.seconds*60)),side=['Left','Right'];let last,before
 for(let j=0;j<=steps;j++){
  const t=j/steps*(goesRound(m)?1:1),p=numbers(m,goesRound(m)?t%1:t),pins=gripPins(m,t),s=pose(p,R,m,pins),g=K.place(R,s);
  ['L','R'].forEach((q,i)=>{
   const ankle=g.at[K.bone.FootL+i],wrist=g.at[K.bone.HandL+i],want=pins.hand[i]??(m.pinned?.[i]?[p['hand'+q+'x'],p['hand'+q+'y'],(i?1:-1)*p['hand'+q+'z']]:K.toGround(R,s,i,[p['hand'+q+'x'],p['hand'+q+'y'],p['hand'+q+'z']]));if(m.part!=='legs'){const miss=K.len(K.sub(wrist,want));if(miss>.06)say(side[i]+' hand cannot reach that far',t,miss);if(wrist[1]<.02)say(side[i]+' hand goes into the ground',t,.02-wrist[1])}
   if(m.part==='arms')return
   const foot=[p['foot'+q+'x'],p['foot'+q+'y']],miss=Math.hypot(ankle[0]-foot[0],ankle[1]-foot[1]);if(miss>.035)say(side[i]+' leg is too short to get there',t,miss)
   const toe=g.at[K.bone.ToeL+i];if(toe[1]<.004||ankle[1]<.045)say(side[i]+' foot goes into the ground',t,max(.004-toe[1],.045-ankle[1]))
   if(last&&m.kind!=='scrub'){const a=last.at[K.bone.FootL+i],down=ankle[1]<.092&&a[1]<.092&&abs(p['foot'+q+'p'])<.12,moved=(ankle[0]-a[0])+(m.kind==='walk'?m.ground/steps:0);if(down&&Math.hypot(moved,ankle[2]-a[2])>.3/60*m.seconds*60/steps+.0035)say(side[i]+' foot slides',t,Math.hypot(moved,ankle[2]-a[2]))}
  })
  // A lurch: a change of speed no body could make.
  if(last&&before)for(const b of [K.bone.Head,K.bone.Pelvis]){const h=m.seconds/steps,a=K.len(K.add(K.sub(g.at[b],K.mul(last.at[b],2)),before.at[b]))/(h*h);if(a>90)say((b===K.bone.Head?'The head':'The hips')+' jumps',t,a/90)}
  before=last;last=g
 }
 return [...out.values()].sort((a,b)=>a.t-b.t)
}
// ---- For the game ---------------------------------------------------------------
const order={kind:Object.keys(kinds),part:Object.keys(parts)}
export function packMoves(list){
 const rows=list.map(checkMove).sort((a,b)=>a.name<b.name?-1:1);if(rows.length>limits.moves)throw Error('There is room for '+limits.moves+' movements')
 const head=Buffer.alloc(16+rows.length*64),keys=[];head.write('MOVE',0,'latin1');[1,rows.length,width].forEach((v,i)=>head.writeUInt32LE(v,4+4*i));let first=0
 rows.forEach((m,i)=>{const o=16+i*64;for(let j=0;j<2;j++)head.writeUInt32LE(contactWord(m.contacts?.[j]),o+56+j*4);head.write(m.name,o,24,'latin1');[order.kind.indexOf(m.kind),order.part.indexOf(m.part),first,m.keys.length,+m.pinned[0]|+m.pinned[1]<<1].forEach((v,j)=>head.writeUInt32LE(v,o+24+4*j));[m.seconds,m.ground??0,m.drag].forEach((v,j)=>head.writeFloatLE(v,o+44+4*j));first+=m.keys.length
  for(const k of m.keys){const b=Buffer.alloc(8+width*4);b.writeFloatLE(k.t,0);b.writeFloatLE(k.soft,4);channels.forEach((c,j)=>b.writeFloatLE(k.pose[c[0]],8+4*j));keys.push(b)}})
 return Buffer.concat([head,...keys])
}
