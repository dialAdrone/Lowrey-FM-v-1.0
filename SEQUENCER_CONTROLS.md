# Sequencer controls

Lowrey FM has two sequencers, each with **16 patterns** that save themselves:

- **The note sequencer:** up to 32 steps, up to 4 notes per step, and every note can have its own length. It works on every bank, OMNI included.
- **The drum sequencer:** 16 steps of the twelve drums, on the RHYTHM bank, laid out like a Volca.

# Note sequencer

## Getting there

- **Hold SEQ** on any bank to open the sequencer screen.
- **Hold SEQ** again, or **tap HOME**, to go back. The pattern keeps playing.

## Transport

| Control | What it does |
|---|---|
| **PLAY** | Start or stop. |
| **REC** | Recording on or off. Stopped, that's step recording; while playing, it's live recording. |
| **Hold REC** | Clear the whole pattern (only the one you're on). |

## Knobs

| Knob | What it sets |
|---|---|
| **K1** | Tempo (BPM), shared by every pattern and the drums. |
| **K2** | Length: 1 to 32 steps. |
| **K3** | Gate: how long notes play when they have no length of their own. |
| **K4** | Swing. |
| **PRESETS** | Which pattern, 1 to 16 (see Patterns below). |

## Patterns

- **Turn PRESETS** on the sequencer screen to pick pattern 1 to 16. The screen shows **PATTERN 01** under the title.
- **Stopped:** the new pattern comes in straight away.
- **Playing:** the next pattern waits its turn (the screen shows **PATTERN 01 > 02**) and comes in at the top of the current pattern, so it stays in time. Turn PRESETS back to the pattern that's playing to cancel.
- **Each pattern keeps its own** notes, note lengths, length (K2), gate (K3) and swing (K4). Tempo is shared.
- Everywhere else, PRESETS still brings the mellotron flute in and out.

## Step recording (REC on, stopped)

| Control | What it does |
|---|---|
| **Play a note or chord** | It goes into the step at the cursor (up to 4 notes) and the cursor moves on. |
| **SELECT** | Move the cursor. |
| **Hold a key and turn SELECT** | Stretch just that note to the step you turn to. Let go and the cursor jumps past it. Hold several keys to stretch them together. |
| **Hold keys and tap EDIT** | Only the held notes carry on, one more step per tap. |
| **Tap EDIT** (nothing held) | Tie: the last step's notes carry on through the next step. |
| **Press a note that's already in the step** | Takes just that note out. The cursor stays put. |
| **Play a new chord on a filled step** | Replaces what was there. |

## Live recording (REC on, playing)

- Play along: notes land on the nearest step and keep the length you held them.
- Each pass adds on top of the last (overdub).

## Erasing

| Control | When stopped | When playing |
|---|---|---|
| **Hold EDIT** | Clears the step under the cursor. | Clears each step the playhead reaches while you hold it. |
| **Hold EDIT and press a key** | Erases that note from the whole pattern. | Erases that note from each step the playhead reaches while you hold it. |

## On screen

- Each step shows its notes like a tiny piano roll: higher notes sit higher up, and a chord's notes sit side by side.
- A long note is drawn as a line across the steps it covers.
- Gold marks the playhead; red marks the cursor.
- The bottom of the screen shows the main controls.

## In OMNI

- The sequencer records chord keys, chord types and strum strings, from the FM-1 or a MIDI keyboard, and plays them back the way you played them, whatever the octave.
- A long chord key holds the chord for its whole length.
- A long strum key keeps a mellotron note ringing.

# Drum sequencer

## Getting there

- **Hold PLAY** to go to the RHYTHM bank, then **hold SEQ** to open the drum sequencer.

## Controls

| Control | What it does |
|---|---|
| **PLAY** | Start or stop. |
| **REC** | Off: step mode. On: live mode. |
| **Hold REC** | Clear the whole pattern (only the one you're on). |
| **SELECT** | Pick a drum (step mode). |
| **White keys** (step mode) | The 16 steps: each key turns the picked drum on or off on its step. Steps 1, 5, 9 and 13 glow at half brightness; the playhead runs along the keys. |
| **Black keys** (step mode) | Play the picked drum. |
| **Keys** (live mode) | Play the drums. While it runs, each hit lands on the nearest step. |
| **ALGORITHM** | Tempo (shared). |
| **K2** | Length. |
| **PRESETS** | Which drum pattern, 1 to 16. |

## Patterns

- The drum sequencer has **its own 16 patterns**, separate from the note sequencer's, so one beat can sit under several note patterns, or the other way round.
- They switch the same way: straight away when stopped, or at the top of the pattern while playing (the screen shows the queued one).

## Erasing

| Control | What it does |
|---|---|
| **Hold EDIT and press a drum's key**, stopped | Erases that drum from the whole pattern. |
| **Hold EDIT and press a drum's key**, playing | Erases that drum from each step the playhead reaches while you hold it. |
| **Hold EDIT and press a white key** (step mode) | Clears that step: every drum on it. |
| **Hold EDIT alone**, playing | Clears each step the playhead reaches while you hold it. |
| **Tap a lit white key** (step mode) | Takes the picked drum off that step. |

In step mode a drum's key is its black key, or the picked drum (SELECT). In live mode any key plays its drum.

# Saving

- **Everything saves on its own:** all 16 note patterns (notes, lengths, length, gate and swing), all 16 drum patterns, and which pattern of each was on. They're all still there after you turn the FM-1 off.
- **When it saves:** about 1.5 seconds after your last change, during a quiet moment: no notes sounding, and the sequencers and beats stopped for at least a second. Writing to the FM-1's memory silences it for a moment, so it never saves while music is playing.
- **What it saves:** only what changed. Your settings, note patterns 1–8, note patterns 9–16 and the drum patterns each have their own storage, so a change to one doesn't rewrite the others.
- **Tip:** after recording, stop the sequencer and wait a couple of seconds before you turn the FM-1 off. Changes made while it's still playing save at the next quiet moment.
- **Older versions:** a pattern saved by an older version of Lowrey FM becomes pattern 1, and its notes follow the gate (K3).

# Good to know

- On the sequencer screens, EDIT edits the pattern instead of switching a voice on or off, and PRESETS picks the pattern instead of controlling the flute.
- Patterns are only lists of notes: having all 32 full doesn't use any extra polyphony or processing. Only the pattern that's playing makes sound.
