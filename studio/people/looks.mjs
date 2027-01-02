// Who somebody is. The game works out a face, a build, hair and clothes from a
// number and a line of work (F::dress in native/figures.inc). This is the same
// sum, so the person chosen in Studio is the one who turns up in the game.
// Keep the two in step: tests/shelves.test.mjs holds answers taken from the game.
import {hash} from '../bell-frame.mjs'
import {wear} from '../posts.mjs'
export const looks=2048 // different people in each line of work
const skins=[0xf2bd97,0x8a5232,0xdfa076,0x5e3a28,0xc48a5a,0xe8b28c,0xf4c8a8,0xa86a3e,0xeaa880,0x70452c,0xf6cfb4],hairs=[0x2c1e18,0x171416,0x4a2d1a,0x5e3a22,0xb8562a,0xd8ac58,0x7a4c2a,0x241c1a,0xe0c078,0x9a9690,0x100f12,0x8a3c1e]
const tops=[0x27375c,0xc4442f,0x23262d,0x2f7f56,0x8c4a28,0x7d848c,0x2c62a8,0x3a4148,0xdc9a2a,0x6b4696,0x2a8f96,0x9c2c3c,0xe2d2b0,0x30333a,0x5888a0,0xb23a5c,0x4f6430,0xb96242,0x34508a,0xd6849c],knits=[0x2a4878,0x9a948a,0xe0cfa8,0x883744,0x3a7a50,0xbe853d,0xb0552e,0x3a3f48,0x5a90b0,0xe6ded0],shirts=[0xf0f2f2,0xbcd6ee,0xbcd8b4,0xf0dcb0,0x2f4468,0x7aaad8,0xeab4b0,0x20242c,0xe8e4da,0x4f86a0]
const bottoms=[0x262a34,0x36405a,0x5c5e62,0x8a7450,0x1e2128,0xb89c70,0x46525e,0x57483c],denims=[0x34508a,0x506d89,0x25304c,0x7c9cc8,0x2a2d36,0x3c5c94],accents=[0x9a5a30,0xb03040,0x2a7a80,0xe0c890,0x3470b0,0x3a3c42,0x5c7a3a,0x7a4c9a,0x262a34,0xd8a030],shoes=[0x1c1c20,0x5a3820,0xe6e6e2,0x23262e,0x7a4a26,0xc83c34],eyes=[0x407996,0x62845b,0x6e3e1c,0x8a5a24,0x648fa4,0x4a2a16]
const holiday=[0xe4e0d6,0x4c8fa8,0xb98237,0xb05560,0x5f8a68,0xd0b468,0x6a6498,0xb8704a,0x2f5f82,0xb6a584,0x8f4668,0x3f7a72],neon=[0xc23a30,0x2a7fa8,0xb8cc3a,0xd07426,0x24272d],bright=[0xb8463a,0x3a7aa8,0xc89a3a,0x4f8a52,0x74528f,0xc06f8a,0x2a3a5a]
// The number the game starts from, for person `n` of the 2048.
export const seedOf=n=>hash((n%looks)*7+3)
export function dress(seed,job){
 seed>>>=0
 const h=Math.imul(seed,2654435761)>>>0,q=(h^Math.imul(h>>>13,0x9e37))>>>0,z=hash(seed^0x51ed27)
 const of=(a,n,k)=>a[(((q>>>k)^(h>>>(Math.floor(k/2)+3)))>>>0)%n],roll=(k,n)=>((z>>>k)&255)%n,Q=(k,n)=>(q>>>k)%n
 const has=new Set(),kit=new Set(['Hands','Eyes']),c={},add=(...v)=>v.forEach(k=>has.add(k)),drop=(...v)=>v.forEach(k=>has.delete(k)),lose=(...v)=>v.forEach(k=>kit.delete(k))
 let woman=!!((q>>>4)&1);if(job==='fire'||job==='docker'||job==='worker')woman=roll(3,8)===0
 let tall=(woman?.905:.980)+.105*(((q>>>9)&255)/255-.5),girth=.895+.445*(((q>>>17)&255)/255)**1.75,belly=Math.max(0,girth-1)*(woman?.24:.62),head=1
 c.Skin=of(skins,11,5);const dark=[0x8a5232,0x5e3a28,0x70452c,0xa86a3e].includes(c.Skin)
 c.Hair=dark?hairs[[1,10,0][Q(7,3)]]:of(hairs,12,8);c.Top=of(tops,20,11);c.Bottom=of(bottoms,8,14);c.Shoe=of(shoes,6,19);c.Trim=of(accents,10,16);c.White=0xe4e2dc;c.Eye=dark?eyes[Q(21,3)?5:2]:eyes[Q(21,6)];c.Under=of(shirts,10,13);c.Prop=0x17191d;c.Sole=c.Shoe===0xd2d0ca||roll(5,3)===0?0xd6d4ce:0x1c1c1e;c.Hat=of(accents,10,18);c.Screen=0x86b4dc
 const age=Q(23,9);if(age<2){c.Hair=age?0x8e8c8a:0xdedcd8;add('Grey')}
 kit.add('Head'+'ABCDEF'[(woman?3:0)+(age<2&&!woman?2:roll(9,3))]);c.Brow=c.Hair
 let locks=(woman?['Long','Bun','PonyTail','Wavy','Bob','Long','Wavy','PonyTail']:['Crop','Side','Quiff','Side','Curls','Quiff','Buzz','Crop'])[(q>>>26)&7]
 if(!woman&&age<2&&roll(1,2))locks='Receding'
 if(!woman&&roll(12,9)===0)locks=null
 else if(!woman&&age>1&&roll(12,40)===1){locks='Mohawk';c.Hair=[0x38b04a,0xd0365c,0x3a78d8,0xe08a28][roll(3,4)]}
 else if(dark)locks=(woman?['Afro','Bun','Curls','PonyTail']:['Buzz','Curls','Afro','Buzz'])[roll(2,4)]
 if(!woman){if(Q(12,5)===0)kit.add('Beard');else if(Q(12,5)===1)kit.add('Moustache');else if(Q(12,3)===0)add('Stubble')}else if(roll(14,3))add('Makeup')
 if(Q(15,7)===0||age<2&&(q>>>15)&1)kit.add('Specs')
 let top='Jumper',legs=roll(6,5)<3?'Jeans':'Trousers',feet=roll(7,5)<3?'Trainers':roll(8,2)?'Smart':'Boots',hat=null,sleeves=true
 const outfit=()=>{switch(roll(4,16)){
  case 0:case 1:top='Jacket';add('Nylon');break;case 2:case 3:top='Puffer';add('Nylon');break;case 4:case 5:top='Coat';add('Wool');if(roll(10,2))feet='Smart';break
  case 6:case 7:top='Hoodie';c.White=roll(11,2)?0xd8d6d0:c.Top;break;case 8:case 9:top='Jumper';add('Knit');c.Top=of(knits,10,11);if(roll(10,4)===0)add('Stripes');break
  case 10:top='Shirt';c.Top=of(shirts,10,13);if(roll(10,3)===0)add('Check');break;case 11:top='Tee';sleeves=false;c.Top=roll(10,2)?of(shirts,10,13):c.Top;break
  case 12:top='Blazer';add('Wool');feet='Smart';legs=roll(10,2)?'Trousers':'Jeans';break;case 13:top='Jacket';add('Leather');c.Top=roll(10,2)?0x18181a:0x3a2719;break;case 14:top='Jacket';add('Wool');break;default:top='Hoodie';add('Nylon');c.White=0xd8d6d0}}
 switch(job){
  case 'civilian':case 'guest':case 'jogger':case 'child':
   outfit()
   if(woman&&job!=='child'&&roll(13,6)===0){if(roll(10,2)&&['Jumper','Shirt','Jacket'].includes(top))legs='Skirt';else if(['Tee','Shirt','Jumper'].includes(top)){top='Dress';sleeves=false;drop('Knit','Stripes','Check');c.Top=of(accents,10,11)}if(legs==='Skirt'||top==='Dress')feet=roll(8,2)?'Smart':'Trainers'}
   if(job==='guest'){top=roll(4,3)===0?'Shirt':'Tee';sleeves=top==='Shirt';drop('Nylon','Wool','Knit','Leather');c.Top=holiday[Q(5,12)];if(Q(10,3)===0)legs='Shorts';if(woman&&roll(10,4)===0){top='Dress';sleeves=false}if(Q(18,5)===0){hat='SunHat';c.Hat=0xc9b68c}}
   if(job==='civilian'){const on=Q(18,12);if(on===0){hat='Beanie';c.Hat=[0x23262b,0x3a4a5c,0x6b2f33,0x6f7274,0x8a7440,0x2f4a3c][roll(17,6)]}else if(on===1)hat='Cap';else if(on===2&&top==='Hoodie')hat='HoodUp';if(woman&&roll(15,5)<2)kit.add('Bag');else if(roll(15,6)===0)kit.add('Rucksack');else if(roll(16,9)===0)kit.add('Shopping')}
   if(job==='jogger'){top=(q>>>2)&1?'Jacket':'Tee';sleeves=top==='Jacket';c.Top=neon[Q(5,5)];c.Bottom=0x15181d;legs=(q>>>3)&1?'Shorts':'Jeans';for(const k of [...has])if(!['Stubble','Makeup','Grey'].includes(k))drop(k);add('Nylon');feet='Trainers';c.Shoe=0xd9d8d4;c.Sole=0xe2e1dc;girth=.93;belly=0;lose('Bag')}
   if(job==='child'){c.Top=bright[Q(5,7)];tall=.62+.16*((q>>>9)&7)/7;head=1.13;girth=.97;belly=0;c.Brow=c.Hair;drop('Stubble','Makeup','Leather','Grey');if(['Blazer','Coat','Dress'].includes(top))top='Hoodie';sleeves=top!=='Tee';feet='Trainers';lose('Beard','Moustache','Bag','HeadA','HeadB','HeadC','HeadD','HeadE','HeadF');kit.add(woman?'HeadE':'HeadF');if(age<2)c.Hair=c.Brow=0x5e3a22;if(locks==='Receding'||!locks)locks='Crop';hat=Q(18,6)===0?'Beanie':null}
   break
  case 'smart':top=roll(4,4)===0&&!woman?'Coat':'Blazer';add('Wool');if((!woman||q&1)&&top==='Blazer')kit.add('Tie');c.Top=c.Bottom=[0x1d2331,0x30343c,0x2f4068,0x1b1c22,0x5a6070][Q(5,5)];c.Under=[0xe6e8e8,0xc7d5e2,0xe6e8e8,0xdccfd0][(q>>>3)&3];c.Shoe=0x161415;c.Sole=0x111112;legs=woman&&Q(10,2)?'Skirt':'Trousers';feet='Smart';if(Q(13,3)===0)kit.add('Bag');break
  case 'worker':case 'docker':{const d=job==='docker';top=d?'Jacket':roll(4,2)?'Hoodie':'Jumper';c.Top=d?0x232c3e:0x34393f;c.Bottom=d?0x232a38:0x32363b;legs='Trousers';add('Tape','Cargo');kit.add('HiVis');c.Under=d?0xe65a22:Q(3,3)?0xc6e02e:0xe8662a;hat='HardHat';c.Hat=[0xe0ac24,0xe6e5e0,0xd05a24,0x2a5f9c][(q>>>7)&3];c.Shoe=0x6b4c2c;feet='Boots';c.Sole=0x1c1a18;break}
  case 'police':top='Shirt';c.Top=0x12161f;c.Bottom=0x12151c;legs='Trousers';add('Patches','Cargo');kit.add((q>>>3)&1?'HiVis':'StabVest');if((q>>>3)&1){add('Tape');c.Under=0xc6e02e}else c.Under=0x12151c;feet='Boots';c.Shoe=0x121213;c.Sole=0x101010;c.Trim=0xc4c8cc;hat=woman||Q(7,3)?'Peaked':'Helmet';c.Hat=0x10151f;break
  case 'guard':top='Jacket';add('Nylon','Badge');c.Top=0x141a28;c.Bottom=0x161a22;legs='Trousers';hat='Peaked';c.Hat=0x161c2c;c.Trim=0xb9bdc2;feet='Boots';c.Shoe=0x121213;break
  case 'fire':top='Bunker';c.Top=0x7a6238;c.Bottom=0x75602f;legs='Trousers';add('FireTape');hat='FireHelmet';c.Hat=0xdcc12e;c.Trim=0xa82228;c.Shoe=0x141415;feet='Boots';break
  case 'medic':top='Shirt';c.Top=0x174534;c.Bottom=0x173a2e;legs='Trousers';add('Tape','Cargo');kit.add('HiVis');kit.add('MedBag');c.Under=0xc6e02e;c.Trim=0x1b6b48;c.Shoe=0x141415;feet='Boots';break
  case 'nurse':top='Tunic';c.Top=q&1?0x35689a:0x3f8580;c.Bottom=q&1?0x1c2736:c.Top;legs='Trousers';sleeves=false;add('Badge');feet='Trainers';break
  case 'trader':top=roll(4,2)?'Jumper':'Shirt';add(top==='Shirt'?'Check':'Knit');kit.add('Apron');c.Trim=[0x1f4335,0x232c3e,0x66282a,0x32271f][(q>>>3)&3];if(Q(7,2)){hat='Cap';c.Hat=0x4a4238}break
  case 'barista':top='Tee';sleeves=false;kit.add('Apron');c.Top=0x1d1f23;c.Trim=0x3a3026;if((q>>>7)&1){hat='Cap';c.Hat=0x1d1f23}break
  case 'shop':top='Shirt';add('Badge');c.Top=[0x1f4478,0x9c2432,0x286a4c,0x31353d][(q>>>3)&3];c.Bottom=0x1f2227;legs='Trousers';break
  case 'chef':top='Tunic';c.Top=0xe6e4de;c.Bottom=0x3a4048;legs='Trousers';add('Whites');sleeves=false;kit.add('Apron');c.Trim=0xdedcd6;hat='ChefHat';break
  case 'farmer':top=roll(4,2)?'Shirt':'Jacket';c.Top=[0x5a5e3c,0x74402f,0x445c6e][Q(3,3)];add(top==='Shirt'?'Check':'Wool');c.Bottom=0x453f31;legs='Jeans';c.Shoe=0x27391f;feet='Boots';hat='Cap';c.Hat=0x5a5340;break
  case 'postie':top='Jacket';c.Top=0x9a1d25;c.Bottom=0x1e2430;legs=q&1?'Shorts':'Trousers';add('Nylon','Badge');kit.add('Bag');c.Trim=0x9a1d25;c.Shoe=0x1c1f24;break
  case 'railway':top='Jacket';c.Top=0x1f2a40;c.Bottom=0x1f2636;legs='Trousers';add('Tape');kit.add('HiVis');c.Under=0xe8662a;feet='Boots';break
  case 'lifeguard':top='Tee';c.Top=0xd0ac24;c.Bottom=0xa91f26;legs='Shorts';sleeves=false;hat='Cap';c.Hat=0xa91f26;break
  case 'sailor':top='Jumper';add('Knit');c.Top=0x1e3048;c.Bottom=0x1c2430;hat='Beanie';c.Hat=0x1c2430;feet='Boots';break
  case 'steward':top='Shirt';c.Top=0xe6e3da;c.Bottom=0x1a1e24;legs='Trousers';add('Badge');kit.add('Tie');c.Trim=0x1a1e24;feet='Smart';c.Shoe=0x141415;break
  case 'officer':top='Blazer';c.Top=c.Bottom=0x141b2a;legs='Trousers';kit.add('Tie');add('Badge','Wool');hat='Peaked';c.Hat=0xe6e5e0;c.Trim=0x101318;c.Under=0xe8e8e4;feet='Smart';c.Shoe=0x121213;break
  case 'engineer':top='Jacket';c.Top=c.Bottom=0x2c4866;legs='Trousers';add('Cargo');hat='HardHat';c.Hat=0xe0ac24;feet='Boots';break
  case 'singer':c.Top=c.Bottom=q&1?0x8c2038:0x1f1f27;if(woman){top='Dress';sleeves=false}else{top='Blazer';legs='Trousers';kit.add('Tie')}feet='Smart';break
  case 'clown':top='Jumper';add('Stripes','Check');c.Top=[0xd8322c,0x2a6fd0,0xf0b429,0x8a3fb0][(q>>>5)&3];c.Trim=0xe02a24;c.Bottom=[0xf0b429,0xd8322c,0x2f9a5a,0xd8327a][(q>>>5)&3];legs='Trousers';feet='Boots';c.Shoe=[0xd8322c,0x2a6fd0][(q>>>9)&1];girth=1.16;lose('Beard','Moustache','Specs');kit.add('ClownNose');c.Hair=c.Brow=[0xe0452a,0x2f9a5a,0x3a78d8,0xf08a24][(q>>>3)&3];locks='Afro';break
  case 'mascot':top='Jumper';c.Top=c.Bottom=c.Hat=c.Skin=c.Shoe=[0x9a6234,0xd98aa8,0x5a8fc8,0xd8a24a][(q>>>5)&3];legs='Trousers';feet='Boots';c.Sole=0x2a2420;c.White=0xf3e6cc;girth=1.30;belly=.20;tall=.99;lose('Beard','Moustache','Specs');hat=(q>>>6)&1?'MascotRabbit':'MascotBear';locks=null;break
  case 'pirate':if((q>>>5)&1){top='Coat';c.Top=0x8c1f26;c.Trim=0xd8a83a}else{top='Jumper';add('Stripes');c.Top=0xe6e0d0;c.Trim=0xa82228}c.Bottom=0x2a2430;legs='Trousers';feet='Boots';c.Shoe=0x1c1614;hat='Tricorn';c.Hat=0x1b1a1e;c.White=0xcfd6da;if(!woman)kit.add('Beard');break
  case 'cowboy':top='Shirt';add('Check');c.Top=[0xa83228,0x2c5f9c,0x4f7a3a][Q(5,3)];c.Trim=0x3a2416;legs='Jeans';feet='Boots';c.Shoe=0x6b3f20;hat='Stetson';c.Hat=[0x8a5a30,0x2a2422,0xd2b88a][Q(7,3)];if(!woman)kit.add('Moustache');break
  case 'spaceman':top='Bunker';c.Top=c.Bottom=0xe8ebee;legs='Trousers';feet='Boots';c.Shoe=0xd6dade;c.Sole=0x3a4048;c.Trim=0xd89a28;c.White=0xf0f2f4;c.Skin=0xe0702a;kit.add('Rucksack');hat='SpaceHelm';locks=null;lose('Beard','Moustache','Specs');break
  case 'bugler':case 'drummer':top='Blazer';c.Top=0xb3202a;c.Bottom=0x1b2238;c.Under=0xf0efe8;c.Trim=0xe0ac34;legs='Trousers';kit.add('Tie');add('Wool');hat='Peaked';c.Hat=job==='drummer'?0x1f3f8c:0xf0efe8;feet='Smart';c.Shoe=0x141415;lose('Bag');break
 }
 if(legs==='Jeans'&&job!=='farmer'&&job!=='jogger'){c.Bottom=of(denims,6,14);add('Denim')}
 kit.add(top);kit.add(feet);kit.add(top==='Dress'?'BareLegs':legs);if(!sleeves)kit.add('BareArms')
 if(hat){kit.add(hat);if(['Beanie','Cap','SunHat','ChefHat'].includes(hat))add('SoftHat')
  if(['Curls','Quiff','Side','Afro','Mohawk'].includes(locks))locks=woman?'Bun':'Crop'
  if(['HoodUp','FireHelmet','ChefHat','Helmet','Tricorn','Stetson'].includes(hat))locks=woman&&hat!=='HoodUp'?'Bun':'Buzz';else if(hat==='Beanie'&&(locks==='Bun'||locks==='Bob'))locks='Long'}
 if(locks)kit.add(locks)
 return {seed,job,colour:c,kit,wear:has,woman,tall,girth,belly,head,top,legs,feet,hat,locks,sleeves}
}

// ---- The figure shown in Studio ------------------------------------------------
// A plain model with the right size, clothes and colours. The game puts its own
// smooth person in this place, so none of these blocks go into a map.
export const lines={civilian:'Passer-by',worker:'Builder',smart:'Office worker',police:'Police officer',fire:'Firefighter',medic:'Paramedic',trader:'Market trader',barista:'Barista',chef:'Chef',farmer:'Farmer',docker:'Docker',postie:'Postal worker',shop:'Shop assistant',nurse:'Nurse',jogger:'Jogger',child:'Child',sailor:'Sailor',steward:'Ship steward',officer:'Ship officer',engineer:'Ship engineer',guest:'Holidaymaker',singer:'Singer',railway:'Station staff',lifeguard:'Lifeguard',guard:'Security guard',clown:'Clown',mascot:'Mascot',pirate:'Pirate',cowboy:'Cowboy',spaceman:'Spaceman',bugler:'Bugler',drummer:'Drummer'}
export const actions={stand:'Standing',chat:'Talking',phone:'On the phone',wait:'Waiting',look:'Looking around',browse:'Browsing',guard:'On guard',clip:'With a clipboard',serve:'Serving',cook:'Working at a bench',toil:'Hard work',sweep:'Sweeping',kneel:'Kneeling',dance:'Dancing',play:'Playing',fish:'Fishing',train:'Exercising',sit:'Sitting',type:'Sitting at a desk',lounge:'Lying back'}
export const seated=['sit','type','lounge']
if(Object.keys(lines).some(k=>!wear.includes(k)))throw Error('Clothes nobody has')
const arms={serve:['out','out'],cook:['out','out'],type:['out','out'],toil:['out','out'],sweep:['out','out'],clip:['out','out'],fish:['out','out'],phone:['down','ear'],chat:['out','down'],browse:['out','down'],train:['up','up'],dance:['up','out'],play:['up','up'],guard:['back','back']}
export function figure(f,{as='civilian',pose='stand',seat=.46,seed=0}){
 const l=dress(seedOf(seed),as),{colour:c,kit,wear:has,girth}=l,T=l.tall,wood=6
 const sits=seated.includes(pose),kneels=pose==='kneel',short=kit.has('Shorts'),skirt=kit.has('Skirt')||kit.has('BareLegs'),dressed=l.top==='Dress'
 // Everything is measured on somebody 1.75 m tall, facing the viewer.
 const box=(x,y,z,w,h,d,rgb,mat=wood)=>f.b(x*T,y*T,z*T,w*T,h*T,d*T,rgb,mat),both=fn=>{fn(-1);fn(1)}
 const hip=.90,drop=sits?seat/T-hip+.07:kneels?-.40:0,hang=y=>y+drop
 const long=l.top==='Coat'||l.top==='Tunic',W=.36*girth,D=.215*girth,legW=.145*Math.min(1.2,girth),bare=short||skirt
 if(sits||kneels)both(s=>{
  const x=s*.095,y=hang(hip)-.07
  box(x,y,-.21,legW,.15,.46,skirt&&!dressed?c.Bottom:dressed?c.Top:c.Bottom)
  if(kneels){box(x,.02,.12,legW*.85,.12,.44,bare?c.Skin:c.Bottom);return}
  if(y>.12){box(x,.09,-.37,legW*.85,y-.09,.14,bare?c.Skin:c.Bottom);box(x,0,-.42,.105,.09,.27,c.Shoe)}
 })
 else{both(s=>{const x=s*.095
   if(bare){box(x,.09,0,legW*.72,.42,.115,c.Skin);if(short)box(x,.50,0,legW,.42,.17,c.Bottom)}
   else{box(x,.09,0,legW*.88,.42,.145,c.Bottom);box(x,.50,0,legW,.42,.175,c.Bottom);if(has.has('Cargo'))box(x+s*legW*.52,.52,0,.03,.15,.12,c.Bottom)}
   box(x,.025,-.045,.105,.085,.265,c.Shoe);box(x,0,-.045,.112,.027,.275,c.Sole);if(kit.has('Boots'))box(x,.10,.01,.125,.16,.155,c.Shoe)})
  if(skirt){const col=dressed?c.Top:c.Bottom;box(0,.66,0,.37*girth,.26,.235*girth,col);box(0,.52,0,.41*girth,.15,.265*girth,col)}
  if(has.has('Tape')||has.has('FireTape'))both(s=>box(s*.095,.36,0,legW*.93,.055,.155,0xd8dcd6))}
 // Body, from the hips to the shoulders.
 const y0=hang(hip),skin=(y,h,w,d,rgb,z=0)=>box(0,hang(y),z,w,h,d,rgb)
 skin(hip,.05,W*.93,D*.98,dressed?c.Top:c.Bottom);skin(.94,.30,W*.92,D,c.Top);skin(1.23,.17,W*1.06,D*1.02,c.Top);skin(1.39,.055,W*.86,D*.84,c.Top)
 if(l.belly>.02&&!['HiVis','StabVest','Apron','Tie'].some(k=>kit.has(k)))skin(.98,.24,W*.8,.06+l.belly*.3,c.Top,-D/2)
 if(long&&!sits&&!kneels)skin(l.top==='Coat'?.56:.78,l.top==='Coat'?.38:.16,W*1.0,D*1.12,c.Top)
 if(l.top==='Puffer')for(const y of [.95,1.05,1.15,1.25])skin(y,.075,W*1.13,D*1.18,c.Top)
 if(l.top==='Hoodie'){skin(.98,.13,.21,.02,c.Top,-D/2-.012);if(!kit.has('HoodUp'))skin(1.38,.10,.21,.10,c.Top,D/2+.02)}
 if(['Blazer','Coat','Jacket'].includes(l.top)){skin(1.14,.28,.11,.014,l.top==='Jacket'?c.Prop:c.Under,-D/2-.008);if(l.top!=='Jacket')both(s=>box(s*.07,hang(1.12),-D/2-.014,.045,.31,.016,c.Top))}
 if(has.has('Stripes'))for(const y of [1.0,1.12,1.24])skin(y,.035,W*1.075,D*1.05,c.Trim)
 if(has.has('Check'))for(const x of [-.1,0,.1])box(x*girth,hang(.95),-D/2-.006,.022,.45,.014,c.Trim)
 if(kit.has('Tie'))skin(1.08,.33,.045,.02,c.Trim,-D/2-.024)
 if(kit.has('Apron')){skin(sits?.95:.60,sits?.36:.71,W*.8,.02,c.Trim,-D/2-.022);skin(1.30,.12,.13,.02,c.Trim,-D/2-.022)}
 if(kit.has('HiVis')||kit.has('StabVest')){skin(.99,.43,W*1.12,D*1.17,c.Under);if(kit.has('HiVis')){for(const y of [1.06,1.19])skin(y,.05,W*1.135,D*1.19,0xd8dcd6);both(s=>box(s*.115*girth,hang(1.0),0,.05,.424,D*1.195,0xd8dcd6))}else skin(1.27,.07,.20,.02,0xd8dcd6,-D*.585-.01)}
 if(has.has('FireTape'))for(const y of [1.0,1.24])skin(y,.06,W*1.08,D*1.05,0xe2d84a)
 if(has.has('Badge'))box(.09*girth,hang(1.29),-D/2-.016,.06,.03,.012,c.Trim===c.Top?0xe6e6e2:c.Trim)
 // Arms.
 const how=arms[pose]??['down','down'],sleeve=.105*Math.min(1.15,girth),tan=l.sleeves?c.Top:c.Skin
 how.forEach((way,i)=>{const s=i?1:-1,x=s*(W/2+.055),top=hang(1.40),A=(y,z,h,d,rgb,w=sleeve,dx=0)=>box(x+dx,top+y,z,w,h,d,rgb)
  if(way==='up'){A(-.09,0,.32,.115,c.Top);A(.22,0,.25,.09,tan,sleeve*.8);A(.46,0,.10,.07,c.Skin,.075);return}
  A(-.29,0,.29,.125,c.Top)
  if(way==='out'){A(-.32,-.15,.095,.30,tan,sleeve*.85);A(-.315,-.335,.075,.10,c.Skin,.085)}
  else if(way==='ear'){A(-.31,-.09,.09,.20,tan,sleeve*.85);A(-.23,-.13,.32,.085,tan,sleeve*.8);A(.08,-.09,.10,.07,c.Skin,.075,-s*.03);A(.06,-.06,.15,.075,c.Prop,.02,-s*.075)}
  else if(way==='back'){A(-.53,.07,.26,.10,tan,sleeve*.85);A(-.58,.14,.08,.08,c.Skin,.085,-s*.08)}
  else{A(-.54,0,.26,.10,tan,sleeve*.85);A(-.63,0,.10,.09,c.Skin,.075)}
 })
 // Things carried.
 const hand=[W/2+.055,hang(1.40)-.28,-.36]
 if(pose==='sweep'){box(.02,.10,-.40,.028,1.32,.028,0xb98a52);box(.02,0,-.40,.34,.11,.07,0x5a4a34)}
 if(pose==='fish'){for(let i=0;i<8;i++)box(hand[0],hand[1]+.05+i*.15,hand[2]-i*.2,.022,.16,.21,0x3a2f28)}
 if(pose==='clip'){box(0,hand[1]+.02,hand[2]-.02,.23,.018,.30,0x8a6238);box(0,hand[1]+.036,hand[2]-.02,.20,.006,.27,0xf2f0ea)}
 if(kit.has('Rucksack'))skin(1.02,.38,.27,.15,c.Trim,D/2+.075)
 if(kit.has('Bag')){box(-W/2-.13,hang(.86),.03,.09,.25,.29,c.Trim);box(-W/2-.13,hang(1.11),.03,.02,.30,.03,c.Trim)}
 if(kit.has('MedBag'))box(W/2+.17,hang(.62),0,.16,.27,.38,0x1b6b48)
 if(kit.has('Shopping')&&!sits)box(W/2+.06,hang(.44),0,.12,.32,.26,0xe8e3d2)
 // Head: big, like everybody's here.
 const n=1.435,k=l.head,H=(x,y,z,w,h,d,rgb,mat)=>box(x*k,hang(n)+(y-n)*k,z*k,w*k,h*k,d*k,rgb,mat),q=l.locks,hair=c.Hair
 H(0,1.42,.008,.105,.10,.105,c.Skin);H(0,1.515,-.012,.178,.05,.190,c.Skin);H(0,1.56,-.004,.225,.17,.240,c.Skin);H(0,1.725,0,.205,.06,.215,c.Skin);H(0,1.78,0,.155,.025,.165,c.Skin)
 both(s=>{H(s*.118,1.61,.01,.022,.065,.045,c.Skin);H(s*.050,1.668,-.121,.052,.050,.012,0xf4f2ec);H(s*.050,1.675,-.127,.026,.034,.008,c.Eye);H(s*.050,1.733,-.121,.062,.014,.014,c.Brow)
  if(kit.has('Specs')){H(s*.050,1.655,-.134,.078,.010,.008,0x1c1c20);H(s*.050,1.725,-.134,.078,.010,.008,0x1c1c20);H(s*.092,1.655,-.134,.008,.08,.008,0x1c1c20)}})
 H(0,1.615,-.135,.042,.055,.045,c.Skin);H(0,1.572,-.122,.080,.013,.008,has.has('Makeup')?0xb84a52:0x9c5a4c)
 if(kit.has('Beard')){H(0,1.505,-.02,.20,.055,.215,hair);both(s=>H(s*.105,1.53,-.03,.025,.10,.12,hair));H(0,1.588,-.126,.10,.016,.012,hair)}
 if(kit.has('Moustache'))H(0,1.588,-.130,.105,.022,.018,hair)
 if(q&&q!=='HoodUp'){
  const cap=(h,g=0)=>{H(0,1.745,.012,.236+g,h,.245+g,hair);H(0,1.60,.108,.232+g,.16,.045+g,hair)}
  if(q==='Receding'){H(0,1.62,.10,.236,.12,.05,hair);both(s=>H(s*.113,1.63,.045,.018,.11,.10,hair))}
  else if(q==='Mohawk'){H(0,1.79,.01,.045,.10,.24,hair);H(0,1.62,.122,.045,.20,.03,hair)}
  else if(q==='Afro'){H(0,1.70,.02,.33,.19,.32,hair);H(0,1.60,.06,.30,.12,.24,hair)}
  else{cap(q==='Buzz'?.05:q==='Quiff'?.085:q==='Curls'?.095:.068,q==='Curls'?.03:0)
   if(q==='Quiff')H(0,1.80,-.085,.19,.055,.085,hair);if(q==='Side')H(-.03,1.80,-.03,.17,.03,.20,hair)
   if(q!=='Buzz')both(s=>H(s*.118,1.655,.02,.020,.10,.12,hair))
   if(['Long','Wavy','Bob'].includes(q)){const low=q==='Bob'?1.50:1.33;H(0,low,.112,.25,1.76-low,.06,hair);both(s=>H(s*.127,low+.03,.035,.035,1.72-low,.13,hair))}
   if(q==='Bun')H(0,1.76,.13,.12,.11,.10,hair);if(q==='PonyTail'){H(0,1.68,.155,.07,.07,.07,hair);H(0,1.40,.170,.075,.29,.055,hair)}}
 }
 const t=l.hat,C=c.Hat
 if(t==='Beanie'){H(0,1.735,.002,.262,.05,.272,C);H(0,1.78,.002,.235,.065,.245,C)}
 else if(t==='Cap'){H(0,1.74,.004,.250,.085,.260,C);H(0,1.742,-.175,.19,.018,.11,C)}
 else if(t==='HardHat'){H(0,1.74,0,.285,.03,.315,C);H(0,1.765,0,.255,.075,.265,C);H(0,1.835,0,.07,.02,.25,C)}
 else if(t==='Peaked'){H(0,1.735,0,.250,.045,.260,c.Trim);H(0,1.78,-.006,.300,.045,.310,C);H(0,1.732,-.165,.19,.014,.08,0x101114);H(0,1.755,-.137,.035,.045,.014,0xd8dadc)}
 else if(t==='Helmet'){H(0,1.735,0,.275,.03,.295,C);H(0,1.76,0,.245,.10,.255,C);H(0,1.855,0,.19,.075,.195,C);H(0,1.80,-.135,.05,.06,.014,0xd8dadc)}
 else if(t==='FireHelmet'){H(0,1.70,.01,.295,.13,.310,C);H(0,1.825,.01,.23,.035,.25,C);H(0,1.715,-.17,.24,.07,.015,0x8fb4c4,5)}
 else if(t==='ChefHat'){H(0,1.74,0,.245,.10,.255,0xf0eee8);H(0,1.83,0,.300,.12,.310,0xf0eee8)}
 else if(t==='SunHat'){H(0,1.745,0,.44,.02,.44,C);H(0,1.76,0,.245,.08,.255,C)}
 else if(t==='HoodUp'){H(0,1.755,.02,.280,.07,.285,c.Top);H(0,1.46,.125,.28,.31,.05,c.Top);both(s=>H(s*.130,1.46,.02,.03,.31,.20,c.Top))}
 return l
}
export const person={
 group:'People',label:'Person',place:'centre',options:{as:'civilian',pose:'stand',seat:.46},range:{seat:[.3,1.2,.01]},model:true,
 choices:{as:Object.entries(lines),pose:Object.entries(actions)},names:{as:'Who they are',pose:'What they are doing',seat:'Height of the seat / m'},
 note:'A model to choose by. The game puts its own person here, with the same build, hair and clothes.',
 draw(f,o){
  figure(f,o)
  // All that is built: a stud in the ground, which the person belongs to.
  f.b(0,0,0,.04,.01,.04,0x97948c,0);f.who(o.pose??'stand',0,seated.includes(o.pose)?o.seat??.46:0,0,2,{as:o.as??'civilian',p:1,look:(o.seed??0)%looks})
 }}
