import {check,bounds,audit,sub,xyz,vector} from './model.mjs'
// Expand obstacles by half the player's width, then sweep the feet through the resulting boxes.
export function clearance(d,{points,height=1.82,width=.58}){
 if(!points||points.length<2||!points.every(vector)||!(height>0&&width>0))throw Error('Supply a path of at least two foot positions in local metres')
 const blocked=new Set()
 for(let b of d.blocks){
 let {lo,hi}=bounds([b])
 for(let k=0;k<3;k++){lo[k]-=k===1?height-.002:width/2;hi[k]+=k===1?-.002:width/2}
 for(let j=1;j<points.length;j++){
 let a=points[j-1],v=sub(points[j],a),start=0,end=1
 for(let k=0;k<3;k++){
 if(!v[k]){if(a[k]<lo[k]||a[k]>hi[k]){start=2;break}continue}
 let t=(lo[k]-a[k])/v[k],u=(hi[k]-a[k])/v[k]
 start=Math.max(start,Math.min(t,u));end=Math.min(end,Math.max(t,u))
 }
 if(start<=end){blocked.add(b.id);break}
 }}
 return [...blocked]
}
export function inspect(d,config={}){
 check(d)
 const count=d.blocks.length,groups=new Map(),faults=[],warnings=[],routes=[]
 const cap=(d.slot>=12&&d.slot<20)?null:(d.slot>=8&&d.slot<20)?32000:d.slot!=null?8192:d.scene?400000:d.owner<63100?400000:512
 const limit=config.budget??cap
 if(!count)faults.push('Empty asset')
 if(limit!==null&&count>limit)faults.push('Over budget by '+(count-limit)+' pieces')
 if(cap&&limit>cap&&count>cap)faults.push('Over native limit')
 for(let b of d.blocks){
 let id=b.owner??d.owner??0
 if(!groups.has(id))groups.set(id,[])
 groups.get(id).push(b)
 }
 const issues={duplicate:[],thin:[],islands:[],blocked:[],oversize:[]}
 let contacts=0,embedded=0
 for(let [id,blocks] of groups){
 if(d.scene&&id>=63100&&blocks.length>512)issues.oversize.push(...blocks.map(b=>b.id))
 if((d.slot>=12&&d.slot<20))continue
 // Authored Bell Street kerbs have a 140 mm rise. Use the lower of the
 // pavement and the object's base to avoid elevating unsupported objects.
 const datum=d.scene&&id>=63100?Math.min(.14,bounds(blocks).lo[1]):0
 let v=audit({...d,blocks:datum?blocks.map(b=>({...b,p:sub(b.p,[0,datum,0])})):blocks})
 contacts+=v.contacts;embedded+=v.overlap
 issues.duplicate.push(...v.duplicate);issues.thin.push(...v.thin)
 if(d.slot==null)issues.islands.push(...v.islands)
 }
 for(const r of config.routes||[]){
 const result=clearance(d,r);routes.push({name:r.name,blocked:result.length});issues.blocked.push(...result)
 }
 if(issues.oversize.length)faults.push('Street fixture exceeds 512 pieces')
 if(issues.blocked.length)faults.push('Player clearance failed')
 if(issues.islands.length)warnings.push(issues.islands.length+' pieces lack a box path to the ground')
 if(issues.duplicate.length)warnings.push(issues.duplicate.length+' coincident boxes')
 if(issues.thin.length)warnings.push(issues.thin.length+' parts under 5 mm')
 if((d.slot>=12&&d.slot<20))warnings.push('Mesh nodes require a native inspection')
 let checks=[count>0,!issues.duplicate.length,!issues.thin.length]
 if(limit!==null)checks.push(count<=limit&&!issues.oversize.length)
 if(d.slot==null)checks.push(!issues.islands.length)
 if(routes.length)checks.push(!issues.blocked.length)
 return {status:faults.length?'Blocked':warnings.length?'Review':'Clear',score:(d.slot>=12&&d.slot<20)?null:Math.round(100*checks.filter(Boolean).length/checks.length),faults,warnings,issues,routes,contacts,embedded,count,limit,dimensions:bounds(d.blocks).s}
}
export function frameStats(csv,targets={day:120,dusk:90,indoor:100,split:90,collapse:60}){
 const stages=new Map()
 for(let line of csv.trim().split(/\r?\n/).slice(1)){
 const [name,,ms]=line.split(',')
 if(!Number.isFinite(+ms)||+ms<=0)continue
 if(!stages.has(name))stages.set(name,[])
 stages.get(name).push(+ms)
 }
 return Array.from(stages,([name,v])=>{
 v.sort((a,b)=>b-a)
 let rate=x=>+(1000*x.length/x.reduce((a,b)=>a+b,0)).toFixed(2)
 let fps=rate(v),goal=targets[name]??null
 return {name,frames:v.length,fps,slowestPercent:rate(v.slice(0,Math.ceil(v.length*.01))),peakMs:v[0],goal,met:goal===null?null:fps>=goal}
 })
}
export function calibration(points,metres){
 if(points.length!==2||!(metres>0&&metres<10000))throw Error('Enter a real distance and choose two points')
 const distance=Math.hypot(...points[0].map((x,i)=>points[1][i]-x))
 if(!(distance>=5))throw Error('Choose points at least 5 pixels apart')
 return distance/metres
}
