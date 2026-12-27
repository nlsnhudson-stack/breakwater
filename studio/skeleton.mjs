// The skeleton everybody hangs on, in Studio. The same sums as native/figures.inc
// (`place`, `leg`, `reach`, `walk`, `stand`), so a movement made here is the one
// seen in the game. tests/moves.test.mjs holds answers taken from the game.
// x points the way they face, y up, z to their right. 0 is left, 1 right.
const {sin,cos,sqrt,atan2,hypot,abs,min,max,PI,floor}=Math
export const clamp=(x,a,b)=>min(b,max(a,x)),ramp=(a,b,x)=>{x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x)}
export const bone=Object.fromEntries('Pelvis,Waist,Chest,Neck,Head,ArmL,ArmR,ForeL,ForeR,HandL,HandR,FingersL,FingersR,ThighL,ThighR,ShinL,ShinR,FootL,FootR,ToeL,ToeR,Lids,ClavicleL,ClavicleR'.split(',').map((n,i)=>[n,i]))
export const hipHigh=.915,thighLong=.425,shinLong=.410,ankleHigh=.080,stretch=.8335,armReach=.537,shoulder=[-.006,1.42,.172],spread=.42
const single=['sink','lean','twist','sway','yaw','nod','cock','mouth','smile','brow','slant','gaze','above','hips','shift','lids'],double=['thigh','knee','foot','arm','bend','wide','splay','cross','toe','out','curl','palm','wrist','shrug']
const rest_={bend:.16,wide:.10,splay:.02,out:.12,curl:.15}
export const stance=()=>{const s={};for(const k of single)s[k]=0;for(const k of double)s[k]=[rest_[k]??0,rest_[k]??0];return s}
export const mix=(a,b,t)=>{const s={};for(const k of single)s[k]=a[k]+(b[k]-a[k])*t;for(const k of double)s[k]=[0,1].map(i=>a[k][i]+(b[k][i]-a[k][i])*t);return s}
export const add=(a,b)=>[a[0]+b[0],a[1]+b[1],a[2]+b[2]],sub=(a,b)=>[a[0]-b[0],a[1]-b[1],a[2]-b[2]],mul=(a,k)=>[a[0]*k,a[1]*k,a[2]*k],dot=(a,b)=>a[0]*b[0]+a[1]*b[1]+a[2]*b[2],len=a=>hypot(...a),norm=a=>mul(a,1/(len(a)||1))
const L=(a,p,b,q)=>[a[0]*p+b[0]*q,a[1]*p+b[1]*q,a[2]*p+b[2]*q]
export const turn=(m,p)=>[m[0][0]*p[0]+m[1][0]*p[1]+m[2][0]*p[2],m[0][1]*p[0]+m[1][1]*p[1]+m[2][1]*p[2],m[0][2]*p[0]+m[1][2]*p[1]+m[2][2]*p[2]]
export function about(m,axis,a){
 if(!a)return m;const c=cos(a),s=sin(a),[x,y,z]=m
 return axis===2?[L(x,c,y,s),L(y,c,x,-s),z]:axis===0?[x,L(y,c,z,s),L(z,c,y,-s)]:[L(x,c,z,-s),y,L(z,c,x,s)]
}
const unit=[[1,0,0],[0,1,0],[0,0,1]]
// Hips, waist and chest: what the arms hang from. Also used to pin a hand to a place in the world.
function trunk(R,s,k){
 const B=bone,root=unit.map(v=>mul(v,k)),lean=-s.lean,at=[],m=[]
 m[B.Pelvis]=about(about(about(root,2,lean*.35),0,s.sway),1,s.hips);at[B.Pelvis]=add(mul(root[1],R[B.Pelvis][1]-s.sink),mul(root[2],s.shift))
 m[B.Waist]=about(about(about(m[B.Pelvis],1,s.twist*.4-s.hips*.8),0,-s.sway*.9),2,lean*.30);m[B.Chest]=about(about(about(m[B.Waist],1,s.twist*.6-s.hips*.9),0,-s.sway*.5),2,lean*.35)
 at[B.Waist]=add(at[B.Pelvis],turn(m[B.Pelvis],sub(R[B.Waist],R[B.Pelvis])));at[B.Chest]=add(at[B.Waist],turn(m[B.Waist],sub(R[B.Chest],R[B.Waist])));return {at,m,root}
}
export function place(R,s,look={}){
 const B=bone,k=look.tall??1,girth=look.girth??1,{at,m,root}=trunk(R,s,k),drawn=[],wide=1+(girth-1)*.75,deep=girth,limb=1+(girth-1)*.8
 for(const b of [B.Pelvis,B.Waist,B.Chest])drawn[b]=m[b]
 const joint=(b,parent,axes,across=1)=>{const d=sub(R[b],R[parent]);d[2]*=across;at[b]=add(at[parent],turn(m[parent],d));m[b]=drawn[b]=axes}
 const gaze=s.yaw-s.twist*.75+s.hips*.7,level=s.lean*.62-s.nod
 joint(B.Neck,B.Chest,about(about(about(m[B.Chest],2,level*.45),1,gaze*.42),0,s.cock*.4+s.sway*.2));joint(B.Head,B.Neck,about(about(about(m[B.Neck],1,gaze*.58),2,level*.55),0,s.cock*.6+s.sway*.2))
 {const g=look.head??1,h=m[B.Head];m[B.Head]=drawn[B.Head]=[mul(h[0],g),mul(h[1],g*(look.high??1)),mul(h[2],g*(look.across??1))]}
 joint(B.Lids,B.Head,about(m[B.Head],2,-1.36*((look.heavy??.2)*(1-s.lids)+s.lids)))
 for(let i=0;i<2;i++){
  const o=i?1:-1,upper=about(about(m[B.Chest],2,s.arm[i]),0,-o*s.wide[i]),lift=s.shrug[i]+.28*max(0,s.arm[i]-.9)+.35*max(0,s.wide[i]-.8)
  joint(B.ClavicleL+i,B.Chest,about(about(m[B.Chest],0,-o*lift*.5),1,-o*.18*clamp(s.arm[i]-.5,-.8,1)),wide)
  const as=a=>about(a,0,o*spread),plain=a=>about(a,0,-o*spread),thick=a=>{const c=plain(a);return as([mul(c[0],limb),c[1],mul(c[2],limb)])}
  joint(B.ArmL+i,B.ClavicleL+i,as(upper),wide);drawn[B.ArmL+i]=thick(m[B.ArmL+i])
  joint(B.ForeL+i,B.ArmL+i,as(about(about(upper,1,o*s.cross[i]),2,s.bend[i])));drawn[B.ForeL+i]=thick(m[B.ForeL+i])
  joint(B.HandL+i,B.ForeL+i,as(about(about(plain(m[B.ForeL+i]),1,o*s.palm[i]),0,o*s.wrist[i])));joint(B.FingersL+i,B.HandL+i,as(about(plain(m[B.HandL+i]),0,o*s.curl[i])))
  joint(B.ThighL+i,B.Pelvis,about(about(about(root,2,s.thigh[i]),0,-o*s.splay[i]),1,-o*s.out[i]),wide)
  joint(B.ShinL+i,B.ThighL+i,about(m[B.ThighL+i],2,-s.knee[i]));joint(B.FootL+i,B.ShinL+i,about(m[B.ShinL+i],2,s.foot[i]));joint(B.ToeL+i,B.FootL+i,about(m[B.FootL+i],2,s.toe[i]))
  for(const b of [B.ThighL+i,B.ShinL+i])drawn[b]=[mul(m[b][0],limb),m[b][1],mul(m[b][2],limb)]
 }
 for(const b of [B.Pelvis,B.Waist,B.Chest,B.ClavicleL,B.ClavicleR])drawn[b]=[mul(m[b][0],deep),m[b][1],mul(m[b][2],wide)]
 return {at,turn:m,drawn}
}
// Put an ankle `x` ahead of the hip and `y` over the ground.
export function leg(s,i,x,y,hip,pitch,toe=0){
 const down=hip-y,d=clamp(hypot(x,down),.12,stretch+.005),a=thighLong,b=shinLong,u=clamp((a*a+d*d-b*b)/(2*a*d),-1,1),v=clamp((a*a+b*b-d*d)/(2*a*b),-1,1)
 s.thigh[i]=atan2(x,down)+atan2(sqrt(1-u*u),u);s.knee[i]=PI-atan2(sqrt(1-v*v),v);s.foot[i]=pitch-s.thigh[i]+s.knee[i];s.toe[i]=toe
}
// Put a wrist at a place on the upright body. `to` is for a right arm; the left is its reflection.
export function reach(s,i,to,out=.25,palm=0,curl=.3){
 const d=sub(to,shoulder),a=.285,b=.255,l=clamp(len(d),.10,a+b-.003),n=norm(d);let hint=norm([-.25,-1,out*2.2]);hint=norm(sub(hint,mul(n,dot(hint,n))))
 const u=clamp((a*a+l*l-b*b)/(2*a*l),-1,1),up=add(mul(n,u),mul(hint,sqrt(1-u*u))),fore=norm(sub(add(shoulder,mul(n,l)),add(shoulder,mul(up,a)))),w=atan2(up[2],sqrt(max(0,1-up[2]*up[2]))),r=atan2(up[0],-up[1])
 s.arm[i]=r;s.wide[i]=w;const m=about(about(unit,2,r),0,-w),q=[dot(fore,m[0]),dot(fore,m[1]),dot(fore,m[2])]
 s.bend[i]=atan2(sqrt(max(0,1-q[1]*q[1])),-q[1]);s.cross[i]=atan2(-q[2],q[0]);s.palm[i]=palm;s.curl[i]=curl
}
// A place over the ground, as the body sees it however it leans: what `reach` wants.
export function fromGround(R,s,i,p){
 const {at,m}=trunk(R,s,1),c=m[bone.Chest],d=sub(p,at[bone.Chest]),q=add([dot(d,c[0]),dot(d,c[1]),dot(d,c[2])],R[bone.Chest]);if(!i)q[2]=-q[2];return q
}
export function toGround(R,s,i,q){const p=q.slice();if(!i)p[2]=-p[2];const {at,m}=trunk(R,s,1);return add(at[bone.Chest],turn(m[bone.Chest],sub(p,R[bone.Chest])))}
// Where each joint of a man and a woman is, from the same place the bodies are made.
export async function skeletons(){const {joints}=await import('./people/body.mjs');return joints.map(j=>Object.keys(bone).map(n=>{const p=j[n[0].toLowerCase()+n.slice(1).replace(/[LR]$/,'')]??j[n[0].toLowerCase()+n.slice(1)];return [p[0],p[1],(p[2]??0)*(/L$/.test(n)&&n!=='Pelvis'?-1:1)]}))}
