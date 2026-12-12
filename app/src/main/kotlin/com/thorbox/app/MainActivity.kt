// SPDX-License-Identifier: GPL-3.0-or-later
package com.thorbox.app

import android.os.Bundle
import android.view.KeyEvent
import android.view.MotionEvent
import android.view.WindowInsets
import android.view.WindowInsetsController
import android.view.WindowManager
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.runtime.collectAsState
import androidx.lifecycle.Lifecycle
import androidx.lifecycle.lifecycleScope
import androidx.lifecycle.repeatOnLifecycle
import com.thorbox.app.dual.DualScreenController
import com.thorbox.app.ui.RoleContent
import com.thorbox.app.ui.SingleScreenContent
import com.thorbox.app.ui.ThorboxTheme
import kotlinx.coroutines.launch
import androidx.compose.runtime.getValue

class MainActivity : ComponentActivity() {
    private val topOnly = androidx.compose.runtime.mutableStateOf(false)
    private lateinit var screens: DualScreenController
    private val state get() = appState
    private val askMic = registerForActivityResult(androidx.activity.result.contract.ActivityResultContracts.RequestPermission()) { ok -> state.onMicPermission(ok) }

    private val pickFolder = registerForActivityResult(ActivityResultContracts.OpenDocumentTree()) { uri ->
        uri?.let { state.setLibraryRoot(it) }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON)
        screens = DualScreenController(this, state)

        lifecycleScope.launch {
            repeatOnLifecycle(Lifecycle.State.STARTED) {
                state.folderPickRequests.collect { pickFolder.launch(null) }
            }
        }
        lifecycleScope.launch {
            repeatOnLifecycle(Lifecycle.State.STARTED) {
                state.micPermissionRequests.collect { askMic.launch(android.Manifest.permission.RECORD_AUDIO) }
            }
        }
        if (state.library.root.value != null && state.library.items.value.isEmpty()) state.rescanLibrary()
        // UPDATES: a quiet look for a newer dev build once per launch (not on emulators: CI's screenshots stay clean)
        val emulator = android.os.Build.FINGERPRINT.contains("generic") || android.os.Build.PRODUCT.contains("sdk")
        if (savedInstanceState == null && !emulator) state.checkForUpdateOnLaunch()

        setContent {
            ThorboxTheme {
                val second by screens.secondShowing.collectAsState()
                // debug `--ez toponly true`: draw just the top screen, as the Thor's wide panel does
                if (topOnly.value) RoleContent(ScreenRole.SESSION, state)
                else if (second) RoleContent(screens.activityRole(), state)
                else SingleScreenContent(screens.activityRole(), state)
            }
        }
        // The physical controls drive the screens from the start (the NAV cursor lands on the top screen);
        // SELECT + A switches to PLAY, where they play the instrument. ⚙ → CONTROLS → START IN NAV.
        if (savedInstanceState == null && state.navDefault.value) state.input.setNav(true)
        applyLaunchExtras(intent)
        // Only after setContent: before it the window has no DecorView, and asking for its insets
        // controller crashes (NPE inside PhoneWindow) on Android 13.
        hideSystemBars()
    }

    // Touching the other screen moves window focus there, and Android brings the status bar back on
    // this one. Hide it again whenever focus changes, in either direction.
    override fun onWindowFocusChanged(hasFocus: Boolean) { super.onWindowFocusChanged(hasFocus); hideSystemBars() }
    override fun onResume() { super.onResume(); hideSystemBars() }

    override fun onNewIntent(intent: android.content.Intent) { super.onNewIntent(intent); applyLaunchExtras(intent) }

    /** `--es view DRUM --es deck FX`: open a given view/deck (used by the emulator smoke test; harmless otherwise). */
    private fun applyLaunchExtras(i: android.content.Intent?) {
        // The launcher activity is exported: in release builds no other app may drive it with extras.
        if (!BuildConfig.DEBUG) return
        i?.getStringExtra("view")?.let { v -> TopView.entries.firstOrNull { it.name == v }?.let(state::selectTop) }
        i?.getStringExtra("deck")?.let { d -> com.thorbox.model.Deck.entries.firstOrNull { it.name == d }?.let(state::selectDeck) }
        if (i?.hasExtra("drumstep") == true) state.setDrumStepMode(i.getBooleanExtra("drumstep", false))   // CI: the DRUMS deck in STEP / PLAY
        i?.getStringExtra("add")?.let { k -> com.thorbox.model.TrackKind.entries.firstOrNull { it.name == k }?.let(state::addTrack) }
        // CI: load a file from the app's own external folder through the real load path (decoder → analysis → chop)
        i?.getStringExtra("loadfile")?.let { p -> val f = java.io.File(p); state.load(android.net.Uri.fromFile(f), f.name) }
        if (i?.hasExtra("fx") == true) i.getIntExtra("fx", -1).let { id -> if (id >= 0) state.groove.fxDown(id, 0.6f, 0.6f) else for (k in 0 until com.thorbox.engine.NativeEngine.Fx.COUNT) state.groove.fxUp(k) }
        if (i?.hasExtra("nav") == true) state.input.setNav(i.getBooleanExtra("nav", false))
        if (i?.hasExtra("settings") == true) i.getIntExtra("settings", -1).let { t -> state.showSettings.value = t >= 0; if (t >= 0) state.settingsTab.intValue = t }
        if (i?.getBooleanExtra("scratch", false) == true) { state.projects.enterScratch(); state.showWelcome.value = false }   // tours never touch your projects
        if (i?.getBooleanExtra("demo", false) == true) state.loadDemo()
        if (i?.getBooleanExtra("dice", false) == true) {                                    // fill every track with a pattern
            for (t in 0 until com.thorbox.model.TRACK_COUNT) if (state.trackKind(t) != com.thorbox.model.TrackKind.EMPTY) state.groove.diceNotes(t)
        }
        i?.getStringExtra("synth")?.let { n ->
            val name = n.replace('_', ' ')
            if (name == "INIT") state.loadSynthPreset(com.thorbox.model.SynthPreset("INIT", com.thorbox.model.SynthCategory.KEYS, com.thorbox.model.SynthPatch()))
            else state.presets.allSynth().firstOrNull { it.name == name }?.let(state::loadSynthPreset)
        }
        i?.getStringExtra("kit")?.let { n -> state.presets.allKits().firstOrNull { it.name == n.replace('_', ' ') }?.let(state.drums::loadKit) }
        if (i?.hasExtra("drumpage") == true) state.drums.page.intValue = i.getIntExtra("drumpage", 0).coerceIn(0, 2)
        if (i?.hasExtra("latch") == true) i.getIntExtra("latch", -1).let { id -> if (id in 0 until com.thorbox.engine.NativeEngine.Fx.COUNT) state.groove.toggleLatch(id, 0.3f, 0.7f) }
        if (i?.getBooleanExtra("dry", false) == true) state.groove.stopAll()
        // recorder test hooks: open the sheet + start / stop a take (the mic permission must already be granted)
        if (i?.getBooleanExtra("recstart", false) == true) { state.showMic.value = true; if (!state.mic.recording.value) state.toggleMicRecording() }
        if (i?.getBooleanExtra("recstop", false) == true && state.mic.recording.value) state.toggleMicRecording()
        i?.getStringExtra("levels")?.let { m -> com.thorbox.app.levels.LevelMode.entries.firstOrNull { it.name == m }?.let(state::setLevels) }
        if (i?.hasExtra("fxxy") == true) state.groove.fxXyMode.value = i.getBooleanExtra("fxxy", false)
        // CI: a synth page (OSC … WIDE) and a factory sound by name
        i?.getStringExtra("synthpage")?.let { n -> com.thorbox.app.synth.SynthPage.entries.firstOrNull { it.name == n }?.let { state.synthPage.value = it } }
        i?.getStringExtra("synthpreset")?.let { n -> com.thorbox.model.FactoryPresets.synth.firstOrNull { it.name == n.replace('_', ' ') }?.let(state::loadSynthPreset) }
        // CI: the KEYS deck's CHORDS layout; chordkey = hold that key (0..11, −1 lets go), chordtype / chordext = buttons
        if (i?.hasExtra("chords") == true) state.chords.layoutChords.value = i.getBooleanExtra("chords", false)
        if (i?.hasExtra("chordtype") == true) i.getIntExtra("chordtype", -1).let { t -> state.chords.setTypes(com.thorbox.app.groove.ChordType.entries.getOrNull(t)?.let { listOf(it) } ?: emptyList()) }
        if (i?.hasExtra("chordext") == true) i.getIntExtra("chordext", -1).let { e -> state.chords.setExts(com.thorbox.app.groove.ChordExt.entries.getOrNull(e)?.let { setOf(it) } ?: emptySet()) }
        if (i?.hasExtra("chordstyle") == true) com.thorbox.app.groove.PlayStyle.entries.getOrNull(i.getIntExtra("chordstyle", 0))?.let(state.chords::setStyle)
        if (i?.hasExtra("chordkey") == true) i.getIntExtra("chordkey", -1).let { k -> if (k in 0..11) state.chords.press(k, 0.85f) else state.chords.stop() }
        if (i?.hasExtra("turntable") == true) state.groove.scratchMode.value = i.getBooleanExtra("turntable", false)   // CI: the SCRATCH deck
        if (i?.hasExtra("meters") == true) state.setMiniMeters(i.getBooleanExtra("meters", false))
        if (i?.hasExtra("controlmap") == true) state.showControllerMap.value = i.getBooleanExtra("controlmap", false)
        if (i?.hasExtra("padedit") == true) i.getIntExtra("padedit", -1).let { pg -> state.showPadEdit.value = pg >= 0; if (pg >= 0) state.padEditPage.intValue = pg.coerceIn(0, 4) }
        if (i?.hasExtra("mic") == true) state.showMic.value = i.getBooleanExtra("mic", false)
        // `--ez duckdemo true`: DUCK keyed off the drum track's kick, the sampler + synth dipping (BOOM BAP POCKET)
        if (i?.getBooleanExtra("duckdemo", false) == true) state.groove.setDuck {
            com.thorbox.model.DuckSettings(source = state.drumTrack.intValue, sourceSlot = 0,
                targets = (1 shl state.samplerTrack.intValue) or (1 shl state.synthTrack.intValue)).withPreset(com.thorbox.model.DuckPresets.all[0])
        }
        i?.getStringExtra("duckpreset")?.let { n -> com.thorbox.model.DuckPresets.all.firstOrNull { it.name == n.replace('_', ' ') }?.let { p -> state.groove.setDuck { it.withPreset(p) } } }
        // `--ez songdemo true`: patterns 2 and 3 copied from 1, a 4-step song (1 ×2 · 2 · 3) · `--ez keylock true|false`
        if (i?.getBooleanExtra("songdemo", false) == true) {
            val g = state.groove
            g.copyPattern(0, 1); g.copyPattern(0, 2)
            g.song.value = emptyList(); g.addSongStep(0); g.setRepeats(0, 2); g.addSongStep(1); g.addSongStep(2); g.addSongStep(0)
            g.setSongMode(true)
        }
        if (i?.getBooleanExtra("stepdemo", false) == true) {                                // the STEP deck mid-edit, for the screenshots
            val g = state.groove
            g.clear(g.synthT)
            g.writeStep(0, intArrayOf(60, 64, 67), 0.9f); g.holdStep(0); g.holdStep(3); g.releaseStep(3, false); g.releaseStep(0, false)
            g.writeStep(4, intArrayOf(62), 0.8f); g.writeStep(6, intArrayOf(65), 0.8f)
            if (!g.stepRec.value) g.toggleStepRec()
            g.stepRecPos.intValue = 8
        }
        if (i?.hasExtra("eqdemo") == true) {                                                // the EQ page mid-mix, for the screenshots
            val t = i.getIntExtra("eqdemo", -1)
            if (t >= 0 && state.trackKind(t) != com.thorbox.model.TrackKind.EMPTY) {
                state.groove.setEq(t) { com.thorbox.app.groove.TrackEq.classic(hpHz = 70f, hp24 = true, lowDb = 2.5f, lowHz = 110f, midDb = -4f, midHz = 420f, midQ = 1.4f,
                    highDb = 3f, highHz = 9000f, lpHz = 15000f).band(4) { com.thorbox.app.groove.EqBand(true, shape = com.thorbox.app.groove.EqShape.BELL,
                    hz = 2800f, db = -3f, q = 3f, dynDb = -6f, threshDb = -30f) } }
                state.selectTop(TopView.MIX)
            }
            state.mixEq.intValue = t
        }
        i?.getStringExtra("masterpreset")?.let { n -> com.thorbox.app.groove.MasterBus.PRESETS.firstOrNull { it.first == n.replace('_', ' ') }?.let { state.groove.setMasterBus(it.second) } }
        if (i?.hasExtra("instpicker") == true) {                                             // PHOSPHOR's instrument picker (-2 closes it)
            state.instrumentPicker.intValue = i.getIntExtra("instpicker", PICKER_CLOSED)
            if (state.instrumentPicker.intValue != PICKER_CLOSED) state.selectTop(TopView.MIX)
        }
        if (i?.hasExtra("stems") == true) {                                                  // STEMS sheet for a track (-1 closes it)
            val t = i.getIntExtra("stems", -1)
            if (t >= 0) { state.selectTop(TopView.SAMPLER); state.stems.open(t) } else state.stems.close()
        }
        if (i?.getBooleanExtra("stemsgo", false) == true) state.stems.split(state.stems.sheet.intValue.takeIf { it >= 0 } ?: state.samplerTrack.intValue)
        if (i?.getBooleanExtra("stemstracks", false) == true) state.stems.sheet.intValue.takeIf { it >= 0 }?.let { state.stems.toTracks(it) }
        if (i?.hasExtra("master") == true) { state.showMaster.value = i.getBooleanExtra("master", false); if (state.showMaster.value) state.selectTop(TopView.MIX) }
        if (i?.hasExtra("resample") == true) state.exporter.showResample.value = i.getBooleanExtra("resample", false)
        if (i?.getBooleanExtra("resamplego", false) == true) {                                  // RESAMPLE with the sheet's choices
            state.exporter.showResample.value = false
            state.exporter.startResample(state.exporter.resample.value)?.let { android.util.Log.w("Thorbox", "resample refused: $it") }
        }
        if (i?.hasExtra("keylock") == true) state.setLockAll(i.getBooleanExtra("keylock", false))
        if (i?.hasExtra("keysheet") == true) state.showKeySheet.value = i.getBooleanExtra("keysheet", false)
        if (i?.hasExtra("exportsheet") == true) state.exporter.showSheet.value = i.getBooleanExtra("exportsheet", false)
        // `--es exportnow pattern|song[-flac][-stems][-fx][-midi]`: start an export right away (CI checks the files)
        i?.getStringExtra("exportnow")?.let { k ->
            val o = com.thorbox.app.export.Exporter.Options(
                what = if (k.contains("song")) com.thorbox.app.export.Exporter.What.SONG else com.thorbox.app.export.Exporter.What.PATTERN, loops = 2,
                format = if (k.contains("flac")) com.thorbox.app.export.Exporter.Format.FLAC else com.thorbox.app.export.Exporter.Format.WAV,
                stems = k.contains("stems"), fxOnStems = k.contains("fx"), midi = k.contains("midi"))
            state.exporter.start(o)?.let { android.util.Log.w("Thorbox", "export: not started: $it") }
        }
        if (i?.hasExtra("toponly") == true) topOnly.value = i.getBooleanExtra("toponly", false)
        if (i?.getBooleanExtra("play", false) == true && !state.groove.playing.value) state.groove.togglePlay()
        if (i?.hasExtra("play") == true && !i.getBooleanExtra("play", true) && state.groove.playing.value) state.groove.togglePlay()
    }

    override fun onStart() {
        super.onStart()
        state.startEngine()
        screens.start()
    }

    override fun onStop() {
        screens.stop()
        state.stopEngine()   // M4 (transport) moves the engine into a foreground Service so audio survives this
        super.onStop()
    }

    // androidx.core marks ComponentActivity.dispatchKeyEvent @RestrictTo, so lint flags the plain
    // super call. It's a known false positive: we only forward to the framework implementation.
    @android.annotation.SuppressLint("RestrictedApi")
    override fun dispatchKeyEvent(event: KeyEvent): Boolean =
        state.input.onKey(event) || super.dispatchKeyEvent(event)

    override fun dispatchGenericMotionEvent(ev: MotionEvent): Boolean =
        state.input.onGenericMotion(ev) || super.dispatchGenericMotionEvent(ev)
}

/** Full-screen: hide status + navigation bars (swipe to peek). Call after setContent/setContentView. */
fun android.app.Activity.hideSystemBars() {
    window.decorView   // forces the DecorView to exist, so the controller below is never null-backed
    window.insetsController?.let {
        it.hide(WindowInsets.Type.systemBars())
        it.systemBarsBehavior = WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE
    }
}
