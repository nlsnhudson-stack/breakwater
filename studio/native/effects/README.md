# New Map effects

The three .pcm files are original AI-generated sound effects from Sound, trimmed, faded and converted to headerless mono signed 16-bit little-endian samples at 48 kHz. They contain no speech or music. Keep their names and format when replacing them. Run native/build.ps1 to relink the executable after any change.

- blast.pcm supplies the transient and outdoor tail. The live synth adds pressure, travel time, obstruction, listener-relative direction and size variation.
- fall.pcm adds masonry texture to Slab and Afterfall. Contact energy and material select the landing. Structural release alone must never play a slab.
- glass.pcm adds the brittle attack to Pane and Glazing. The bank retains procedural chip timing and pitch variation.

Build from the native directory as build.ps1 does. hybrid.inc embeds the PCM bytes at assembly time. No extra files are needed beside the game executable.

Run the hidden desktop --map --map-sound suite with a built map. Take 6 includes the distant blast. Take 14 separates a glass break, a release and an injected masonry landing. Review the exported WAVs too. The cost recorded after each take measures only the mixer at the end of that scene.

## Studio sound bank

soundbank.ima embeds 53 mono Sound effects, including 30 trimmed footfalls, three vehicle impacts and 20 continuous layers. Loop tails are crossfaded into the start offline. The mixer varies loop entry, pitch and stereo spread and adds procedural detail.

To replace a clip, encode 32 kHz mono WAVE IMA ADPCM with 1024-byte blocks (2041 frames per block). Concatenate only the data chunks in SoundId order. Keep effects/soundbank.inc offsets in bytes and lengths in decoded frames excluding final padding. Keep the six steps in each family contiguous. Rebuild from native to relink. sound_bank.inc expands the bank once before playback.

The map sound suite includes footsteps, sirens, vehicle impacts and flight. Listen to window for a leak moving between sides, shelter for the transition indoors during rain, and coast-fire for the position of the fire against the surf.
