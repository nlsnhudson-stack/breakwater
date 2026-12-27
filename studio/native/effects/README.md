# New Map Studio sound

The standalone executable embeds effects/soundbank.ima. Build from native. No external player, plug-in or network connection is needed. The mixer expands the bank once before the device starts. It does no file I/O or decompression on the audio thread.

## Sources

See [Credits.md](Credits.md) for the 87 credited Freesound sources, including their individual licenses. Include those credits with any distributed build. The game packager copies this file to Audio-Credits.md beside the executable. The recordings include field sound, performed foley, voices and some edited composites. The car bands use extracts of the petrol, Corvette, Rover and Mercedes recordings. The jet bands use different sections of fly-bys, with the pass envelope flattened. These are approximate power bands without calibrated RPM metadata.

Earlier Sound passes supplied folded panel and rubble accents, muted officer commands, slipstream, room hum and siren layers. The older loose blast, fall and glass PCM are unused by this mixer.

The clarity pass uses six additional OpenAI Sound sources. Fifty existing variations include trimmed, pitched and filtered layers for vehicle deformation, gun reports, debris and hard-surface footsteps. Two more loops add tyre contact and aircraft airflow, with a 120 ms wrap crossfade baked into each. These changes add 202,752 packed bytes. No generation runs during play.

The New Map mixer gates chatter, calls and police commands with `npcVoices` in sound_world.inc. The rescue test sends all three inputs and checks that they stay muted. Sirens and rescue equipment remain active.

The impact pass uses six more OpenAI Sound sources. The launch, blast and three crush families have four mixes each. Ignition plays once. A separate 3.15 second exhaust loop follows the strongest audible rocket or guided missile, with a 200 ms crossfade baked in. The loop adds 51,200 packed bytes. Airframe crashes also use the slowed steel crush layer. The mixer reads two delayed, filtered copies of each explosion to spread the tail in stereo.

The recording pass revises or adds 107 entries. The New Map mixer uses recorded contact sounds for footfalls, latches, tyre landings and side scrapes. The motor, train, aircraft and bird layers no longer use a bank of oscillator tones. Filtered noise still supplies air movement and surface texture. The low explosion layer follows the recorded pressure wave. Separate families cover structural strain, sheet tearing, small glass debris and soft impacts.

## Bank layout

Mono 32 kHz WAVE IMA ADPCM, little endian. Each entry begins on a new 1024-byte block. Each block holds 2041 samples, starting with a signed predictor and an index. Offsets are in bytes. Lengths count decoded samples without final padding. The mixer owns the interpolation guard sample. Keep all numbered families contiguous and preserve the low, mid and high order of engine bands. The generated index asserts the layout at compile time.

The bank has four variants per event family, six per walking surface and continuous crossfaded loops. Some variants combine different segments of the same recording. Event players share a last-choice table by family. Impacts combine recorded attacks, bodies, filtered weight and scatter, with live material layers, propagation and room returns. A structure releasing and a floor hitting the ground remain separate events.

## Listening checks

Use the hidden desktop map sound suite in a private output directory with matching map, aircraft, moves and people assets. The sound check writes stereo 48 kHz WAV files there. Select a single take with --sound=INDEX, or use --sound-from=INDEX and --sound-to=INDEX inclusive.

- Takes 0–14 cover aircraft, street, park, explosions, rain, traffic, calls, siren and materials.
- Takes 15–22 isolate walking surfaces, vehicle crashes, flight wind, engine load, water and rail, coast and fire, cabin openings and shelter.
- Takes 23–25 cover near and distant rifle shots, a release followed by landings, and explosions in three spaces.
- Takes 26–27 inject responder and rotor signals into the same mixer. These test the sounds independently from dispatch and flight logic.
- Takes 28–29 cover a single launch, guided motor and boost, receding missile, two detonation ranges and three aircraft impacts. These use controlled mixer inputs.
- Take 30 covers door latches and hinges, charge placement, hammer swings and hits, and steel and stone scrapes.

For A/B review, copy the two full sets of sound-*.wav files into studio/cache/sound-review/before and studio/cache/sound-review/after. In Studio, open Sound in the footer. The player loops the selected pair on one clock with a short crossfade when switching. The captures stay local and do not ship in the game. Replace them after a new test run. Run Electron from studio with `--smoke --sounds-only` to verify the pairs and transport.

Listen to the exports. The logged timing samples only the mixer at the end of each take.
