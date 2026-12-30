// Preview uses the same address hash as the game's floor roster.
function priority(a){
 a^=a>>>16;a=Math.imul(a,0x7feb352d);a^=a>>>15;a=Math.imul(a,0x846ca68b)
 return ((a^(a>>>16))>>>0)%100
}
export function destination(p,h){return h<p.start||h>=p.end?p.home:h===p.lunch&&p.stop?p.stop:p.work}
export function staffing(building,plan,h){
 const fill=h<8||h>=20?3:h>=18?12:h===12||h===13?Math.floor(plan.peak*2/3):plan.peak
 const reserved=new Map(plan.people.map(p=>[p.work,p])),levels=new Map()
 for(const post of building.posts){
  if(!post.desk)continue
  const y=Math.round(post.y/50)
  if(!levels.has(y))levels.set(y,{y,desks:0,working:0})
  const floor=levels.get(y),p=reserved.get(post.id)
  floor.desks++;if(p?destination(p,h)===post.id:priority(post.id)<fill)floor.working++
 }
 return [...levels.values()].sort((a,b)=>b.y-a.y)
}
export async function showRoutines(root,api){
 const dialog=root.closest('dialog');dialog.classList.add('shifts')
 dialog.addEventListener('close',()=>dialog.classList.remove('shifts'),{once:true})
 root.textContent='Reading homes and desks…'
 const {list,plan}=await api('schedule-load')
 if(!dialog.classList.contains('shifts'))return
 root.innerHTML=`<section class="schedule">
 <div class="roster"><h3>Residents</h3><div id="residents"></div><button id="addShift">+ Add resident</button></div>
 <div class="assign"><h3>Daily routine</h3>
 <label>Person number<input id="person" type="number" min="1" max="2048"></label>
 <label>Home<select id="homeBuilding"></select></label><label>Seat<select id="home"></select></label>
 <label>Workplace<select id="office"></select></label><label>Desk<select id="work"></select></label>
 <div class="hours"><label>Start<select id="start"></select></label><label>Lunch<select id="lunch"></select></label><label>Finish<select id="end"></select></label></div>
 <label>Lunch on this floor<select id="stop"></select></label>
 <button id="removeShift">Remove from schedule</button></div>
 <div class="floors"><h3>Office occupancy</h3><label>Peak staffing <output id="percent"></output><input type="range" min="10" max="90" id="peak"></label>
 <label>Preview hour <output id="hourLabel"></output><input type="range" id="hour" min="6" max="23" value="10"></label>
 <p id="building"></p><div id="levels"></div><p id="summary"></p><small>Door counts come from the building plan. Check the walking route in play.</small></div>
 <footer><span id="shiftStatus" role="status">British map · Applies on the next build</span><button class="accent" id="saveShifts">Save shifts</button></footer></section>`
 const $=id=>root.querySelector('#'+id),homes=list.filter(b=>!b.desks),offices=list.filter(b=>b.desks).sort((a,b)=>b.desks-a.desks)
 const label=b=>b.name+' · '+b.owner+' ('+b.x+', '+b.z+')'
 const add=(id,v,n)=>$(id).add(new Option(n,v))
 const group=addr=>70000+Math.floor((addr-1)/65536)
 const spot=p=>p.pose+' · '+(p.y/50).toFixed(1)+' m · '+p.x/50+', '+p.z/50
 const message=t=>$('shiftStatus').textContent=t
 let person
 for(const b of homes)add('homeBuilding',b.owner,label(b))
 for(const b of offices)add('office',b.owner,label(b))
 for(const id of ['start','lunch','end'])for(let h=6;h<=22;h++)add(id,h,h+':00')
 $('peak').value=plan.peak
 function showFloor(){
  const b=offices[$('office').selectedIndex],h=+$('hour').value
  if(!b)return
  $('hourLabel').textContent=h+':00';$('percent').textContent=plan.peak+'%'
  $('building').textContent=b.name+' · '+b.doors+' doors'+(b.doors?'':' · Check exits')
  $('levels').replaceChildren()
  let total=0
  for(const f of staffing(b,plan,h)){
   const line=document.createElement('div'),bar=document.createElement('meter')
   bar.min=0;bar.max=f.desks;bar.value=f.working;total+=f.working
   line.append(f.y+' m',bar,f.working+' / '+f.desks);$('levels').append(line)
  }
  const activity=!person?'':destination(person,h)===person.home?'Home':destination(person,h)===person.stop?'On break':'At work'
  $('summary').textContent=total+' of '+b.desks+' desks staffed · '+activity
 }
 function selectPlaces(id,posts,v){
  $(id).replaceChildren();if(id==='stop')add(id,0,'Stay at desk')
  for(const p of posts)add(id,p.id,spot(p))
  if(v)$(id).value=v
  person[id]=+$(id).value
 }
 function home(v){selectPlaces('home',homes[$('homeBuilding').selectedIndex].posts,v)}
 function office(v,stop){
  const b=offices[$('office').selectedIndex]
  selectPlaces('work',b.posts.filter(p=>p.desk),v)
  const seat=b.posts.find(p=>p.id===person.work)
  selectPlaces('stop',b.posts.filter(p=>!p.desk&&Math.abs(p.y-seat.y)<=60),stop)
  showFloor()
 }
 function choose(p){
  person=p;$('residents').replaceChildren()
  for(const a of plan.people){
   const b=document.createElement('button');b.textContent='Person '+a.id+'   ·   '+a.start+'–'+a.end
   b.className=a===p?'selected':'';b.onclick=()=>choose(a);$('residents').append(b)
  }
  root.querySelector('.assign').hidden=!p
  if(!p){showFloor();return}
  $('person').value=p.id;for(const id of ['start','lunch','end'])$(id).value=p[id]
  $('homeBuilding').value=group(p.home);$('office').value=group(p.work)
  home(p.home);office(p.work,p.stop)
 }
 $('peak').oninput=()=>{plan.peak=+$('peak').value;showFloor()}
 $('hour').oninput=showFloor
 $('office').onchange=()=>office()
 $('homeBuilding').onchange=()=>home()
 $('work').onchange=()=>office(+$('work').value)
 for(const id of ['start','lunch','end','home','stop','person'])$(id).onchange=()=>{person[id==='person'?'id':id]=+$(id).value;choose(person)}
 $('addShift').onclick=()=>{
  const b=offices[$('office').selectedIndex]??offices[0],taken=new Set(plan.people.flatMap(a=>[a.work,a.home,a.stop]))
  const seat=b.posts.find(a=>a.desk&&!taken.has(a.id)),house=homes.find(b=>b.posts.some(a=>!taken.has(a.id)))
  if(!seat||!house||plan.people.length>=128)return message('No free place for another resident')
  let id=1;while(plan.people.some(p=>p.id===id))id++
  const p={id,home:house.posts.find(a=>!taken.has(a.id)).id,work:seat.id,stop:0,start:9,end:17,lunch:13}
  plan.people.push(p);choose(p)
 }
 $('removeShift').onclick=()=>{plan.people.splice(plan.people.indexOf(person),1);choose(plan.people[0])}
 $('saveShifts').onclick=async()=>{try{await api('schedule-save',plan);message('Saved for the next British map build')}catch(e){message(e.message)}}
 choose(plan.people[0])
}
