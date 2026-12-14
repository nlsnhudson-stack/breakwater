// Save/replay robustness (item 8): versioned CRC footer + backup recovery.
// New saves (record tag BWC8) end with a 16-byte footer:
//   magic 'BWF1', version, payloadBytes, crc32(payload)
// The payload is every byte before the footer, so corruption or a torn
// write anywhere in the record/edits/flight/motor/holiday/fire sections
// is detected before any of it is parsed. Legacy BWC6/BWC7 saves have no
// footer and still load (unverified, as before). Writing stays atomic:
// payload -> .tmp, flush, footer appended + flush, previous .bin rotated
// to .bak, then .tmp renamed over .bin. Loading tries .bin, then .bak.
#pragma once
extern "C" __declspec(dllimport) U SetFilePointer(H,long,long*,U);
namespace Save06 {
static bool enabled=true; // menu toggle: CRC footer + .bak recovery
constexpr U FOOTER_MAGIC=0x31465742u; // 'BWF1'
constexpr U FOOTER_VERSION=1;
constexpr U MAX_SAVE_BYTES=96u*1024u*1024u;
struct Footer {U magic,version,payloadBytes,crc;};
static_assert(sizeof(Footer)==16);
static U crc32(const B* data,U n,U crc=0xffffffffu){
 for(U i=0;i<n;i++){
  crc^=data[i];
  for(int k=0;k<8;k++)crc=(crc>>1)^(0xedb88320u&(0u-(crc&1u)));
 }
 return crc;
}
static U crcFinish(U crc){return crc^0xffffffffu;}
// Stream a file once, CRC-ing everything except a held-back final footer.
// Returns false on IO error / implausible size. `footer` is filled when
// the file is at least a footer long; `hasFooter` says the magic matched.
static bool scan(const char* path,Footer& footer,bool& hasFooter,U& payloadCrc){
 hasFooter=false;payloadCrc=0;footer={};
 H f=openf(path);if(!valid(f))return false;
 U size=GetFileSize(f,nullptr);
 if(size<16||size>MAX_SAVE_BYTES){closef(f);return false;}
 B hold[16];U held=0,crc=0xffffffffu,seen=0;
 B chunk[8192];U got=0;
 bool ok=true;
 while(seen<size){
  U want=size-seen;if(want>sizeof chunk)want=sizeof chunk;
  if(!ReadFile(f,chunk,want,&got,nullptr)||got!=want){ok=false;break;}
  seen+=got;
  // Feed all but the last 16 bytes seen so far into the CRC.
  U feed=held+got>16?held+got-16:0;
  if(feed){
   U fromHold=feed<held?feed:held;
   crc=crc32(hold,fromHold,crc);
   if(feed>fromHold)crc=crc32(chunk,feed-fromHold,crc);
   // Shift the surviving tail into hold.
   U keep=held+got-feed; // == 16 once feed>0
   B tail[16];U at=0;
   for(U i=fromHold;i<held;i++)tail[at++]=hold[i];
   for(U i=feed-fromHold;i<got;i++)tail[at++]=chunk[i];
   memcpy(hold,tail,keep);held=keep;
  }else{
   memcpy(hold+held,chunk,got);held+=got;
  }
 }
 closef(f);
 if(!ok||held!=16)return false;
 memcpy(&footer,hold,16);
 hasFooter=footer.magic==FOOTER_MAGIC;
 payloadCrc=crcFinish(crc);
 return true;
}
// Verify a candidate save file. Legacy files (no footer) pass unverified
// only when `allowLegacy`; a present-but-wrong footer always fails.
static bool verify(const char* path,bool allowLegacy){
 Footer footer;bool has=false;U crc=0;
 if(!scan(path,footer,has,crc))return false;
 if(!has)return allowLegacy;
 H f=openf(path);if(!valid(f))return false;
 U size=GetFileSize(f,nullptr);closef(f);
 return footer.version==FOOTER_VERSION&&
        footer.payloadBytes==size-16&&footer.crc==crc;
}
// Append the footer to a fully written+flushed payload file, then flush.
static bool appendFooter(const char* path){
 Footer footer;
 // CRC the whole payload directly (scan() holds back a footer).
 H in=openf(path);if(!valid(in))return false;
 U size=GetFileSize(in,nullptr);
 if(!size||size>MAX_SAVE_BYTES-16){closef(in);return false;}
 U state=0xffffffffu,seen=0;B chunk[8192];U got=0;bool ok=true;
 while(seen<size){
  U want=size-seen;if(want>sizeof chunk)want=sizeof chunk;
  if(!ReadFile(in,chunk,want,&got,nullptr)||got!=want){ok=false;break;}
  state=crc32(chunk,got,state);seen+=got;
 }
 closef(in);if(!ok)return false;
 footer={FOOTER_MAGIC,FOOTER_VERSION,size,crcFinish(state)};
 // FILE_APPEND_DATA | OPEN_EXISTING: writes land at end of file.
 H out=CreateFileA(path,4,1,nullptr,3,128,nullptr);
 if(!valid(out))return false;
 ok=put(out,&footer,sizeof footer)&&FlushFileBuffers(out);
 closef(out);
 return ok&&verify(path,false);
}
// After parsing a BWC8 payload the handle must sit exactly at the footer:
// trailing or missing bytes mean the sections did not line up.
static bool atPayloadEnd(H f,const char* path){
 U pos=SetFilePointer(f,0,nullptr,1); // FILE_CURRENT
 H probe=openf(path);if(!valid(probe))return false;
 U size=GetFileSize(probe,nullptr);closef(probe);
 return pos!=0xffffffffu&&size>=16&&pos==size-16;
}
// Atomically install tmp as bin, keeping the previous bin as bak.
// On failure the previous bin is restored if it was rotated away.
static bool install(const char* tmp,const char* bin,const char* bak){
 bool rotated=false;
 H old=openf(bin);
 if(valid(old)){closef(old);rotated=MoveFileExA(bin,bak,9)!=0;}
 if(MoveFileExA(tmp,bin,9))return true;
 if(rotated)MoveFileExA(bak,bin,9);
 return false;
}
}
