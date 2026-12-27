// Mono IMA, byte offset and decoded frame count. Keep variant groups contiguous.
enum SoundId {
 Cab, Gust, Leaf, Rain, Roof, Surf, Flame, Town, Rail, Tyres, Yelp, Chatter, Bird, Gull, Idle, Drive, Fast, Sport, SportMid, SportHigh, TruckLow, Diesel, TruckHigh, JetLow, JetMid, Turbine, FighterLow, FighterMid, FighterHigh, Rotor, Skid, RotorNear, Prop, Air0, Air1, Air2, Air3, Blast0, Blast1, Blast2, Blast3, Body0, Body1, Body2, Body3, Chip0, Chip1, Chip2, Chip3, Chip4, Chip5, Creak0, Creak1, Creak2, Creak3, CrushBrick0, CrushBrick1, CrushBrick2, CrushBrick3, CrushConcrete0, CrushConcrete1, CrushConcrete2, CrushConcrete3, CrushMetal0, CrushMetal1, CrushMetal2, CrushMetal3, Cry0, Cry1, Cry2, Cry3, Deck0, Deck1, Deck2, Deck3, Deck4, Deck5, Fire0, Fire1, Fire2, Fire3, Fracture0, Fracture1, Fracture2, Fracture3, Gasp0, Gasp1, Gasp2, Gasp3, Grass0, Grass1, Grass2, Grass3, Grass4, Grass5, Gravel0, Gravel1, Gravel2, Gravel3, Key0, Key1, Key2, Key3, Ladder0, Ladder1, Ladder2, Ladder3, Latch0, Latch1, Latch2, Latch3, Launch0, Launch1, Launch2, Launch3, Masonry0, Masonry1, Masonry2, Masonry3, Pane0, Pane1, Pane2, Pane3, Pave0, Pave1, Pave2, Pave3, Pave4, Pave5, Plate0, Plate1, Plate2, Plate3, Police0, Police1, Police2, Police3, Rake0, Rake1, Rake2, Rake3, Road0, Road1, Road2, Road3, Road4, Road5, Saw0, Saw1, Saw2, Saw3, Ship0, Ship1, Ship2, Ship3, Shot0, Shot1, Shot2, Shot3, Slab0, Slab1, Slab2, Slab3, Splash0, Splash1, Splash2, Splash3, Steam0, Steam1, Steam2, Steam3, Steel0, Steel1, Steel2, Steel3, Steel4, Steel5, Tile0, Tile1, Tile2, Tile3, Tile4, Tile5, Timber0, Timber1, Timber2, Timber3, Wet0, Wet1, Wet2, Wet3, Wet4, Wet5, Slip, Hum, Wail, Breach, TreadDetail, CabinDetail, RocketBurn, GlassBits0, GlassBits1, GlassBits2, GlassBits3, JetBed, MetalDrag, RailBody, RipSteel0, RipSteel1, RipSteel2, RipSteel3, SoftHit0, SoftHit1, SoftHit2, SoftHit3, Splitting0, Splitting1, Splitting2, Splitting3, StoneDrag, Wake, Total
};
static constexpr Entry entries[Total]={
 {0,213000}, // Cab
 {107520,288520}, // Gust
 {252928,246400}, // Leaf
 {376832,266120}, // Rain
 {510976,245000}, // Roof
 {634880,309000}, // Surf
 {790528,245000}, // Flame
 {914432,158600}, // Town
 {994304,245000}, // Rail
 {1118208,53000}, // Tyres
 {1144832,100360}, // Yelp
 {1196032,309000}, // Chatter
 {1351680,277000}, // Bird
 {1490944,448000}, // Gull
 {1716224,115080}, // Idle
 {1774592,12960}, // Drive
 {1781760,11280}, // Fast
 {1787904,21840}, // Sport
 {1799168,18240}, // SportMid
 {1808384,33424}, // SportHigh
 {1825792,62599}, // TruckLow
 {1857536,22080}, // Diesel
 {1868800,31200}, // TruckHigh
 {1885184,252700}, // JetLow
 {2012160,111720}, // JetMid
 {2068480,163100}, // Turbine
 {2150400,140700}, // FighterLow
 {2221056,230300}, // FighterMid
 {2336768,207900}, // FighterHigh
 {2441216,122120}, // Rotor
 {2502656,26880}, // Skid
 {2516992,62280}, // RotorNear
 {2548736,161800}, // Prop
 {2630656,17280}, // Air0
 {2639872,17280}, // Air1
 {2649088,17280}, // Air2
 {2658304,17280}, // Air3
 {2667520,107520}, // Blast0
 {2721792,107520}, // Blast1
 {2776064,107520}, // Blast2
 {2830336,107520}, // Blast3
 {2884608,25920}, // Body0
 {2897920,25920}, // Body1
 {2911232,25920}, // Body2
 {2924544,25920}, // Body3
 {2937856,12480}, // Chip0
 {2945024,12480}, // Chip1
 {2952192,12480}, // Chip2
 {2959360,12480}, // Chip3
 {2966528,12480}, // Chip4
 {2973696,12480}, // Chip5
 {2980864,18880}, // Creak0
 {2991104,18880}, // Creak1
 {3001344,18880}, // Creak2
 {3011584,18880}, // Creak3
 {3021824,59520}, // CrushBrick0
 {3052544,59520}, // CrushBrick1
 {3083264,59520}, // CrushBrick2
 {3113984,59520}, // CrushBrick3
 {3144704,59520}, // CrushConcrete0
 {3175424,59520}, // CrushConcrete1
 {3206144,59520}, // CrushConcrete2
 {3236864,59520}, // CrushConcrete3
 {3267584,59520}, // CrushMetal0
 {3298304,59520}, // CrushMetal1
 {3329024,59520}, // CrushMetal2
 {3359744,59520}, // CrushMetal3
 {3390464,37760}, // Cry0
 {3409920,23040}, // Cry1
 {3422208,52160}, // Cry2
 {3448832,44800}, // Cry3
 {3471360,12480}, // Deck0
 {3478528,12480}, // Deck1
 {3485696,12480}, // Deck2
 {3492864,12480}, // Deck3
 {3500032,12480}, // Deck4
 {3507200,12480}, // Deck5
 {3514368,58560}, // Fire0
 {3544064,58561}, // Fire1
 {3573760,58560}, // Fire2
 {3603456,58561}, // Fire3
 {3633152,48960}, // Fracture0
 {3657728,48960}, // Fracture1
 {3682304,48960}, // Fracture2
 {3706880,48960}, // Fracture3
 {3731456,24000}, // Gasp0
 {3743744,11849}, // Gasp1
 {3749888,24000}, // Gasp2
 {3762176,24000}, // Gasp3
 {3774464,12480}, // Grass0
 {3781632,12480}, // Grass1
 {3788800,12480}, // Grass2
 {3795968,12480}, // Grass3
 {3803136,12480}, // Grass4
 {3810304,12480}, // Grass5
 {3817472,42240}, // Gravel0
 {3838976,42240}, // Gravel1
 {3860480,42240}, // Gravel2
 {3881984,42240}, // Gravel3
 {3903488,12480}, // Key0
 {3910656,12480}, // Key1
 {3917824,12480}, // Key2
 {3924992,12480}, // Key3
 {3932160,45440}, // Ladder0
 {3955712,45440}, // Ladder1
 {3979264,45440}, // Ladder2
 {4002816,45440}, // Ladder3
 {4026368,12800}, // Latch0
 {4033536,12800}, // Latch1
 {4040704,12800}, // Latch2
 {4047872,12800}, // Latch3
 {4055040,60480}, // Launch0
 {4085760,60480}, // Launch1
 {4116480,60480}, // Launch2
 {4147200,60480}, // Launch3
 {4177920,27520}, // Masonry0
 {4192256,27520}, // Masonry1
 {4206592,27520}, // Masonry2
 {4220928,27520}, // Masonry3
 {4235264,41600}, // Pane0
 {4256768,41600}, // Pane1
 {4278272,41600}, // Pane2
 {4299776,41600}, // Pane3
 {4321280,9920}, // Pave0
 {4326400,9920}, // Pave1
 {4331520,9920}, // Pave2
 {4336640,9920}, // Pave3
 {4341760,9920}, // Pave4
 {4346880,9920}, // Pave5
 {4352000,39680}, // Plate0
 {4372480,39680}, // Plate1
 {4392960,39680}, // Plate2
 {4413440,39680}, // Plate3
 {4433920,38720}, // Police0
 {4453376,69440}, // Police1
 {4489216,63680}, // Police2
 {4521984,69120}, // Police3
 {4556800,36160}, // Rake0
 {4575232,36160}, // Rake1
 {4593664,36160}, // Rake2
 {4612096,36160}, // Rake3
 {4630528,9920}, // Road0
 {4635648,9920}, // Road1
 {4640768,9920}, // Road2
 {4645888,9920}, // Road3
 {4651008,9920}, // Road4
 {4656128,9920}, // Road5
 {4661248,60680}, // Saw0
 {4691968,62920}, // Saw1
 {4723712,56200}, // Saw2
 {4752384,37000}, // Saw3
 {4771840,109121}, // Ship0
 {4827136,109121}, // Ship1
 {4882432,109120}, // Ship2
 {4937728,109120}, // Ship3
 {4993024,46400}, // Shot0
 {5016576,46400}, // Shot1
 {5040128,46400}, // Shot2
 {5063680,46400}, // Shot3
 {5087232,78720}, // Slab0
 {5127168,78720}, // Slab1
 {5167104,78720}, // Slab2
 {5207040,78720}, // Slab3
 {5246976,49920}, // Splash0
 {5272576,49920}, // Splash1
 {5298176,49920}, // Splash2
 {5323776,49920}, // Splash3
 {5349376,59521}, // Steam0
 {5380096,59521}, // Steam1
 {5410816,59520}, // Steam2
 {5441536,59520}, // Steam3
 {5472256,12480}, // Steel0
 {5479424,12480}, // Steel1
 {5486592,12480}, // Steel2
 {5493760,12480}, // Steel3
 {5500928,12480}, // Steel4
 {5508096,12480}, // Steel5
 {5515264,9920}, // Tile0
 {5520384,9920}, // Tile1
 {5525504,9920}, // Tile2
 {5530624,9920}, // Tile3
 {5535744,9920}, // Tile4
 {5540864,9920}, // Tile5
 {5545984,27520}, // Timber0
 {5560320,27520}, // Timber1
 {5574656,27520}, // Timber2
 {5588992,27520}, // Timber3
 {5603328,12480}, // Wet0
 {5610496,12480}, // Wet1
 {5617664,12480}, // Wet2
 {5624832,12480}, // Wet3
 {5632000,12480}, // Wet4
 {5639168,12480}, // Wet5
 {5646336,169598}, // Slip
 {5732352,169598}, // Hum
 {5818368,95998}, // Wail
 {5867520,203401}, // Breach
 {5969920,153600}, // TreadDetail
 {6047744,248000}, // CabinDetail
 {6172672,100800}, // RocketBurn
 {6223872,26240}, // GlassBits0
 {6237184,26240}, // GlassBits1
 {6250496,26240}, // GlassBits2
 {6263808,26240}, // GlassBits3
 {6277120,93320}, // JetBed
 {6324224,55880}, // MetalDrag
 {6352896,133640}, // RailBody
 {6420480,36480}, // RipSteel0
 {6438912,36480}, // RipSteel1
 {6457344,36480}, // RipSteel2
 {6475776,36480}, // RipSteel3
 {6494208,19840}, // SoftHit0
 {6504448,19840}, // SoftHit1
 {6514688,19840}, // SoftHit2
 {6524928,19840}, // SoftHit3
 {6535168,48960}, // Splitting0
 {6559744,48960}, // Splitting1
 {6584320,48960}, // Splitting2
 {6608896,48960}, // Splitting3
 {6633472,89800}, // StoneDrag
 {6678528,216200}, // Wake
};
static_assert(Air1==Air0+1 && Air2==Air0+2 && Air3==Air0+3);
static_assert(Blast1==Blast0+1 && Blast2==Blast0+2 && Blast3==Blast0+3);
static_assert(Body1==Body0+1 && Body2==Body0+2 && Body3==Body0+3);
static_assert(Chip1==Chip0+1 && Chip2==Chip0+2 && Chip3==Chip0+3 && Chip4==Chip0+4 && Chip5==Chip0+5);
static_assert(Creak1==Creak0+1 && Creak2==Creak0+2 && Creak3==Creak0+3);
static_assert(CrushBrick1==CrushBrick0+1 && CrushBrick2==CrushBrick0+2 && CrushBrick3==CrushBrick0+3);
static_assert(CrushConcrete1==CrushConcrete0+1 && CrushConcrete2==CrushConcrete0+2 && CrushConcrete3==CrushConcrete0+3);
static_assert(CrushMetal1==CrushMetal0+1 && CrushMetal2==CrushMetal0+2 && CrushMetal3==CrushMetal0+3);
static_assert(Cry1==Cry0+1 && Cry2==Cry0+2 && Cry3==Cry0+3);
static_assert(Deck1==Deck0+1 && Deck2==Deck0+2 && Deck3==Deck0+3 && Deck4==Deck0+4 && Deck5==Deck0+5);
static_assert(Fire1==Fire0+1 && Fire2==Fire0+2 && Fire3==Fire0+3);
static_assert(Fracture1==Fracture0+1 && Fracture2==Fracture0+2 && Fracture3==Fracture0+3);
static_assert(Gasp1==Gasp0+1 && Gasp2==Gasp0+2 && Gasp3==Gasp0+3);
static_assert(Grass1==Grass0+1 && Grass2==Grass0+2 && Grass3==Grass0+3 && Grass4==Grass0+4 && Grass5==Grass0+5);
static_assert(Gravel1==Gravel0+1 && Gravel2==Gravel0+2 && Gravel3==Gravel0+3);
static_assert(Key1==Key0+1 && Key2==Key0+2 && Key3==Key0+3);
static_assert(Ladder1==Ladder0+1 && Ladder2==Ladder0+2 && Ladder3==Ladder0+3);
static_assert(Latch1==Latch0+1 && Latch2==Latch0+2 && Latch3==Latch0+3);
static_assert(Launch1==Launch0+1 && Launch2==Launch0+2 && Launch3==Launch0+3);
static_assert(Masonry1==Masonry0+1 && Masonry2==Masonry0+2 && Masonry3==Masonry0+3);
static_assert(Pane1==Pane0+1 && Pane2==Pane0+2 && Pane3==Pane0+3);
static_assert(Pave1==Pave0+1 && Pave2==Pave0+2 && Pave3==Pave0+3 && Pave4==Pave0+4 && Pave5==Pave0+5);
static_assert(Plate1==Plate0+1 && Plate2==Plate0+2 && Plate3==Plate0+3);
static_assert(Police1==Police0+1 && Police2==Police0+2 && Police3==Police0+3);
static_assert(Rake1==Rake0+1 && Rake2==Rake0+2 && Rake3==Rake0+3);
static_assert(Road1==Road0+1 && Road2==Road0+2 && Road3==Road0+3 && Road4==Road0+4 && Road5==Road0+5);
static_assert(Saw1==Saw0+1 && Saw2==Saw0+2 && Saw3==Saw0+3);
static_assert(Ship1==Ship0+1 && Ship2==Ship0+2 && Ship3==Ship0+3);
static_assert(Shot1==Shot0+1 && Shot2==Shot0+2 && Shot3==Shot0+3);
static_assert(Slab1==Slab0+1 && Slab2==Slab0+2 && Slab3==Slab0+3);
static_assert(Splash1==Splash0+1 && Splash2==Splash0+2 && Splash3==Splash0+3);
static_assert(Steam1==Steam0+1 && Steam2==Steam0+2 && Steam3==Steam0+3);
static_assert(Steel1==Steel0+1 && Steel2==Steel0+2 && Steel3==Steel0+3 && Steel4==Steel0+4 && Steel5==Steel0+5);
static_assert(Tile1==Tile0+1 && Tile2==Tile0+2 && Tile3==Tile0+3 && Tile4==Tile0+4 && Tile5==Tile0+5);
static_assert(Timber1==Timber0+1 && Timber2==Timber0+2 && Timber3==Timber0+3);
static_assert(Wet1==Wet0+1 && Wet2==Wet0+2 && Wet3==Wet0+3 && Wet4==Wet0+4 && Wet5==Wet0+5);
static_assert(GlassBits1==GlassBits0+1 && GlassBits2==GlassBits0+2 && GlassBits3==GlassBits0+3);
static_assert(RipSteel1==RipSteel0+1 && RipSteel2==RipSteel0+2 && RipSteel3==RipSteel0+3);
static_assert(SoftHit1==SoftHit0+1 && SoftHit2==SoftHit0+2 && SoftHit3==SoftHit0+3);
static_assert(Splitting1==Splitting0+1 && Splitting2==Splitting0+2 && Splitting3==Splitting0+3);
