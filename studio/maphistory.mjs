// Undo for a map of any size. It remembers every item as text, and keeps only
// what a change touched, so a step on a region of 100,000 things is small.
// No files and no page.
const lists=['ways','hills','areas','waters','buildings','objects','cars','ships','tubes','spots']
export function mapHistory(map,most=200){
 // Items are known by their number, or by their place in the list if they have none.
 let was,undo=[],redo=[]
 const look=m=>{const o={rest:JSON.stringify({...m,...Object.fromEntries(lists.map(k=>[k,undefined]))})};for(const k of lists)o[k]=m[k]?.map(v=>JSON.stringify(v));return o}
 // What two pictures of a list have in common at each end is left out.
 const differ=(a,b)=>{
  if(!a||!b)return a===b?null:{all:[a,b]}
  let i=0,n=a.length,m=b.length;while(i<n&&i<m&&a[i]===b[i])i++;while(n>i&&m>i&&a[n-1]===b[m-1]){n--;m--}
  return i===n&&i===m?null:{at:i,out:a.slice(i,n),in:b.slice(i,m)}
 }
 const shift=(step,back)=>{const d=back?1:0
  for(const [k,v] of Object.entries(step)){
   if(k==='rest'){const next=JSON.parse(v[1-d]);for(const n of Object.keys(map))if(!lists.includes(n))delete map[n];Object.assign(map,next);was.rest=v[1-d];continue}
   if(v.all){const n=v.all[1-d];if(n){map[k]=n.map(t=>JSON.parse(t))}else delete map[k];was[k]=n;continue}
   const [from,to]=back?[v.in,v.out]:[v.out,v.in],join=(l,mid)=>[...l.slice(0,v.at),...mid,...l.slice(v.at+from.length)];map[k]=join(map[k],to.map(t=>JSON.parse(t)));was[k]=join(was[k],to)
  }}
 const compare=()=>{const now=look(map),step={};if(now.rest!==was.rest)step.rest=[was.rest,now.rest];for(const k of lists){const d=differ(was[k],now[k]);if(d)step[k]=d}return Object.keys(step).length?{now,step}:null}
 was=look(map)
 return {
  // Call after a change. Says whether anything is different.
  note(){const c=compare();if(!c)return false;undo.push(c.step);if(undo.length>most)undo.shift();redo=[];was=c.now;return true},
  // Put the map back to how it was at the last note.
  revert(){const c=compare();if(c){was=c.now;shift(c.step,true)}},
  undo(){const s=undo.pop();if(s){shift(s,true);redo.push(s)}return !!s},redo(){const s=redo.pop();if(s){shift(s,false);undo.push(s)}return !!s},
  get steps(){return [undo.length,redo.length]}
 }
}
