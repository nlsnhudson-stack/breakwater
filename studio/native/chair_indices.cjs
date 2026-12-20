// Offsets within the passenger interior index group of planes.bin. The
// original nodes remain in that buffer and need no second copy of the mesh.
const fs=require('fs');
module.exports=function writeChairs(models){
let output='// Generated from the Passenger seat nodes by chair_indices.cjs.\n';
output+='constexpr ChairList chairs[]={\n';
for(let id=0;id<models.length;++id){
 const m=models[id];
 let offset=0,indices=0,rows=[];
 for(let [i,v] of m.nodes.entries()){
  if(!v.v)continue;
  let cabin=false;
  for(let j=i;j>=0;j=m.nodes[j].parent)if(j===m.ids.interior)cabin=true;
  if(!cabin)continue;
  const n=Buffer.from(v.i,'base64').length/4;
  if(v.name.startsWith('Passenger seat')){
   if(indices&&indices!==n)throw Error('nonuniform seat mesh');
   indices=n;rows.push(offset);
  }
  offset+=n;
 }
 if(rows.length>640)throw Error('seat list overflow');
 output+=' {'+[offset,indices,rows.length].join(',')+',{'+rows.join(',')+'}},\n';
}
fs.writeFileSync('chair_indices.inc',output+'};\n');
};
if(require.main===module)require('./planes.cjs');
