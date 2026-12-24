// Names over shops and garages, each with its own colours. Every name used in
// the game is in this one list, so any of them can be changed or replaced here.
//   band: the fascia, ink: the lettering, room: what is inside.
export const brands={
 Tesco:{band:0xf1f2f0,ink:0x0b4f9e,trim:0xd8322c,room:'Corner shop'},'Co-op':{band:0x12a4c4,ink:0xf7fbfb,room:'Corner shop'},Sainsburys:{band:0xe8772a,ink:0xfaf6ee,room:'Corner shop'},Aldi:{band:0x1b2f63,ink:0xf08a2c,room:'Corner shop'},
 Boots:{band:0x17326f,ink:0xf3f6fb,room:'Corner shop'},Superdrug:{band:0xe13d8d,ink:0xfaf3f7,room:'Corner shop'},Greggs:{band:0x15558f,ink:0xf6c744,room:'Cafe'},Costa:{band:0x6c1f35,ink:0xf5e9dc,room:'Cafe'},
 WHSmith:{band:0x173f8c,ink:0xf4f6fa,room:'Corner shop'},Waterstones:{band:0x1c1e20,ink:0xf0eadb,room:'Corner shop'},Barclays:{band:0x17a5dc,ink:0xf6fafc,room:'Office'},Lloyds:{band:0x1f4536,ink:0xf3f5ee,room:'Office'},
 Subway:{band:0x1d7a42,ink:0xf7d14a,room:'Cafe'},Wetherspoon:{band:0x20304e,ink:0xe0b867,room:'Cafe'},Specsavers:{band:0x1c8048,ink:0xf6f8f5,room:'Office'},Dominos:{band:0x1c5f95,ink:0xf4f4f1,trim:0xd13a35,room:'Cafe'},
 Shell:{band:0xf6cf35,ink:0xcf2f27,trim:0xcf2f27,room:'Corner shop'},'Post Office':{band:0xc42f2c,ink:0xf8dc62,room:'Corner shop'},Halfords:{band:0xe0662a,ink:0x1d2023,room:'Corner shop'},Argos:{band:0xcf2e2c,ink:0xf7f5f2,room:'Corner shop'}
}
const byName=new Map(Object.entries(brands).map(([k,v])=>[k.toUpperCase(),v]))
export const brandOf=title=>byName.get((title??'').trim().toUpperCase())
