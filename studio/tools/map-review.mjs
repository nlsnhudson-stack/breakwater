// Hand adjustments after the streets, plots and dressing have been laid out.
// Use positions for later street dressing whose IDs can change with the map.
export function access(m){
 const objects=new Map(m.objects.map(o=>[o.id,o])),areas=new Map(m.areas.map(a=>[a.id,a]))
 function move(id,x,z){const o=objects.get('o'+id);if(!o)throw Error('Missing fixture '+id);Object.assign(o,{x,z})}
 // The cottage stair, police and fire desks and consulting rooms have their
 // own clearances in the building recipes. Keep the approach outside free.
 move(21224,-12.82,196.5);move(22957,-339.9,434);move(52120,723,531);move(52122,745,531)
 move(3705,48,-2302.3);move(53042,-902.25,174.1);move(52323,66,-754.1)
 // Set scaffold standards either side of the door rather than on the sill.
 for(const o of m.objects)if(o.master==='Scaffolding'){
  if(o.x===-2710.75&&o.z===2487.35)o.x+=.85
  if(o.x===50.8&&o.z===-2305.45)o.z=-2306.3
  if(o.x===290&&o.z===966.8)o.x+=.85
 }
 // Give sheds clear doors away from boundary trees and raised beds.
 move(3358,126.5,-2407.5);move(82251,-2613.8,2361);move(83440,-1398.6,2305.6)
 move(95993,-66,460);move(96269,-488,-461);move(96420,-693.5,193);move(96957,-366,605)
 move(80577,2276.4,-2338.2)
 areas.get('a29997').clear=[{x:-967.83,z:572.9,r:2}]
 // Foundry Allotments shared its southern edge with the backs of the terrace.
 // Keep the small growing plots on the north side of the playground.
 const foundry=areas.get('a69020')
 foundry.pts[2].z=foundry.pts[3].z=848
 const play=areas.get('a73128')
 play.pts[0].z=play.pts[1].z=848
 move(69021,475.4,846.5);move(69022,501.6,846.5);move(69023,527.8,846.5)
 // Keep Cable Green between the terrace fences and leave both ends open.
 const cable=areas.get('a69024')
 cable.pts[0].z=cable.pts[1].z=918.2
 cable.edge='None'
 move(69025,485.25,922.5);move(69026,501.6,922.5);move(69027,517.95,922.5)
 move(69030,525,922.5)
 // Split the pocket garden from the growing beds and the terrace to its south.
 const pocket=areas.get('a69031'),plots=areas.get('a73135')
 pocket.pts[0].z=pocket.pts[1].z=858.5
 pocket.pts[2].z=pocket.pts[3].z=865.5
 pocket.edge='None'
 plots.pts[2].z=plots.pts[3].z=858.5
 move(73136,535.4,856);move(73137,549.6,856);move(73138,563.8,856)
 move(69032,547.6,862.6);move(69033,552.1,862)
 // The original shed doors opened into tree trunks or the end of a bed.
 move(5277,3931.65,-1472.5);move(83618,-1302.8,2305.8)
 move(70726,-624.95,-131.2);move(70993,-750.6,-284.8)
 move(81269,-75.7,-2519.35)
 // Put the shed doors across the hillside, off the steep garden lips.
 for(const [id,x,z,turn] of [[81268,-74.8,-2515.8,3],[81293,-89.8,-2515.8,3],[81319,-49.9,-2520.1,3],[81585,993.5,-3678.15,1],[81632,1038.4,-3677.3,3]]){
  move(id,x,z);objects.get('o'+id).turn=turn
 }
 for(const o of m.objects)if(o.master==='Doorstep things'&&o.x===649.93&&o.z===776.406)o.z=777.4
 // Keep the basin beside the upstairs shop door clear of its approach.
 m.buildings.find(b=>b.id==='b25645').own.seed=2
 // Kiln Green. The petrol station was sitting in six terraced back gardens.
 // Retain the homes, pumps and play equipment. Enter from the north.
 const yard=areas.get('a45289')
 yard.pts=[{x:1050,z:109},{x:1032.5,z:109},{x:1032.5,z:71},{x:1044,z:71},{x:1044,z:83},{x:1050,z:83}]
 const green=areas.get('a70602')
 green.pts[0].x=1050.5
 green.pts.push({x:1034.4,z:110},{x:1050.5,z:110})
 m.buildings.find(b=>b.id==='b45290').x=1041.5
 move(45291,1041.5,88);move(45292,1045.75,88);move(45293,1037.25,88)
 move(45294,1043,73.6);move(45295,1034.5,97);move(45296,1048,96.8);move(45297,1035.5,96.8)
 move(98876,1041.65,112);move(98877,1045.15,115);move(98878,1041.65,121);move(98879,1043.5,125);move(98880,1041.65,128)
}

// Individual British map placements, never used to populate another map.
export function districts(m){
 const byId=new Map(m.objects.map(o=>[o.id,o]))
 const move=(id,x,z,turn)=>Object.assign(byId.get('o'+id),{x,z},turn===undefined?{}:{turn})
 const put=(master,x,z,turn=0)=>m.objects.push({id:'o'+m.next++,master,x,z,turn})
 // Centre. A reading garden behind the museum, two sides of Cathedral Close
 // and a clear run between the hotel steps and the cycle hire stand.
 move(23115,448,233,0);move(23116,454,233);move(23118,454,244)
 put('Raised beds',-144,-49.5);put('Bird bath',-135,-49.5);put('Flower bed',-116,-49.5)
 put('Street bench',-101,-49.5,2);put('Planter',-97,-49.5);put('Street bench',-68,-49.5,2)
 put('Flower bed',-50,-49.5);put('Raised beds',-30,-49.5)
 put('Notice board',-267,407);put('Yew tree',-268.5,401);put('Flower buckets',-227,408)
 put('Street bench',-227,402,3)
 // Reuse the wharf furniture that was inside towers along the approach
 // to Albion Docks station. Keep the station axis and taxi lane open.
 move(52027,-981,2091);move(52045,-982,2096,1)
 move(52030,-983,2101);move(52046,-982,2106,1);move(52039,-983,2111)
 move(52031,-983,2146);move(52032,-983,2151);move(52047,-982,2156,1)
 move(52040,-983,2161);move(52041,-981,2166)
 move(52035,-1008,2093);move(52049,-1007,2098,1)
 put('Street clock',-981,2117);put('Cycle stand',-981,2139,1)
 put('Taxi rank sign',-989,2119);put('Litter bin',-989,2140);put('Notice board',-1007,2103,1)
 move(83301,-904,2418);move(76998,-3003,46)
 // Castle ward and Stonewall Farm
 move(1902,1149,-3719);move(4203,1149,-3709)
 put('Cannon',-10,-2986,3);put('Cannon',-10,-2974,3);put('Notice board',-7,-2963,1)
 put('Bird bath',41,-2947);put('Raised beds',40,-2955);put('Yew tree',52,-2938)
 // Northern villages, the market town and its sports ground
 put('Picnic table',4007,-1466);put('Rockery',4023,-1455);put('Cherry',4006,-1454)
 put('Milk churns',-3760,-768);put('Apple tree',-3745,-767);put('Picnic table',-3759,-758)
 put('Chess table',197,-2284);put('Cherry',184,-2286);put('Street lantern',197,-2272)
 put('Raised beds',95,-2279);put('Bird bath',110,-2272)
 put('Pergola',-2719,-2682);put('Chess table',-2713,-2672,1);put('Planter',-2729,-2672)
 put('Rockery',-2712,-2855);put('Picnic table',-2722,-2840)
 put('Cycle stand',2617,-2683);put('Refuse bins',2667,-2684);put('Street lantern',2656,-2683)
 put('Drinking fountain',2617,-2512)
 put('Cherry',2264,-2266);put('Chess table',2275,-2251);put('Street lantern',2264,-2250)
 put('Flower post',2215,-2213);put('Garden table',2222,-2197)
 put('War memorial',2801,-2511);put('Flower bed',2812,-2503);put('Flagpole',2812,-2512)
 // Metrocentre flanking lawns. Keep the view to the clock and the bus exits.
 put('Bistro tables',490,-994);put('Flower buckets',495,-989);put('Street bench',513,-995,2)
 put('Coffee cart',571,-993,2);put('Bistro tables',576,-989);put('Cycle stand',546,-995)
 // Eastern streets, south bank and wharf courts
 put('Drinking fountain',835,-531);put('Cycle stand',835,-558,1);put('Street bench',860,-544,3)
 put('Bandstand',1163,788);put('Flower bed',1183,803);put('Street bench',1166,804,2)
 put('Cherry',1185,788);put('Notice board',1176,806)
 put('Sculpture',1160,102);put('Raised beds',1143,111)
 put('Pergola',1104,2);put('Chess table',1097,16);put('Street lantern',1110,16)
 put('Sandpit',481,657);put('Picnic table',487,671);put('Litter bin',474,672)
 put('Climbing frame',557,657);put('Street bench',551,671,2);put('Cherry',564,671)
 put('Fountain',456,-663);put('Flower bed',449,-649);put('Avenue lamp',462,-649)
 put('Bird bath',-969,365);put('Raised beds',-962,383);put('Street lantern',-970,384)
 put('Garden table',885,547);put('Cherry',886,568)
 put('Rockery',890,899);put('Picnic table',890,921)
 put('Apple tree',-617,867);put('Chess table',-597,867,1)
 put('Swings',925,668);put('Litter bin',921,685)
 put('Flower post',-641,688);put('Raised beds',-642,709)
 // Coast and country lanes
 put('Ice cream kiosk',-2718,2336);put('Bistro tables',-2702,2346);put('Street clock',-2701,2335)
 put('Pergola',-2762,2396);put('Picnic table',-2770,2406);put('Flower bed',-2754,2406)
 put('Sculpture',2218,2508);put('Avenue lamp',2223,2522)
 put('Rockery',2726,2524);put('Picnic table',2726,2508)
 put('Signpost',3295,862);put('Picnic table',3295,883)
}

// Short pavements at the station corner, Torrington Place and Brook Lane.
export function corners(m){
 const objects=new Map(m.objects.map(o=>[o.id,o]))
 const move=(id,x,z)=>Object.assign(objects.get('o'+id),{x,z})
 // Step the end pair back together, taking the space from their own gardens.
 for(const id of ['b84590','b84597']){
  const b=m.buildings.find(b=>b.id===id)
  b.z=-189.1
  for(const a of m.areas)if(a.plot===id)for(const p of a.pts){
   if(a.use==='Path'||p.z===-196.35)p.z=+(p.z-3.4).toFixed(2)
  }
 }
 move(84596,-954.6,-201.9);move(84603,-947.6,-201)
 move(84604,-950.3,-201.4);move(84605,-947.2,-202.4)
 move(41128,435,-694.75)
 for(const p of m.areas.find(a=>a.id==='a41120').pts)if(p.x===442.4)p.x=441.25
 move(4078,931.55,-3710)
 for(const p of m.areas.find(a=>a.id==='a4077').pts)if(p.x===934.1)p.x=933.15
 move(4082,932,-3717.7)
 for(const p of m.areas.find(a=>a.id==='a4071').pts)if(p.x===937.6)p.x=933.45
 for(const o of m.objects)if(o.master==='Grit bin'&&o.x===934.985&&o.z===-3705.295)o.z=-3711
}
