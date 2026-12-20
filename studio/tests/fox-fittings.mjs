// Coordinates are measured from the middle of the entrance, positive into the pub.
export function fittings({commands,original,local,depth}){
 const brass='#c49953',walnut='#5b301f',cream='#f2daa0',dark='#253033',tile='#eee6d3',copper='#b55a35',oak='#945634',green='#195346'
 let floor=0,section='Public bar',y0=0
 function put(group,x,y,z,w,h,d,color,mat=6,lamp=false){
 const b={id:'u'+original.next++,p:local(x,y0+y+h/2,z),s:[w,h,d],part:section+' / '+group,color,mat,floor:Math.max(0,floor),level:floor}
 if(lamp)b.lamp=true
 original.blocks.push(b)
 }
 function pint(x,y,z,ale){
 put('Beer mats',x,y,z,.146,.009,.146,cream)
 put('Beer mats',x,y+.009,z,.12,.008,.12,green)
 put('Pints / Glass',x,y+.017,z,.086,.151,.086,'#a8c4c4',5)
 put('Pints / Ale',x,y+.036,z,.08,.108,.08,ale)
 put('Pints / Head',x,y+.144,z,.084,.018,.084,'#fff3cc',7)
 }
 for(const x of [-4.438,3.505])for(const z of [1.948,4.921]){
 pint(x-.28,.772,z+.09,'#b6631c');pint(x+.23,.772,z-.16,'#612b17')
 put('Menus / Stand',x+.05,.772,z+.19,.27,.033,.118,walnut)
 put('Menus / Card',x+.05,.805,z+.19,.22,.238,.018,green)
 for(let i=0;i<5;i++)put('Menus / Print',x+.05,.842+.036*i,z+.177,i===4?.09:.165,.009,.008,cream)
 }
 for(const [i,c] of ['#813733','#152b42','#307459','#253141','#a15023'].entries()){
 const x=-1.52+.28*i
 put('Handpulls / Knobs',x,1.75,7.776,.088,.093,.088,walnut)
 put('Handpulls / Caps',x,1.84,7.776,.073,.019,.073,brass,4)
 put('Handpulls / Ferrules',x,1.677,7.776,.067,.022,.067,brass,4)
 put('Handpulls / Shield rim',x,1.466,7.684,.18,.21,.04,brass,4)
 put('Handpulls / Enamel',x,1.482,7.657,.156,.178,.018,c)
 for(let j=0;j<5;j++)put('Handpulls / Crest',x+(j-2)*.02,1.543,7.641,.016,.071-Math.abs(j-2)*.016,.015,cream)
 put('Handpulls / Badge',x,1.504,7.64,.089,.012,.015,cream)
 put('Handpulls / Swans neck',x,1.39,7.971,.039,.085,.043,brass,4)
 }
 put('Drip tray / Rim',-.96,1.121,7.94,1.56,.025,.286,'#a89a77',4)
 for(let i=0;i<26;i++)put('Drip tray / Slots',-1.68+i*.057,1.146,7.94,.028,.009,.221,dark,4)
 for(let i=0;i<4;i++)pint(-3.94+i*.35,1.121,7.548+i%2*.19,['#88411e','#b76520','#462317','#cd8e2c'][i])
 for(let j=0;j<3;j++)for(let k=-2;k<=1;k++)for(let i=0;i<10;i++){
 const x=-.68+(k+.5)*1.97+(i-4.5)*.134
 const neck=original.blocks.find(b=>b.id.startsWith('r')&&Math.abs(b.p[0]-local(x,0,0)[0])<.005&&Math.abs(b.s[0]-.041)<.001&&Math.abs(b.p[1]-(1.076+.515*j+.43))<.11)
 if(neck)put('Cellar stock / Bottle caps',x,neck.p[1]-.18+neck.s[1]/2,9.43,.048,.015,.048,i%3?brass:'#b63528',4)
 }
 for(let i=0;i<7;i++){
 const x=-3.96+i
 for(let side of [-1,1])put('Counter / Beading',x+side*.357,.238,7.315,.021,.536,.022,oak)
 for(let y of [.24,.758])put('Counter / Beading',x,y,7.315,.699,.019,.022,oak)
 }
 for(let x of [-3.27,-.96,1.35]){
 put('Pendant / Rod',x,2.59,7.37,.03,.98,.03,brass,4)
 put('Pendant / Crown',x,2.56,7.37,.17,.12,.17,brass,4)
 put('Pendant / Shade',x,2.446,7.37,.37,.12,.32,green)
 put('Pendant / Shade',x,2.407,7.37,.46,.039,.4,brass,4)
 put('Pendant / Opal',x,2.365,7.37,.388,.042,.336,'#ffdca0',7,true)
 }
 for(let i=0;i<6;i++){
 const z=1.05+1.62*i
 put('Oak ceiling / Beams',-.68,3.365,z,10.98,.205,.156,walnut)
 put('Oak ceiling / Moulding',-.68,3.334,z,11,.031,.194,oak)
 }
 for(const x of [-5.93,-2.82,.72,4.54])put('Oak ceiling / Joists',x,3.31,5.25,.135,.066,9.9,walnut)
 for(let i=0;i<14;i++)for(const x of [-1.575,.575])put('Runner / Motif',x,.019,2.19+i*.289,.089,.006,.136,i%2?brass:cream)
 for(const side of [-1,1]){
 const x=side*3.6375
 for(let j=0;j<4;j++){
 const u=x+(j-1.5)*1.15125
 for(const s of [-1,1]){
 put('Transom / Leading',u+s*.294,2.126,-.009,.026,.399,.035,brass,4)
 put('Transom / Amber',u+s*.402,2.158,-.014,.161,.32,.019,'#dfa152',5)
 }
 for(let j=0;j<5;j++)put('Transom / Lozenge',u,2.185+j*.055,-.018,.35-.115*Math.abs(j-2),.055,.022,j%2?'#468776':'#337866',5)
 }
 for(let rise of [2.73,3.433])put('Fascia / Fillets',x,rise,-.303,4.587,.038,.116,brass,4)
 }
 floor=-1;section='Cellar';y0=-depth
 // Back kitchen, central cold store and a separate washroom.
 commands('Wall','Cellar / Kitchen screen',-1,-depth,2.77,-.48,5.12,-.48,10.2,{thickness:.14})
 commands('Wall','Cellar / Kitchen door',-1,-depth,2.77,-6.2,5.12,-.55,5.12,{thickness:.14,openings:[{width:1.45,offset:1.66}]})
 commands('Kitchen','Cellar / Galley',-1,-depth,2.77,-6.16,9.34,-.56,10.1)
 commands('Wall','Cellar / Washroom',-1,-depth,2.77,2.42,7,2.42,10.2,{thickness:.14})
 commands('Doorway','Cellar / Washroom',-1,-depth,2.77,2.49,7,6.2,7,{thickness:.14})
 commands('Brick wall','Cellar / Brick pier',-1,-depth,2.77,-.4,5.12,.32,5.12,{thickness:.14})
 for(const x of [-5.65,-3.28,-.96,1.6,4]){
 for(let z of [2.35,6.59]){
 if(x>3&&z>3)continue
 put('Lighting / Bracket',x,2.62,z,1.15,.15,.206,dark,4)
 put('Lighting / Opal',x,2.557,z,1.062,.063,.163,'#ffdfaa',7,true)
 }
 }
 for(let j=0;j<5;j++){
 const z=2.86+.285*j
 commands(j===4?'Cable':'Pipe','Cellar / Overhead services',-1,-depth+2.48,1,-6.2,z,4.8,z)
 put('Copper risers',-6.146,0,z,.053,2.5,.053,j===4?dark:copper,4)
 }
 for(let i=0;i<8;i++){
 const z=.64+1.235*i
 put('Framing / Joist',-.675,2.594,z,11.05,.176,.102,walnut)
 }
 for(let j=0;j<2;j++)for(let i=0;i<5;i++){
 const x=-5.77+i*.83,z=3.87+j*.75
 put('Stillages',x,0,z,.81,.147,.636,walnut)
 for(let k=0;k<9;k++){
 const w=.618-.009*(4-k)**2
 put('Casks / Oak staves',x,.147+k*.093,z,w,.093,w,k%2?oak:'#8e4e2c')
 if([1,3,6,8].includes(k))put('Casks / Hoops',x,.147+k*.093,z,w+.032,.043,w+.032,dark,4)
 }
 put('Casks / Bung',x,.556,z-.316,.117,.117,.039,brass,4)
 put('Casks / Tap',x,.581,z-.404,.041,.044,.152,brass,4)
 put('Casks / Label',x,.772,z-.303,.19,.093,.027,i%2?green:cream)
 }
 for(const z of [6.37,8.25,9.82]){
 for(const x of [.1,1.85])put('Racks / Uprights',x,0,z,.078,2.3,.081,dark,4)
 for(let j=0;j<3;j++){
 put('Racks / Shelf',.975,.18+j*.69,z,1.77,.078,.6,oak)
 for(let i=0;i<3;i++){
 const x=.431+.553*i,y=.258+j*.69
 put('Crates / Sides',x,y,z,.497,.312,.475,(i+j)%2?'#376451':'#873b2b')
 put('Crates / Handles',x,y+.215,z-.24,.159,.048,.015,dark)
 for(let k=0;k<4;k++)put('Crates / Bottles',x+(k-1.5)*.107,y+.312,z-.12,.054,.135,.055,'#552e1d',5)
 }
 }
 }
 // Extraction hood, backsplash, crockery, shelving and cooler.
 put('Kitchen / Extractor',-5.85,1.78,9.69,.69,.23,.87,'#92999a',4)
 put('Kitchen / Duct',-5.85,2.01,9.86,.37,.76,.387,'#748080',4)
 for(let i=0;i<18;i++)for(let j=0;j<5;j++)put('Kitchen / Tiles',-5.99+i*.3,.91+j*.15,10.175,.295,.144,.043,j%2?'#d6dbcd':tile,0)
 for(let j=0;j<2;j++){
 put('Kitchen / Shelf',-3.63,1.39+j*.52,9.967,3.37,.052,.388,oak)
 for(let i=0;i<10;i++){
 const x=-5.115+i*.334,y=1.442+j*.52
 put('Kitchen / Tins',x,y,9.953,.194,.244,.194,['#843a25','#477269','#d1a444'][(j+i)%3],4)
 put('Kitchen / Labels',x,y+.068,9.854,.166,.108,.015,cream)
 put('Kitchen / Lids',x,y+.244,9.953,.21,.031,.21,'#9a9d9b',4)
 }
 }
 put('Kitchen / Refrigerator',-5.71,0,6.18,.926,2.15,1.497,'#9da9ad',4)
 for(let s of [-1,1]){
 put('Kitchen / Door',-5.222,.118,6.18+s*.37,.06,1.98,.716,'#bfc7c7',4)
 put('Kitchen / Handle',-5.17,.74,6.18+s*.107,.07,.7,.043,dark,4)
 }
 put('Kitchen / Prep table',-3.65,.868,7.567,2.31,.085,.888,'#b0b8ba',4)
 for(const x of [-4.71,-2.59])for(const z of [7.2,7.936])put('Kitchen / Table legs',x,0,z,.083,.868,.083,dark,4)
 put('Kitchen / Board',-3.91,.953,7.567,.65,.048,.467,oak)
 for(let i=0;i<6;i++)put('Kitchen / Plates',-2.934,.953+i*.027,7.55,.34,.027,.34,i%2?tile:'#c2b9a8',0)
 // Washroom.
 put('Washroom / Partition',4.24,0,9.482,.11,2.2,1.436,green)
 for(let x of [3.28,5.18]){
 put('Washroom / Pan',x,0,9.526,.405,.281,.462,tile,0)
 put('Washroom / Seat',x,.281,9.49,.52,.132,.655,tile,0)
 put('Washroom / Seat',x,.413,9.49,.49,.03,.612,tile,0)
 put('Washroom / Bowl',x,.444,9.49,.31,.012,.41,'#778d8c',5)
 put('Washroom / Door',x+(x>4?.69:-.61),0,9.231,.085,1.96,1.14,green)
 put('Washroom / Knob',x+(x>4?.63:-.55),.973,8.855,.087,.06,.072,brass,4)
 put('Washroom / Cistern',x,.42,9.905,.537,.547,.254,tile,0)
 put('Washroom / Flush',x+.16,.836,9.755,.081,.049,.059,brass,4)
 }
 put('Washroom / Basin',2.75,.78,7.82,.52,.164,.74,tile,0)
 put('Washroom / Water',2.756,.944,7.82,.319,.012,.52,'#709596',5)
 put('Washroom / Mirror',2.52,1.12,7.82,.044,.876,.69,'#95b8ba',5)
 put('Washroom / Trap',2.75,0,7.82,.079,.78,.079,'#97a2a8',4)
 put('Washroom / Tap',2.598,.944,7.82,.067,.22,.047,brass,4)
 put('Washroom / Light',4.322,2.61,8.15,.923,.16,.21,'#ffefdd',7,true)
}
