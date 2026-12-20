// Floor-plan input is in local metres. All outputs are ordinary destructible boxes.
export const tools=['Room','Wall','Doorway','Window','Brick wall','Floor','Foundation','Stairs','Roof','Cellar','Kitchen','Pipe','Cable','Fence']
export const linear=['Wall','Doorway','Window','Brick wall','Pipe','Cable','Fence']
export function architecture(spec){
 const {kind,a,b,base=0,height=3,thickness=.18,floor=0,part=kind}=spec
 if(kind==='Cellar'&&(floor!==-1||base>=0))throw Error('Use level -1 and a below-ground base for a cellar')
 if(!tools.includes(kind)||![a,b].every(v=>Array.isArray(v)&&v.length===2&&v.every(Number.isFinite))||
 ![height,base,thickness].every(Number.isFinite)||height<.1||height>15||thickness<.03||thickness>1||
 !Number.isInteger(floor)||floor< -1||floor>7||typeof part!=='string'||!part.trim())throw Error('Invalid construction parameters')
 const t=thickness,H=height,W=Math.abs(b[0]-a[0]),D=Math.abs(b[1]-a[1]),X=(a[0]+b[0])/2,Z=(a[1]+b[1])/2
 const blocks=[],brick='#a54e37',wood='#925934',stone='#9b968b',cream='#e1d3b4',iron='#384345'
 function box(label,x,y,z,w,h,d,mat,color,props){
 if(Math.min(w,h,d)<.001||blocks.length>=15000)throw Error('Invalid or oversized assembly')
 blocks.push({part:part+' / '+label,p:[x,base+y+h/2,z],s:[w,h,d],mat,color,level:floor,floor:Math.max(0,floor),...props})
 }
 if(Math.max(W,D)>60||Math.max(W,D)<.15)throw Error('Use a span between 0.15 and 60 m')
 if(!linear.includes(kind)&&Math.min(W,D)<.2)throw Error('Drag a rectangle at least 20 cm wide')
 function wall(x,z,length,turn,openings=[],courses=false){
 const emit=(name,u,y,w,h,d,mat,color,off=0)=>turn?box(name,x+off,y,z+u,d,h,w,mat,color):box(name,x+u,y,z+off,w,h,d,mat,color)
 const body=(l,r,y,h)=>{
 if(r-l<.0001||h<.0001)return
 if(!courses)return emit('Masonry',(l+r)/2,y,r-l,h,t,3,brick)
 const n=Math.ceil(h/.09)
 for(let i=0;i<n;i++){
 const m=Math.ceil((r-l)/.235),step=(r-l)/m
 for(let j=0;j<m+i%2;j++){
 const left=Math.max(l,l+(j-i%2*.5)*step),right=Math.min(r,l+(j+1-i%2*.5)*step)
 emit('Brickwork',(left+right)/2,y+i*h/n,right-left,h/n,t,3,['#92422f','#aa5439','#af6246','#9d4732','#aa5038'][(j*7+i*3+Math.floor(j/3))%5])
 }
 }
 }
 let cursor=-length/2
 for(const hole of [...openings].sort((u,v)=>(u.offset??0)-(v.offset??0))){
 const {offset=0,width=1.12,sill=0,clear=2.18}=hole,l=offset-width/2,r=offset+width/2,top=sill+clear
 if(![offset,width,sill,clear].every(Number.isFinite)||width<.45||clear<.45||sill<0||l<cursor+.06||r>length/2-.06||top>H-.1)throw Error('Opening needs clear space at both sides and above')
 body(cursor,l,0,H);body(l,r,0,sill);body(l,r,top+.09,H-top-.09)
 emit('Lintel',offset,top,width,.09,t,0,stone)
 for(let side of [-1,1])emit('Jamb',offset+side*(width-.065)/2,sill,.065,clear,t+.045,6,cream)
 emit('Head',offset,top-.065,width-.13,.065,t+.045,6,cream)
 if(sill>0){
 emit('Sill',offset,sill,width-.13,.07,t+.14,6,cream)
 emit('Mullion',offset,sill+.07,.04,clear-.135,.075,6,cream)
 for(let sign of [-1,1]){
 emit('Sash',offset+sign*(width-.09)/4,sill+clear*.5,(width-.17)/2,.045,.075,6,cream)
 for(let j=0;j<2;j++)emit('Glazing',offset+sign*(width-.09)/4,sill+(j?.5*clear+.045:.07),(width-.17)/2,clear/2-(j?.11:.07),.018,5,'#86b2bb')
 }
 }
 cursor=r
 }
 body(cursor,length/2,0,H)
 }
 if(linear.includes(kind)){
 const turn=D>W,L=Math.max(W,D)
 if(Math.min(W,D)>.0001)throw Error('Wall and service runs must follow a grid axis')
 if(kind==='Cable'||kind==='Pipe'){
 const size=kind==='Pipe'?.048:.019,c=kind==='Pipe'?'#ba734d':iron
 box('Run',X,0,Z,turn?size:L,size,turn?L:size,4,c)
 for(let i=0;i<Math.ceil(L);i++){
 const u=(i+.5)*L/Math.ceil(L)-L/2
 box('Clip',X+(turn?0:u),-.01,Z+(turn?u:0),turn?size+.02:.03,size+.02,turn?.03:size+.02,4,'#88847a')
 }
 }else if(kind==='Fence'){
 const n=Math.ceil(L/.17)
 for(let i=0;i<n;i++){const u=(i+.5)*L/n-L/2;box('Pickets',X+(turn?0:u),0,Z+(turn?u:0),turn?.045:L/n*.88,H,turn?L/n*.88:.045,6,wood)}
 for(let y of [.2,.72])box('Rails',X+(turn?.05:0),y*H,Z+(turn?0:.05),turn?.055:L,.075,turn?L:.055,6,'#794631')
 }else wall(X,Z,L,turn,spec.openings??(kind==='Doorway'?[{}]:kind==='Window'?[{width:1.55,sill:.86,clear:1.46}]:[]),kind==='Brick wall')
 }else if(kind==='Room'||kind==='Cellar'){
 if(Math.min(W,D)<2*t+.3)throw Error('Room too narrow for these walls')
 for(let side of [-1,1]){
 wall(X,Z+side*(D-t)/2,W,false,side===1?spec.openings:[])
 wall(X+side*(W-t)/2,Z,D-2*t,true)
 }
 if(kind==='Cellar')box('Excavated slab',X,-t,Z,W,t,D,0,stone,{excavate:true})
 }else if(kind==='Floor'||kind==='Foundation'){
 const cut=spec.well
 if(cut){
 const [x,z,w,d]=cut,dx=x-X,dz=z-Z
 if(![x,z,w,d].every(Number.isFinite)||w<=0||d<=0||Math.abs(dx)+w/2>=W/2||Math.abs(dz)+d/2>=D/2)throw Error('Stairwell must fit inside slab')
 for(const sign of [-1,1]){
 let span=(W-w)/2-sign*dx
 box('Side slab',X+sign*(W-span)/2,-t,Z,span,t,D,0,stone)
 span=(D-d)/2-sign*dz
 box('Landing',x,-t,Z+sign*(D-span)/2,w,t,span,0,stone)
 }
 }else box('Slab',X,-t,Z,W,t,D,0,stone)
 if(kind==='Foundation')for(const sign of [-1,1])box('Footing',X+sign*(W-t)/2,-t*3,Z,t,t*2,D,0,'#696a62')
 }else if(kind==='Stairs'){
 const turn=(spec.axis??(W>D?0:2))===0,n=Math.ceil(H/.195),run=(turn?W:D)/n,wide=turn?D:W
 if(run<.19||wide<.6)throw Error('Stair run too short or width below 60 cm')
 for(let i=0;i<n;i++){
 const k=(i+.5)/n
 box('Treads',turn?a[0]+(b[0]-a[0])*k:X,i*H/n,turn?Z:a[1]+(b[1]-a[1])*k,turn?run:wide,H/n,turn?wide:run,6,i%2?'#845335':wood)
 }
 }else if(kind==='Roof'){
 if(W<2*t+.1)throw Error('Roof narrower than gables')
 const half=Math.max(2,Math.ceil(D/.32/2)),step=D/(2*half),lift=H/half
 for(const side of [-1,1]){
 for(let i=0;i<half;i++){
 const rise=lift*i,z=Z+side*(D/2-(i+.5)*step)
 box('Slate',X,rise,z,W+.22,lift+.038,step,4,i%2?'#474950':'#51565e')
 if(i)for(const end of [-1,1])box('Gables',X+end*(W-t)/2,0,z,t,rise,step,3,brick)
 for(const end of [-1,1])box('Bargeboards',X+end*(W+.24)/2,rise,z,.036,lift+.074,step,6,cream)
 }
 box('Fascia',X,-.11,Z+side*(D/2+.037),W+.22,lift+.121,.074,6,cream)
 box('Gutters',X,-.064,Z+side*(D/2+.124),W+.24,.079,.102,4,iron)
 }
 box('Ridge',X,H+.038,Z,W+.25,.105,.165,3,'#77473b')
 }else if(kind==='Kitchen'){
 if(W<1.8||D<.5||D>1.2)throw Error('Use a counter at least 1.8 m long and 0.5–1.2 m deep')
 const n=Math.max(3,Math.round(W/.62)),w=W/n
 for(let i=0;i<n;i++){
 const x=X-W/2+(i+.5)*w,z=Z+D/2
 box('Plinth',x,0,Z,w,.11,D-.09,6,iron)
 box('Carcass',x,.11,Z-.018,w,.75,D-.036,6,'#415850')
 box('Worktop',x,.86,Z,w,.05,D+.05,0,'#cfc4b0')
 for(let j=0;j<3;j++){
 box('Drawer',x,.112+j*.25,z-.018,w-.014,.239,.036,6,'#527469')
 box('Brass pull',x,.285+j*.25,z+.017,w*.36,.022,.034,4,'#c99856')
 }
 if(i===0){
 box('Hob',x,.91,Z,w-.04,.025,D*.8,4,iron)
 for(let sign of [-1,1])for(let s of [-1,1])box('Burner',x+sign*w*.22,.935,Z+s*D*.2,.135,.018,.135,4,'#777b79')
 }else if(i===n-1){
 box('Basin',x,.91,Z,w-.09,.025,D*.68,4,'#889699')
 box('Tap',x,.91,Z-D*.4,.035,.31,.035,4,'#b4c2c2')
 box('Spout',x,1.185,Z-D*.25,.035,.035,.3*D,4,'#b4c2c2')
 }
 }
 }
 return blocks
}

// Cut one flat plate while preserving its original native row on the largest remainder.
export function stairwell(doc,{a,b,floor,base}){
 if(![a,b].every(p=>Array.isArray(p)&&p.length===2&&p.every(Number.isFinite))||!Number.isFinite(base))throw Error('Invalid stairwell')
 const w=Math.abs(a[0]-b[0]),d=Math.abs(a[1]-b[1]),x=(a[0]+b[0])/2,z=(a[1]+b[1])/2
 if(Math.min(w,d)<.62)throw Error('Allow at least 62 cm of clearance')
 const plates=doc.blocks.filter(v=>(v.level??v.floor??0)===floor&&v.mat===0&&!v.excavate&&v.s[1]<=1&&
 Math.abs(v.p[1]+v.s[1]/2-base)<.01&&Math.abs(v.p[0]-x)+w/2<v.s[0]/2-.02&&Math.abs(v.p[2]-z)+d/2<v.s[2]/2-.02)
 if(plates.length!==1)throw Error('Draw inside one concrete slab at this level’s base height')
 const old=plates[0],[u,y,v]=old.p,[W,t,D]=old.s
 const slabs=architecture({kind:'Floor',floor,base:y+t/2,thickness:t,a:[u-W/2,v-D/2],b:[u+W/2,v+D/2],well:[x,z,w,d]})
 return {old,blocks:slabs.map(({s,p})=>({...old,s,p})).sort((a,b)=>b.s[0]*b.s[2]-a.s[0]*a.s[2])}
}
