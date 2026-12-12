# Clamshell Beats — User Manual

A touch-first sampler and synth groovebox for the AYN Thor dual-screen handheld. Chop it, put it on 16 pads, play it in, swing it. The big picture lives on the top screen, your hands on the bottom.

This manual covers the alpha builds. It is written to be read on a phone or printed, and it is rebuilt from `docs/MANUAL.md` with `tools/build-manual.py`, so it can grow with the app.

## 1. The two screens

The **top screen** (the wide 6" panel) shows what you're working on: the sampler, the synth, the drums, the steps, the mixer or the visuals. Pick one with the **screen keys** down its left, grouped by job: SAMPLE · SYNTH · DRUMS (make sounds), STEPS · SONG (arrange), MIXER · DUCK (mix) and VISUAL. Each key shows its icon, its name and three small **identity dots** in its instrument's colour (fire for drums, ice for the synth, aurora for the sampler, neon for the mix screens). A key glows in that colour while its instrument is sounding, and red while it records.

The **bottom screen** (the near-square panel) is the **Touch Deck** under your thumbs: PADS · KEYS · DRUMS · STEP · FX. Each tab carries the same icon and identity dots as its screen key. Switching the deck to PADS or KEYS also switches the top screen to the sampler or synth, and the screen keys do the same the other way. Along its bottom edge a **status line** names the track the deck plays (with its identity dots) and what's selected on it: the sample, pad and play mode on PADS, the key and octave on KEYS, the kit on DRUMS. On the right are the bar and beat, with four beat lights (the playing beat lights white). While the NAV cursor is on the bottom screen, its own status line takes that spot.

Across the top runs the **top bar**, laid out like a DAW's: **BPM** (drag sideways, a tenth at a time; double-tap rounds it) and **KEY** (tap for the key sheet) on the left; **PLAY / STOP** (it lights white while playing), the bar.beat and the bar's 16 steps in the middle; the master level, **settings** and **?** (help; hold it for the tour) on the right. Hold the level meter for diagnostics.

![The sampler on the top screen, the pads on the bottom](img/sampler.jpg)

## 2. Playing with the buttons

Everything can be driven from the Thor's buttons as well as by touch. The app opens in **NAV**: the D-pad walks the controls on both screens like a console menu, and a status line says what the cursor is on and what each button does there. **SELECT + A** switches to **PLAY**, where the buttons play the instrument instead. **Hold SELECT** to see the whole button map on screen.

| NAV | |
|---|---|
| D-pad · left stick | move to the nearest control that way (off the edge: the other screen) |
| A | press · hold for pads, keys and hold-buttons · held 0.5 s = long-press |
| A on a knob or fader | grab it: ◀ ▶ fine, ▲ ▼ coarse, X back to default, A or B let go |
| A on a grid | enter it (pads, keys, step grids, FX tiles): D-pad walks the cells, A plays / toggles, B steps out |
| L1 tap · R1 | top / bottom screen |
| L1 hold | note repeat while you play pads or keys with A |
| L2 · R2 | previous / next top view |
| X · Y | previous / next bottom deck |
| START | play / stop |
| B | let go · step out · close the sheet · leave NAV |

**SELECT is Shift** in every view: ◀ ▶ top view, ▲ ▼ bottom deck, L1 / R1 previous / next track, L2 / R2 tempo −1 / +1, A NAV ↔ PLAY, B undo, X tap tempo, Y metronome, START play from bar 1. Tap SELECT on its own to arm **REC**.

## 3. The sampler

### Loading a sample

Tap **FOLDER** once to give the app your samples folder; after that the library on the left lists everything in it. Tap a file to load it onto the current sampler track. WAV (8/16/24/32-bit and float), AIFF / AIFF-C, MP3, FLAC, OGG and M4A all load. Files that start with "._" (Mac leftovers) are hidden.

While a file loads, a **loading card** shows its name, size and the track it's going to, a progress bar through the steps (open → decode → key & tempo → chop), the time so far and an estimate, and **CANCEL**. Long files load their **first 10 minutes**; the app says so when it does. Decoding runs as fast as the phone's decoder allows, and key and tempo detection on long songs listens to excerpts, so a whole album side is ready in seconds.

The sample's **key and BPM** are detected and shown next to the project's. **KEY MATCH** moves the sample into the project's key by the smallest step. **STRETCH** changes its tempo with the pitch kept: SYNC to the project tempo, HALF-TIME, DOUBLE-TIME, or FIT to 1, 2, 4 or 8 bars (good for field recordings with no clean tempo). **USE SAMPLE KEY+BPM** does the opposite: the project takes the sample's key and tempo. Stretching always renders from the original, so the quality never degrades.

### PHOSPHOR: one layer at a time

In PHOSPHOR the SAMPLE screen keeps the sample, its key and tempo and the waveform in view, and puts the controls under three tabs: **CHOP** (bars, the chop pattern, how it's cut), **PAD n** (the selected pad's pitch, WARP, NORMALIZE, PAD EDIT, play mode) and **KEY · TEMPO** (KEY MATCH, STRETCH, USE SAMPLE KEY+BPM). STEMS sits beside the sample.

### Sampling from a turntable, synth or phone (LINE IN)

Plug a class-compliant USB audio interface into the USB-C port, or a cable into the headset jack, and choose it in **SETTINGS → AUDIO → INPUT**. **MIC** then records from it: in stereo when the interface has two channels, and without the phone-call processing the built-in mic uses (no automatic gain, no noise suppression), so levels and dynamics stay as they are. Set the level on the source or the interface; **GAIN** in the recorder adds up to +24 dB if it's quiet. The headset jack takes a mono microphone-level signal, so a line or phone output wants a TRRS adapter and the source turned down.

### Stems

**STEMS** (next to USE SAMPLE KEY+BPM) splits the track's sample into **drums, bass, other and vocals**, on the Thor itself: nothing is uploaded. Tap **SPLIT WHOLE SAMPLE**, or **SPLIT PAD n SLICE** to separate only the selected pad's slice (much quicker on a long song; the stems stay the sample's full length so the chops still line up, and outside the slice all the audio stays in OTHER). **NEW SPLIT** starts again on the original. Then a progress bar shows how far it's got and about how long is left. It takes a while (the separation model is big), so you can close the sheet and keep playing; the STEMS button shows the percentage. The four stems are saved as WAVs in Music/Clamshell Beats/Stems/<project>/, at the sample's own length and rate, and they always add back up to exactly the original.

Then, with your chops, pad settings, KEY MATCH and STRETCH kept as they are:

- **USE** a stem: the track plays just that one. Drums alone to chop a break, the vocal alone for an acapella.
- **MIX:** set each stem's **LEVEL** (drag; double-tap resets), with **M** to mute and **S** to solo, then **APPLY MIX** to hear that balance. Turn the vocal off for an instrumental, or pull the bass down to put your own under it.
- **TO TRACKS:** every stem you can hear gets its own sampler track (named DRUMS, BASS…), with the same chops, playing the same notes in every pattern, at the level you set. The track you split is muted, so the beat sounds the same until you start changing it. Stems that don't fit in the 8 tracks are skipped, and the app says which.
- **ORIGINAL:** back to the sample you split.

The key and tempo stay those of the original sample, since a drum stem on its own has no key.

### The waveform

![The waveform with its slices and the pattern lane](img/wave.jpg)

The waveform is drawn in **slices**, each in its pad's colour: the solid body is the loudness you hear (RMS), the thin outline the peaks. Red ticks along the top mark clipping. Underneath runs a **time ruler**; when the sample has a tempo, faint **beat and bar lines** with bar numbers sit behind it. The top-right readout gives the length, sample rate, mono or stereo and the peak level; the bottom-left one gives the selected pad's start → end and length. While something plays, the playhead shows its time.

Tap a slice to hear it and select its pad. Drag a marker to move it.

**Zoom in for precise chops:** pinch with two fingers to zoom around the spot between them, and slide them to move along. Zoomed in, one finger drags a marker (down to the sample) or scrolls the view. A strip at the bottom shows where you are in the whole sample. The ruler counts down to milliseconds. **Double-tap**, or press **FIT** (it shows how far in you are), to see the whole sample again.

### Chopping

**Pitch:** the **PAD n | ALL** switch picks what **PITCH − / +** moves: the selected pad, or every pad on the track at once (**ALL**, a transpose on top of each pad's own pitch). While a transpose is set, the switch reads "ALL +2". It works turntable-style (higher = faster) except on WARP pads, which keep their length. **Y** on the controller resets whichever one is selected.

Loading a sample chops it at its transients onto **16 pads** (pad 1 bottom-left, like an MPC). Re-chop with **AUTO** (DETECT sets how sensitive), **÷4 / ÷8 / ÷16** equal slices, **RANDOM** (16 slices cut at random places, on the hits where it can; every tap is a new flip), or **TAP-CHOP** (the sample plays; tap pads where you want the cuts). **NORMALIZE** brings every chop to the same loudness (tap again to undo).

### Playing the pads

Pads fire on touch-down, and how hard you hit is where you hit: the top of a pad is loud, the bottom soft. Each pad shows its number, its slice's waveform, how it plays (→ one shot, ▮ note on, ↻ loop), its mute group (G1…G16) if it has one, its pitch and the slice's length.

**One at a time (the default):** playing a pad silences whatever the track's other pads were playing, like a classic chopped-loop sampler, so chops never pile up. To let pads layer, turn **1 AT A TIME** off in **PAD EDIT → MUTE**. It's a track setting, saved with the project. Mute groups and mute targets still apply when it's off. **▶** (hold) previews the whole sample. **■ STOP** lights up whenever anything on the sampler is sounding and cuts it all, one-shots and loops included (R3 on the controller in PLAY mode).

**Note repeat:** tap **RPT** on the deck to latch it on (tap again: off), or hold it; then hold a pad to retrigger it on the grid you pick (1/8 … 1/32T, swing-aware). On the controller, hold **L1** while you play.

**16 LEVELS** spreads one pad across all 16: by VELOCITY, TUNE (−8 … +7 semitones) or DECAY. Note repeat works there too.

### Writing a beat from your chops

![The pattern lane](img/pattern.jpg)

Right under the waveform is the sampler track's **pattern**: one cell per 1/16 step, each showing the pad that plays there (in its colour, with its number; the selected pad's hits are outlined).

**Length and bars:** the strip above the lane sets how long the pattern is. Use **÷2 / − / + / ×2**, anything from 8 steps to **64 bars**. The lane shows 4 bars at a time. For longer patterns, **◀ ▶** or a tap on the bar strip turns the page (lit bars have notes, and the playhead's bar is marked). **FOLLOW** turns the pages with the playhead.

- **Tap a step** to put the selected pad there (you hear it). Tap again to take it off. Select another pad and keep tapping to build the beat.
- **Long-press a step** to clear everything on it.
- **SEQ CHOPS** writes the chops in their original order and timing (by the sample's tempo, its FIT bars or half / double time, up to 4 bars), so the loop plays back as pad hits. Rearrange from there.
- **●** records what you play on the pads, live, in time.
- **✕** empties the pattern (↶ undo brings it back).
- **SWING** on the right swings it (drag; double-tap for straight).

The **STEPS** view on the top screen and the **STEP** deck on the bottom edit the same pattern in more detail (velocity, probability, ratchets, conditions, locks).

### PAD EDIT

![PAD EDIT](img/padedit.jpg)

**PAD EDIT** (the button beside the play mode, or L3) opens the selected pad's settings, styled like a hardware sampler's backlit screen with soft keys F1 – F6 under it. **◀ PAD ▶** in the title steps through the pads, and hitting a pad selects it. On every field, tap the left half for less and the right half for more, drag sideways to sweep, double-tap to reset, or use NAV (A grabs, ◀ ▶ fine, ▲ ▼ coarse, X resets).

| Page | Settings | Picture |
|---|---|---|
| F1 PARAMS | tune, fine, level, pan, reverse, warp | the slice as it plays, the pan marker |
| F2 AMP | attack, decay (HOLD or a fade after the hit), release, velocity → level | the envelope |
| F3 FILTER | low-pass cutoff (OFF = untouched), resonance | the response curve |
| F4 MUTE | 1 AT A TIME (the whole track), mute group, mute target 1 and 2 | the 16 pads: tap one to make it a target (all hatched while 1 AT A TIME is on) |
| F5 PLAY | one shot · note on · loop, voice overlap mono · poly | how a second hit behaves |

A **mute group** makes pads cut each other off, like an open and a closed hi-hat: put both in group 1 and the closed hat chokes the open one. A **mute target** is a pad this one cuts when it plays. **ONE SHOT** plays the whole slice however short the tap; **NOTE ON** plays while held and fades over the release; **LOOP** loops while held. **MONO** pads cut their last hit when retriggered; **POLY** hits overlap. **WARP** keeps a pitched pad's length and timing instead of speeding it up like a turntable. Everything is saved with the project.

## 4. The field recorder

**MIC** opens the recorder: a live waveform, a clip warning and a clock. Stop to review: **▶ PLAY** the take, **DISCARD**, **REDO**, or **KEEP → PADS**, which lays it on a sampler track (the current one, or the next free one) already chopped. Takes are saved to *Music/Clamshell Beats/Field Recordings*.

### Resample

**RESAMPLE** bounces part of your beat onto a sampler track's 16 pads, so you can chop it and flip it: build a loop, bounce it, then rearrange the slices into something new. Open it from **RESAMPLE** under the sample library, beside MASTER in the MIXER, or from a track's **⋯** menu (which picks that track).

- **FROM:** **MIX** (everything, as you hear it right now, with the master FX) or one track on its own (heard even if it's muted).
- **LENGTH:** this pattern once (**LOOP**), **×2** or **×4**, or the whole **SONG**.
- **ONTO:** a **NEW TRACK** (a sampler track called RESAMPLE), or one of your sampler tracks, whose sample is replaced. Picking the track you're bouncing resamples it **in place**.
- **MUTE WHAT I BOUNCED** (on by default) mutes the source afterwards, so the chops don't double the original.

It renders faster than real time, like EXPORT, and lands cut into **16 equal slices**, so every slice sits on the grid. A pattern bounce also arrives **playing its slices in order**, so the beat sounds the same until you start moving pads around. KEY LOCK leaves a resample alone, because it's already in the project's key. The WAV is kept in *Music/Clamshell Beats/Resamples/<project>*, and UNDO takes back the new track's pattern.

## 5. The synth

![The synth with the cat](img/synth.jpg)

A 16-voice, two-oscillator morphing synth (sine → triangle → saw → square), a resonant low-pass filter with its own envelope, amp envelope, an LFO, pitch envelope (the 808 boom), glide, mono legato, drive and noise. Eight pages: **OSC · FILTER · AMP · F·ENV · LFO · PITCH · VOICE · WIDE**, four colour-capped encoders each, and the colour of every encoder is the colour of the thing it moves on screen. Swipe the screen sideways to change page. Double-tap an encoder to reset it.

**Presets:** 38 factory sounds in seven families (808, BASS, LEAD, KEYS, PLUCK, PAD, WEIRD). Tap the name to browse, ◀ ▶ to step, **DICE** rolls a brand-new sound in the family, **MUTATE** nudges the one you have, ↶ undoes, **SAVE** keeps your own.

**Bigger sounds.** The **FILTER** page has a button for the filter's kind: **LP12** (the classic), **LP24** (steeper and fatter, for basses and acid), **HP** (thins a sound from below), **BP** (only a band, like a telephone) and **NOTCH** (cuts a band out; sweep it with the LFO for a phaser). The **WIDE** page makes a sound bigger: **UNISON** stacks up to 4 copies of the oscillators per note, **SPREAD** detunes them and spreads them left to right, **CHORUS** is a Juno-style stereo chorus (lush on pads, keys and strings), and **SUB** adds a square wave an octave under oscillator 1 for weight. Try SUPERSAW, JUNO STRINGS, BIG SUB, THIN PLUCK and NOTCH SWEEP to hear them.

### The cat

Half the synth screen is Biscuit, in dots, in a black display window (every look shows the characters this way). She makes biscuits on something that suits the sound's family: a **pillow** (PAD), a **waterbed** (808), a **speaker** (BASS), a **turntable** (LEAD), a **keyboard** (KEYS, the notes you hold light up), a **guitar** (PLUCK) or **slime** (WEIRD). And she reads your patch. While you turn a knob, a caption under her says what it does to her.

| You turn | She |
|---|---|
| SHAPE 1 / 2, MIX | her tail is the waveform (smooth for sine … square for square) |
| DETUNE | a ghost twin sits beside her; MIX makes it more solid |
| CUTOFF, ENV AMT, KEY TRK | how many of the city's lights are on in her window (the live cutoff) |
| RESO | her whiskers light up (orange near the top) |
| ATTACK / RELEASE, volume | her paws press in time while notes sound |
| LFO | a moth flies on it (wing beat = rate, how far it roams = depth); on pitch it bobs her head, on volume it pulses her glow, on shape it wiggles her tail |
| OCT 1 / 2 | low sits her down, high lifts her up |
| P.ENV / P.DECAY | she hops on every note |
| MONO off | every extra note held brings a kitten |
| DRIVE · NOISE | a mohawk · static crackling round her |

### CHORDS: one finger, one chord

The KEYS deck has two layouts: **SCALE** (the 4 × 4 scale keyboard) and **CHORDS** (switch with the two buttons at the top left), which works like a chord synth: the left thumb picks what kind of chord, the right picks its root on a one-octave keyboard, and one finger plays the whole chord.

- **KEY mode** (on by default, the button shows your key): with no button held, every key plays the chord that belongs to your key. In C major, D plays D minor and G plays G major. Each key is labelled with its **roman numeral** (I, ii, V…) and the chord's name. Keys outside the key are dimmed; they still play, as a borrowed major chord. Tap the button for **FREE**, where a key with no button held plays a single note.
- **Chord types:** **DIM · MIN · MAJ · SUS** (sus4). Hold one while you play, or tap it to latch it on (tap again to let go).
- **Colours:** **6 · m7 · M7 · 9** add notes on top, alone or together (MAJ + M7 + 9 = maj9). In KEY mode with no type held they come from the key too, so either 7 button gives the key's own seventh (G7 on V, Dm7 on ii).
- **VOICING ‹ ›** walks the chord up or down through its inversions. Chords always move to the nearest notes, the way a pianist's hand does, so a progression sounds smooth without thinking about it. **OCT ‹ ›** moves everything an octave.
- **BASS** adds the chord's root down low.
- **PLAY:** how a chord sounds: **BLOCK** (all the notes at once), **STRUM** (low to high, like a guitar), **SLOP** (loose, human timing), **ARP** and **ARP ×2** (one note at a time, over one or two octaves, at the rate beside it: 1/8, 1/16, 1/16T or 1/32). Arps lock to the tempo, and keep going while the transport is stopped.
- **REC** records what you play into the synth's pattern (strums and arps note for note), and STEP REC writes a whole chord per step.

**On the top screen**, the synth's page gives way to the chord: its name, big, its roman numeral and its job in the key (**HOME** where the song rests, **AWAY** lifting off, **TENSION** wanting to go home, **COLOUR** borrowed from outside the key), its notes on a keyboard, and **NEXT**: the chords that usually follow it. Those also glow on the keyboard, so you can learn progressions by following the light. Before you play, it shows the key's seven chords as a cheat sheet.

## 6. The drums

![The drum screen with BIG DAWG](img/drums.jpg)

The drum synth has 16 sounds built from 10 models (kick, snare, clap, hat, tom, rim, cowbell, cymbal, zap, shaker) and 12 factory kits.

**The top screen shows the beat.**
- **Kit row:** the kit, with < >, DICE, UNDO and SAVE. Tap its name to browse.
- **Beside Big Dawg:** the selected drum with DICE SOUND, the pattern controls (DICE BEAT and its UNDO, CLEAR, banks A = sounds 1–8 and B = 9–16) and the groove: tap the feel's name (or < >) to step through the feels, and drag FEEL or SWING sideways to set them.
- **The pattern:** every lane by 16 steps, full width, with the automation and the bar strip (length, and bars past 16) under it. Hits glow in fire, deeper when soft and hotter when hard. While the beat plays, the empty steps glow with the music, lows on the left, and the landscape rises from the floor below. Tap a lane's name to hear it and select it, and tap a step to toggle it.

While the beat plays, a landscape of fire-coloured dots rises behind it all and moves with the music.

**The bottom screen is where you play.** Its 4 × 4 grid has two jobs, set by **PLAY / STEP**:
- **PLAY:** the 16 pads, with 16 LEVELS and REPEAT under them.
- **STEP:** the same 16 buttons are steps 1–16 of the selected drum (pick it with < >), lit where there's a hit, with the playhead sweeping across them. Tap to toggle. The bar strip under the grid sets the pattern's length and pages past step 16.

Beside the grid are that drum's three pages of knobs: **SOUND** (tune, decay, tone, snap…), **MIX** and **DUST**, the kit's character bus (crunch, muffle, tape, vinyl dust). The deck remembers whether you left it on PLAY or STEP.

### BIG DAWG

BIG DAWG, in dots, plays exactly the kit that's loaded. Only the pieces your sounds use are on stage (a cowbell voice adds a cowbell, ZAP a little pad, SHAKE a shaker, two toms a rack and a floor tom, a cymbal called RIDE the ride). Each piece flashes when its sound hits, as bright as the hit and for as long as the sound's decay; the kick and toms grow when tuned down; the hi-hat opens on an open hat. His paws go to what they play (open-handed: hats, crash and clap with one paw, snare, toms, ride and bell with the other), and his head drops on the kick.

## 7. Steps, groove and recording

**STEPS** edits any track's pattern, from 8 steps to **64 bars**: the same length and bar strip as the sampler (÷2 · − · BARS · + · ×2, ◀ ▶, FOLLOW) sits above the grid, and the drum grid and the piano roll have it too. It comes with lanes for velocity, probability and gate. Hold a step to open its components: **ratchet** ×1 – 4, **condition** (plays on 1:2, 2:4…), **nudge**, **velocity** and **parameter locks**. For the synth, the **NOTE GRID** is a piano roll that folds to the key; the **STEP** deck works like a hardware step sequencer:

- **Play a key, then tap an empty step:** that note goes in. Whatever you last played is remembered, chords included.
- **Hold keys, then press a step:** those notes go in. **Hold a step, then press keys:** each key adds that note, or takes it off if it's already there. While you hold a step, its notes light up on the keys (and you hear them when stopped).
- **Hold a step and press a later one:** the note lasts until that step. Press the later step again and the note ties over into the next one.
- **Tap a lit step** to clear it. **Hold a lit step and let go** to copy it; then tap an empty step to paste. Playing a key, or **PASTE ✕**, forgets the copy.
- **STEP REC:** play keys and they fill the steps one after another, with a chord on a single step. Use **‹ ›** to move without writing; going back lets you hear what's there. The yellow **DICE** on every grid rolls a melody, a beat or a pad's steps, with ↶ right beside it; MUTATE, CHANCE and SNAP to scale work there too.

**Metronome:** **CLK** on STEPS (or Y) turns it on. Only you hear it: it's never recorded or exported. **⚙ → AUDIO** sets its sound (CLICK, WOOD, COWBELL, HAT), level and beat-1 accent, a **count-in** of 1 or 2 bars before recording (press ● REC while stopped; a big countdown shows the beats left), and whether it clicks only while recording.

**Groove** per track: STRAIGHT, MPC 60, GRIT, DRUNK, LAZY, BOOM BAP, TRAP or HOUSE, with a FEEL amount and swing (50 – 75 %, on 1/8 or 1/16). **REC** (tap SELECT, or ● REC) records live playing with quantize.

## 8. Patterns, songs and the key

![SONG](img/song.jpg)

**SONG** (on the rail, after STEPS) is where loops become a track. Two ideas:

- **Patterns are your loops.** There are 16 (the pads on the left). The lit one says **HERE** (**▶ PLAY** while it plays): it's the pattern SYNTH, DRUMS and STEPS are editing. Tap another to switch to it. While playing, it waits for the end of the bar and changes exactly on the beat (it says **NEXT** while it waits; tap it again to cancel). The playing pad fills as it goes; the dots show which tracks have notes, and **SONG** marks the ones the song uses.
- **The song is the order they play in.** The list on the right plays top to bottom, and the strip across the top shows it as a timeline, each part as long as it plays, with the playhead moving through.

To make a song:

1. Make a beat in pattern 1 (SYNTH, DRUMS or STEPS).
2. **DUPLICATE** it and change the copy: a chorus, a break, a drop. **CLEAR** empties the pattern you're on.
3. Tap a pattern and press **ADD … TO SONG →**. It goes after the part you've picked, or at the end. Repeat in the order you want.
4. **▶ PLAY SONG.**

Tap a part (in the list or on the timeline) to change it: **PLAYS − / +** sets how many times it plays, **◀ EARLIER / LATER ▶** moves it, **▶ PLAY FROM HERE** starts the song there, **EDIT** jumps to its pattern (changing a pattern changes every part that uses it), **REMOVE** takes it out.

In the header:

- **▶ PLAYS: THE SONG / ONE PATTERN** sets what the play button does. Switching to a pattern by hand while the song plays leaves the song, and the pattern loops.
- **LOOP SONG ↻ / PLAY ONCE** sets what happens at the end of the song.
- The text on the right says what's happening ("▶ PART 2/4 · PAT 2 (1 of 2)": part 2 of 4, playing PAT 2 for the first of two times).

Recording, automation and the playheads all count from the start of the current pattern, so each pattern loops on its own beat 1. **Each pattern has its own automation:** moves you record go into the pattern you're on and change with it, like the notes. DUPLICATE copies them too.

**KEY LOCK** holds the whole project in one key. Tap the key (in the SONG header, or the **PROJECT** box on the sampler) for the key sheet: pick the root and the scale, then **KEY LOCK ON**. Locked:

- Every sampler track is key-matched to it, including samples you load later.
- Synth patterns snap into the scale as they play. The notes you wrote are kept, so turning the lock off brings them back.
- The keys stay in scale, and the key stops following whatever sample you load.
- Change the key and everything moves with it.

**Arranging with the controller (SONG):** **L1 / R1** pick a part of the song (it lights on the timeline; past either end picks none). With a part picked, **◀ ▶** move it earlier or later, **▲ ▼** change how many times it repeats, and **B** removes it. With none picked, the D-pad moves over the 16 patterns, **A** switches to one and **X** adds it to the song.

### EXPORT

![EXPORT](img/export.jpg)

**EXPORT** (in the SONG header) bounces your track to audio files, faster than real time. The speakers stay quiet while it works.

- **WHAT:** the **SONG** (all of it, or **FROM** / **TO** a stretch of parts), or the current **PATTERN** × loops.
- **FILE:** **WAV** or **FLAC**, **24-bit** or **16-bit** (dithered), **48 kHz** or **44.1**.
- **STEMS ON** writes a file per track as well as the mix. Only tracks you can hear and that have notes get a stem.
- **FX ON MIX** (the default): each stem is its track after the fader, pan and DUCK, before the master FX. Line them up in a DAW and they add up to the dry mix, so you can mix and add effects there. The mix file has the FX.
- **FX ON STEMS**: each stem is rendered on its own with the master FX on it, echo and reverb tails included. This takes one pass per track.
- **TAIL ↘** keeps going after the last note until the echoes and reverb have died away. **TAIL CUT** stops exactly at the end, for loops that line up.
- **+ MIDI** saves a .mid of the same stretch next to the audio.

The summary line under the options says how long the bounce is, what files it makes and about how much space they take ("~48 MB": exact for WAV; FLAC is an estimate, since it depends on the music).

Press **EXPORT**. A bar shows the progress on both screens; **CANCEL** (or **B**) stops it and keeps nothing. The files land in **Music/Clamshell Beats/Exports/<project>/**, named after the project ("Beat 3 - song.flac", "Beat 3 - song - 02 SYNTH.flac"). **SHARE** sends them to any app that takes audio. What you hear is what you get: the bounce plays the same song parts, automation and DUCK as playing it live, sample for sample.

## 9. Mixer and FX

**Rename a track:** open its menu (⋯ on the strip) and tap the name at the top: type up to 12 characters (KICK, BASS, CHOPS). The channel takes the name, it's saved with the project, and stems from EXPORT use it in their file names. Clear it to go back to the instrument's name.

![The mixer](img/mixer.jpg)

**MIXER** has a strip per track, coloured like its instrument; **+ TRACK** adds a sampler, synth or drum track (8 tracks, any instrument on any track). From the top down, each strip has:

- **Name** (tap to open the track) and **⋯** (the track menu: EQ, DUCK THIS TRACK, open the DUCK page, clear, remove).
- **EQ**: a little picture of the track's EQ curve (a flat line until you touch it). Tap it for the EQ page.
- **Pan** above the fader. It only follows sideways drags, so a fader move can't pan by accident. It moves relative to where you touch, and a double-tap re-centres it. The readout says C, L40 or R25.
- **Fader** on its own, with the dB readout above it. Grab it anywhere: it moves relative to your finger and never jumps to it. The scale marks +6, 0, −6, −12, −24, −48 and −∞; a double-tap returns to 0 dB.
- **LED meters** (left and right) with peak hold, and a **clip light** that stays on for a moment after an overload.
- **M / S** for mute and solo. On a track that DUCK turns down, a thin bar shows how far it's ducked right now.

### EQ (per track)

Every track has its own EQ for getting a mix to sit: tap the curve on its strip. The page shows the EQ curve over 20 Hz – 20 kHz on top of a live analyzer of the track, drawn in dots: grey is the track before the EQ, colour is after it, so you can see what you're cutting. Up to **eight bands**, each a numbered handle in its own colour.

**On the curve**

- **Add a band:** double-tap an empty spot, or just drag from one (the new band comes with your finger). On the far left it's a low cut, on the far right a high cut, anywhere else a bell. **+ BAND** adds one in the widest gap.
- **Move a band:** drag it. Sideways is frequency; up and down is its boost or cut (up to ±30 dB). On a band with no gain (cuts, notch, band pass), up and down sets its Q instead.
- **Width:** pinch with two fingers (spread = wider).
- **Hear one band on its own:** hold it still for half a second (SOLO, until you let go). A bell or notch plays its band, a shelf the side it works on, a cut what it's taking away.
- **Double-tap a band** to set its gain back to 0.

**The picked band** (tap its handle or its chip in the row under the curve)

- **Shape:** BELL, LOW SHELF, HIGH SHELF, LOW CUT, HIGH CUT, NOTCH, BAND PASS, TILT (each button shows the shape). A tilt pivots around its frequency: lows go one way, highs the other.
- **FREQ, GAIN, Q** exactly (drag, or the D-pad). On a cut, Q is **RESO**: above 0.71 it adds a bump at the corner. **dB/OCT** steps a cut's slope: 6, 12, 18, 24, 36 or 48.
- **DYN** makes the band dynamic: it only moves when that part of the sound gets loud. A negative DYN (say −6) with **THRESH** around −30 tames a harsh or boomy spot only when it flares up; a positive one lifts a part only while it plays. The handle grows a bar showing the range, a marker shows where it is right now, and the curve moves with it (the still curve stays faint behind).
- **ON / BYPASS** takes just this band out; **SOLO** latches the audition; **✕** removes the band.

**Around it:** **PRE + POST / POST / OFF** picks what the analyzer shows; **±6 / 12 / 18 / 30 dB** zooms the view; **OUT** is the EQ's output level. **START** sets the whole EQ to a starting point you then adjust (CLEAN, ROOM, KICK, BASS, HATS, WARM, AIR, LO-FI, FLAT, and two dynamic ones: DEHARSH and UN-BOOM). **EQ ON** / **BYPASSED** compares with the dry sound. Every change glides or crossfades, so nothing clicks, even switching a shape while it plays. **‹ ›** steps through the tracks so you can do the whole mix from this page. UNDO (SELECT + B) takes back EQ moves too, one drag at a time. Projects from before the band EQ open with their old settings as bands.

The EQ comes before the fader, pan and DUCK, like an insert, and it's in your exports and stems. A track that DUCK listens to as its KEY is heard post-EQ: a high-passed kick ducks the others without its sub.

The **FX** deck has twelve punch-in effects. Hold a tile to engage it, move your finger for its X / Y, latch it to keep it on, **ALL DRY** to kill everything. TONE: filter + drive, isolator, lo-fi. TIME: looper, scatter, slicer. SPACE: tape echo, reverb, resonator. MEDIA: vinyl, cassette, tape stop. **TILT** steers held effects by leaning the Thor; shake it to dice.

### MASTER (the master bus)

Tap **MASTER** (its name, or the **BUS** curve on its strip) for the master bus. Across the top is the signal chain, each stage showing what it's doing right now: **EQ → GLUE → the master fader → LIMIT = LOUDNESS**. Tap a stage to open it underneath. **CLEAN · GENTLE GLUE · PUNCHY · LOUD · OFF** set the whole bus (the EQ is left as it is); everything stays adjustable and UNDO takes moves back.

- **EQ:** the same EQ as the tracks (bands, analyzer, dynamics), for the whole mix. A low cut around 25–30 Hz clears rumble; a gentle high shelf adds air.
- **GLUE:** a bus compressor that pulls the mix together.
  - **2:1 / 4:1 / 10:1** sets the ratio. THRESHOLD, ATTACK and RELEASE work as usual; **AUTO** release lets go faster after a single hit than after a long loud stretch, so it doesn't pump.
  - **MAKEUP** brings the level back up, and **MIX** blends in the uncompressed mix (parallel compression).
  - **SIDECHAIN HP** stops the kick's sub from driving it.
  - The graph shows the curve, and the meter shows the gain reduction as it happens. A couple of dB on the loud hits is the classic glue.
- **LIMIT:** a brickwall after the master fader. Nothing gets past the **CEILING** (−0.3 dB by default), so a hot mix is caught instead of clipping. **INPUT** pushes the mix into it for loudness; RELEASE sets how fast it lets go. It looks 1.5 ms ahead to catch every peak, and adds no delay when it's off. It's on in every new project (and in older ones when you open them), and it's transparent until the mix would clip.
- **LOUDNESS:** short-term, momentary and integrated LUFS and the peak, against a **TARGET**: −14 (STREAMING), −11 (LOUD) or −9 (CLUB). It tells you how far off you are and what to turn.

### The mixer in dots

In the mixer, faders, meters and pan are dots. The fader is a bar of three dots (orange on the selected track). The meters light white, turn yellow from −6 dB and red from −1 dB, keep a peak dot per side, and light their top dot red after a clip. Falling levels fade out like an old screen.

### Instrument characters (PHOSPHOR)

Every instrument is a dot-matrix character, and each mixer strip shows its track's character at the top:

- **The rat** plays the SAMPLER. It nods on every beat; its whiskers twitch on the off-beat.
- **Biscuit** plays the SYNTH. It sways over two beats, and a glint runs across its shades each bar.
- **Big Dawg** plays the DRUMS. It drops on the kick and flicks a stick on the snare.
- **BLIP** sits on MASTER and on empty tracks.

A character only moves while its own track is sounding, and breathes (with the odd blink) when it isn't. It wears what its track is playing: Biscuit gets headphones for a bass sound, a halo for a pad, a third eye for something weird; Big Dawg's cap carries a badge for each kit; the rat holds a mic for a mic take and loop arrows for a resample. Its eyes show the track's state: closed when muted, orange when soloed, red when it clips.

**Tap a character** for the **instrument picker**: pick the rat, Biscuit or Big Dawg, and one of its starting points (a sound family, a kit, or where the sample comes from), then **use**. Switching between the sampler and the drums keeps the pattern (both play 16 pads); to or from the synth, you choose **keep notes** or **clear**. UNDO takes the switch back. The last track of a kind can't change instrument (the editors need one): add another first. **+ TRACK** opens the same picker.

The master bus is in your exports. Stems are taken before it, so they still sum to the dry mix.


In the instrument picker, **▶ HEAR** plays the starting point you've picked before you commit: a chord and a little run for a synth sound, a bar of beat for a kit. It plays on this track if it's already that kind, otherwise on the first unmuted track that is. Then the track's own sound comes straight back, with no undo step and nothing changed. The sample sources (library, mic, resample) have nothing to hear in advance.
### FX on one track

Every effect plays on the whole mix unless you move it. Hold **TO** (top of the FX deck, next to SCRATCH) and tap an effect: each tap moves it to the next track (ALL → SAMPLER → SYNTH → DRUMS → … → ALL). The tile says where it plays (→ DRUMS, in the track's colour). On the controller, **R3** (click the right stick) does the same for the effect under the cursor. Then play it as usual: punch, latch, XY, tilt. A routed effect sits on the track's channel after its EQ and before its fader; an engaged effect moves with it, and an echo or reverb tail rings out where it was.

### SCRATCH (FX deck)

Tap **SCRATCH** on the FX deck and the bottom screen becomes a turntable; the top screen shows the record: the last 4 s of the track as a waveform, the beat grid, and a white needle where the record is while it's what you hear. Pick what's on the record along the top: a track (SAMPLER, SYNTH, DRUMS, or any you added), or one of the built-in scratch sounds, **AHH** (a sung "aaah") and **STAB** (a brass stab), which play through the chosen track's channel.

- **Touch the record**: it stops under your finger. With **CUE BEAT** (the default) it lands on the last beat, so your first push plays a hit; **NOW** lands right where the track is.
- **Turn it**: the track plays at your speed, clockwise forwards, anticlockwise back. One turn is 2.4 s of audio. The sound swells with the record's speed, like a cartridge: slow drags are soft, fast cuts jump out.
- **Let go**: the record keeps your speed and the motor brings it back to 33⅓ (flick it backwards for a spinback), then it slips back on the beat. Grab it while it's still spinning and it stops right there.
- **The crossfader** along the bottom: drag it (or tap where you want it). The record sounds with it at the open end (marked in the track's colour). **SHARP** cuts hard near the closed end, like a scratch mixer (with a little cut-in); **SMOOTH** fades across. **REV** swaps its ends (the hamster switch).
- **CUT** (hold) flips the fader while you hold it: with the fader open it cuts, pulled closed it opens (then it reads **OPEN**). That's your fader hand for chirps, transforms and flares.
- **AUTO 8 / 16 / 32** chops the fader in time for you.
- **HOLD BAR** keeps the last whole bar on the record while the track plays on, so you can scratch the same phrase again and again.

On the controller (PLAY mode): **circle the right stick** to turn the record (one circle is one turn; let go and it spins back up), and pull **R2** as the fader hand (past half flips the fader, like CUT).

The top screen also shows your scratch as **notation**, the way turntablists write it down: up is forwards on the record, across is time; a solid line where you heard it, faint dots where the fader cut it.

The screen keys still work while you scratch: they show that screen on top and the deck keeps scratching; **VIEW** puts the record back on top.

The record holds the last ~10 s of the track, recorded while SCRATCH is open. The strobe dots on the platter's rim stand still at 33⅓ and drift when the speed is off. **‹ FX** goes back to the effects.

### DUCK (sidechain)

![DUCK: the rat on DUCK ST](img/duck.jpg)

**DUCK** (on the rail, after MIXER) makes tracks dip every time a **KEY** hits, then swell back up in time. That's the boom-bap pump: the chop breathes with the kick while the drums stay punchy. It's one sidechain compressor for the whole mix.

- **KEY** is what makes it duck: a track, or **BEAT** (a ghost kick on every quarter note, no drum needed). With a drum track you pick one voice (**KICK ▸**, tap to step through the kit, or ALL DRUMS), so only the kick pumps the mix and the snare doesn't.
- **DIPS** are the tracks that get ducked: tap as many as you like. Drums usually stay dry. A track can't duck itself.
- **The six knobs** (kid name = the real control):

| Knob | Real control | Range | What you hear |
|---|---|---|---|
| WEIGHT | threshold | −60 … 0 dB | how hard the key must hit before anything ducks (lower = ducks more often) |
| SQUASH | ratio | 1:1 … ∞:1 | how far it pushes the targets down: a nudge at 2:1, a slam at ∞ |
| SNAP | attack | 0.1 … 50 ms | how fast it grabs. Fast lets the kick's click through clean |
| BOUNCE | release | 20 … 1000 ms | how fast the targets swell back. This is the swing of the pump |
| PUMP | mix | 0 … 100 % | how much of the ducking you hear |
| LOUD | makeup | 0 … +12 dB | turns the ducked tracks back up so the mix stays loud |

- **Presets** set the sound and keep your routing: **BOOM BAP POCKET** (the chop dips under every kick), **HEAVY DILLA PUMP** (deep and slow, the loop breathes), **SUBTLE GLUE** (a nudge), **LO-FI GHOST** (a soft, slow swell). **ON / OFF** keeps every setting.
- **The rat** stands on the platform, in dots, holding his slice. He sinks and squashes exactly as far as the mix ducks, then springs back along the BOUNCE curve, overshooting a little. Each key hit kicks dust from his feet and bursts over the slice, and the sign above him shows the dB he's ducking (red past 12).
- **The meter** beside him shows how far the targets are down right now, the last 3 seconds of it as a curve (the dips are the kicks, the climbs are BOUNCE), and the key's level against the **WEIGHT** line: cross the line and it ducks.

Older projects that used the mixer's PUMP open with those settings moved onto the DUCK page.

## 10. Projects and settings

The whole session saves itself every few seconds and when the app goes to the background; the last project reopens at launch. **⚙ → PROJECTS** saves, saves as new, opens, renames, copies and deletes. Each project keeps its own copy of its samples.

**⚙ → LOOK:** the app has one look now, everything in dots, so LOOK holds glass FULL / SUBTLE / OFF, the meters strip, hints and 120 Hz. **DEFAULTS:** what every launch starts with.

**AUDIO:**
- **OUTPUT** picks where the sound goes: the speaker, headphones, a USB audio interface, HDMI or Bluetooth. Bluetooth adds delay, so play live on the others.
- **INPUT** picks what the field recorder records from.
- **METRONOME** settings are covered in section 7.

**MIDI** works with USB and Bluetooth MIDI gear. A light shows incoming messages.
- **PLAYS THE APP** picks the keyboard or pad controller (ALL, one, or NONE).
  - Notes go to the track you're on (**OMNI**), or channels 1–8 go to tracks 1–8.
  - Pads and drum sounds start at C1 (36).
  - CC 74 / 71 move the synth's cutoff / resonance and CC 1 its LFO depth. CC 7 / 10 set the track's volume / pan.
- **SYNC IN** follows outside MIDI clock (the tempo) and START / STOP.
- **SENDS TO** picks the device the app plays.
  - **CLOCK OUT** keeps drum machines and DAWs in time.
  - Give a track a **channel** to send its notes (pattern and live) to outboard. Drums send General MIDI notes. Mute the track in the MIXER to hear only the outboard.
  - **TIMING** nudges what's sent if the outboard runs early or late.

**CONTROLS:** start in NAV, tilt, the controller map. **SYSTEM:** audio status, diagnostics and logs, version.

## 11. Button map (PLAY mode)

| View | Buttons |
|---|---|
| SAMPLE | D-pad picks a pad · A / R1 hold plays it · left stick ◀ ▶ ±1 st, ▲ ▼ ±12 st (the pad, or ALL pads when ALL is on) · X play mode · Y reset pitch · L3 PAD EDIT · R3 stop the sound |
| SYNTH | sticks = the four encoders · ◀ ▶ page, ▲ ▼ octave · A / R1 hold = root (or chord) · X chord mode · Y reset page · L3 next preset · R3 DICE |
| DRUMS | ◀ ▶ step, ▲ ▼ sound · A toggle step · R1 hold plays the sound · sticks = encoders · X dice beat · Y undo · L3 next kit · R3 dice kit |
| STEPS | ◀ ▶ step, ▲ ▼ lane · A toggle · X dice · Y undo |
| SONG | D-pad picks a pattern · A switches to it (on the beat) · X adds it to the song · Y ▶ plays the song / one pattern · L3 duplicate · R3 KEY LOCK |
| MIXER | ◀ ▶ channel, ▲ ▼ ±1 dB · A mute · Y solo · X open the track · left stick volume · right stick pan |
| DUCK | left stick ◀ ▶ WEIGHT, ▲ ▼ SQUASH · right stick ◀ ▶ SNAP, ▲ ▼ BOUNCE · ▲ ▼ PUMP ±5 % · ◀ ▶ preset · A plays the key · X next key · Y on / off |
| FX deck | D-pad picks an effect · A / R1 hold punches in · sticks sweep X / Y · X latch · Y ALL DRY |
| always | START play / stop · B back · L1 hold note repeat · L2 / R2 filter / stutter punch-in |

## 12. If something's off

- **A sample won't load:** the toast says why (format, too large, unreadable). Files over 10 minutes load their first 10.
- **No sound from a pad:** check the track's strip in the MIXER (mute / solo / level), and the pad's LEVEL and CUTOFF in PAD EDIT.
- **A pad keeps playing:** ■ STOP on the sampler (or R3).
- **Logs for a bug report:** ⚙ → SYSTEM → diagnostics, or run `thor-dev.bat` on a PC with the Thor plugged in.

*Clamshell Beats is free software (GPL-3.0-or-later). Unofficial: not affiliated with AYN or Akai Professional. MPC is a trademark of its owner, mentioned only to describe the workflow that inspired this app.*

## Updates

**SET → SYSTEM → UPDATES** keeps the app current without a PC:

1. **CHECK** asks GitHub for the newest build on your channel.
2. **GET** downloads it (about 220 MB, so use Wi-Fi) and checks it against the release's checksum.
3. **INSTALL** saves your project and hands the build to Android's installer. The first time, Android asks you to allow installs from Clamshell Beats: allow it, come back and tap INSTALL again. Then confirm, and the app closes and comes back updated, with your projects and presets.

**CHANNEL** picks what you're offered: **BETA** (tagged releases, for testers; a release build starts here) or **DEV** (every build that passes the checks: newest, least tested).

**AUTO CHECK** (on by default) looks once each time the app starts and tells you when a new build is ready. The app only goes online for this, and only to github.com.

Android won't install an older build over a newer one: if the newest dev build comes from another branch with fewer commits, INSTALL says so, and `thor-dev.bat` on the PC can still put it on.

