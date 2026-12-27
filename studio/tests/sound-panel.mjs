export async function checkSounds({capture,sleep}){
 const find=s=>document.querySelector(s)
 find('#sounds').click()
 for(let i=0;i<100&&!find('#mixPlay');i++)await sleep(30)
 const menu=find('.audition select'),play=find('#mixPlay')
 if(menu.options.length!==31)throw Error('Scene list')
 for(const option of menu.options){
  menu.value=option.value
  await menu.onchange()
  if(play.disabled)throw Error('Missing audio '+menu.value)
 }
 menu.selectedIndex=0;await menu.onchange()
 play.click()
 await sleep(260)
 const seek=find('.audition input')
 const t=Number(seek.value)
 find('#mixOld').click()
 await sleep(160)
 if(!t||Number(seek.value)<=t||!find('#mixOld.on'))throw Error('A/B playback '+t+' -> '+seek.value+' '+find('#mixOld').className)
 find('#mixNew').click()
 await capture('Sound-review')
 play.click();find('#mixReset').click()
 if(Number(seek.value)!==0)throw Error('Restart')
 find('#close').click()
}
