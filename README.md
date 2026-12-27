# BOOM FM – a mini DAW on the VIBE

![BOOM FM](icon.png)

**BOOM FM by Sven Trogus (zvenson)**

BOOM FM turns the VIBE into a small studio: eight tracks, each its own instrument, a pattern sequencer with a drum grid
and a piano roll, a mixer with sends and master effects, audio tracks you record into – and it plays nicely with your DAW.
It began as "trap beats on the VIBE" and grew from there.

**Try it in the browser:** https://play.thefirmwarehub.com/?fw=boom

BOOM FM is a native firmware for [VIBE FM](https://thefirmwarehub.com/platform/): the VIBE FM Mk1, the plugin (VST3 / CLAP /
AU) and the browser run the same `.wasm`. Its controls, sequencer, mixer, effects and audio tracks are OberVave 3.9's.

## Eight tracks, one kind of sound each

| Kind | |
|---|---|
| **DRUMS** | eight synth drums (KICK SNARE CLAP CH OH RIM SNAP PERC, the closed hat chokes the open one) – or an **acoustic kit**, a **hip hop kit** and a **jazz kit** (cross stick, hat by the foot, flat ride, sizzle cymbal) from samples |
| **BASS** | a playable 808: mono, punch, click, sub, three drives, DECAY or GATE, SLIDE legato or always |
| **OBERVAVE** | the analog poly synth with its 64 sounds |
| **DX** | a DX7 voice (6 operators, 32 algorithms) under four macros and OP pages (each operator's ratio, level, envelope); loads `.syx` banks from the card. Its first 16 sounds are the former MEL kind's (4-op FM), rewritten as DX7 voices |
| **WAVETABLE** | two oscillators and a sub reading one of 8 tables (ANALOG, PULSE, VOCAL, ORGAN, SYNC, FOLD, BELL, COMB) of 8 frames each – POSITION moves through them, with its own envelope and the LFO; 8 voices |
| **STRINGS** | a string ensemble: 16' / 8' / 4' registers through a three-line chorus |
| **PIANO** | a sampled grand – **only in private builds**: its recordings are not part of this repository (they come from a digital piano whose sound belongs to its maker). Without them TYPE does not offer PIANO and a saved PIANO track stays silent |
| **E-PIANO** | an electric piano: MODEL **TINE** or **REED** (struck tines or reeds, a pickup that barks when played hard, preamp, mono or stereo tremolo) – or **CLAV**: a struck, damped string with two pickups (NECK, BRIDGE, BOTH, OUT of phase), modelled, with the felt's MUTE, the key's CLICK and an envelope filter (WAH, RESO, SPEED) |
| **CRATE** | sounds as lifted off an old record: a SOURCE (e-piano, vibes, upright piano, double bass (plucked soft or hard, bowed), muted trumpet, flute, trombone, harp), a CHORD that one key plays (a note … a 13th), taken once at a key and sped up or slowed down over the keys as an old sampler does (SAMPLED), through that sampler's converters (DUST), with the record's noise (VINYL) and its uneven turning (WOBBLE) |
| **SAMPLER** | record or load a sample, play it in tune or chop it into slices (even or on the hits), four quality steps from clean to lo-fi |
| **MIDI** | silent – the track's notes, program and four CCs go out to an external synth |
| **AUDIO** | takes per pattern from IN 1 / IN 2 – or up to 16 inputs of an interface, armed and recorded at once (multitrack) |

## Sequencer, mixer, effects

- 64 patterns, 8 tracks, up to 256 steps a track, its own length, meter, swing and quantise; tracks start and stop on the bar.
- **Icons** – each kind of sound has a small picture: in TRACKS before the sound's name and, for the chosen track, in the header of every page.
- **BEAT** (a DRUMS track; SEQ once more from STEPS) – the beat creator: STYLE (16, from TRAP and DRILL over HOUSE, DNB and AFRO to JAZZ and BOSSA), VARI (16 takes), MIX (the plain groove … ghost notes, rolls, a fill) and BARS (1 to 16) write a groove into the track as ordinary drum notes, for whatever kit is on it.
  SEQ once more (or the tab tapped again): HATS, the hats as a page of their own: HATS (AUTO – the style's – or one of 17: 8THS, 16THS, OFFBEAT, TECHNO,
  SKIPPY, GALLOP, SHAKER, FUNK, TRAP, DRILL, POLY, BOSSA, RIDE, JAZZ RIDE, NONE …), H-VARI, ROLLS (hat runs, for any hats)
  and SWING – a boom bap groove with trap hats, a house kick under a bossa shaker. ENTER rolls the dice (on HATS: only
  the hats); the style HATS ONLY writes nothing but hats, for a second drums track.
- **Drum grid** – a row for each drum, velocity and rolls per hit; encoder A picks the step, encoder B the drum; A pushed sets it,
  B pushed clears it, DATA's push does both (also in BEAT). F5 is UNDO, SHIFT + F5 REDO. The beat creator's values are
  saved with the pattern. **Piano roll** – 12 pitch rows, FOLD shows only the notes in use.
- **PATTERNS**: SLOT, MOVE (the pattern changes places with its neighbour – steps, sounds, mixer, audio tracks and name go
  along), ENTER goes there, encoder A pushed copies this pattern there, B pushed clears the slot (asked twice) – the pattern that is open goes blank altogether: every track its factory sound, mixer, EQ, sends, effects and MASTER as on a first start, the tempo stays. REC held / SHIFT + REC (the track cleared) does the same for the chosen track alone: steps, its factory sound, its mixer strip and EQ.
- **Knobs recorded**: REC on while the sequencer plays – every turn is written onto the steps: the sound's knobs, and (0.60) the MIXER (LEVEL, PAN, the sends, EQ), the effects, DRIVE, MASTER and MASTER FX (not REPEAT, mute / solo, the tempo). Eight knobs a track. Clearing a track clears what was recorded on it. A pattern is called what it was saved or loaded as – the name stands in
  the header in place of P1.
- **MIDI in**: a dot beside the level meters lights for a moment with every note, controller or bend that comes in.
- **STEPS**: a strip shows the whole track above the bar being edited; DATA moves the cursor, a push sets or clears the step.
- **TRACK**: every track as a time line – notes where they play, how high and how long, the beats and bars behind them;
  an audio track's wave on the same grid.
- **TIME**: a track without bars – record notes or audio freely, REC closes the loop, START / END snap onto the beats.
- **Sustain pedal** (the VIBE's PEDAL jack or MIDI CC 64): holds the notes of the track it plays – REC records it as its own
  events beside the notes, where it went down and up, never quantised; a take's first pedal replaces the track's old one;
  a MIDI track sends it on as CC 64. Clearing a track clears its pedal.
- Mixer EQ per track (LOW / MID / HIGH). SAMPLER: TRIM cuts away what lies outside START–END, NORMALIZE, a recording threshold.
- Mixer rows LEVEL · FX · PAN · EQ · DLY · REVERB · CHORUS · DRIVE · MASTER · SPEC (the spectrum of the sum, MASTER's knobs). Delay ANALOG / DIGITAL / TAPE, reverb HALL / ROOM / PLATE,
  drive OVERDRIVE / DIST / FUZZ / CRUSH or a **tube amp** as an insert on any track.
- Master FX on the sum: FILTER (low-pass / high-pass), CRUSH, DUB (a self-oscillating tape echo on one knob), REPEAT.
- Play without a keyboard: SHIFT + K1–K6 play the scale (or its chords); the pads play notes and drums.
- F6 → SCALE: KEY, SCALE, **CHORD** (every note a chord: the scale's triad or seventh, major, minor, sus4, power – not on a kit or the sampler's slices) and **TUNING** (just, Pythagorean, meantone, Werckmeister III, Rast, 19/24/31-EDO – every pitched kind, the sequencer too); ENTER: what pads 9–16 play.

## In the DAW

In the VIBE FM plugin each track gets its own MIDI channel (1–8) and seven tracks their own stereo outputs. Every sound,
mixer and master parameter can be automated, MIDI channel 16 switches patterns, a track can play the DAW's notes instead of
its steps, and F4 SAVE → MIDI exports a pattern as a MIDI file. Projects are versioned: a newer BOOM FM opens an older one.

**Sounds:** every kind has **128 program slots** (encoder B steps through them and stops at 1 and 128): its factory sounds
first – DRUMS 32, BASS 24, OBERVAVE 72, DX 48, WAVETABLE 24, STRINGS 20, E-PIANO 25 (with the CLAVs), CRATE 19, SAMPLER 8,
MIDI 16 – then INIT slots ("WT INIT 25"). SHIFT + F6 (STORE) stores the track's sound in any slot of its kind (DATA picks it); while "SAVE
HERE?" shows, ENTER gives that slot its factory sound back. A **MIDI program change 0–127 selects slot 1–128 of the
track's kind**. Older projects and stored sounds are carried over: each stored sound into its kind's bank at the place it had.

## Controls

`cheatsheet.html` lists every key and page. HOME on the device shows what every control does right now.

## Build

Built with the [VIBE FM SDK](https://github.com/Vibe-FM-SDK/vibe-fm-sdk). Put this repository at `firmware/boom/` in the SDK, then:

```
tools/build.sh boom                      # build/boom.wasm (+ boom.vibe.aot for the device)
node tools/vibe-check.mjs build/boom.wasm
tools/deploy-device.sh boom              # onto a VIBE
```

Files: `main.c` events and the device glue · `bm_engine.h` the voices of every kind · `bm_params.h` / `bm_patches.h` the
parameters and factory sounds · `bm_sampler.h` the sampler's pages · `bm_save.h` the versioned file format ·
`o3_*.h` / `obv_*.h` OberVave 3's frame: panel, sequencer, mixer, effects, audio tracks, files · `dx7_core.h` the DX7 engine.

## License

GPL-3.0 with an additional attribution term (section 7(b)) – see `COPYRIGHT` and `LICENSE`.
Copyright 2026 Sven Trogus (zvenson). If you use BOOM FM or any part of it, keep the credit
**"BOOM FM by Sven Trogus (zvenson)"** in the sources and name it in your README or documentation.

Third-party parts (see `NOTICE`): the DX7 engine is a port of Dexed's msfa (Copyright 2012 Google Inc., 2016–2025
Pascal Gauthier, Apache-2.0, `LICENSE-APACHE-2.0`); the acoustic, hip hop and jazz kits are made from Virtuosity Drums by
Versilian Studios (CC0-1.0); the recorded PIANO is not included (see `NOTICE`). The name BOOM FM and the logo are not part of the license; VIBE FM is a trademark of Sven Trogus.
