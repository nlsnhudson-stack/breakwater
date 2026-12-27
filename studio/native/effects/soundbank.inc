// Mono IMA, byte offset and decoded frame count. Keep variant groups contiguous.
enum SoundId {
 Cab, Gust, Leaf, Rain, Roof, Surf, Flame, Town, Rail, Tyres, Yelp, Chatter, Bird, Gull, Idle, Drive, Fast, Sport, SportMid, SportHigh, TruckLow, Diesel, TruckHigh, JetLow, JetMid, Turbine, FighterLow, FighterMid, FighterHigh, Rotor, Skid, RotorNear, Prop, Air0, Air1, Air2, Air3, Blast0, Blast1, Blast2, Blast3, Body0, Body1, Body2, Body3, Chip0, Chip1, Chip2, Chip3, Chip4, Chip5, Creak0, Creak1, Creak2, Creak3, CrushBrick0, CrushBrick1, CrushBrick2, CrushBrick3, CrushConcrete0, CrushConcrete1, CrushConcrete2, CrushConcrete3, CrushMetal0, CrushMetal1, CrushMetal2, CrushMetal3, Cry0, Cry1, Cry2, Cry3, Deck0, Deck1, Deck2, Deck3, Deck4, Deck5, Fire0, Fire1, Fire2, Fire3, Fracture0, Fracture1, Fracture2, Fracture3, Gasp0, Gasp1, Gasp2, Gasp3, Grass0, Grass1, Grass2, Grass3, Grass4, Grass5, Gravel0, Gravel1, Gravel2, Gravel3, Key0, Key1, Key2, Key3, Ladder0, Ladder1, Ladder2, Ladder3, Latch0, Latch1, Latch2, Latch3, Launch0, Launch1, Launch2, Launch3, Masonry0, Masonry1, Masonry2, Masonry3, Pane0, Pane1, Pane2, Pane3, Pave0, Pave1, Pave2, Pave3, Pave4, Pave5, Plate0, Plate1, Plate2, Plate3, Police0, Police1, Police2, Police3, Rake0, Rake1, Rake2, Rake3, Road0, Road1, Road2, Road3, Road4, Road5, Saw0, Saw1, Saw2, Saw3, Ship0, Ship1, Ship2, Ship3, Shot0, Shot1, Shot2, Shot3, Slab0, Slab1, Slab2, Slab3, Splash0, Splash1, Splash2, Splash3, Steam0, Steam1, Steam2, Steam3, Steel0, Steel1, Steel2, Steel3, Steel4, Steel5, Tile0, Tile1, Tile2, Tile3, Tile4, Tile5, Timber0, Timber1, Timber2, Timber3, Wet0, Wet1, Wet2, Wet3, Wet4, Wet5, Slip, Hum, Wail, Breach, TreadDetail, CabinDetail, RocketBurn, Total
};
static constexpr Entry entries[Total]={
 {0,213000}, // Cab
 {107520,245000}, // Gust
 {231424,230920}, // Leaf
 {348160,277000}, // Rain
 {487424,245000}, // Roof
 {611328,309000}, // Surf
 {766976,245000}, // Flame
 {890880,158600}, // Town
 {970752,245000}, // Rail
 {1094656,53000}, // Tyres
 {1121280,100360}, // Yelp
 {1172480,309000}, // Chatter
 {1328128,277000}, // Bird
 {1467392,241800}, // Gull
 {1589248,37000}, // Idle
 {1608704,12960}, // Drive
 {1615872,11280}, // Fast
 {1622016,21840}, // Sport
 {1633280,18240}, // SportMid
 {1642496,33424}, // SportHigh
 {1659904,30000}, // TruckLow
 {1675264,22080}, // Diesel
 {1686528,31200}, // TruckHigh
 {1702912,252700}, // JetLow
 {1829888,111720}, // JetMid
 {1886208,163100}, // Turbine
 {1968128,140700}, // FighterLow
 {2038784,230300}, // FighterMid
 {2154496,207900}, // FighterHigh
 {2258944,78600}, // Rotor
 {2298880,26880}, // Skid
 {2313216,62280}, // RotorNear
 {2344960,161800}, // Prop
 {2426880,17280}, // Air0
 {2436096,17280}, // Air1
 {2445312,17281}, // Air2
 {2454528,17281}, // Air3
 {2463744,107520}, // Blast0
 {2518016,107520}, // Blast1
 {2572288,107520}, // Blast2
 {2626560,107520}, // Blast3
 {2680832,30080}, // Body0
 {2696192,30080}, // Body1
 {2711552,30080}, // Body2
 {2726912,30080}, // Body3
 {2742272,9920}, // Chip0
 {2747392,9920}, // Chip1
 {2752512,9920}, // Chip2
 {2757632,9920}, // Chip3
 {2762752,9920}, // Chip4
 {2767872,9920}, // Chip5
 {2772992,15681}, // Creak0
 {2781184,15681}, // Creak1
 {2789376,15681}, // Creak2
 {2797568,15680}, // Creak3
 {2805760,59520}, // CrushBrick0
 {2836480,59520}, // CrushBrick1
 {2867200,59520}, // CrushBrick2
 {2897920,59520}, // CrushBrick3
 {2928640,59520}, // CrushConcrete0
 {2959360,59520}, // CrushConcrete1
 {2990080,59520}, // CrushConcrete2
 {3020800,59520}, // CrushConcrete3
 {3051520,59520}, // CrushMetal0
 {3082240,59520}, // CrushMetal1
 {3112960,59520}, // CrushMetal2
 {3143680,59520}, // CrushMetal3
 {3174400,37760}, // Cry0
 {3193856,23040}, // Cry1
 {3206144,52160}, // Cry2
 {3232768,44800}, // Cry3
 {3255296,9920}, // Deck0
 {3260416,9920}, // Deck1
 {3265536,9920}, // Deck2
 {3270656,9920}, // Deck3
 {3275776,9920}, // Deck4
 {3280896,9920}, // Deck5
 {3286016,58560}, // Fire0
 {3315712,58561}, // Fire1
 {3345408,58560}, // Fire2
 {3375104,58561}, // Fire3
 {3404800,48960}, // Fracture0
 {3429376,48960}, // Fracture1
 {3453952,48960}, // Fracture2
 {3478528,48960}, // Fracture3
 {3503104,24000}, // Gasp0
 {3515392,11849}, // Gasp1
 {3521536,24000}, // Gasp2
 {3533824,24000}, // Gasp3
 {3546112,9920}, // Grass0
 {3551232,9920}, // Grass1
 {3556352,9920}, // Grass2
 {3561472,9920}, // Grass3
 {3566592,9920}, // Grass4
 {3571712,9920}, // Grass5
 {3576832,47360}, // Gravel0
 {3601408,47360}, // Gravel1
 {3625984,47360}, // Gravel2
 {3650560,47360}, // Gravel3
 {3675136,16000}, // Key0
 {3683328,16000}, // Key1
 {3691520,15835}, // Key2
 {3699712,16000}, // Key3
 {3707904,50240}, // Ladder0
 {3733504,50240}, // Ladder1
 {3759104,50240}, // Ladder2
 {3784704,50240}, // Ladder3
 {3810304,12160}, // Latch0
 {3816448,12161}, // Latch1
 {3822592,12160}, // Latch2
 {3828736,12161}, // Latch3
 {3834880,60480}, // Launch0
 {3865600,60480}, // Launch1
 {3896320,60480}, // Launch2
 {3927040,60480}, // Launch3
 {3957760,28160}, // Masonry0
 {3972096,28160}, // Masonry1
 {3986432,28160}, // Masonry2
 {4000768,28160}, // Masonry3
 {4015104,41600}, // Pane0
 {4036608,41600}, // Pane1
 {4058112,41600}, // Pane2
 {4079616,41600}, // Pane3
 {4101120,9920}, // Pave0
 {4106240,9920}, // Pave1
 {4111360,9920}, // Pave2
 {4116480,9920}, // Pave3
 {4121600,9920}, // Pave4
 {4126720,9920}, // Pave5
 {4131840,36800}, // Plate0
 {4151296,36800}, // Plate1
 {4170752,36800}, // Plate2
 {4190208,36800}, // Plate3
 {4209664,38720}, // Police0
 {4229120,69440}, // Police1
 {4264960,63680}, // Police2
 {4297728,69120}, // Police3
 {4332544,37440}, // Rake0
 {4352000,37440}, // Rake1
 {4371456,37440}, // Rake2
 {4390912,37440}, // Rake3
 {4410368,9920}, // Road0
 {4415488,9920}, // Road1
 {4420608,9920}, // Road2
 {4425728,9920}, // Road3
 {4430848,9920}, // Road4
 {4435968,9920}, // Road5
 {4441088,60680}, // Saw0
 {4471808,62920}, // Saw1
 {4503552,56200}, // Saw2
 {4532224,37000}, // Saw3
 {4551680,109121}, // Ship0
 {4606976,109121}, // Ship1
 {4662272,109120}, // Ship2
 {4717568,109120}, // Ship3
 {4772864,46400}, // Shot0
 {4796416,46400}, // Shot1
 {4819968,46400}, // Shot2
 {4843520,46400}, // Shot3
 {4867072,80640}, // Slab0
 {4908032,80640}, // Slab1
 {4948992,80640}, // Slab2
 {4989952,80640}, // Slab3
 {5030912,49920}, // Splash0
 {5056512,49920}, // Splash1
 {5082112,49920}, // Splash2
 {5107712,49920}, // Splash3
 {5133312,59521}, // Steam0
 {5164032,59521}, // Steam1
 {5194752,59520}, // Steam2
 {5225472,59520}, // Steam3
 {5256192,9920}, // Steel0
 {5261312,9920}, // Steel1
 {5266432,9920}, // Steel2
 {5271552,9920}, // Steel3
 {5276672,9920}, // Steel4
 {5281792,9920}, // Steel5
 {5286912,9920}, // Tile0
 {5292032,9920}, // Tile1
 {5297152,9920}, // Tile2
 {5302272,9920}, // Tile3
 {5307392,9920}, // Tile4
 {5312512,9920}, // Tile5
 {5317632,27520}, // Timber0
 {5331968,27520}, // Timber1
 {5346304,27520}, // Timber2
 {5360640,27520}, // Timber3
 {5374976,9920}, // Wet0
 {5380096,9920}, // Wet1
 {5385216,9920}, // Wet2
 {5390336,9920}, // Wet3
 {5395456,9920}, // Wet4
 {5400576,9920}, // Wet5
 {5405696,169598}, // Slip
 {5491712,169598}, // Hum
 {5577728,95998}, // Wail
 {5626880,169598}, // Breach
 {5712896,153600}, // TreadDetail
 {5790720,248000}, // CabinDetail
 {5915648,100800}, // RocketBurn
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
