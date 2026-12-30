# Lowrey FM v 1.4

A firmware for the M-VAVE FM-1 emulating the kind of sounds you might find at a thrift store if you're lucky.

In addition to the voices of a **Lowrey Teenie Genie organ** there is **a Farfisa Compact style organ,** a Critter and Guitari **pocket piano inspired synth**, a **sampled Xylophone,** an **omnichord you can play all the voices with**, some **lofi glitches**, **Yamaha PS-20** inspired sounds, and a **mellotron flute** sampled from original tapes. 

TOG organs were an early adventure in additive synthesis, you can layer the different tones on top of each other to create new sounds. Each image functions the same way the voice tabs do on an organ. 

The ENV, LFO, EDIT, GlO, ARP, SEQ, PLAY, and REC buttons correlate to the 8 images on the screen. Press them to turn voices on and off.

**Hold SAVE  or turn the preset Knob to turn the mellotron on and off** You can layer it into the other voices.
**Turn SELECT to scroll through the banks/modes. 
**Hold EDIT to get to the semi-secret hammond mode, hold home to return to standard banks

[TRY IT IN YOUR BROWSER!](https://dialadrone.github.io/Lowrey-FM-v-1.0/)

<img width="480" height="480" alt="lowrey_fm" src="https://github.com/user-attachments/assets/bcbd6094-d499-44c1-92a5-ecfe191f6822" />


Based on the Lowrey Teenie Genie Organ, Omnichord, Yamaha PS-20, Farfisa Compact, Poly5 firmware, FMEL-1 firmware, and Critter and Guitari Pocket Piano. Built with FM1 Studio (`fm1.h`), flute pulled from the amazing FMEL-1 firmware.

## New in 1.4

- A new **FARFISA** soundbank inspired by the Farfisa Compact Organ and the Combo Model F plugin.
- A new **SHAPES** bank inspired by the poly 5 firmware: download the real firmware, it rules! I wanted access to similar sounds without having to flash my fm1
- New **Effects** including Warmth, vibrato, and a sample crusher.
- a secret wannabee **Hammond Organ** bank you get to by holding edit. This puts you in an organ bank only mode where select switches between Lowrey, Farfisa, and Hammond. Hold home to go back to the general banks.
- a fun **Polyglide mode and updated ARP settings** Hold ARP to access arps and a poly glide mode where you can hold chords and glide right hand melodies. in Poly-glide you play multiple notes at the same time they are polyphonic. if you play a single note it glides like a mono synth with portamento allowing both expressive melodies and underlining chords.

## New in 1.3
- includes the ability to save 16 sequences and 16 drum patterns
- fixed some popping sounds related to memory issues in omni mode when more that 4 voices are selected
  
## The Sound Banks:

- **LOWREY, is based on a Lowrey Teenie Genie top octave generator organ, Sounds were modeled after my actual organ.
- **THRIFT and GLITCH:** Some glitchy sounds inspired by the band Broadcast, some softer sounds from the legendary Yamaha PS-20, a dial-up modem, and some other fun stuff..
- **SHAPES:** modeled after the amazing poly5 fm1 firmware
- **XYLO:** a sampled Xylophone, put it in reverse, play it with a fast stacato, turn it into a ring modulated tone, layer it all... have fun
- **POCKET:** is modeled after the early version of Critter & Guitari's Pocket Piano, it's arpegiator has been moved into an ARP window, the old WAVES bank has been condensed into pocket
- **OMNI:** an Omnichord emulator. You can play any of the banks or classic omni chord sounds
- **FARFISA:** is modeled after the mini compact combo organ and the combo model F plugin
- **RHYTHM:** an organ rhythm unit with an automatic bass: on bank A with BASS on and a beat running, the lowest octave of keys plays the bass on every kick.
- **Also:** a note sequencer, MIDI in (single or multi-channel), USB MIDI out, and USB audio, with an option to put the organ on the left channel and the drums on the right.

## OMNICHORD MODE

Get there by turning SELECT or hold **OCT- and OCT+ together**

- **F3 to E4 (lower left hand keys):** pick the chord. The left hand note played is the root note of the chord, press SEL to turn on the hold function
- **higher white keys (F4 to G5):** the strum plate. Run your finger across them.
- **higher black keys:** F#4 7th, G#4 m7, A#4 sus4, C#5 major, D#5 minor. Hold **F#5** to move the chord up an octave.
- **Voice buttons:** BANK, HARP, PIANO and CHORD, then MAJ7, DIM, AUG and ADD9.
  - **BANK** (the big letter): plays whatever voices you have on in bank A, B, C or POCKET. **ALGORITHM** picks which bank is selected.
  - **HARP:** an omnichord style harp.
  - **PIANO:** bank B's piano.
  - **CHORD:** the classic Omnichord organ chord and bass.
- **Knobs:** K1 reverb, K2 sustain, K3 chord level, K4 filter.
- Start a beat on the RHYTHM bank and the bass follows the kick, like the Omnichord's auto bass.

## Effects

Press FX repeatedly to scroll through effects. **Hold FX** to turn TAPE on or off.

## Drum sequencer

Hold SEQ on the RHYTHM bank. 16 steps, laid out on the 16 white keys, like a Volca:

- **Step mode (REC off):** SELECT picks a drum; the white keys turn its steps on and off and light up
  to show them. Steps 1, 5, 9 and 13 glow at half brightness; the playhead runs along the keys.
  Black keys play the picked drum.
- **Live mode (REC on):** the keys play the drums, recorded onto the nearest step while it runs.
- PLAY starts and stops, hold REC to clear, ALGORITHM sets the tempo, K2 the length.

## Changing modes and sound banks

SELECT knob steps through all banks except the drums. Tap the corresponding 8 button on the right side of the FM-1 to turn voices on and off.

There are also shortcuts to different banks by holding buttons down:
| Hold | Goes to |
|---|---|
| HOME | LOWREY |
| ENV | THRIFT |
| LFO | GLITCH |
| EDIT | HAMMOND |
| ARP | ARP |
| SEQ | SEQUENCER |
| OCT- and OCT+ | OMNI |
| PLAY | DRUM SEQUENCER |
| GLO | GLOBAL (MIDI and USB settings) |
| FX | TAPE on or off |


## Installing
[Try this web installer](https://dialadrone.github.io/Lowrey-FM-v-1.0/install/)

or

Copy the text of [main.c](https://github.com/dialAdrone/Lowrey-FM-v-1.0/blob/main/main.c) into [FM1 Studio](https://fm1studio.com), then COMPILE, and DOWNLOAD or INSTALL.

or

download the firmware file from the [latest release](https://github.com/dialAdrone/Lowrey-FM-v-1.0/releases/latest) and use your preferred firmware installer.


The vibes are strong with this one! Install at your own risk! I have tested this on my own FM1 and play it daily.

[AU/VST plugin and standalone version available here](https://github.com/dialAdrone/LOWREY-FM-AU-Plugin/releases/tag/v1.4)
 
## Credits and licence

- GPL-3.0 (see `LICENSE`), built with FM1 Studio by Tim Samshuijzen.
- Lowrey Organ voices are modeled off of my own 1970s Lowrey Teenie Genie Organ.
- Mellotron M400S flute tapes: recorded by Taijiguy (Bernie Kornowicz), free to use but not in
  commercial software. From his site leisureland.us (via the Wayback Machine) Sourced by AntonioAltea 
- The tape preparation and playback are from the amazing [FMEL-1](https://github.com/AntonioAltea/fmel-1) by AntonioAltea (GPL-3.0).
- The effects (reverb, tape echo and tape) are from FMEL-1 too: its hall reverb after Felucca's (Leo Kuroshita, GPL-3.0), its plate after Dattorro.
- The Pocket bank is based on the open source [Pocket Piano](https://github.com/critterandguitari/201-PocketPiano) created by Critter and Guitarri
- OMNI's harp, chord and bass are loosly based on FoMni by Charles Vestal (GPL-3.0), after Chordian (Jan125's OM-84 emulator, CC0). Chord selection is different from other chord firmwares as it is more intuitive to me to play the root notes
- I ain't no techie. The free claude account for educators did the coding, I brought the organ samples to analyze, the vibes, and the concepts. Take it, modify it, play it.
