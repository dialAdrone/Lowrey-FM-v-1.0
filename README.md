# Lowrey FM

A firmware for the M-VAVE FM-1 that turns it into a 70s home organ, built with FM1 Studio (`fm1.h`).

## What it does

- **Bank A, LOWREY:** flute, harpsichord, horn, reed, strings, vox, vibes and bass, stacked like organ
  stops, plus a Mellotron flute layer.
- **Bank B and Bank C:** more organ and character voices, including PIANO (a soft analog electric
  piano in the style of the late-70s electronic pianos) and M.BOX (a vibraphone with motor tremolo).
- **WAVES:** a wavetable synth: PWM (a pulse whose width sweeps), LUSH (three detuned saws), RING (ring
  modulation), BELL (two-operator FM), GROWL and FOLDS (wavefolders), PLUCK (a plucked string) and 5TH+OCT.
- **POCKET:** after Critter & Guitari's Pocket Piano, with seven modes including its two-octave
  arpeggiator and octave cascade.
- **OMNI:** an Omnichord played like an organ, with FoMni's harp, chord and bass sounds. The low
  keys pick the chord, the upper white keys are the strum plate, and the upper black keys pick the
  chord type.
- **RHYTHM:** an organ rhythm unit with eight built-in beats (two can play at once), a drum sequencer,
  and an automatic bass: on bank A with BASS on and a beat running, the lowest octave of keys plays
  the bass on every kick, with only the mellow voices (no harpsichord or strings) held under it.
  The drums' volume and tone are remembered.
- **Also:** a note sequencer, MIDI in (single or multi-channel) and MIDI out, and USB audio, with an
  option to put the organ on the left channel and the drums on the right.

## Effects

Press FX for REVERB, again for ECHO, again for TAPE (and once more to go back). Each page shows what
the effect does and its four knobs, K1 to K4 left to right:

- **REVERB:** MIX, SIZE (the tail, in seconds), TONE, TYPE (HALL or PLATE)
- **ECHO:** a tape echo: MIX, TIME (60 ms to 1 s), REPEATS, TONE
- **TAPE:** some warmth, after FMEL-1's tape: DRIVE, WOW, FLUTTER, HISS. It starts off; **hold FX** to
  switch it on (as you last had it, or at FMEL-1-like settings the first time) or off. FX glows while it's on.

## POCKET knobs

Laid out like the other banks: K1 reverb, K2 the mode's first control (speed), K3 volume, K4 the
mode's second control (gate). The octave buttons tune. The eighth voice button is the Pocket Piano's
BUTTON (waveform, or octave jump).

## OMNI

Get there with SELECT (after POCKET), or hold **OCT- and OCT+ together** (again to go back to bank A).

- **F3 to E4:** the chord's root. Chord and bass sound while you hold it (or stay, with HOLD; the strum plate always rings out on its own).
- **Upper white keys (F4 to G5):** the strum plate, nine strings on the chord's notes, low to high, an octave above the chord.
- **Upper black keys:** F#4 7th, G#4 m7, A#4 sus4, C#5 major, D#5 minor (tap, and it stays).
  Hold **F#5** for the chord an octave up (the strum plate stays where it is).
- **Voice buttons:** BANK, HARP, PIANO and CHORD, then MAJ7, DIM, AUG and ADD9. Each of the first
  three plays both the strum plate and the held chord, in its own sound:
  - **BANK** (its picture is a big letter): bank A, B or C's voices, whichever are selected in that
    bank, or POCKET's waveform (P; no arpeggiators). **ALGORITHM** picks which. Off to start.
  - **HARP:** FoMni's harp, with its shimmer; the chord plucked. On to start.
  - **PIANO:** bank B's piano.
  - **CHORD:** the classic Omnichord organ chord, and the bass. On to start.
- **Knobs:** K1 reverb, K2 sustain (how long the strings and piano ring), K3 (CHD) the chord's level, every voice's, K4 filter (open at the start; closing it darkens everything,
  piano included). The
  octave buttons move the chord and strings.
- With a beat going (hold PLAY for the RHYTHM bank, then back), the bass plays on the kicks,
  root then fifth, as the Omnichord's auto bass.

## Drum sequencer

Hold SEQ on the RHYTHM bank. 16 steps, laid out on the 16 white keys, like a Volca:

- **Step mode (REC off):** SELECT picks a drum; the white keys turn its steps on and off and light up
  to show them. Steps 1, 5, 9 and 13 glow at half brightness; the playhead runs along the keys.
  Black keys play the picked drum.
- **Live mode (REC on):** the keys play the drums, recorded onto the nearest step while it runs.
- PLAY starts and stops, hold REC to clear, ALGORITHM sets the tempo, K2 the length.

## Getting around

| Hold | Goes to |
|---|---|
| HOME | Bank A |
| ENV | Bank B |
| LFO | Bank C |
| ARP | WAVES |
| SCL | POCKET |
| OCT- and OCT+ | OMNI |
| PLAY | RHYTHM |
| GLO | GLOBAL (MIDI and USB settings) |
| FX | TAPE on or off |

SELECT steps through the banks. Tap a voice button to switch it on or off.

## Build

Open `main.c` in [FM1 Studio](https://fm1studio.com), then COMPILE, and DOWNLOAD or INSTALL.
Everything is synthesized in code except the Mellotron flute layer on bank A.

## Credits and licence

- GPL-3.0 (see `LICENSE`), built with FM1 Studio by Tim Samshuijzen.
- Mellotron M400S flute tapes: recorded by Taijiguy (Bernie Kornowicz), free to use but not in
  commercial software. Because of them, this firmware may be shared but not sold.
- The tape preparation and playback follow FMEL-1 by AntonioAltea (GPL-3.0).
- The effects (FX: REVERB, ECHO, TAPE) come from FMEL-1 by AntonioAltea (GPL-3.0): its HALL after
  Felucca's (Leo Kuroshita, GPL-3.0), its PLATE after Dattorro, its tape echo and its tape.
- OMNI's sound is FoMni's by Charles Vestal (GPL-3.0): its harp, chord and bass, after Chordian
  (Jan125's OM-84 emulator, CC0), whose single-cycle waves it uses.
