# Changelog

What changed, newest first. Releases are the `v*` tags; everything since the last tag is under
**Unreleased**. Add a line here in the same PR as the change, written for players (what it does for
them), not for developers.

## Unreleased

### Developer
- The emulator check also builds the optimized (minified) release APK, installs it over the debug build and makes sure it launches, plays and stays open.

### Player-facing
- **Bigger synth**: 16 voices (was 8); a WIDE page with UNISON (up to 4 stacked, detuned oscillator pairs), SPREAD (stereo width), a Juno-style CHORUS and a SUB oscillator; filter kinds LP12 / LP24 / HP / BP / NOTCH on the FILTER page. Several factory sounds use them now, plus four new ones (BIG SUB, THIN PLUCK, JUNO STRINGS, NOTCH SWEEP). Old patches sound exactly as before.
- **CHORDS on the KEYS deck**, in the spirit of a chord synth: chord types (DIM MIN MAJ SUS) and colours (6 m7 M7 9) under the left thumb, a one-octave keyboard under the right, one finger per chord. KEY mode plays your key's own chords and labels each key with its roman numeral; smooth voicings with a VOICING control; BASS; BLOCK / STRUM / SLOP / ARP / ARP ×2 locked to the tempo (the synth arpeggiator); recorded into the pattern. The top screen names the chord, says what it does in the key and lights the chords that usually come next.
- **New icon and logo**: a clamshell handheld in dots, its screen showing a hit's waveform and one pad lit orange.
- **New EQ**, in the style of the big draw-on-the-curve EQs: up to 8 bands (bell, shelves, cuts at 6–48 dB/oct with resonance, notch, band pass, tilt), dynamic bands (DYN + THRESH), hold a band to solo it, pinch for width, a live dot analyzer of the track before and after, output gain, a zoomable range and two dynamic starting points. On every track and the master; old projects convert.
- FX routing (TO) and the SCRATCH deck's setup (fader curve, REV, CUE, AUTO, what's on the record) are saved with the project.
- On the FX deck, **R3** moves the effect under the cursor to its next track (the controller's TO).
- **Rename a track** (#13): tap its name in the strip's menu on MIXER (12 characters); it's saved and names the stems.
- **Arrange the song from the controller** (#12): L1 / R1 pick a part; ◀ ▶ move it, ▲ ▼ repeats, B removes it.
- **UPDATES has channels**: BETA (tagged releases, the default on a release build) or DEV (every green build).
- **EXPORT shows the size** (#11) before you press it ("~48 MB").

## 0.9.0-beta.1 — 2026-12-11

### Developer
- STEMS model: `tools/models/stems-model.sh` fetches HT-Demucs (ONNX, pinned by SHA-256), merges duplicate weights and checks it against the full-precision export before it can ship. CI runs it and caches the result; it isn't in git.
- The engine is split by thread (`AudioEngine.cpp` for the main thread, `AudioRender.cpp` for the audio thread, `AudioExport.cpp` for the offline bounce). There's a code map in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), dead code is gone, and lint has zero findings.

### Player-facing
- **Updates in the app**: SET → SYSTEM → UPDATES checks GitHub for the newest dev build, downloads it with progress (checked against its checksum), saves your project and installs it over the top, keeping projects and presets. A launch checks once by itself (AUTO CHECK) and says when a new build is ready. The app now asks for internet (only github.com, only for this) and permission to install updates.
- **FX to one track**: hold **TO** on the FX deck and tap an effect to send it to a track instead of the whole mix (ALL → SAMPLER → SYNTH → DRUMS → ALL); the tile shows where it plays. Effects still play on the whole mix until you move them, and an engaged effect moves with it.
- **Bigger DRUMS pads**: on the Thor the pads take the whole deck (about twice the size). The drum's sound (‹ ›, SOUND / MIX / DUST, the knobs, 16 LEVELS) opens over them with **EDIT**; a chip shows when 16 LEVELS is on. REPEAT stays under the pads.
- SCRATCH no longer locks the top screen: a screen key shows that screen while the deck keeps scratching, and **VIEW** brings the record back.
- **MPC-style transport**: ▶ starts from bar 1, and pressed while playing jumps back to bar 1 on the spot (drop the intro again). ■ stops; pressed again it's ALL SOUND OFF: every voice, echo and reverb tail silenced at once.
- **SCRATCH sounds like scratching**: two built-in scratch sounds of our own on the record (AHH, a sung "aaah", and STAB, a brass stab), the sound swells with the record's speed like a cartridge, fast cuts stay bright (the old low-pass dulled them), and the platter is livelier (one turn = 2.4 s).
- **SCRATCH, the fader hand**: a real crossfader strip (SHARP / SMOOTH curve, cut-in, REV hamster switch), CUT flips whatever the fader is doing, R2 on the controller is the fader hand and circling the right stick turns the record. The top screen draws your scratch as notation (record position over time, gaps where you cut).
- **SCRATCH, take two**: a proper turntable (strobe dots, label sticker, tonearm) and the record's waveform with the needle on the top screen. Touches land on the last beat (CUE BEAT/NOW); let go and it keeps your speed and spins back up to 33⅓ (spinbacks); HOLD BAR keeps a bar on the record; AUTO 8/16/32 chops the fader in time. It sounds cleaner on fast cuts, with a little groove noise while it moves.
- **Biscuit in the code rain** (SYNTH): she's a dark, side-on silhouette in falling dot characters, only her shades lit. The rain falls with the loudness, brightens with the cutoff and flashes a column per note; RESO pricks her ears, a pitch drop makes her pounce, a plucky attack makes her swat, DRIVE raises her fur, the tail is the oscillator's wave at the LFO's rate, the octave lifts her head, NOISE scatters specks, and after 8 quiet seconds she lies down.
- **The rat and the trap** (DUCK): every duck snaps the trap's bar down on him as far as the mix ducks (X-eyed past 18 dB); as it recovers he shoves the bar up and crawls out, and free he stands beside the trap with the cheese he stole.
- SCRATCH sounds more like a hip-hop scratch: tighter to your hand, a little vinyl drive on the record, and a FADER mode key: OPEN (hold CUT to cut out) or CLOSED (hold OPEN to let the record through, for chirps and transforms).
- The top bar has its own ▶ PLAY, ■ STOP and ● REC keys (PLAY lights white while running, REC red while recording) instead of one PLAY/STOP toggle.
- SAMPLER: grab a slice's numbered flag and drag it to move that marker. The flags are bigger, turn white while held, move with your finger instead of jumping to it, and slice 1's flag now trims where the sample starts.
- STEMS: each stem has a ▶ to hear it right there (the track switches to it and plays it from the top; ■ stops). Before, USE only swapped the file, so the sheet seemed silent until you played a pad.
- **UNDO on screen**: a ↶ key in the top bar undoes the last change on any track (recorded notes, steps, sound, kit, EQ), the same as B on the controller.
- SAMPLER's step lane shows one bar at a time (pages with the bar pager), so each step is a finger wide; tapping a lit step erases it whichever pad is on it (it used to add the selected pad instead).
- The NAV cursor is four brackets of dots on the control's edge; it no longer covers labels.
- DRUMS lane names shrink to fit their rows instead of overlapping.
- **SCRATCH** (FX deck → SCRATCH): put any track on a record. The bottom screen becomes a platter: touch it and the track stops under your finger, turn it to scratch forwards or back, let go and the track is right back on the beat (slip, like a CDJ). Hold CUT to close the fader for chops. The last ~10 s of the track is on the record.
- **Fixes from the first Thor test**:
  - The bar.beat beside PLAY no longer counts while stopped (it showed the engine's free-running clock); it rests at 1.1.
  - SAMPLER's SEQ CHOPS lane: empty steps are columns of dots (brighter on the beat and the bar) instead of near-black blocks you couldn't see.
  - Changing screen fades both screens in together (140 ms) instead of the top dissolving while the deck snapped.
  - Big Dawg's kit is redrawn cleaner: solid shaded drums, edge-on cymbals, tripod stands. It still rests in embers and lights fire on each hit; the dog is unchanged.
  - The NAV status strip uses the dot look (black, dotted edge).
- **One look, and new controls around every screen** ([docs/DESIGN.md](docs/DESIGN.md), "Shared controls"):
  - **Screen keys** down the left of the top screen, grouped by job (SAMPLE · SYNTH · DRUMS, STEPS · SONG, MIXER · DUCK, VISUAL), each with a dot icon and three identity dots in its instrument's colour. A key glows in that colour while its instrument sounds, and red while it records.
  - **A top bar** like a DAW's: BPM and KEY on the left, PLAY / STOP with the bar.beat and the bar's steps in the middle, the master level, settings and help on the right. PLAY lights white.
  - **Deck tabs** with the same icons and identity dots as the screen keys, and a status line that ends in white beat lights.
  - **One look:** everything is dots now, so the theme picker (and the L3 theme button) is gone.
- **DRUMS, dotted out** (the new design, [docs/DESIGN.md](docs/DESIGN.md)):
  - **Top screen:** the beat is the hero. The kit sits along the top, with the selected drum, the pattern and groove controls beside a bigger Big Dawg, then every lane × 16 steps in dots, full width.
  - **The landscape:** while the beat plays, a fire-coloured landscape of dots rises behind it all and moves with the music.
  - **Bottom screen:** one 4 × 4 grid with two jobs, under a **PLAY / STEP** switch. PLAY gives you the 16 pads; STEP turns the same buttons into steps 1–16 of the selected drum, with the playhead sweeping across them. It remembers which one you were in.
  - **The knobs** for the selected drum moved down beside the grid.
  - **The type** is Doto, a dot-matrix font.
  - **Easier to read:** every key, name, step and number keeps a black field, so the landscape glows between them but never under a word; idle outlines are brighter; hits glow in fire by velocity.
  - **Every control is a dot key:** the dice, groove, FEEL and SWING, REC, the bar strip, 16 LEVELS and REPEAT. Each DICE says what it rolls (DICE SOUND, DICE BEAT).
  - **Big Dawg, redrawn:** on a finer dot stage, a proper bulldog (scowl, rose ears, jowls, underbite, gold chain) behind a kit drawn in dots that rests as embers and flashes fire on each hit, with his paw print on the kick.
  - **The breathing grid:** while the beat plays, the pattern's empty steps glow with the music, column by column (lows on the left), and the landscape lives on the floor below the pattern.
  - **STEP** has the bar strip right under the grid, to set the length and reach steps past 16.
- **Big Dawg, redrawn:** a proper bulldog now: flat-brim cap, brows down over heavy lids, a wide nose, jowls, an underbite with one gold fang, and a gold chain. On the DRUMS stage he's bigger (shoulders and all) and sits behind his kit, the rack tom and kick in front of him.
- **The rat, redrawn:** round ears (one torn), beady eyes, a pointed snout with buck teeth and whiskers; his whiskers twitch up off the beat.
- **The characters come alive:** Biscuit, Big Dawg and the rat blink, perk up when the transport starts; a hard kick hypes Big Dawg (eyes flash orange), a deep duck makes the rat strain (eyes red), and left alone he takes a bite of his slice. Stage dots are bolder.
- **PHOSPHOR view changes** dissolve through a screen of dots (220 ms).
- **LINE IN:** pick a USB audio interface, a line input or the headset jack in SETTINGS → AUDIO → INPUT and the recorder takes it in stereo (when the device has two channels), without the phone-call processing (no automatic gain, no noise suppression), for sampling turntables, synths and phones. The recorder says where it's recording from.
- **PHOSPHOR design pass:** dark pads (the pad's colour as an edge, its waveform and the glow when hit; an orange LED); a type scale with fixed roles (dot font for live numbers, mono for values and labels, Inter for names and sentences; three sizes); tighter corners; the SAMPLE screen shows one layer at a time (CHOP · PAD · KEY · TEMPO tabs under the waveform, STEMS beside the sample); big numbers white, orange only for what's live.
- **PHOSPHOR chrome:** flat surfaces with a hairline (no block shadows, no shine ticks, no glass); buttons stay dark when active and light an LED instead (orange, red for record and warnings), so the screen isn't a wall of colour; sheets and panels on the near-black surfaces; screen tags are three dots.
- **STEMS on a slice:** split just the selected pad's slice (much quicker on a long song); the stems keep the sample's length so the chops line up, and the rest of the sample stays in OTHER. NEW SPLIT starts again on the original.
- **Instrument picker: ▶ HEAR** plays a synth sound (chord and run) or a kit (a bar of beat) before you choose it, then puts the track's own sound back: no undo step, nothing changed.
- **PHOSPHOR, the last screens:** the sample waveform is dot columns (peaks and body), the DUCK meter (squash bar, BOUNCE history, key against WEIGHT) is dots, and the FX icons, EQ and master curves, the analyser and VISUAL draw their lines as dots.
- **SONG:** the pattern pads' tags fit on the Thor's narrow pads (HERE, ▶ PLAY, NEXT, SONG on one line).
- **PHOSPHOR, phases 4 and 5, and the characters in dots:** Biscuit (with her kittens and the moth), Big Dawg and the rat are now dot-matrix characters on black display windows, in every look, still driven by the engine (the patch, the kit's hits, the ducking). In PHOSPHOR the drum grid, step lanes and piano roll are dots, pads and keys are flat keycaps with an LED, knobs are rings of dots, the song is a row of bar dots, and the synth pages draw in dots. The NIGHT LINE '79 illustrations are retired.
- **PHOSPHOR, phase 2 and 3:** a dot-matrix top bar (transport, bar.beat, the bar's steps with the playhead, BPM you can drag, key, pattern, swing, master meter), and dot-matrix faders, meters and pan in the mixer.
- **New app icon:** black, dots only, one orange: a hit's waveform on the top screen, pads below, one lit.
- **STEMS:** split a sample into drums, bass, other and vocals on the device (HT-Demucs; nothing leaves the Thor). Use one stem, rebalance them and apply the mix, or give each its own track playing the same notes. Your chops stay in every case, and the stems always add back up to the original. The APK is bigger now because the model ships inside it.
- **PHOSPHOR**, a new look (⚙ → LOOK): near-black, one signal-orange accent, Inter and JetBrains Mono type, and dot-matrix art.
  - **Instrument characters:** every mixer strip shows its track's instrument as a dot-matrix character: the rat (sampler), Biscuit (synth), Big Dawg (drums), BLIP (master, empty tracks). Each moves to the beat in its own way while its track sounds, wears what the track is playing, and shows mute, solo and clipping with its eyes.
  - **Instrument picker:** tap a character to change the track's instrument and pick a starting sound. Pattern kept between sampler and drums; keep or clear notes to and from the synth; undoable.
- **The MASTER bus.** Tap MASTER in the mixer. The signal chain runs EQ → GLUE (a bus compressor) → fader → LIMIT, then LOUDNESS, with each stage live along the top.
  - **GLUE:** 2:1, 4:1 or 10:1, attack, AUTO release, makeup, parallel MIX and a sidechain high-pass. A curve and a gain-reduction meter show what it's doing.
  - **LIMIT:** a look-ahead brickwall, so a hot mix no longer clips harshly. It's on by default at −0.3 dB, with INPUT to push for loudness.
  - **LOUDNESS:** LUFS against a streaming, loud or club target.
  - **Presets:** CLEAN, GENTLE GLUE, PUNCHY, LOUD and OFF. Undoable, saved with the project and included in exports.
- **RESAMPLE.** Bounce the mix, or one track, onto a sampler track's 16 pads, then chop and flip it.
  - **Length:** one pass of the pattern, ×2, ×4 or the whole song.
  - **Destination:** a new track or one of your sampler tracks, including in place.
  - It renders faster than real time and arrives cut on the grid.
  - A pattern bounce arrives already playing back in order, with the original muted, so nothing changes until you start rearranging.
  - Open it from the sample library, the MIXER, or a track's ⋯ menu.
- **EQ on every track.** Tap the curve on a mixer strip for its EQ:
  - **LOW CUT** and **HIGH CUT** filters, at 12 or 24 dB per octave.
  - Low and high **shelves**, and a **mid bell** with adjustable width.
  - Drag the handles right on the curve, or set exact values underneath.
  - **START** points (CLEAN LOWS, MAKE ROOM, KICK, BASS, HATS, WARM, AIR, LO-FI) to begin from.
  - Click-free bypass for A/B, ‹ › to work through every track, and UNDO for EQ moves.
  - It's in exports and stems, and saved with the project (older projects open flat).
- **One art style: NIGHT LINE '79.** The whole app now follows a single house style taken from late-'70s New York subway graffiti: silver and cascade green, black keylines, one hard shadow, white shine, drips and hard 3D blocks, with Anton and Archivo Black lettering.
  - **The crew:** the rat, Big Dawg and Biscuit all live in the same night-time city and wear the crew's cascade.
  - **Biscuit:** she now kneads in her room by the El, where a train with pieces on its side rolls past, and wears Y2K white-frame chrome shades.
  - **Big Dawg:** his gate piece is a silver and cascade blockbuster.
  - **Buttons, knobs and panels:** these get keylines, hard blocks and a shine when active, on every theme.
  - See `docs/ART_STYLE.md`.
- **The synth STEP deck works like a hardware step sequencer.** Tap an empty step and it gets the note (or chord) you last played. Hold keys and press a step to drop them in, or hold a step and press keys to add or remove notes. Hold a step and press a later one to stretch the note (again to tie it over), and hold and let go to copy a step, then tap an empty one to paste. A held step lights its notes on the keys, and longer notes show their tails across the steps. **STEP REC** fills the steps one after another as you play (‹ › to move).
- **A new fit for the DUCK rat:** a proper hoodie with sleeves, baggy denim stacked on Timbs, a backwards fitted, a gold chain and headphones round his neck (the theme colour is on the sleeve stripes and cap button now, not the whole hoodie). Each kick now hits with a BOOM burst, dust off his boots, a puff through the grate and a little platform shake, all as big as the dip. The tunnel is a real arch.
- **Patterns up to 64 bars**, any length you like (÷2 · − · + · ×2), in every editor. A bar strip shows where the notes are and turns the page, and FOLLOW keeps the page on the playhead.
- **RANDOM chop:** 16 slices cut at random places, on the hits where it can. Every tap is a new flip.
- **Zoom the waveform:** pinch to zoom in and out, slide to move, and drag markers to the sample. Double-tap or FIT shows the whole sample again.
- **Metronome:** four sounds (CLICK, WOOD, COWBELL, HAT), level, beat-1 accent, a 1- or 2-bar count-in before recording with a big countdown, and click only while recording (⚙ → AUDIO).
- **⚙ → AUDIO:** choose the output (speaker, headphones, USB interface, HDMI, Bluetooth) and the field recorder's input.
- **⚙ → MIDI:**
  - Play the app from a USB or Bluetooth MIDI keyboard or pad controller, with CCs for filter, LFO, volume and pan.
  - Follow outside MIDI clock and START / STOP.
  - Send clock, and any track's notes on its own channel, to drive outboard gear, timed to what you hear.
- **A clearer SONG page.** Patterns (your loops) on the left, the song (the order they play in) on the right and as a timeline across the top, with the play button's job and what's playing spelled out in words.
- **EXPORT to WAV / FLAC, with stems.** Bounce the song (or a stretch of it, or a pattern × N) faster than real time: WAV or FLAC, 24 / 16-bit, 48 / 44.1 kHz, and optionally a stem per track (dry, so they sum to the mix, or with the master FX printed on each) and a MIDI file of the same bars. It renders the same song steps, automation and ducking as live playback, sample for sample (host-tested), and our own FLAC encoder is checked bit-exact against a decoder and ffmpeg. Files go to *Music/Clamshell Beats/Exports* and **SHARE** sends them on. Automation is now kept per pattern.
- **PATTERNS + SONG.** There are 16 patterns per project, each a pattern for every track (MPC-style sequences). Launch one and it changes exactly on the bar line: the engine swaps it in at the right sample, so it's never late. Chain patterns into a **song** (× repeats, reorder, loop or stop at the end), copy a pattern to start a variation, and save it all with the project.
- **KEY LOCK.** Pick a key and lock it. Every sampler track key-matches to it (new samples too), synth patterns snap into the scale as they play (your notes are kept), and the keys stay in scale. Change the key and everything follows.
- **Characters with real motion:** spring physics (follow-through, anticipation, squash and stretch) for the rat, the cat and BIG DAWG, tuned with an offline motion sim (`tools/anim-sim`).

- **DUCK, a sidechain page for the whole mix.** One key (the kick alone, any track, or a ghost BEAT) ducks any set of tracks: WEIGHT, SQUASH, SNAP, BOUNCE, PUMP and LOUD are real threshold, ratio, attack, release, mix and makeup. There are four presets (BOOM BAP POCKET, HEAVY DILLA PUMP, SUBTLE GLUE, LO-FI GHOST), a gain-reduction meter with the last 3 s of the pump, and an NYC subway rat on the DUCK ST platform. He holds a slice overhead and squashes by the real gain reduction, then rises on the release. The mixer's PUMP moved here (older projects carry over).

- **Sampler: 1 AT A TIME** (the default). Playing a pad silences the pad before it, so chops never pile up; turn it off in PAD EDIT → MUTE to layer them. Mute groups and targets still work either way.
- **Sampler: transpose ALL.** The PITCH − / + buttons switch between the selected pad and **ALL** pads (a track transpose on top of each pad's pitch, saved with the project).
- **Bottom screen:** a status line where the empty NAV band was (track, sample · pad · mode · 1 AT A TIME, key, kit, bar.beat with beat lights), and pads that show their slice's waveform, play mode, mute group, pitch and length.
- **Light themes:** the synth cat's "closed filter" shading no longer spills over the waveform in Pastel and Vintage, and the NAV cursor no longer hides small labels.

- **Sampler**
  - **Faster loading:** MP3/FLAC/OGG/M4A decode as fast as the phone's decoder allows (the old loop capped it at ~10–15× realtime), and key/tempo detection on long songs listens to excerpts (a 4-minute song ~2.5× faster, 10 minutes ~7×). Long files load their first 10 minutes; WAV/AIFF are read directly; a **loading card** shows each step with an estimate and **CANCEL**.
  - **A waveform that tells you things:** each slice in its pad's colour, RMS body inside a peak outline, clip marks, a time ruler, a beat/bar grid from the detected BPM, length · rate · channels · peak, the selected slice's start → end, and the playhead's time.
  - **■ STOP** lights while anything on the sampler sounds and cuts it all (R3 on the controller).
  - **PAD EDIT**, styled like a hardware sampler's backlit LCD with F1–F6 soft keys: tune, fine, level, pan, reverse, warp · attack, decay, release, velocity → level · low-pass cutoff + resonance · **mute groups** (choke: open/closed hat) and two **mute targets** · ONE SHOT / NOTE ON / LOOP and MONO / POLY. Each page has a picture of what it does. Saved with the project.
  - **Pattern lane under the waveform:** tap a step to put the selected pad there, long-press to clear; **SEQ CHOPS** writes the chops in their original order and timing as a starting point; **●** records live, **✕** clears, **SWING** sits right there.
  - **Note repeat fixed:** in NAV mode L1 only switched screens; now L1 hold = note repeat, L1 tap = top screen. RPT on the decks latches with a tap. 16 LEVELS repeats too.
  - **Field recorder:** MIC input (it used the raw source at −52 dBFS), ▶ PLAY the take, KEEP → PADS lays it on a sampler track.
- **Synth:** half the screen is now **a cat in shades making biscuits** on something that suits the sound family (pillow, waterbed, speaker, turntable, keyboard, guitar, slime), and she reads the patch: her tail is the waveform, detune brings a twin, the cutoff is the room's light, resonance buzzes her whiskers, attack/release set her kneading, the LFO flies a moth, octave sets her size, a pitch drop makes her hop, poly notes bring kittens, drive grows a mohawk, noise makes her fur crackle. Turning a knob captions what it does to her.
- **BIG DAWG, redrawn:** a real right-handed kit seen from the crowd (kick front and centre, rack tom on the kick, snare between his knees, hi-hat with his foot on the pedal, crash, floor tom and ride), one shell finish per kit, a rug; proper elbows (two-bone IK) and short bulldog arms; a hoodie, jeans and sneakers. The bodega corner reacts to the kit: shutter rattle and a glowing piece on the kick, brick flash and flapping posters on the snare, dust and the OPEN sign on the hats, a crash lighting the corner, BODEGA neon following the level, a pumping boombox and a rippling puddle.
- **Mixer, rebuilt:** pan moved above the fader and only follows sideways drags (raising a fader from the bottom used to grab the pan); the fader moves relative to your finger with a dB scale and a double-tap to 0 dB; 28-segment LED meters with peak hold and a clip light; a colour band per track.
- **Themes:** two new ones (**Bodega**, navy + neon; **Vintage**, warm light grey) for eight in all; deeper pads and readable muted text in Pastel; Grayscale pads alternate so neighbours separate. Text on any coloured button or tab now picks dark or light by contrast (light themes' selected tabs used to go blank). **⚙ → LOOK** shows each theme as a live preview tile.
- **UI:** small text is centred everywhere (it sat low and clipped in small chips), drum rows show full names, drum pads share one text size, the characters sit on the left of both instrument screens.
- **Engine:** per-pad sound (pan, envelope, SVF filter, reverse, choke, poly, velocity), StopPads, and [min, max, rms] waveform data; host tests cover all of it.
