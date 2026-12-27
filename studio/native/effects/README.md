# New Map Studio sound

The standalone executable embeds effects/soundbank.ima. Build from native. No external player, plug-in or network connection is needed. The mixer expands the bank once before the device starts. It does no file I/O or decompression on the audio thread.

## Sources

See [Credits.md](Credits.md) for the 78 Freesound sources, including their individual licenses. Include those credits with any distributed build. The packaging change falls outside the audio files. The recordings include field sound, performed foley, voices and some edited composites. The car bands use extracts of the petrol, Corvette, Rover and Mercedes recordings. The jet bands use different sections of fly-bys, with the pass envelope flattened. These are approximate power bands without calibrated RPM metadata.

Sound generated four additional sources for this pass. They supply accents for folded panels and rubble, the ladder mechanism and four officer commands. The slipstream, room hum, wail and air leak retain previous generated layers. The older loose blast, fall and glass PCM are unused by this mixer.

## Bank layout

Mono 32 kHz WAVE IMA ADPCM, little endian. Each entry begins on a new 1024-byte block. Each block holds 2041 samples, starting with a signed predictor and an index. Offsets are in bytes. Lengths count decoded samples without final padding. The mixer owns the interpolation guard sample. Keep all numbered families contiguous and preserve the low, mid and high order of engine bands. The generated index asserts the layout at compile time.

The bank has four variants per event family, six per walking surface and continuous crossfaded loops. Some variants combine different segments of the same recording. Event players share a last-choice table by family. Impacts combine recorded attacks, bodies, filtered weight and scatter, with live material layers, propagation and room returns. A structure releasing and a floor hitting the ground remain separate events.

## Listening checks

Use the hidden desktop map sound suite in a private output directory with matching map, aircraft, moves and people assets. The sound check writes stereo 48 kHz WAV files there. Select a single take with --sound=INDEX, or use --sound-from=INDEX and --sound-to=INDEX inclusive.

- Takes 0–14 cover aircraft, street, park, explosions, rain, traffic, calls, siren and materials.
- Takes 15–22 isolate walking surfaces, vehicle crashes, flight wind, engine load, water and rail, coast and fire, cabin openings and shelter.
- Takes 23–25 cover near and distant rifle shots, a release followed by landings, and explosions in three spaces.
- Takes 26–27 inject responder and rotor signals into the same mixer. These test the sounds independently from dispatch and flight logic.

Listen to the exports. The logged timing samples only the mixer at the end of each take.
