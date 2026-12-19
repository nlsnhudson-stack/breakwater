// Original Breakwater Skipton 36-byte box bake, stored losslessly.
// Source map includes © OpenStreetMap contributors, openstreetmap.org/copyright,
// and OS data © Crown copyright and database right 2026.
const fs=require('node:fs'), path=require('node:path')
const root=path.resolve(__dirname,'../native'), dst=path.join(root,'run/skipton.bin')
const digest=b=>require('node:crypto').createHash('sha256').update(b).digest('hex')
const sha='1a3cd5d52c74e263c67b4b5fdd992e3b48ae24cf0242e73b5fed13c9b2b69220'
if(!fs.existsSync(dst)||digest(fs.readFileSync(dst))!==sha){
 const data=require('node:zlib').gunzipSync(fs.readFileSync(path.join(root,'assets/skipton.bin.gz')))
 if(digest(data)!==sha)throw Error('Bad Skipton data')
 fs.mkdirSync(path.dirname(dst),{recursive:true})
 fs.writeFileSync(dst+'.partial',data)
 fs.renameSync(dst+'.partial',dst)
}
