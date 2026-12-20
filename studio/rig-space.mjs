// Match the large hulls' native deck adjustment in mersey_hull.inc. Authored
// coordinates remain unchanged, including in all saved projects.
export function displayBlock(b,slot){
 if(slot!==8&&slot!==9&&slot!==11)return b
 const deck=slot===9?4:4.8,drop=slot===9?.6:.75
 const lower=y=>y-drop*Math.max(0,Math.min(1,(y-.2)/(deck-.5)))
 const a=b.p[1]-b.s[1]/2,z=a+b.s[1],full=a>=deck-.301
 const lo=full?a-drop:lower(a),hi=full?z-drop:lower(z)
 return {...b,p:[b.p[0],(lo+hi)/2,b.p[2]],s:[b.s[0],hi-lo,b.s[2]]}
}
