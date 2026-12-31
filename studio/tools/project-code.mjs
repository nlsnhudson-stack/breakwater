// Lightweight source navigation. Preserve offsets while blanking strings and comments.
const blank=s=>s.replace(/[^\r\n]/g,' ')
export function mask(source){
 return source.replace(/\/\/[^\r\n]*|\/\*[\s\S]*?\*\/|R"(\w*)\([\s\S]*?\)\1"|"(?:\\[\s\S]|[^"\\])*"|'(?:\\.|[^'\\\r\n])*'|\x60(?:\\[\s\S]|[^\x60\\])*\x60/g,blank)
}

export function functions(file,source){
 const code=mask(source), js=/\.[cm]?js$/.test(file)
 const pattern=js
  ? /\b(?:export\s+)?(?:default\s+)?(?:async\s+)?(?:function\s+(\w+)\s*\([^;]*?\)|(?:let|var|const)\s+(\w+)\s*=\s*(?:async\s*)?(?:function\s*\([^;]*?\)|(?:\([^;]*?\)|\w+)\s*=>))\s*(?=\{)/g
  : /(?:^|(?<=[;{}]))[ \t]*(?!(?:return|else|if|while|for|switch|case|delete|new)\b)(?:[\w:<>]+[ \t*&]+)+(?:\w+::)*(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?(?:noexcept\s*)?(?=\{)/gm
 const found=[]
 let offset=0,line=1
 for(const m of code.matchAll(pattern)){
  const start=m.index+m[0].length-m[0].trimStart().length
  for(;offset<start;offset++)if(code[offset]==='\n')line++
  const open=m.index+m[0].length
  let depth=1,end=open+1
  while(depth&&end<code.length){
   const c=code[end++]
   if(c==='{')depth++
   if(c==='}')depth--
  }
  if(!depth)found.push({file,name:m[1]||m[2],line,start,open,end})
 }
 return {found,code}
}

export function lookup(files,read,mode,name,filter='',full=false){
 if(!/^[a-zA-Z_]\w*$/.test(name))throw Error('Use a bare function name and optional file filter')
 const matches=[],call=new RegExp('\\b'+name+'\\s*\\(','g')
 for(const file of files){
  if(!file.toLowerCase().includes(filter.toLowerCase()))continue
  const source=read(file)
  if(!source.includes(name))continue
  const {found,code}=functions(file,source)
  if(mode==='callers'&&/\.[cm]?js$/.test(file)){
   for(const m of code.matchAll(call)){
    if(found.some(f=>f.start<=m.index&&m.index<f.end))continue
    matches.push({label:file+':'+code.slice(0,m.index).split('\n').length+' module or callback'})
   }
  }
  for(const f of found){
   const label=file+':'+f.line+' '+f.name
   if(mode==='function'){
    if(f.name===name)matches.push({label,body:source.slice(f.start,f.end)})
    continue
   }
   const body=code.slice(f.open+1,f.end-1)
   for(const m of body.matchAll(call)){
    const pos=f.open+1+m.index
    if(found.some(n=>n.start>f.start&&n.start<=pos&&pos<n.end))continue
    const line=f.line+code.slice(f.start,pos).split('\n').length-1
    matches.push({label:label+' → '+line})
   }
  }
 }
 if(!matches.length)throw Error('No indexed match. Try rg -n for macros, methods or indirect calls.')
 if(mode==='function'&&matches.length===1){
  const {label,body}=matches[0]
  if(full||body.length<=5000)return label+'\n'+body
  return label+'\n'+body.slice(0,5000)+'\n… use --full for all '+body.length+' characters'
 }
 const hint=mode==='function'?'Multiple definitions. Add a file filter.':'Possible direct callers (name matches)'
 return [hint,...matches.slice(0,20).map(m=>m.label),...(matches.length>20?['More matches. Narrow by file.']:[])].join('\n')
}
