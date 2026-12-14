// Synthetic WinMM data only. No enumeration or input polling in tests.
bool sonyCheck06(){
 Sony06::Caps c={};c.vendor=0x054c;c.product=0x05c4;c.axes=6;c.buttons=14;
 c.flags=31;c.xmax=c.ymax=c.zmax=c.rmax=c.umax=c.vmax=65535;
 if(!Sony06::supported(c))return false;
 c.product=0x0ce6;if(!Sony06::supported(c))return false;
 c.vendor=0x045e;if(Sony06::supported(c))return false;
 c.vendor=0x054c;c.product=0xffff;if(Sony06::supported(c))return false;
 c.product=0x09cc;
 Sony06::Sample s={};s.pov=65535;s.x=s.y=s.z=s.r=s.u=s.v=32768;
 auto read=[&](){return Sony06::decode(c,s);};
 Pad neutral=read();
 if(neutral.buttons||neutral.lt||neutral.rt||neutral.lx||neutral.ly||neutral.rx||neutral.ry)return false;
 constexpr U keys[]={0x4000,0x1000,0x2000,0x8000,0x100,0x200,0,0,0x20,0x10,0x40,0x80,0,0,0};
 for(int k=0;k<15;k++){s.buttons=1u<<k;if(read().buttons!=keys[k])return false;}
 s.buttons=0;
 constexpr U directions[]={1,1|8,8,2|8,2,2|4,4,1|4};
 for(int k=0;k<8;k++){s.pov=k*4500;if(read().buttons!=directions[k])return false;}
 s.pov=65535;s.x=s.y=0;s.z=s.r=65535;
 s.u=16384;s.v=65535;s.buttons=64|128;
 Pad p=read();
 if(p.lx!=-32768||p.ly!=32767||p.rx!=32767||p.ry!=-32768||p.lt!=64||p.rt!=255)return false;
 c.flags=16;s.buttons=64;p=read();if(p.lt!=255||p.rt)return false;
 c.flags=31;
 Sony06::Connection link={};
 auto next=[&](U mask){s.buttons=mask;Pad state=read();link.filter(state);return state;};
 p=next(4|128);if(p.buttons||p.rt)return false; // already held when connected
 p=next(4|128|2);if(p.buttons!=4096||p.rt)return false;
 next(0);p=next(4|128);if(p.buttons!=8192||p.rt!=255)return false;
 link={};p=next(4|128);if(p.buttons||p.rt)return false;
 next(0);p=next(4);return p.buttons==8192&&!p.lt&&!p.rt;
}
