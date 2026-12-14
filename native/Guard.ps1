# Headless tests run only on a temporary, non-interactive Windows desktop.
Add-Type -TypeDefinition @"
using System;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.IO;
using System.ComponentModel;
public static class BWDesktop {
 [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Unicode)]
 struct Start { public int size; public string reserved,desktop,title; public int x,y,w,h,x1,y1,attr,flags;public short show,bytes; public IntPtr ext,input,output,error; }
 [StructLayout(LayoutKind.Sequential)] struct Info {public IntPtr process,thread;public int pid,tid;}
 [StructLayout(LayoutKind.Sequential)] struct Memory {public uint size,load;public ulong total,free,page,room,virt,unused,ext;}
 [DllImport("user32.dll",CharSet=CharSet.Unicode,SetLastError=true)] static extern IntPtr CreateDesktop(string name,IntPtr dev,IntPtr mode,int flags,int access,IntPtr sa);
 [DllImport("user32.dll")]static extern bool CloseDesktop(IntPtr d);
 [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)]static extern bool CreateProcess(string file,string command,IntPtr s,IntPtr t,bool inherit,uint flags,IntPtr env,string wd,ref Start start,out Info info);
 [DllImport("kernel32.dll")]static extern bool CloseHandle(IntPtr p);
 [DllImport("kernel32.dll")]static extern uint WaitForSingleObject(IntPtr p,uint ms);
 [DllImport("kernel32.dll")]static extern bool TerminateProcess(IntPtr p,uint code);
 [DllImport("kernel32.dll")]static extern bool GetExitCodeProcess(IntPtr p,out int code);
 [DllImport("kernel32.dll")]static extern bool GlobalMemoryStatusEx(ref Memory mem);
 public static int Run(string exe,string args,string wd,string log,bool managed){
  if(!args.StartsWith("--test ")||!File.Exists(exe))throw new ArgumentException();
  string name="NativeTest"+Guid.NewGuid().ToString("N");
  IntPtr d=CreateDesktop(name,IntPtr.Zero,IntPtr.Zero,0,0x1ff,IntPtr.Zero);
  if(d==IntPtr.Zero)throw new Win32Exception();
  try{
   Start s=new Start();s.size=Marshal.SizeOf(s);s.flags=1;s.desktop=name;
   Info c;if(!CreateProcess(exe,"\""+exe+"\" "+args,IntPtr.Zero,IntPtr.Zero,false,0x08000000,IntPtr.Zero,wd,ref s,out c))throw new Win32Exception();
   CloseHandle(c.thread);
   try{
    using(var writer=new StreamWriter(log)){
     var clock=Stopwatch.StartNew();writer.WriteLine("elapsed_ms,working_set,private_bytes,cpu_ms,commit_free,disk_free");
     while(WaitForSingleObject(c.process,150)==258){
      Memory m=new Memory();m.size=(uint)Marshal.SizeOf(m);
      long disk=new DriveInfo(Path.GetPathRoot(wd)).AvailableFreeSpace;
      if(!GlobalMemoryStatusEx(ref m)||m.free<2147483648UL||m.room<536870912UL||disk<2147483648L||clock.Elapsed.TotalSeconds>420){
       TerminateProcess(c.process,126);return 126;
      }
      try{using(var p=Process.GetProcessById(c.pid))writer.WriteLine("{0},{1},{2},{3},{4},{5}",clock.ElapsedMilliseconds,p.WorkingSet64,p.PrivateMemorySize64,p.TotalProcessorTime.TotalMilliseconds,m.room,disk);}catch(ArgumentException){}catch(InvalidOperationException){}
     }
    }
    int code;if(!GetExitCodeProcess(c.process,out code))throw new Win32Exception();return code;
   }finally{CloseHandle(c.process);}
  }finally{CloseDesktop(d);}
 }
}
"@
