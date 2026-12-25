// The container ship: 144 m, six container bays and a stern full of
// machinery, with the crew's block standing over it. Boxes are hollow, stacked
// in cell guides below and between lashing bridges on deck.
import {Yard,hullForm,M,C,S,shade,pick,rnd,always,yaw,tilt} from './shipyard.mjs'
import * as R from './shiprooms.mjs'
const {metal,glass,wood,lit,lamp,stone}=M,both=f=>{f(-1);f(1)},times=(n,f)=>{for(let i=0;i<n;i++)f(i,(i+.5)/n)}
const D=5.2,T=-5.4,B=-1.6,A=2,P1=2.3,P2=-1.55,LID=8,H=2.9,X0=-53.9,X1=-37.9,Z=11,L=[0,1,2,3,4,5,6].map(i=>D+i*H),ROOF=D+7*H
const W=0xf1f0ea,hullRgb=0x1f5a4c,deckRgb=0x7d4038,grey=0x9aa5a2,yellow=0xd9b23c,dark=0x59636a,PITCH=13.9,BAYS=6,bayAt=i=>-35.3+i*PITCH
// The lines whose boxes she carries: colour, lettering and name.
const lines=[[0x8fb3c4,0x1b3b55,'MAERSK'],[0x2f7a4f,0xf2f0e8,'EVERGREEN'],[0xd9772e,0xf2f0e8,'HAPAG LLOYD'],[0xc9a94a,0x2a2a2a,'MSC'],[0x2a4a86,0xf2f0e8,'CMA CGM'],[0xc23f7c,0xf2f0e8,'ONE'],[0x8a3a32,0xf2f0e8,'TRITON'],[0xb9bdba,0x22445f,'COSCO'],[0x7b5a44,0xf2f0e8,'TEXTAINER'],[0x3d6f86,0xf2f0e8,'SEACO']]
const BL=12.2,BW=2.44,BH=2.59
// One forty-foot box, its underside at y. `see` says which sides show.
export function container(Y,x,y,z,seed,see={},{cold=false,open=false}={}){
 const [body,ink,name]=pick(lines,seed),c=cold?0xe9ecea:shade(body,Math.round((rnd(seed,2)-.5)*26)),d=shade(c,-22),t=.05,top=y+BH
 Y.b(x,y,z,BL,.14,BW,dark);Y.b(x,top-t,z,BL,t,BW,see.top?c:d)
 both(s=>{const w=z+s*(BW/2-t/2),show=s>0?see.right:see.left;Y.b(x,y+.14,w,BL,BH-.14-t,t,c)
  if(show){times(16,(i,u)=>Y.b(x+(u-.5)*(BL-.3),y+.2,w+s*.035,.34,BH-.34,.03,i%2?d:shade(c,8)));Y.b(x,top-.13,w+s*.03,BL,.13,.06,d);Y.b(x,y,w+s*.03,BL,.15,.06,d)
   if(show>1){Y.b(x,y+.92,w+s*.05,name.length*.98+.5,1.06,.02,c);Y.sign(cold?'REEFER':name,x,y+1.02,w+s*.07,.86,cold?0x2f6f98:ink,s>0?0:2,metal)}}})
 const bow=x+BL/2,aft=x-BL/2
 Y.b(bow-t/2,y+.14,z,t,BH-.14-t,BW-.1,shade(c,-8));if(!open)Y.b(aft+t/2,y+.14,z,t,BH-.14-t,BW-.1,shade(c,-4))
 both(s=>{Y.b(aft-.02,y,z+s*(BW/2-.08),.1,BH,.16,d);Y.b(bow+.02,y,z+s*(BW/2-.08),.1,BH,.16,d)});Y.b(aft-.02,top-.12,z,.1,.12,BW,d);Y.b(bow+.02,top-.12,z,.1,.12,BW,d)
 if(open)both(s=>{Y.b(aft-.55,y+.14,z+s*(BW/2-.1),1.1,BH-.3,.05,c);Y.b(aft-.55,y+.3,z+s*(BW/2-.05),.04,BH-.6,.05,C.steel)})
 else{Y.b(aft-.03,y+.14,z,.04,BH-.3,.03,C.black);for(const k of [-.82,-.36,.36,.82])Y.b(aft-.05,y+.1,z+k,.04,BH-.2,.04,C.steel);both(s=>Y.b(aft-.07,y+1.05,z+s*.55,.03,.05,.36,C.steel));Y.b(aft-.045,y+1.7,z+.6,.02,.3,.7,0xf2f0e8,lit)}
 if(cold){Y.b(bow+.05,y+.3,z,.1,2,2,0xc3cbcd);Y.b(bow+.11,y+1.5,z,.03,.7,1.5,C.ink);Y.b(bow+.12,y+.6,z-.5,.03,.5,.6,C.black);Y.b(bow+.12,y+.7,z+.5,.03,.12,.12,0x6fe08a,lit)}else times(4,(i,u)=>Y.b(bow+.03,y+.2,z+(u-.5)*2,.04,BH-.4,.28,i%2?d:c))
 if(see.top)times(8,(i,u)=>Y.b(x+(u-.5)*BL,top,z,.5,.025,BW-.1,d))
 // What is inside, for when a box is torn open.
 if(open||rnd(seed,5)<.34)Y.inside(()=>{const k=seed%5;times(k===4?3:6,(i,u)=>{const X=x+(u-.5)*(BL-1.2),q=rnd(seed+i,3);if(k===0)both(s=>{Y.b(X,y+.16,z+s*.55,1.3,.12,1,C.oak,wood);Y.b(X,y+.28,z+s*.55,1.2,.7+q,.95,pick([0xb98a5a,0xc9a878,0xa8794c],i+seed),wood)});else if(k===1)Y.put('fridge',X,y+.14,z,i%2?0:2);else if(k===2)times(4,(j)=>Y.b(X,y+.14+j*.5,z,1.5,.46,2,pick(R.cloths,seed+i+j),wood));else if(k===3)both(s=>Y.put('washer',X,y+.14,z+s*.6,s>0?2:0));else{Y.b(X,y+.14,z,2.4,.5,1.7,C.oak,wood);Y.b(X,y+.64,z,2.1,1.1,1.3,0x4a7a62);Y.b(X+.5,y+1.74,z,.6,.3,.6,C.steel)}})})
}
export function containerShip({name='Sandhaven Trader',seed=5}={}){
 const form=hullForm({name,half:72,beam:13,draft:6.4,deck:D,flare:LID,bow:.46,bowPower:2,deckBow:.66,transom:.8,flat:.84,round:2.6,walls:[-36.2,5.55],tonnes:12600,ahead:9.5,astern:3.2,thrust:6200,turn:.06,lag:2.5,centre:-1.6,eye:[X1-2.7,L[6]+1.65,0],wheel:[X1-1.8,L[6]+1,0]})
 const Y=new Yard(form),at=(x,y=D)=>form.at(x,y);Y.as(7,()=>{
 Y.hull({colour:hullRgb,deckRgb,deckMat:metal,step:4,fine:1,top:{y:LID,paint:()=>hullRgb,skip:(a)=>a<54}})
 both(s=>{Y.sign('SANDHAVEN LINE',-12,1.35,s*13.03,3,0xf2f0e8,s>0?0:2,metal);Y.b(-13,.92,s*13.02,88,.14,.03,0xf2f0e8);for(const x of [-60,-4,26]){for(let i=0;i<9;i++)Y.b(x,-3.2+i*.42,s*(at(x,0)+.02),.34,.1,.03,0xf2f0e8)}})
 // Rudders and screws under the stern.
 both(s=>{Y.b(-70.6,-6.2,s*4.6,1.9,4.6,.34,0x8e3a30);Y.b(-68.6,-4.6,s*4.6,1.4,.7,.7,C.brass);for(let k=0;k<4;k++)Y.b(-68.6,-4.25-1.05,s*4.6+(k%2?1:-1)*(k<2?.55:-.55)*1.3,.3,1.05+(k<2?1.1:0),.7,C.brass,yaw(metal,.4))})

 // ================= Boxes. Six bays forward of the block.
 const taken=new Map(),key=(b,r,t)=>b+'/'+r+'/'+t
 for(let i=0;i<BAYS;i++){
  const x=bayAt(i),e=x+BL,m=x+BL/2,lim=Math.min(at(x),at(e)),wide=lim>12.6,rows=[];for(let r=-5;r<5;r++){const z=(r+.5)*2.49;if(wide||Math.abs(z)+1.22+1.6<=lim)rows.push([r,z])}
  const inner=wide?8:rows.length,half=inner*1.245+.1,flat=Math.abs(at(x)-at(e))<.02
  // The hatch: a coaming with stays, and covers laid across it.
  both(s=>{Y.b(m,D,s*half,BL,LID-D-.34,.12,grey);times(9,(k,u)=>Y.b(x+u*BL,D,s*(half+.12),.1,LID-D-.4,.18,shade(grey,-18)));Y.b(m,D+1.5,s*(half+.1),BL,.08,.14,shade(grey,-18));Y.b(s>0?e:x,D,0,.12,LID-D-.34,half*2,grey);times(Math.round(half),(k,u)=>Y.b((s>0?e:x)+s*.1,D,(u-.5)*half*2,.12,LID-D-.4,.1,shade(grey,-18)));if(i%2===0){Y.b(m+3,D+.25,s*(half+.22),.7,1.1,.22,C.red);Y.b(m+3,D+.45,s*(half+.35),.46,.7,.03,0xf2f0e8,lit)}Y.b(m-3.4,D+.5,s*(half+.16),1.1,.7,.12,yellow)})
  times(3,(k,u)=>Y.b(m,LID-.34,(u-.5)*2*half*1.0,BL+.3,.34,2*half/3-.05,shade(0x8c5046,k%2?6:-4)))
  if(flat)Y.hole(x+.3,e-.3,-half+.3,half-.3,D)
  if(wide)both(s=>{for(const X of [x+.5,m,e-.5]){Y.b(X,D,s*12.3,.24,LID-D-.2,.24,grey);Y.b(X,LID-.2,s*11.3,.3,.2,2.3,grey)}})
  // How high each row is stacked. Lower towards the bow, for the view.
  const most=[5,5,4,5,4,3][i],high=r=>i===2&&Math.abs(r+.5)<3?1:Math.max(1,most-(rnd(i*17+r,9)<.3?1:0)-(rnd(i*7+r,4)<.12?1:0))
  for(const [r] of rows)for(let t=0;t<high(r);t++)taken.set(key(i,r,t),1)
  rows.forEach(([r,z])=>{for(let t=0;t<high(r);t++){const n=seed+i*101+r*13+t*7+500,left=!taken.has(key(i,r-1,t)),right=!taken.has(key(i,r+1,t)),up=!taken.has(key(i,r,t+1)),far=v=>v?(Math.abs(r+.5)>3?2:1):0;container(Y,m,LID+t*BH,z,n,{left:far(left),right:far(right),top:up},{cold:t<2&&rnd(n,8)<.16});if(up)both(s=>both(q=>Y.b(m+s*(BL/2-.1),LID+(t+1)*BH,z+q*1.1,.2,.06,.2,C.steel)))}
   // Machinery and boats lashed down in the middle of bay three.
   if(i===2&&high(r)===1){const y=LID+BH;Y.b(m,y,z,11.6,.16,2.3,0x8a3a32);both(s=>Y.b(m+s*5.7,y+.16,z,.16,1.6,2.3,0x8a3a32));const k=(r+5)%3;if(k===0){Y.put('tractor',m-2.6,y+.16,z,1);Y.put('tractor',m+2.6,y+.16,z,1)}else if(k===1){Y.b(m,y+.16,z,8,1.5,1.9,0xb98a5a,wood);times(5,(q,u)=>Y.b(m+(u-.5)*7.6,y+.16,z,.12,1.56,2,C.oak,wood))}else{Y.b(m,y+.3,z,7,.9,1.8,0xf2f0e8,wood);Y.b(m+3.8,y+.5,z,.8,.7,1.1,0xf2f0e8,wood);Y.b(m-.6,y+1.2,z,3,.7,1.4,0x2f6f98,wood);Y.b(m-.6,y+1.5,z,2.6,.3,1.44,C.ink,glass)}}})
  // Rods crossed over the ends of the lowest boxes.
  for(const [,z] of rows)both(s=>both(q=>Y.b(m+s*(BL/2+.16),LID+BH*.5-1.45,z,.035,2.9,.035,C.steel,(q>0?(3<<28|((Math.round(.62*1024)+4096)<<15)):(1<<28|((Math.round(.62*1024)+4096)<<15)))>>>0)))
  // Lashing bridge ahead of the bay, with two floors for the men to work from.
  const g=e+.85,span=rows.length*1.245;{for(let k=0;k<=rows.length;k+=2)Y.b(g,D,-span+k*2.49,.2,LID+BH*2+.1-D,.2,W);both(s=>Y.b(g,D,s*(span-.08),.2,LID+BH*2+.1-D,.2,W))
   for(const y of [LID,LID+BH,LID+BH*2]){Y.b(g,y-.08,0,1.1,.08,span*2,shade(grey,-10));both(s=>{Y.b(g+s*.53,y+.98,0,.045,.045,span*2,yellow);Y.b(g+s*.53,y+.5,0,.03,.03,span*2,yellow);times(rows.length+1,(k,u)=>Y.b(g+s*.53,y,(u-.5)*2*span,.04,1,.04,yellow))})}
   both(s=>{const z=s*(span-.5);both(q=>Y.b(g,D,z+q*.2,.05,LID+BH*2+1-D,.05,yellow));for(let y=D+.3;y<LID+BH*2;y+=.36)Y.b(g,y,z,.04,.035,.4,yellow);Y.b(g,LID+BH*2+1,s*(span-1.6),.3,.22,.3,C.cool,lamp)})
   for(let k=1;k<4;k++)Y.b(g,D+.08,0,.12,.12,span*1.9,shade(grey,-26+k*4))}
  if(i%2)both(s=>Y.post(g,D,s*(half-2),s>0?0:2))
 }
 // ================= The side decks, rails, pipes and lamps along them.
 Y.edge(-71.6,54,D,{top:W});for(let x=-36;x<48;x+=3){const w=Math.min(at(x),at(x+3));both(s=>{if(w>12.5){Y.b(x+1.5,D+.12,s*(w-.36),3,.12,.12,C.red);if((x+90)%6===0)Y.b(x+1.5,LID-.38,s*11.3,.5,.08,.2,C.cool,lamp)}})}
 both(s=>{for(const x of [-69,-57,-34,2,40])R.bollards(Y,x,D,s*(at(x)-.75));for(const x of [-30,-2,26])Y.post(x,D,s*11.5,s>0?0:1);Y.put('lifebuoy',-36.5,D,s*12.5,s>0?0:2)})
 // ================= The bow: a breakwater, a raised deck and its store.
 {const y=LID;Y.floor(54,71.9,y,.18,deckRgb);Y.bulwark(54,72,y,x=>1.15+.7*((x-54)/18)**2,hullRgb,{cap:hullRgb});for(let x=55;x<70;x+=2)both(s=>Y.b(x,y,s*(at(x,y)-.32),.08,1,.5,shade(hullRgb,20)))
  Y.b(71.4,y,0,.5,1.6,1,hullRgb)
  Y.wall(54.1,-at(54.1)+.1,54.1,at(54.1)-.1,D,LID-D-.18,.14,W,metal,[{at:0,w:1.1,h:2.1}]);both(s=>Y.flight(50.2,s*(at(54)-1.15),D,LID,1,.95,{rgb:dark,tread:grey,rail:yellow,open:true,guard:false}));Y.rail(54,-at(54)+1.75,54,at(54)-1.75,LID,W,W);both(s=>Y.rail(54,s*(at(54)-.55),54,s*(at(54,LID)-.1),LID,W,W))
  Y.inside(()=>{const id=Y.room('Bosun\'s store',54.2,66,-7.5,7.5,D,LID-D-.2);Y.door(id,-1,54.1,0,1.08,2,2.08);both(s=>{R.shelves(Y,56,62,s*4.6,D,2.6,s+4,'Boxes',-s);for(let i=0;i<4;i++){const x=56+i*2;for(let k=0;k<3;k++){Y.b(x,D+k*.18,s*2.6,1.1-k*.12,.18,1.1-k*.12,pick([0xd8c79a,0x4a7fa0,0xe8e4d8],i+k),wood)}}Y.post(58,D,s*1.4,s>0?0:2)});Y.b(64.6,D,0,1.4,2.4,1.2,0x4a5053);R.workshop(Y,62.4,64,-2.6,2.6,D,2.6,3);Y.lights(55,64,-4,4,LID,{every:4,rgb:C.cool})})
  both(s=>{R.windlass(Y,60.5,y,s*3,s);R.winch(Y,56.6,y,s*6.4,1);R.bollards(Y,62,y,s*(at(62)-1.3));R.bollards(Y,67,y,s*(at(67)-.9));Y.b(68.2,1.6,s*(at(68,2.6)+.25),1.3,2.4,.3,C.ink);Y.b(68.2,1.4,s*(at(68,2.6)+.3),2.2,.4,.3,C.ink);Y.post(58,y,s*4.6,1);Y.b(66,y,s*1.1,.6,.9,.6,W);Y.b(66,y+.9,s*1.1,.9,.16,.9,W)})
  Y.b(55.4,y,0,.7,9.5,.7,W);Y.b(55.4,y+7.2,0,1.4,.12,3,W);both(s=>{Y.b(55.7,y+7.35,s*1.2,.34,.34,.5,C.cool,lamp);Y.b(55.4,y+4.8,s*.9,.1,.1,1.8,W)});Y.b(55.4,y+9.5,0,.3,.3,.3,0xffffff,lamp);for(let q=.4;q<7;q+=.4)Y.b(55,y+q,0,.04,.04,.42,yellow)
  Y.b(53,D,0,.16,2.1,at(53)*1.3,W);times(7,(k,u)=>Y.b(52.6,D,(u-.5)*at(53)*1.24,.7,1.7,.12,W));Y.title(name,61.5,LID-1.05,.72,0xf2f0e8)}
 // ================= The stern: mooring winches and the boat on its ramp.
 both(s=>{R.winch(Y,-67.6,D,s*5.8,2+s);R.winch(Y,-67.6,D,s*9.4,4+s);Y.post(-66,D,s*7.6,3);both(k=>Y.b(-65.2+k*.8,D,s*3.4,.16,4.2+k*.55,.16,W))});Y.rail(-71.6,-at(-71.6)+.2,-71.6,at(-71.6)-.2,D,W,W,{bars:3})
 both(s=>{Y.b(-67.4,D+4,s*1.25,10.6,.24,.22,W,tilt(metal,.42));both(k=>Y.b(-67.4+k*3.2,D,s*1.25,.24,k>0?5.2:2.5,.24,W))})
 {const o=0xe8702a,m=tilt(wood,.42),along=(d,h)=>[-67.2+d*Math.cos(.42)-h*Math.sin(.42),D+4.4+d*Math.sin(.42)+h*Math.cos(.42)],bit=(d,h,l,t,w,c,q=wood)=>{const [x,y]=along(d,h);Y.b(x,y-t/2,0,l,t,w,c,tilt(q,.42))};bit(0,.9,7.6,1.1,2.5,o);bit(0,.3,6.8,.4,1.6,0xf0ece2);bit(.2,1.7,6.2,.7,2.1,shade(o,14));bit(-4.1,.9,.9,.8,1.7,o);bit(-4.6,.9,.4,.5,1,o);bit(0,1.42,7.8,.1,2.6,0xf4f1ea);bit(2.4,2.3,1.3,.7,1.2,shade(o,-10));bit(2.4,2.4,1.34,.3,1.24,C.ink,glass);bit(3.9,1.2,.1,1,.8,C.ink)}
 Y.sign(name,-72.1,D-1.5,0,.8,0xf2f0e8,3,metal);Y.sign('SANDHAVEN',-72.1,D-2.6,0,.55,0xf2f0e8,3,metal);Y.b(-71.6,D,0,.09,3.6,.09,W);Y.b(-72.3,D+2.7,0,1.3,.8,.03,0xb5333a,wood)
 // The funnel casing, and boats either side of it.
 {const x=-60.4;Y.c(x-3,x+3,D,ROOF-4,-4,4,W,metal);Y.b(x,ROOF-4,0,6.4,.16,8.4,dark);for(let i=0;i<8;i++){const y=ROOF-3.84+i*.85,k=1-i*.018;for(const [l,w] of [[5.2,3.6],[4.6,4.6],[3.4,5.2]])Y.b(x-.2,y,0,l*k,.87,w*k,i<2?hullRgb:i<5?0xd9772e:i<6?0xf2f0e8:hullRgb)}both(s=>{Y.sign('SL',x-.2,ROOF-1,s*2.62,2,0xf2f0e8,s>0?0:2,metal);times(3,(i,u)=>Y.b(x-.2+(u-.5)*3,ROOF+2.9,s*.8,.6,1.4,.6,C.black));for(let y=D+3;y<ROOF-6;y+=2.9){times(6,(i,u)=>Y.b(x+(u-.5)*4,y,s*4.03,.5,1.1,.06,shade(W,-40)))}R.lifeboat(Y,x+.6,D+1.6,s*12.9,s,{l:6.6})});for(let y=D+.4;y<ROOF-4;y+=.38)Y.b(x-3.12,y,0,.05,.04,.5,yellow);Y.solid(x-3,x+3,D,ROOF+3,4)}

 // ================= The crew's block. Seven floors about one stair.
 const E=X1-X0,sx0=X0+.1,sx1=X0+4.8,cx=X0+6.1,h=H-.22,pass=[4.6,5.8],halls=[],wallRgb=0xe6e5dc,trim=dark
 for(let i=0;i<8;i++){const y=D+i*H;if(i)Y.deck(X0,X1+(i===7?.8:0),-Z,Z,y,.2,i===7?W:0xcfcabd)
  if(i&&i<7){for(const s of [-1,1])Y.deck(X0-3,X1,s>0?Z:-13,s>0?13:-Z,y,.16,0x6f8a80);Y.deck(X0-3,X0,-Z,Z,y,.16,0x6f8a80);both(s=>{Y.rail(X0-3,s*12.88,X1,s*12.88,y,C.teak,W,{bars:3});Y.rail(X1-.06,s*11.05,X1-.06,s*12.85,y,C.teak,W)});Y.rail(X0-2.92,-12.85,X0-2.92,-4.3,y,C.teak,W);Y.rail(X0-2.92,4.3,X0-2.92,12.85,y,C.teak,W);Y.rail(X0-2.92,-4.3,X0-2.92,4.3,y,C.teak,W)
   both(s=>{for(const x of [X0-2.7,X0+4,X0+10,X1-.3])Y.b(x,y-H,s*12.7,.14,H-.16,.14,W);Y.b(X0+8,y-.3,s*11.2,.5,.08,.2,C.lamp,lamp);Y.put('lifebuoy',X1-1.2,y,s*11.25,s>0?0:2)})}
  if(i<6)both(s=>Y.flight(i%2?X0+8.2:X0+.8,s*12.4,y,y+H,1,.8,{rgb:W,tread:grey,rail:yellow,open:true}))}
 const frontWin=(n,w=1.4)=>Array.from({length:n},(_,k)=>({at:-Z+(2*Z)*(k+.5)/n,w,h:1,sill:1,glass:true,frame:C.dark}))
 for(let i=0;i<6;i++){const y=L[i];both(s=>Y.wall(X0,s*Z,X1,s*Z,y,h,.14,W,metal,(i===0||i===1?[1,3,5,7,9,11,13,15]:i<4?[0,1,2,3,4].map(k=>(k+.5)*3.2):[0,1,2,3].map(k=>(k+.5)*4)).map(k=>({at:X0+k,w:i<2?.7:1.3,h:i<2?.7:.95,sill:1.1,glass:true,frame:C.dark}))));Y.wall(X1,-Z,X1,Z,y,h,.14,W,metal,i?frontWin(8):[]);Y.wall(X0,-Z,X0,Z,y,h,.14,W,metal,[{at:-5.2,w:1,h:2.08},{at:5.2,w:1,h:2.08},{at:-8.6,w:.7,h:.7,sill:1.2,glass:true},{at:8.6,w:.7,h:.7,sill:1.2,glass:true}])}
 Y.inside(()=>{
  // Each floor: a passage along either side of the stair, a passage across
  // between them, a public room ahead and stores beside the stair.
  for(let i=0;i<6;i++){const y=L[i],well=Y.room('Stairs',sx0,sx1,-1.5,1.5,y,h),cross=Y.room('Cross passage',sx1,cx,-4.6,4.6,y,h),P={};halls[i]=well
   both(s=>{P[s]=Y.room(s>0?'Starboard passage':'Port passage',X0+.1,X1-.1,s>0?4.6:-5.8,s>0?5.8:-4.6,y,h);Y.door(P[s],-1,X0,s*5.2,.98,2,2.06);Y.door(cross,P[s],(sx1+cx)/2,s*4.6,1.1,always,2.3)});Y.door(well,cross,sx1,0,2.6,always,2.4)
   R.carpet(Y,X0+.1,cx,-1.45,1.45,y,0x4a5f66,stone);R.carpet(Y,sx1,cx,-4.6,4.6,y,0x4a5f66,stone);both(s=>{R.carpet(Y,X0+.1,X1-.1,s>0?4.6:-5.8,s>0?5.8:-4.6,y,i>3?0x3f5870:0x4a5f66,i>3?wood:stone);Y.b((cx+X1)/2,y+.95,s*4.72,X1-cx-.4,.05,.05,C.oak,wood);Y.lights(X0+1,X1-1,s*5.2-.05,s*5.2+.05,y+H,{every:3,size:[.7,.18],rgb:C.cool})
    // Notices, extinguishers and pipes along the passage.
    times(3,(k,u)=>{const x=X0+7+u*8.4;Y.b(x,y+1.25,s*4.68,.9,.6,.03,C.oak,wood);Y.b(x-.2,y+1.32,s*4.7,.36,.46,.02,pick([0xffffff,0xe9d08a,0x9fc7d6],k+i),wood);Y.b(x+.2,y+1.38,s*4.7,.28,.34,.02,pick([0xffffff,0xe0a0a8,0xd6e6ea],k+i*2),wood);Y.b(x+.95,y+.5,s*4.72,.16,.55,.16,C.red);Y.b(x+.95,y+1.05,s*4.72,.07,.12,.07,C.ink)});Y.b(X0+15,y+1.75,s*4.68,.7,.24,.03,0x2f8f5a,lit);both(q=>Y.b((X0+X1)/2,y+h-.2,s*(5.2+q*.42),E-.4,.09,.09,q>0?0xc4cdd0:0xb9503a))
    // Stores beside the stair.
    const j=Y.cell('Store',P[s],sx0,sx1,s>0?1.5:-4.6,s>0?4.6:-1.5,y,h,{x:X0+2.4,z:s*4.6,w:.88,style:3});Y.wall(sx0,s*4.6,sx1,s*4.6,y,h,.09,wallRgb,wood,[{at:X0+2.4,w:.9,h:2.05,trim}]);Y.wall(sx0,s*1.5,sx1,s*1.5,y,h,.09,wallRgb,wood);Y.wall(sx1,s*1.5,sx1,s*4.6,y,h,.09,wallRgb,wood)
    if(i%3===0)R.shelves(Y,X0+.4,X0+4.5,s*2,y,h,i*5+s,i?'Linen':'Boxes',s);else if(i%3===1){times(4,(k,u)=>{const x=X0+.3+u*4.3;Y.b(x,y,s*2.1,.9,.4,.5,0xffffff,lit);Y.b(x,y+.4,s*1.8,.5,.5,.2,0xffffff,lit);Y.b(x+.55,y,s*2.5,.05,1.9,1.4,0x9fb9c4,wood)});Y.b(X0+3.9,y,s*4.2,1,.85,.45,0xffffff,lit)}else times(4,(k,u)=>{const x=X0+.4+u*4;Y.b(x,y,s*2,.7,.95,.7,0xf4f4f0,lit);Y.b(x,y+.3,s*2.36,.4,.4,.03,C.ink,glass);Y.b(x,y+1.15,s*2,.7,.85,.65,0xe2e6e4)});Y.lamp(X0+2.4,s*3,.6,.25,y+H,C.cool)})
   Y.wall(sx1,-1.5,sx1,1.5,y,h,.09,wallRgb,wood,[{at:0,w:2.6,h:2.4}]);both(s=>Y.wall(sx1,s*4.6,cx,s*4.6,y,h,.09,wallRgb,wood,[{at:(sx1+cx)/2,w:1.1,h:2.3}]));Y.lamp((sx1+cx)/2,0,.25,.8,y+H,C.cool);Y.sign(['UPPER DECK','A DECK','B DECK','C DECK','D DECK','E DECK'][i],cx-.07,y+1.6,-2.9,.26,C.navy,3)
   // Stairs, back and forth in two lanes.
   Y.flight(i%2?X0+4.35:X0+.95,i%2?.75:-.75,y,y+H,i%2?-1:1,1,{going:.22,rgb:dark,tread:0x7f8b8d,rail:yellow})
   // The public room ahead, between the passages.
   const front=['Cargo office','Crew mess','Day room','Gymnasium','Officers\' lounge','Conference room'][i],id=Y.cell(front,cross,cx,X1-.1,-4.6,4.6,y,h,{x:cx,z:0,w:1.38,style:i>3?5:1,h:2.1});both(s=>{Y.wall(cx,s*4.6,X1-.1,s*4.6,y,h,.09,wallRgb,wood)});Y.wall(cx,-4.6,cx,4.6,y,h,.09,wallRgb,wood,[{at:0,w:1.4,h:2.12,trim}]);const a=cx+.2,b=X1-.2;R.carpet(Y,cx+.05,X1-.1,-4.55,4.55,y,[0x5f6f70,0x8f9a96,0x6e4a3a,0x3f4a52,0x2f4a63,0x7a2f36][i],i<2?stone:wood)
   both(s=>times(3,(k,u)=>R.picture(Y,a+.9+u*(b-a-1.8),y+1.55,s*4.54,-s,i*9+k*3+s,i>3?1.3:.9,.6)));Y.b(a-.1,y+1.5,2.4,.04,.8,1.4,C.oak,wood);times(4,(k,u)=>Y.b(a-.07,y+1.58,1.85+u*1.1,.02,.3+.1*(k%2),.22,pick([0xffffff,0xe9d08a,0x9fc7d6],k+i),wood));Y.b(a-.08,y+2.05,-2,.05,.4,.4,0xffffff,lit);Y.b(a-.05,y+2.23,-2,.02,.03,.16,C.ink)
   if(i===0){R.console_(Y,b-1.2,y,0,6,1,3);both(s=>{Y.put('desk',a+1.6,y,s*3.4,s>0?2:0);Y.put('filing',a+4,y,s*4.1,s>0?2:0);Y.post(a+1.6,y,s*2.3,s>0?0:2,{job:3})});Y.put('whiteboard',b-3.6,y,4.4,2)}
   else if(i===1)R.crewMess(Y,a,b,-4.5,4.5,y,h,3)
   else if(i===2){R.lounge(Y,a,b,-4.4,4.4,y,h,4,3.3);Y.put('bookcase',a+.3,y,3.4,1,{seed:2})}
   else if(i===3)R.gym(Y,a,b,-4.5,4.5,y,h,2)
   else if(i===4){R.lounge(Y,a,b-.3,-4.4,1,y,h,7,3.2);R.bar(Y,(a+b)/2,y,2.7,-1,4.6,{seed:4})}
   else{R.table(Y,(a+b)/2,y,0,6,1.7,{cloth:C.walnut,seed:3});both(s=>times(6,(k,u)=>{R.chair(Y,(a+b)/2+(u-.5)*5.6,y,s*1.35,s>0?2:0,C.navy);Y.post((a+b)/2+(u-.5)*5.6,y,s*1.35,s>0?2:0,{seat:.46,job:3})}));Y.put('sideboard',a+2,y,4.2,2);Y.b(b,y+1,-3.4,.05,1,1.7,C.black)}
   Y.lights(a+.4,b-.4,-4,4,y+H,{every:3.2,size:[.8,.3]})
   // Rooms along the ship's sides.
   both(s=>{const D2=Z-5.8-.07,z=s*5.8,za=s>0?5.8:-Z,zb=s>0?Z:-5.8
    if(i>1){const n=i<4?5:4,w=(E-.2)/n;for(let k=0;k<n;k++)R.cabin(Y,'Ocean',X0+.1+(k+.5)*w,y,z,s,D2,h,900+i*40+k*3+(s>0?20:0),{first:!k,w,hall:P[s],corr:wallRgb})
     if(i===5)for(let k=0;k<n;k++)Y.b(X0+.1+(k+.5)*w,y+2.12,s*5.72,.9,.16,.02,C.brass)
     return}
    const parts=i===0?(s>0?[['Fire control',5,x=>{R.switchboard(Y,x[0]+.3,x[1]-.3,s*10.4,-s,y,2);times(4,(k,u)=>{const X=x[0]+.4+u*(x[1]-x[0]-.8);Y.b(X,y,s*8,.36,1.5,.36,C.red);Y.b(X,y+1.5,s*8,.12,.2,.12,C.brass)})}],['Ship\'s office',5.4,x=>{Y.put('desk',x[0]+1.5,y,s*9.6,s>0?2:0);Y.put('desk',x[1]-1.5,y,s*9.6,s>0?2:0);Y.put('filing',x[0]+.6,y,s*7,1);Y.post(x[0]+1.5,y,s*8.6,s>0?0:2,{job:3});Y.put('cooler',x[1]-.5,y,s*6.6,3)}],['Hospital',5.4,x=>R.medical(Y,x[0]+.1,x[1]-.1,5.9,10.8,y,h,3)]]:
      [['Changing room',5.4,x=>{both(q=>times(5,(k,u)=>{const X=x[0]+.4+u*(x[1]-x[0]-.8);Y.b(X,y,s*(q>0?10.5:7.6),.8,1.9,.5,0x4a6a86);Y.b(X,y+1.4,s*(q>0?10.5:7.6)-s*.26,.5,.1,.02,C.ink)}));Y.b((x[0]+x[1])/2,y,s*9,3.6,.42,.4,C.oak,wood);times(5,(k,u)=>Y.b(x[0]+.5+u*4.2,y+1,s*8.02,.4,.9,.2,pick([C.safety,yellow,C.safety],k),wood));Y.post((x[0]+x[1])/2,y,s*8.5,0)}],['Laundry',5.4,x=>R.laundry(Y,x[0]+.2,x[1]-.2,-10.8,-6,y,h,2,{x:(x[0]+x[1])/2,s:-1})],['Paint store',5,x=>{both(q=>R.shelves(Y,x[0]+.3,x[1]-.3,s*(q>0?10.4:7.4),y,h,q+8,'Tins',-s*q))}]]):
      (s>0?[['Galley',10.4,x=>R.galley(Y,x[0]+.1,x[1]-.1,6.3,10.8,y,h,4)],['Cold room',5.4,x=>R.coldRoom(Y,x[0]+.3,x[1]-.3,7.2,10.7,y,h,'MEAT',1)]]:[['Officers\' mess',8.4,x=>{R.carpet(Y,x[0]+.05,x[1]-.05,za,zb,y,0x7a2f36);both(q=>{R.table(Y,(x[0]+x[1])/2+q*2,y,s*8.4,2.6,1.1,{seed:3+q});both(k=>both(u=>{const X=(x[0]+x[1])/2+q*2+u*.7,zz=s*8.4+k*.95;R.chair(Y,X,y,zz,k>0?2:0,C.navy);Y.post(X,y,zz,k>0?2:0,{seat:.46,job:3})}))});Y.put('sideboard',x[0]+1.4,y,s*10.6,0)}],['Provisions',7.4,x=>R.pantry(Y,x[0]+.1,x[1]-.1,-10.8,-6,y,h,5,'Tins')]])
    let x=X0+.1;parts.forEach(([n,l,fn],k)=>{const e=k===parts.length-1?X1-.1:x+l,mid=(x+e)/2;Y.cell(n,P[s],x,e,za,zb,y,h,{x:mid,z,w:.94,style:3});Y.wall(x,z,e,z,y,h,.09,wallRgb,wood,[{at:mid,w:.96,h:2.05,trim}]);if(k<parts.length-1)Y.wall(e,s*5.85,e,s*Z-s*.07,y,h,.09,wallRgb,wood);fn([x,e]);R.plaque(Y,n,mid,y+2.14,s*5.73,.13,C.navy,s>0?2:0,0xf2f0e8);Y.lights(x+.5,e-.5,za+.5,zb-.5,y+H,{every:2.8,size:[.8,.25],rgb:C.cool});x=e})
   })
   R.ceiling(Y,X0+.1,X1-.1,-Z+.1,Z-.1,y+H,0xeceae2)}
  // ---- The bridge.
  const y=L[6],hh=H-.2;Y.deck(X0+7,X1+.4,-15.4,-Z,y,.2,0x6f8a80);Y.deck(X0+7,X1+.4,Z,15.4,y,.2,0x6f8a80);R.carpet(Y,X0+.1,X1-.1,-Z+.1,Z-.1,y,0x46545c);both(s=>R.carpet(Y,X0+7.1,X1-.1,s>0?Z:-15.3,s>0?15.3:-Z,y,0x46545c))
  const helm=Y.room('Bridge',X0+7,X1,-15.4,15.4,y,hh),back=Y.room('Stairs',X0+.1,X0+7,-1.6,1.6,y,hh);Y.door(back,helm,X0+7,0,1.4,3,2.1);Y.wall(X0+7,-Z,X0+7,Z,y,hh,.1,wallRgb,wood,[{at:-6,w:.92,h:2.05,trim},{at:0,w:1.42,h:2.12,trim},{at:6,w:.92,h:2.05,trim}])
  both(s=>{Y.wall(X0+.1,s*1.6,X0+7,s*1.6,y,hh,.09,wallRgb,wood);const id=Y.cell(s>0?'Radio room':'Chart room',helm,X0+.1,X0+7,s>0?1.6:-Z,s>0?Z:-1.6,y,hh,{x:X0+7,z:s*6,w:.9,style:3});
   if(s>0){R.switchboard(Y,X0+.6,X0+6,2.1,1,y,6);R.console_(Y,X0+1,y,7,5,-1,5);Y.b(X0+4.4,y,9.9,2.4,1.9,.9,0xb9c6c1)}else{Y.b(X0+3.4,y,-6.4,3.6,.95,1.6,C.oak,wood);Y.b(X0+3.4,y+.95,-6.4,3.3,.02,1.3,0xd6e6ea,lit);times(5,(k,u)=>Y.b(X0+3.4+(u-.5)*3,y+.98,-6.4+(k%2-.5)*.5,.5,.02,.05,C.brass));Y.put('bookcase',X0+1.2,y,-10.7,0,{seed:4});Y.put('sofa',X0+4.6,y,-10.3,0);Y.post(X0+3.4,y,-5.2,2,{job:3})}Y.lights(X0+.8,X0+6.4,s>0?2.4:-10.4,s>0?10.4:-2.4,ROOF,{every:3.2})})
  for(const [z,w,k] of [[0,3.4,1],[-4.8,3.2,2],[4.8,3.2,3],[-9,2.4,4],[9,2.4,5]])R.console_(Y,X1-1.3,y,z,w,-1,k);both(s=>{Y.b(X1-2.9,y,s*2.2,.14,.5,.14,C.steel);Y.b(X1-2.9,y+.5,s*2.2,.62,.12,.62,C.navy,wood);Y.b(X1-3.18,y+.62,s*2.2,.12,.8,.56,C.navy,wood);Y.b(X1-1.2,y,s*14,.9,1.05,1.2,0x2f3a42);Y.b(X1-1.3,y+1.05,s*14,.6,.04,.9,0x1d4668,lit);Y.b(X0+8.6,y,s*7.6,1,.95,2.6,C.oak,wood);Y.b(X0+8.6,y+.95,s*7.6,.9,.02,2.3,0xd6e6ea,lit);Y.post(X0+9.6,y,s*7.6,3,{job:3})});Y.b(X1-1.86,y,0,.2,1,.2,C.walnut,wood);R.helm(Y,X1-1.95,y+.92);Y.b(X1-2.6,y+hh-.5,0,.3,.24,1.4,C.ink);Y.b(X1-2.77,y+hh-.44,0,.02,.12,1.1,0xe0503f,lit)
  Y.lights(X0+7.6,X1-1,-14,14,ROOF,{every:3.2,size:[.3,.2],rgb:0xffe0b0})
 })
 {const y=L[6],hh=H-.2,pane=(n,a,b,w)=>Array.from({length:n},(_,k)=>({at:a+(b-a)*(k+.5)/n,w,h:1.35,sill:.95,glass:true,frame:C.dark}));Y.wall(X1,-15.4,X1,15.4,y,hh,.14,W,metal,pane(18,-15.3,15.3,1.6));both(s=>{Y.wall(X0+7,s*15.4,X1,s*15.4,y,hh,.14,W,metal,pane(4,X0+7.1,X1-.1,1.95));Y.wall(X0+7,s*Z,X0+7,s*15.4,y,hh,.14,W,metal,[{at:s*13.4,w:2.6,h:1.3,sill:.95,glass:true,frame:C.dark}]);Y.wall(X0,s*Z,X0+7,s*Z,y,hh,.14,W,metal,[{at:X0+3.5,w:1.6,h:.95,sill:1.1,glass:true,frame:C.dark}]);Y.deck(X0+6.8,X1+.8,s>0?Z:-15.7,s>0?15.7:-Z,ROOF,.2,W);for(const x of [X0+8,X1-1])Y.b(x,y-1.6,s*13.4,.22,1.7,4.6,W,(1<<28|((Math.round(-s*.35*1024)+4096)<<15))>>>0)});Y.wall(X0,-Z,X0,Z,y,hh,.14,W,metal,[{at:0,w:1.6,h:.9,sill:1.2,glass:true}])
  // On the roof: masts, domes, a compass and the horn.
  const m=X0+9;Y.b(m,ROOF,0,1.1,6.4,1.1,W);Y.b(m,ROOF+3,0,2.6,.14,6,W);Y.b(m,ROOF+5.2,0,2,.14,4,W);both(s=>{Y.b(m,ROOF+3.14,s*2.3,.34,.5,.34,C.dark);Y.b(m,ROOF+3.64,s*2.3,.24,.26,3,0xe9e6da);Y.b(m,ROOF+5.34,s*1.7,.12,2.4,.12,W);Y.b(X0+3,ROOF,s*6,1.2,.6,1.2,W);Y.b(X0+3,ROOF+.6,s*6,1.6,1.4,1.2,0xfafaf6,wood);Y.b(X0+3,ROOF+.6,s*6,1.2,1.4,1.6,0xfafaf6,wood);Y.b(X1-1.4,ROOF,s*6,.5,.9,.5,C.steel);Y.b(X1-1.2,ROOF+.9,s*6,.8,.6,.7,W);Y.b(X1-.78,ROOF+.95,s*6,.05,.5,.56,C.cool,lamp);Y.rail(X0,s*10.8,X1,s*10.8,ROOF,W,W);Y.rail(X0+.1+(s>0?E-.2:0),-10.8,X0+.1+(s>0?E-.2:0),10.8,ROOF,W,W)});Y.b(m,ROOF+6.4,0,.3,.3,.3,0xffffff,lamp);Y.b(X1-3,ROOF,0,.6,1.3,.6,C.oak,wood);Y.b(X1-3,ROOF+1.3,0,.5,.3,.5,C.brass);both(s=>Y.b(X1-3,ROOF+.9,s*.45,.24,.24,.24,s>0?0x2f7a4f:C.red))}

 // ================= Below: engines aft under the block, then the box holds.
 Y.inside(()=>{
  const half=(x,y)=>at(x,y)-.55;for(let y=T;y<B-.2;y+=.62){const w=at(-68.4,y)-.05;Y.wall(-68.4,-w,-68.4,w,y,Math.min(.62,B-.1-y),.1,0xb9bfb4,metal)}Y.platform(-68.4,-36.4,T,0x77827f,metal,{t:.08,inset:.17});Y.platform(-71.9,-36.4,B,0x8f9a96,metal,{inset:.17});Y.platform(-71.9,-36.4,A,0xa9b0a8,metal,{inset:.17});Y.platform(-36,5.4,T,0x6f5a50,metal,{t:.08,inset:.17});Y.platform(5.7,63,T,0x6f5a50,metal,{t:.08,inset:.17})
  Y.machinery([-50,-4],[-50,4])
  // The stair in the block carries on down to the engineers' deck.
  Y.flight(X0+4.4,.75,A,D,-1,.95,{going:.21,rgb:dark,tread:0x7f8b8d,rail:yellow})
  both(s=>{const S=s>0,z=(a,b)=>S?[a,b]:[-b,-a],face=S?2:0,away=S?0:2
   // Ways down to the engine room from the open deck, under a small house.
   Y.flight(-62.1,s*9.5,A,D,1,.95,{hatch:S?2:0,rgb:dark,tread:0x7f8b8d,rail:yellow,going:.24,guard:false})
   const n=Y.wells.length;Y.flight(-60.5,s*9.4,T,B,1,.9,{rgb:dark,tread:0x7f8b8d,rail:yellow,open:true,going:.23});Y.flight(-55.8,s*11.4,B,A,-1,.9,{rgb:dark,tread:0x7f8b8d,rail:yellow,open:true,going:.23});Y.wells.length=n
   // The main engine, three decks of it, with rails round the opening above.
   Y.hole(-57.8,-42,S?1.9:-7.3,S?7.3:-1.9,B);both(q=>Y.rail(-57.8,s*(4.6+q*2.78),-42,s*(4.6+q*2.78),B,yellow,dark));for(const x of [-57.88,-41.92])Y.rail(x,s*1.9,x,s*7.3,B,yellow,dark)
   Y.put('shipEngine',-50,T,s*4.6,away,{l:13,h:5.6,c:S?0x6f8f7a:0x5f8f86});Y.put('propShaft',-64,T,s*4.6,0,{l:11.6});Y.b(-64,T,s*2.6,12,.06,1.1,0x4b565c)
   times(3,(i)=>Y.put('shipGenerator',-52.4+i*4.6,T,s*10.4,face,{c:i%2?0x4a7a96:0xd0a13c}));[[-28,1.2,.16,0xb3543a],[0,.9,.12,0x4a7a96],[2,8.6,.2,0xc4cdd0]].forEach(([,q,r,c],i)=>R.pipe(Y,-68,-37,B-.55-i*.1,s*q,r,c));R.pipe(Y,-60,-37,A-.6,s*8.2,.22,0xc9b23c);R.pipe(Y,-60,-37,A-.5,s*11.9,.14,0x3f7a5c)
   R.tank(Y,-40.6,-37,...z(7,11),T,2.6,0x8a6a48,'FUEL OIL');Y.put('valveChest',-38.8,T,s*1.1,away,{w:3.4});Y.put('shipPumps',-63.6,T,s*7.4,face,{n:2});Y.put('crewLockers',-39,T,s*6.2,face,{w:2.6})
   both(q=>{Y.post(-50+q*5,T,s*8.4,q>0?1:3,{job:4});Y.post(-49+q*5.5,B,s*8.6,q>0?2:face,{job:4})});Y.lights(-68,-37,...z(1,11),B,{every:5.2,rgb:C.cool})
   // The middle deck: the control room, switchboards, the workshop and spares.
   Y.wall(-41.4,s*.1,-41.4,s*half(-41.4,B),B,3.4,.1,0xcfd6d2,metal,[{at:s*2.6,w:2.6,h:1.3,sill:1,glass:true},{at:s*5.6,w:2.2,h:1.3,sill:1,glass:true},{at:s*8.4,w:1,h:2.05}]);Y.leaf(-41.4,B,s*8.4,.98,3,true);R.console_(Y,-40.2,B,s*4,5.4,-1,5);Y.put('shipSwitchboard',-38.9,B,s*12.1,face,{w:4.4});Y.put('telegraph',-40.4,B,s*7.2,S?3:1);both(q=>Y.post(-38.8,B,s*(4+q*1.5),3,{job:4}));Y.put('filing',-37,B,s*1,3);Y.put('desk',-37.4,B,s*6.6,3)
   Y.put('shipSwitchboard',-48,B,s*12.05,face,{w:9});R.workshop(Y,-69.4,-62.6,...z(.5,6.4),B,3.3,2+s);Y.wall(-61.8,s*.1,-61.8,s*half(-61.8,B),B,3.4,.1,0xcfd6d2,metal,[{at:s*7.4,w:1.2,h:2.05}]);R.shelves(Y,-68,-63,s*9.2,B,3.3,s+3,'Boxes',-s);Y.put('spareScrew',-59.8,B,s*2.4,away);Y.lights(-69,-37,...z(1,11),A,{every:5.2,rgb:C.cool})
   // The top deck: steering gear, stores, lockers and the workshops.
   Y.put('steeringGear',-68.6,A,s*3.6,1);Y.wall(-65.2,s*.1,-65.2,s*half(-65.2,A),A,2.95,.1,0xcfd6d2,metal,[{at:s*8.4,w:1,h:2.05}]);Y.leaf(-65.2,A,s*8.4,.98,2,true);Y.post(-67,A,s*7.2,3,{job:4})
   R.pantry(Y,-64.6,-56.8,...z(.6,6.2),A,2.9,s+6);Y.wall(-65.1,s*6.5,-56,s*6.5,A,2.95,.09,0xe3e6e0,wood,[{at:-59.4,w:1.2,h:2.05}]);Y.put('crewLockers',-50,A,s*12.2,face,{w:5});Y.put('firePoint',-54.6,A,s*12.3,face)
   if(S){R.coldRoom(Y,-46.8,-42.2,1.6,7,A,2.8,'FISH',2);R.coldRoom(Y,-41.6,-37,1.6,7,A,2.8,'MEAT',1);R.pantry(Y,-46.8,-37,8.8,12.2,A,2.9,4,'Tins')}else{R.workshop(Y,-47,-37,-7,-.6,A,2.9,3);R.shelves(Y,-46.6,-37,-11.9,A,2.9,7,'Boxes',1);Y.b(-52,A,-4,3.4,1.2,1.7,0x4a7a62);Y.b(-52,A+1.2,-4,1.4,.7,1.1,C.steel)}
   Y.lights(-69,-37,...z(1,11),D-.1,{every:5,rgb:C.cool});both(q=>Y.post(-51+q*4,A,s*8.4,q>0?1:3,{job:4}))
   // A little house over the way down.
   Y.outside(()=>{Y.wall(-62.9,s*8.75,-56.95,s*8.75,D,2.2,.1,W,metal);Y.wall(-62.9,s*10.25,-56.95,s*10.25,D,2.2,.1,W,metal);Y.wall(-62.9,s*8.75,-62.9,s*10.25,D,2.2,.1,W,metal);Y.wall(-56.95,s*8.75,-56.95,s*10.25,D,2.2,.1,W,metal,[{at:s*9.5,w:.98,h:2.05}]);Y.b(-59.9,D+2.2,s*9.5,6.3,.12,1.7,W);Y.leaf(-56.95,D,s*9.5,.96,2,true);Y.lamp(-59.9,s*9.5,.6,.2,D+2.5,C.cool,.3);Y.put('ventCowl',-61.4,D+2.32,s*9.5,1,{h:1.8})})
   // Two galleries along the ship's side past the holds, and stairs between.
   for(const [a,b,k] of [[-36.1,5.4,0],[5.7,48.4,1]]){const walks=[0,1,2,3,4,5].map(i=>bayAt(i)+BL+.85).filter(g=>g>a&&g<b&&g!==5.55)
    for(const y of [P1,P2])for(let x=a;x<b-.5;x+=2.51){const e=Math.min(b,x+2.51),o=Math.min(at(x,y),at(e,y))-.1,i0=o-2.45;if(i0<1)continue
      Y.deck(x,e,S?i0:-o,S?o:-i0,y,.1,y===P1?0x8f9a96:0x7f8a87);const cuts=walks.filter(g=>y===P1&&g+.55>x&&g-.55<e);let p=x;for(const g of [...cuts,99]){const q=Math.min(e,g-.55);if(q-p>.2)Y.rail(p,s*(i0+.05),q,s*(i0+.05),y,yellow,dark,{every:2.6});p=g+.55}
      if(Math.round((x-a)/2.51)%2===0)Y.b(x+1.2,y+2.2,s*(o-.3),.5,.08,.2,C.cool,lamp);Y.b(x+1.2,y+1.5,s*(o-.12),2.51,.16,.16,y===P1?C.red:0x4a7a96);Y.b(x+1.2,y+1.75,s*(o-.1),2.51,.09,.09,0xc4cdd0);if(Math.round((x-a)/2.51)%5===2)Y.put('firePoint',x+1.2,y,s*(o-.35),face)}
    const zz=s*10.95;Y.flight(a+1.6,zz,P1,D,1,.8,{hatch:k?(S?3:1):(S?5:4),rgb:dark,tread:0x7f8b8d,rail:yellow,going:.23});const m=Y.wells.length;Y.flight(a+8.4,zz,P2,P1,1,.8,{rgb:dark,tread:0x7f8b8d,rail:yellow,open:true,going:.23});Y.flight(a+15.4,s*10.95,T,P2,1,.8,{rgb:dark,tread:0x7f8b8d,rail:yellow,open:true,going:.23});Y.wells.length=m
    for(const x of [a+23,a+32])if(at(x,P1)>12){Y.post(x,P1,s*12,1);if(x<a+30)Y.post(x,T,s*11.2,face)}
   }
   // The fore peak: stores on one floor, pumps and the thruster on the next.
   Y.post(52,P1,s*3,1);Y.post(51.6,P2,s*2.4,1,{job:4});R.shelves(Y,49.4,54,s*(at(54,P1)-.5),P1,2.6,s+12,'Tins',-s);for(let i=0;i<3;i++)for(let k=0;k<3;k++)Y.b(50+i*1.8,P1+k*.18,s*1.3,1.2-k*.12,.18,1.2-k*.12,pick([0xd8c79a,0x4a7fa0,0xe8e4d8],i+k+(S?1:0)),wood);Y.put('shipPumps',52.6,P2,s*4.6,face,{n:3});Y.put('valveChest',51,P2,s*.7,away,{w:3});Y.put('crewLockers',57,P1,s*2.4,face,{w:2.4});Y.lights(49,57,...z(1,5),D-.1,{every:4,rgb:C.cool});Y.lights(49,57,...z(1,5),P1,{every:4,rgb:C.cool})
   Y.b(55.4,T,s*2,1.7,1.7,3.6,0x3f6a86);Y.b(55.4,T+1.7,s*1.6,1,1.5,1,0xd0a13c)
  })
  Y.floor(47.7,59.8,P1,.1,0x8f9a96,metal,{inset:.17});Y.floor(48.4,59.8,P2,.1,0x7f8a87,metal,{inset:.17});both(s=>Y.rail(48.5,s*.1,48.5,s*(at(48.4,P2)-2.6),P2,yellow,dark));for(const [y0,y1] of [[P2,.4],[.4,P1],[P1,D-.2]]){const w=at(59.8,y0)-.05;Y.wall(59.8,-w,59.8,w,y0,y1-y0,.1,0xb9bfb4,metal)}
  // ---- Boxes in the holds, deep between their guides.
  const down=new Map(),k=(i,r,t)=>i+'/'+r+'/'+t,list=[]
  for(let i=0;i<BAYS;i++){const x=bayAt(i),e=x+BL,tiers=Math.abs(at(x)-at(e))<.02?5:4;for(let r=-4;r<4;r++){const z=Math.sign(r+.5)*(1.4+(r<0?-r-1:r)*2.49);for(let t=0;t<tiers;t++){const y=T+.02+t*BH;if(Math.abs(z)+1.22>Math.min(at(x,y),at(e,y))-(t?2.66:1.7))continue;if(i===2&&(t>1||(r+t)%3===0))continue;if(t===tiers-1&&rnd(i*9+r,3)<.25)continue;down.set(k(i,r,t),1);list.push([i,r,t,x+BL/2,y,z])}
     if(Math.abs(z)+1.2<Math.min(at(x,0),at(e,0))-2.6)both(q=>both(w=>Y.b(x+BL/2+q*(BL/2+.12),T,z+w*1.24,.1,D-T-.4,.1,shade(grey,-24))))}
   // A cross walk and its lamps in the gap ahead of the bay.
   const g=e+.85;if(i!==2)both(s=>{const w=Math.min(at(g-1.3,P1),at(g+1.3,P1))-2.6;if(w>2){Y.deck(g-.5,g+.5,s>0?.1:-w,s>0?w:-.1,P1,.08,0x8f9a96);both(q=>i===BAYS-1&&q>0||Y.rail(g+q*.5,s*.3,g+q*.5,s*(w-.02),P1,yellow,dark));for(const z of [3,7])if(z<w){Y.b(g,D-.7,s*z,.3,.2,.6,C.cool,lamp);Y.b(g,-1.9,s*z,.3,.2,.6,C.cool,lamp)}}})}
  for(const [i,r,t,x,y,z] of list)container(Y,x,y,z,seed+i*57+r*11+t*3+40,{left:!down.has(k(i,r-1,t))&&r!==0?1:0,right:!down.has(k(i,r+1,t))&&r!==-1?1:0,top:!down.has(k(i,r,t+1))},{open:i===2&&t===0&&r%2===0})
 })
 })
 // ---- What it touches the quay with, and the walk round it.
 for(let x=-72;x<72;x+=6){const b=x+6;Y.solid(x,b,-6.4,x>=54?LID+1:D+.9,Math.max(.6,(at(x,2)+at(b-.01,2))/2))}for(let i=0;i<BAYS;i++){const x=bayAt(i),l=Math.min(at(x),at(x+BL)),w=l>12.6?12.4:Math.floor((l-1.6)/2.49)*2.49;Y.solid(x,x+BL,D+.9,LID+BH*[5,5,4,5,4,3][i],w)}Y.solid(X0-3,X1,D+.9,ROOF,12.9);Y.solid(X0+7,X1+.4,L[6],ROOF,15.4)
 for(const p of Y.posts)if((p.code>>4&15)===0)p.code|=pick([7,4,7,3],Math.round(p.x*7+p.z*3))<<4
 Y.stop('Forecastle',57,LID,0,0).stop('Side deck',-20,D,11.7,0).stop('Box hold',-9,P1,11.6,-1.2).stop('Engine room',-59.6,B,6.4,0).stop('Crew mess',X0+7,L[1],0,0).stop('Bridge',-40.8,L[6],0,0)
 return Y.finish()
}
