const {ipcRenderer,contextBridge}=require('electron')
contextBridge.exposeInMainWorld('studio',(method,arg)=>ipcRenderer.invoke('studio',method,arg))
