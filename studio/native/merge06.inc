// Greedy merge of static boxes (item 2), live in the submit path:
// Visibility06 compacts each task's selected rows, replacing a run with one
// marker only when every constituent row was selected consecutively and none
// is removed, otherwise rows fall back individually, so carve/damage
// (removed[], owner/group) is never masked by a merged block. Menu toggle:
// Merge06::enabled (Settings > Engine), default on.
#pragma once
namespace Merge06 {
struct Run {int first,count;Box merged;};
static Run* runs; static int runN,mergedRows; static int* rowRun; // row -> run+1
static bool enabled=true;
static bool mergeable(const Box&b){
 return !mapMode&&b.p.z<4900.f&&!(b.flags&(512|8192|1024|2048|16384)) && b.group>=100;
}
static bool adjacent(const Box&a,const Box&b,int axis){
 if(a.rgb!=b.rgb||a.flags!=b.flags||a.group!=b.group)return false;
 float d[3]={ab(a.p.x-b.p.x),ab(a.p.y-b.p.y),ab(a.p.z-b.p.z)};
 float s[3]={a.s.x,a.s.y,a.s.z},t[3]={b.s.x,b.s.y,b.s.z};
 for(int i=0;i<3;i++){
  if(i==axis){ if(ab(d[i]-(s[i]+t[i])*.5f)>.01f)return false; }
  else if(d[i]>.01f||ab(s[i]-t[i])>.01f)return false;
 }
 return true;
}
// Build runs from consecutive renderRows (same page/order). Constituent row
// ids are the renderRows entries themselves; rowRun maps row->run.
static void analyse(const U*rows,int n){
 if(runs||!enabled)return;
 // The source map contains millions of rows but only thousands of
 // compatible runs. Grow with the actual run count, never reserve n/2.
 int capacity=8192;
 runs=make<Run>(capacity);rowRun=make<int>(nbox);
 int i=0;
 while(i<n){
  int r=int(rows[i]&0x7fffffffu); const Box& a=boxes[r];
  if(!mergeable(a)){i++;continue;}
  int axis=-1,count=1; Box m=a;
  for(int j=i+1;j<n&&count<64;j++){
   int r2=int(rows[j]&0x7fffffffu); const Box& b=boxes[r2];
   if(!mergeable(b))break;
   int ax=-1; for(int k=0;k<3;k++)if(adjacent(m,b,k))ax=k;
   if(ax<0||(axis>=0&&ax!=axis))break;
   axis=ax; count++;
   float lo[3]={mn(m.p.x-m.s.x*.5f,b.p.x-b.s.x*.5f),mn(m.p.y-m.s.y*.5f,b.p.y-b.s.y*.5f),mn(m.p.z-m.s.z*.5f,b.p.z-b.s.z*.5f)};
   float hi[3]={mx(m.p.x+m.s.x*.5f,b.p.x+b.s.x*.5f),mx(m.p.y+m.s.y*.5f,b.p.y+b.s.y*.5f),mx(m.p.z+m.s.z*.5f,b.p.z+b.s.z*.5f)};
   m.p={(lo[0]+hi[0])*.5f,(lo[1]+hi[1])*.5f,(lo[2]+hi[2])*.5f};
   m.s={hi[0]-lo[0],hi[1]-lo[1],hi[2]-lo[2]};
  }
  if(count>1){
   if(runN==capacity){
    capacity*=2;auto* next=make<Run>(capacity);
    memcpy(next,runs,runN*sizeof(Run));dealloc(runs);runs=next;
   }
   runs[runN]={i,count,m};
   for(int j=i;j<i+count;j++)rowRun[int(rows[j]&0x7fffffffu)]=runN+1;
   runN++; mergedRows+=count-1; i+=count;
  } else i++;
 }
 logline("MERGE06 runs=%d rowsSaved=%d",runN,mergedRows);
}
// True if run may be drawn merged this frame: all constituents alive.
static bool runAlive(const Run&run,const U*rows){
 for(int j=0;j<run.count;j++)if(removed[int(rows[run.first+j]&0x7fffffffu)])return false;
 return true;
}
// Scratch encoding for a merged run in Visibility06 task lists. Row ids are
// < 2^24, so the top bit is free.
constexpr U Marker=0x80000000u;
static bool isMarker(U v){return (v&Marker)!=0;}
static int markerRun(U v){return int(v&0x7fffffffu);}
static U markRun(int run){return Marker|U(run);}
static int constituent(const Run&run,const U*rows,int j){
 return int(rows[run.first+j]&0x7fffffffu);
}
}
