// Hair and hats, all laid over the one shape of skull. They are drawn at the size
// of a plain head and grown to fit the big ones people have.
import {clamp,mix,ramp,bell,join,both,cut,ball,egg,rod,box,curve,section,noise,crease,spin} from './clay.mjs'
import {head,faces,grown,grownBox} from './head.mjs'
const {abs,max,min,sqrt,sin,cos,atan2,PI}=Math
export const skull=(x,y,z)=>join(egg(x,y,z,-.0150,1.6640,0,.0955,.0790,.0760),egg(x,y,z,-.004,1.6880,0,.0870,.0640,.0690),.030)
// The side of the head and jaw, for hair that comes down past the ears.
const sideOf=(x,y,z)=>y>1.62?skull(x,y,z):mix(skull(x,1.62,z),section(x+.010,z,.080,.082,.066),ramp(1.62,1.56,y))
const around=(x,z)=>atan2(abs(z)/.077,(x+.0145)/.0965) // 0 straight ahead, pi behind
const line=rows=>curve(rows,120)
const short=line([[0,1.7290],[.30,1.7300],[.55,1.7260],[.80,1.7100],[.98,1.6880],[1.12,1.6480],[1.24,1.6060],[1.34,1.6020],[1.44,1.6260],[1.62,1.6440],[1.80,1.6400],[1.98,1.6180],[2.2,1.5880],[2.6,1.5720],[3.15,1.5680]])
const back=line([[0,1.7360],[.3,1.7340],[.6,1.7180],[.82,1.7280],[.98,1.7050],[1.12,1.6520],[1.24,1.6100],[1.34,1.6060],[1.44,1.6280],[1.62,1.6440],[1.80,1.6400],[1.98,1.6180],[2.2,1.5880],[2.6,1.5740],[3.15,1.5700]])
const long_=line([[0,1.7270],[.35,1.7250],[.62,1.7130],[.82,1.6920],[.98,1.6550],[1.12,1.6200],[1.24,1.5800],[1.4,1.55],[3.15,1.5500]])
// Locks run out from the crown; their number and depth by style.
const locks=(x,y,z,many,deep,seed=0)=>{const a=atan2(z,x+.045),r=sqrt((x+.045)**2+z*z)+max(0,1.70-y)*.9;return deep*(noise(a*many+seed,r*16,seed)+.6*noise(a*many*2.3+seed,r*24,seed+4)-.25)}
const cap=(low,thick,{many=9,deep=.0022,seed=0,edge=.020,ragged=.0040,shape}={})=>(x,y,z)=>{const t=around(x,z),b=low.at(t,0),up=y-b,full=thick(x,y,z,t),h=full*(.08+.92*ramp(-.004,edge*mix(2.4,1.0,ramp(.6,1.1,t)),up)),k=shape?shape(x,y,z):skull(x,y,z);return max(k-h-max(-full*.45,locks(x,y,z,many,deep,seed))*ramp(0,.03,up),-k-.012,-up*.85+mix(ragged,.0030,ramp(.6,1.1,t))*noise(t*mix(17,34,ramp(.6,1.1,t))+seed,z>0?3:7,seed))}
const bounds=[[-.150,1.545,-.115],[.125,1.835,.115]]
const one=(f,extra={})=>[{f,b:bounds,step:.0026,n:[2400,800,240,70],slot:'Hair',...extra}]
const falling=(low,out,{wave=0,seed=0,flare=.0}={})=>{const shell=(x,y,z)=>{const s=abs(z),u=1.66-y,wv=wave*sin(y*74+atan2(z,x)*3+seed)*ramp(1.62,1.52,y);let a=y>1.50?sideOf(x,max(y,1.50),z):section(x+.012+(1.50-y)*.22,z,.074,.080+(1.50-y)*.30,.068+(1.50-y)*.36*ramp(1.50,1.40,y));return a-out-.0045*bell(y,1.615,.030)-flare*u-wv}
 return(x,y,z)=>{const t=around(x,z),strand=.0032*(noise(t*13+seed,y*5,z>0?3:8)+.5*noise(t*31,y*8,z>0?1:6)),open=(1.10+.10*ramp(1.60,1.45,y)-t)*.075,d=shell(x,y,z)-strand;return max(d,-(d+.017),open,low-y+.012*noise(t*16,seed,2),y-1.70)}}
const flat=line([[0,1.680],[3.15,1.680]])
const styles={
 Buzz:()=>one(cap(short,()=>.0042,{deep:0.00069,many:20}),{n:[1500,500,160,60]}),
 Crop:()=>one(cap(short,(x,y,z,t)=>mix(.0075,.0185,ramp(1.690,1.735,y))+.004*ramp(.03,.07,x)*ramp(1.70,1.73,y),{deep:0.00483,many:11,seed:2})),
 Side:()=>one(cap(short,(x,y,z,t)=>{const part=z+.030,top=ramp(1.690,1.735,y);return mix(.0080,.0225,top)*(1-.70*bell(part,0,.007)*ramp(1.70,1.735,y)*ramp(-.07,.0,x))+(part>0?.007:.0)*top},{deep:0.00368,many:8,seed:5})),
 Quiff:()=>one(cap(short,(x,y,z,t)=>mix(.0055,.018,ramp(1.690,1.738,y))+.034*bell(x-.055,0,.040)*ramp(1.700,1.745,y)*ramp(.075,.045,abs(z)),{deep:0.00575,many:9,seed:9}),{b:[[-.150,1.545,-.115],[.145,1.850,.115]]}),
 Receding:()=>one(cap(back,(x,y,z,t)=>mix(.0070,.0060,ramp(1.690,1.735,y)),{deep:0.00161,many:16,seed:3,ragged:.0012,edge:.030}),{n:[2600,760,220,70]}),
 Curls:()=>[{f:(x,y,z)=>{const t=around(x,z),b=short.at(t,0),up=y-b,k=skull(x,y,z);const c=noise(x*44,y*44,z*44)*.0105+noise(x*90,y*90,z*90)*.0022;return max(k-(.012+.022*ramp(1.62,1.73,y))*(.35+.65*ramp(0,.025,up))-c,-k-.012,-up*.85)},b:[[-.165,1.545,-.125],[.140,1.845,.125]],step:.0028,n:[3400,1000,280,80],slot:'Hair'}],
 Long:()=>one(join2(cap(long_,(x,y,z,t)=>.0125+.005*ramp(1.70,1.74,y),{deep:0.00276,many:9,seed:12,edge:.012}),falling(1.375,.0165)),{b:[[-.190,1.350,-.150],[.125,1.800,.150]],step:.0032,n:[3600,1100,320,90]}),
 Wavy:()=>one(join2(cap(long_,(x,y,z,t)=>.0150+.008*ramp(1.70,1.74,y),{deep:0.00460,many:8,seed:17,edge:.012}),falling(1.405,.0200,{wave:.0052,seed:3,flare:.03})),{b:[[-.190,1.375,-.150],[.130,1.810,.150]],step:.0032,n:[3800,1100,320,90]}),
 Bob:()=>one(join2(cap(long_,(x,y,z,t)=>.0145+.006*ramp(1.70,1.74,y)-.008*bell(z-.02,0,.005)*ramp(1.72,1.745,y),{deep:0.00253,many:10,seed:21,edge:.012}),falling(1.515,.0185,{flare:.05})),{b:[[-.160,1.490,-.125],[.125,1.800,.125]],step:.0030,n:[3200,1000,300,80]}),
 Bun:()=>one(join2(cap(short,(x,y,z,t)=>.0085,{deep:0.00253,many:14,seed:27}),(x,y,z)=>egg(x,y,z,-.112,1.712,0,.034,.033,.036)-.0030*noise(atan2(y-1.712,z)*3,x*60,2)-.002*sin(atan2(y-1.712,z)*2+sqrt((y-1.712)**2+z*z)*260)),{b:[[-.155,1.545,-.115],[.125,1.800,.115]]}),
 PonyTail:()=>{const q=[[-.092,1.690,0],[-.128,1.692,0],[-.148,1.650,0],[-.150,1.580,0],[-.140,1.510,0],[-.132,1.450,0]],r=[.012,.019,.024,.022,.016,.005];return one(join2(cap(short,(x,y,z,t)=>.0088,{deep:0.00253,many:14,seed:33}),(x,y,z)=>{let d=9;for(let i=0;i<5;i++)d=join(d,rod(x,y,z,q[i],q[i+1],r[i],r[i+1]),.006);return d-.0028*noise(z*150,y*9,x*90)}),{b:[[-.190,1.430,-.115],[.125,1.800,.115]],n:[2900,900,260,80]})},
 Afro:()=>[{f:(x,y,z)=>{const t=around(x,z),b=short.at(t,0),up=y-b;const k=skull(x,y,z)-.043*ramp(-.004,.045,up)-.010*noise(x*30,y*30,z*30)-.0045*noise(x*75,y*75,z*75);return max(k,-skull(x,y,z)-.012,-up*.85)},b:[[-.190,1.545,-.150],[.150,1.870,.150]],step:.0032,n:[2600,800,240,70],slot:'Hair'}],
 Mohawk:()=>one((x,y,z)=>{const s=abs(z),t=around(x,z),up=y-short.at(t,0),r=atan2(y-1.665,x+.015),spike=.052+.016*cos(r*13);const k=skull(x,y,z),fin=max(k-spike*ramp(-.35,.35,r)*ramp(3.35,2.7,r),s-.015-.012*(1-ramp(0,spike,k)),-k-.01,x<-.02&&y<1.60?1.60-y:-1);return min(fin,max(k-.0030,-k-.01,-up*.85))},{b:[[-.200,1.545,-.115],[.160,1.850,.115]]}),
}
function join2(a,b){return(x,y,z)=>join(a(x,y,z),b(x,y,z),.006)}
// ---- Hats ----------------------------------------------------------------------
const dome=(low,gap,extra=0)=>(x,y,z)=>{const k=skull(x,y,z)-gap-extra*ramp(low,1.75,y);return max(k,-(k+.006),low+.10*0-y)}
const brim=(y0,reach,drop,from,to,thick=.0035)=>(x,y,z)=>{const t=around(x,z),e=skull(x,y0,z),r=reach*(from===undefined?1:clamp((to-t)/(to-from))**.5);return max(abs(y-(y0-drop*clamp(e/max(.001,reach))-(from===undefined?0:z*z*.9)))-thick/2,e-r,-e-.004)}
const hb=[[-.175,1.63,-.155],[.215,1.86,.155]],hat=(f,x={})=>({f,b:hb,step:.0030,n:[1500,480,160,50],slot:'Hat',...x})
const crowns={
 Cap:()=>[hat((x,y,z)=>{let d=dome(1.684,.0215,.008)(x,y,z);const s=abs(z);d+=.0010*(bell(z,0,.0022)+bell(s-(.052-.0*x),0,.0022))*ramp(1.70,1.72,y);d=min(d,brim(1.686,.078,.016,.55,1.12,.0042)(x,y,z));return min(d,egg(x,y,z,-.008,1.7825,0,.0075,.004,.0075))})],
 Beanie:()=>[hat((x,y,z)=>{const k=skull(x,y,z),t=around(x,z),low=1.676-.050*ramp(.9,1.7,t),roll=y<low+.042;const rib=.0012*sin(atan2(z,x)*62);return max(k-(roll?.0235:.0190+.016*ramp(1.70,1.76,y))-rib,-(k-.004),low-y)},{b:[[-.150,1.60,-.12],[.130,1.83,.12]],n:[1700,520,170,50]})],
 HardHat:()=>[hat((x,y,z)=>{const s=abs(z);let d=dome(1.690,.0340,.004)(x,y,z)-.0;const k=skull(x,y,z);for(const [c,w] of[[0,.012],[.030,.006]])d=min(d,max(k-.0400,abs(s-c)-w,1.72-y,-(k-.02))-.001);d=min(d,brim(1.692,.056,.010,.75,1.55,.0045)(x,y,z),brim(1.692,.0420,.004,undefined,0,.005)(x,y,z));return d})],
 Peaked:()=>[hat((x,y,z)=>{const k=skull(x,1.700,z);return max(k-.0165,-(k-.010),abs(y-1.700)-.021)},{slot:'Prop',n:[500,180,70,24]}),hat((x,y,z)=>{const e=skull(x,1.700,z),lift=.018*ramp(-.10,.09,x);return join(max(egg(x,y,z,-.008,1.744+lift*.75,0,.142,.0255,.130),1.716-y),max(e-.017,abs(y-1.727)-.014),.008)}),hat((x,y,z)=>brim(1.690,.066,.032,.62,1.10,.004)(x,y,z),{slot:'Prop',n:[360,130,50,18],step:.0026}),hat((x,y,z)=>egg(x,y,z,.1035,1.716,0,.005,.0165,.0130),{slot:'Trim',n:[160,50,0,0],step:.0020})],
 Helmet:()=>[hat((x,y,z)=>{const y1=1.672+.0*x;const k=egg(x,y,z,-.010,1.700,0,.128,.152,.110);let d=max(k,y1-y,-(k+.007));d=min(d,brim(1.678,.052,.014,undefined,0,.004)(x,y,z));return min(d,egg(x,y,z,-.010,1.856,0,.010,.010,.010),max(k-.0025,abs(y-1.712)-.007))},{b:[[-.185,1.64,-.165],[.185,1.89,.165]]}),hat((x,y,z)=>egg(x,y,z,.112,1.752,0,.012,.030,.025),{slot:'Trim',n:[240,80,20,0],step:.0024})],
 FireHelmet:()=>[hat((x,y,z)=>{const k=egg(x,y,z,-.022,1.690,0,.146,.118,.122);const t=around(x,z),low=1.690-.062*ramp(1.0,1.9,t);let d=max(k,low-y,-(k+.007));d=min(d,max(k-.012,abs(z)-.012,1.74-y));return d},{b:[[-.190,1.60,-.150],[.150,1.835,.150]]}),hat((x,y,z)=>{const k=egg(x,y,z,-.022,1.690,0,.146,.118,.122);return max(abs(k-.004)-.003,-(x-.045),abs(y-1.708)-.019)},{slot:'Prop',n:[420,150,50,16]})],
 ChefHat:()=>[hat((x,y,z)=>{const k=skull(x,1.70,z);return min(max(k-.013,-(k-.007),abs(y-1.722)-.030),max(join(egg(x,y,z,-.02,1.800,0,.128,.046,.112),max(k-.010,abs(y-1.76)-.02),.02)-.006*sin(atan2(z,x)*9)*ramp(1.75,1.79,y),1.745-y))},{slot:'White',b:[[-.175,1.68,-.15],[.140,1.87,.15]]})],
 SunHat:()=>[hat((x,y,z)=>min(max(skull(x,y,z)-.0220-.010*ramp(1.72,1.76,y),1.694-y,-(skull(x,y,z)-.012)),brim(1.696,.098,.020,undefined,0,.004)(x,y,z)),{b:[[-.24,1.66,-.20],[.22,1.80,.20]]}),hat((x,y,z)=>max(abs(skull(x,y,z)-.0235)-.0025,abs(y-1.708)-.010),{slot:'Trim',n:[360,120,40,0]})],
 HoodUp:()=>[hat((x,y,z)=>{const t=around(x,z),k=y>1.62?skull(x,y,z):sideOf(x,y,z);const o=k-.030-.012*ramp(.6,2.6,t)-.004*crease(x*26,y*22,z*26);return max(o,-(o+.012),(.78+.25*ramp(1.66,1.55,y)-t)*.08,1.470-y)},{slot:'Top',b:[[-.175,1.455,-.135],[.125,1.835,.135]],n:[2000,620,200,60]})],
}
// Everything grown to the size of the head it goes on.
const fit=o=>Object.fromEntries(Object.entries(o).map(([n,make])=>[n,()=>make().map(p=>({...p,f:grown(p.f),b:grownBox(p.b),step:p.step*1.22}))]))
export const hats=fit(crowns)
// Whiskers follow the face itself, whichever one it is.
const face=[head(faces.HeadA),head(faces.HeadB),head(faces.HeadC)],skin=(x,y,z)=>min(face[0](x,y,z),face[1](x,y,z),face[2](x,y,z)),chinBox=[[-.02,1.470,-.140],[.175,1.720,.140]]
export const hair={...fit(styles),
 Beard:()=>[{f:(x,y,z)=>{const s=abs(z),d=skin(x,y,z),top=1.600+max(0,s-.050)*1.05,edge=min(top-y,(x+.004)*.8,(y-1.487)*1.2);let k=d-.0165*sqrt(ramp(-.002,.022,edge))*(1+.35*bell(s,0,.05)*ramp(1.56,1.52,y))-.0022*noise(atan2(z,x)*13,y*26,2);k=max(k,-(d+.006),-edge);k=cut(k,egg(x,y,z,.118,1.5860,0,.045,.0150,.0400),.006);return min(k,tash(x,y,z,d))},b:chinBox,step:.0030,n:[1500,460,140,30],slot:'Hair'}],
 Moustache:()=>[{f:(x,y,z)=>tash(x,y,z,9),b:chinBox,step:.0024,n:[520,170,50,0],slot:'Hair'}],
}
function tash(x,y,z){const s=abs(z);return join(rod(x,y,s,[.1220,1.6165,.006],[.1130,1.6100,.036],.0135,.0125),rod(x,y,s,[.1130,1.6100,.036],[.0960,1.5960,.062],.0125,.0045),.006)-.0016*noise(z*160,y*20,3)}
