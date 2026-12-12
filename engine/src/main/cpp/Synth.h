// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Polyphonic 2-oscillator morphing synth. Header-only and Android-free, so it can be tested
// on a desktop (engine/src/test/cpp/synth_test.cpp).
//
// Signal path per voice:
//   osc1 (shape morph) ─┐
//                       ├─ equal-power mix ─ soft drive ─ TPT state-variable LPF ─ amp env ─ out
//   osc2 (shape morph, detune, octave) ─┘
// Modulation (control rate, every kCtrl samples): filter env, key tracking, global LFO
// → {pitch | cutoff | amp | shape}.
//
// Everything here is RT-safe: no allocation, no locks, no syscalls. Parameters arrive already
// validated (finite, clamped) from the JNI layer; setParam clamps again defensively.

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace synth {

constexpr float kPi = 3.14159265358979f;
constexpr float kTwoPi = 6.28318530717959f;
constexpr int kVoices = 16;
constexpr int kUnison = 4;      // oscillator pairs a voice can stack (UNISON)
constexpr int kCtrl = 16;   // control-rate sub-block (3 kHz at 48 kHz): filter coefs, LFO, pitch

// Must match com.thorbox.engine.SynthParam ids. Units are physical (Kotlin owns the knob curves).
enum Param : int {
    Osc1Shape = 0,   // 0..1  sine → tri → saw → square
    Osc2Shape,       // 0..1
    Osc2Detune,      // cents -100..100
    OscMix,          // 0..1  (0 = osc1 only, 1 = osc2 only, equal-power)
    Osc1Octave,      // -3..3
    Osc2Octave,      // -3..3
    CutoffHz,        // 20..20000
    Resonance,       // 0..1
    FilterEnvAmt,    // -1..1  (±5 octaves)
    KeyTrack,        // 0..1
    AmpA, AmpD, AmpS, AmpR,       // ms, ms, 0..1, ms
    FEnvA, FEnvD, FEnvS, FEnvR,   // ms, ms, 0..1, ms
    LfoRateHz,       // 0.05..20
    LfoDepth,        // 0..1
    LfoShape,        // 0 sine, 1 tri, 2 saw, 3 square, 4 sample&hold
    LfoTarget,       // 0 pitch, 1 cutoff, 2 amp, 3 shape
    GainDb,          // -40..+6
    // --- added in 0.7 (ids appended so saved p-locks keep their meaning) ---
    PitchEnvAmt,     // semitones -48..48: the pitch starts this far off and falls back (808 "boom", zaps)
    PitchEnvDecay,   // ms 1..5000
    GlideMs,         // 0..2000: portamento time between notes
    Mono,            // 0 poly, 1 mono (last-note priority; with glide > 0 it's legato: no retrigger)
    Drive,           // 0..1: pre-filter saturation (0 = the original gentle soft clip)
    Noise,           // 0..1: white noise mixed into the oscillators
    // --- added in 0.9 (the big-sound pass) ---
    Unison,          // 1..4: oscillator pairs per note, detuned and spread across the stereo field
    Spread,          // 0..1: how far the unison detunes (±30 ct) and pans (hard L/R at 1)
    FilterType,      // 0 LP12, 1 LP24, 2 HP, 3 BP, 4 NOTCH
    Sub,             // 0..1: a square one octave under oscillator 1
    Chorus,          // 0..1: a Juno-style stereo chorus on the synth's output (0 = off)
    kParamCount
};
enum FilterKind : int { LP12 = 0, LP24, HP, BP, NOTCH, kFilterKinds };

struct ParamRange { float lo, hi, def; };
inline constexpr std::array<ParamRange, kParamCount> kRanges = {{
    {0, 1, 0.66f}, {0, 1, 1.f}, {-100, 100, 7.f}, {0, 1, 0.35f}, {-3, 3, 0}, {-3, 3, 0},
    {20, 20000, 1800.f}, {0, 1, 0.25f}, {-1, 1, 0.45f}, {0, 1, 0.5f},
    {0.5f, 10000, 5}, {1, 10000, 250}, {0, 1, 0.8f}, {1, 10000, 300},
    {0.5f, 10000, 2}, {1, 10000, 350}, {0, 1, 0.15f}, {1, 10000, 300},
    {0.05f, 20, 1.5f}, {0, 1, 0.2f}, {0, 4, 0}, {0, 3, 1}, {-40, 6, -9},
    {-48, 48, 0}, {1, 5000, 80}, {0, 2000, 0}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0},
    {1, 4, 1}, {0, 1, 0}, {0, 4, 0}, {0, 1, 0}, {0, 1, 0},
}};
static_assert(kParamCount <= 64, "p-lock mask is 64 bits");

// ---------- small fast math ----------
inline float fastSin(float x) {   // x in [-π, π], max err ≈ 0.001
    const float B = 4.f / kPi, C = -4.f / (kPi * kPi);
    float y = B * x + C * x * std::fabs(x);
    return 0.225f * (y * std::fabs(y) - y) + y;
}
inline float softClip(float x) {   // Padé tanh approximation, clamped
    x = std::clamp(x, -3.f, 3.f);
    return x * (27.f + x * x) / (27.f + 9.f * x * x);
}
inline float polyBlep(float t, float dt) {
    if (t < dt) { t /= dt; return t + t - t * t - 1.f; }
    if (t > 1.f - dt) { t = (t - 1.f) / dt; return t * t + t + t + 1.f; }
    return 0.f;
}
inline float noteHz(float note) { return 440.f * std::exp2((note - 69.f) / 12.f); }

// Band-limited shape morph. Each segment crossfades two neighbouring waveforms.
inline float oscSample(float t, float dt, float shape) {
    const float s = std::clamp(shape, 0.f, 1.f) * 3.f;
    const int seg = std::min(2, (int)s);
    const float f = s - (float)seg;
    auto sine = [&] { return fastSin(kTwoPi * t - kPi) * -1.f; };     // phase-aligned sine
    auto tri  = [&] { return 1.f - 4.f * std::fabs(t - 0.5f); };
    auto saw  = [&] { return (2.f * t - 1.f) - polyBlep(t, dt); };
    auto sqr  = [&] {
        float v = t < 0.5f ? 1.f : -1.f;
        float t2 = t + 0.5f; if (t2 >= 1.f) t2 -= 1.f;
        return v + polyBlep(t, dt) - polyBlep(t2, dt);
    };
    switch (seg) {
        case 0:  return sine() * (1.f - f) + tri() * f;
        case 1:  return tri() * (1.f - f) + saw() * f;
        default: return saw() * (1.f - f) + sqr() * f;
    }
}

// ---------- envelope ----------
// One-pole segments: attack aims past 1.0 (so it lands in finite time with a natural curve),
// decay and release approach their targets exponentially. Times are "≈ time to 98%".
struct Adsr {
    enum Stage : int { Off = 0, Attack, Decay, Sustain, Release };
    Stage stage = Off;
    float level = 0.f, coef = 0.f, target = 0.f, sustain = 1.f;
    float stageTime = 0.f;   // seconds in current stage (telemetry / animation)

    static float coefFor(float ms, float sr) {
        const float tau = std::max(0.0005f, ms * 0.001f) / 4.f;
        return 1.f - std::exp(-1.f / (tau * sr));
    }
    void gateOn(float a, float d, float s, float sr) {
        sustain = s; stage = Attack; stageTime = 0.f;
        // Aim at 1.25 and stop at 1.0: that's reached after ln(5)·τ, so scale τ to land on `a` ms.
        target = 1.25f; coef = coefFor(a * 2.486f, sr);
        decayCoef = coefFor(d, sr);
    }
    void gateOff(float r, float sr) {
        if (stage == Off) return;
        stage = Release; stageTime = 0.f; target = 0.f; coef = coefFor(r, sr);
    }
    void setSustain(float s) { sustain = s; if (stage == Sustain || stage == Decay) target = s; }
    inline float tick(float dtSec) {
        stageTime += dtSec;
        level += (target - level) * coef;
        if (stage == Attack && level >= 1.f) {
            level = 1.f; stage = Decay; stageTime = 0.f; target = sustain; coef = decayCoef;
        } else if (stage == Decay && std::fabs(level - sustain) < 1e-3f) {
            stage = Sustain; stageTime = 0.f;
        } else if (stage == Release && level < 1e-4f) {
            level = 0.f; stage = Off;
        }
        return level;
    }
private:
    float decayCoef = 0.f;
};

// ---------- TPT state-variable filter (Simper / Zavalishin), multimode ----------
struct Svf {
    float ic1 = 0.f, ic2 = 0.f, a1 = 0.f, a2 = 0.f, a3 = 0.f, k = 2.f;
    void set(float fc, float res, float sr) {
        fc = std::clamp(fc, 20.f, 0.45f * sr);
        setG(std::tan(kPi * fc / sr), 2.f - 1.96f * std::clamp(res, 0.f, 1.f));   // never fully self-oscillates
    }
    void setG(float g, float kk) { k = kk; a1 = 1.f / (1.f + g * (g + k)); a2 = g * a1; a3 = g * a2; }
    inline float process(float v0) { float bp; return run(v0, bp); }   // low-pass
    /** One step: returns the low-pass, [bp] gets the band-pass state (v1). */
    inline float run(float v0, float& bp) {
        const float v3 = v0 - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.f * v1 - ic1; ic2 = 2.f * v2 - ic2;
        bp = v1;
        return v2;
    }
    /** The [kind] of filter (LP24 uses [second] as its next stage). */
    inline float process(float v0, int kind, Svf& second) {
        float bp;
        const float lp = run(v0, bp);
        switch (kind) {
            case LP24: { float b2; return second.run(lp, b2); }
            case HP: return v0 - k * bp - lp;
            case BP: return k * bp;
            case NOTCH: return v0 - k * bp;
            default: return lp;
        }
    }
    void reset() { ic1 = ic2 = 0.f; }
};

// ---------- a Juno-style stereo chorus (one modulated delay, opposite sweeps on L and R) ----------
// Reusable by any instrument on its output. [amount] 0 = bypass (the line keeps listening, so turning it
// on mid-note doesn't replay stale audio); 1 = deep and a little faster.
struct StereoChorus {
    static constexpr int kLen = 4096;              // ≥ 40 ms at 96 kHz
    float buf[2][kLen] = {};
    int w = 0;
    float ph = 0.f, lpL = 0.f, lpR = 0.f;
    void reset() { for (auto& b : buf) std::fill(b, b + kLen, 0.f); w = 0; ph = 0.f; lpL = lpR = 0.f; }
    void process(float* lr, int n, float amount, float sr) {
        const float a = std::clamp(amount, 0.f, 1.f);
        const float rate = 0.45f + 0.4f * a;                         // Hz
        const float centre = 0.0035f * sr, depth = (0.0006f + 0.0016f * a) * sr;
        const float dryG = 1.f - 0.3f * a, wetG = 0.75f * a;
        const float lpk = 1.f - std::exp(-kTwoPi * 7500.f / sr);    // the bucket brigade's dark top end
        for (int i = 0; i < n; ++i) {
            const float l = lr[2 * i], r = lr[2 * i + 1];
            buf[0][w] = l; buf[1][w] = r;
            if (a > 0.f) {
                ph += rate / sr; if (ph >= 1.f) ph -= 1.f;
                const float tri = 1.f - 4.f * std::fabs(ph - 0.5f);   // −1..1
                auto tap = [&](int ch, float d) {
                    float pos = (float)w - d; if (pos < 0.f) pos += (float)kLen;
                    const int i0 = (int)pos; const float fr = pos - (float)i0;
                    const int i1 = (i0 + 1) & (kLen - 1);
                    return buf[ch][i0] + (buf[ch][i1] - buf[ch][i0]) * fr;
                };
                const float wl = tap(0, centre + depth * tri), wr = tap(1, centre - depth * tri);
                lpL += (wl - lpL) * lpk; lpR += (wr - lpR) * lpk;
                // each side hears the other's delay too: the wide Juno sound
                lr[2 * i] = l * dryG + (0.7f * lpL + 0.3f * lpR) * wetG;
                lr[2 * i + 1] = r * dryG + (0.7f * lpR + 0.3f * lpL) * wetG;
            }
            w = (w + 1) & (kLen - 1);
        }
    }
};

struct Voice {
    int note = -1;
    float velocity = 0.f;
    float pitch = 60.f;      // current (gliding) pitch in semitones
    float penv = 0.f;        // pitch envelope, 1 → 0
    float ph1[kUnison] = {}, ph2[kUnison] = {};
    float sub = 0.f;
    float lastCutoff = 1000.f;
    uint64_t stamp = 0;
    Adsr amp, fenv;
    Svf filter, filter2, filterR, filterR2;   // L (or mono), its LP24 stage; the same for R
    void resetOsc(uint32_t& rng) {
        ph1[0] = 0.f; ph2[0] = 0.25f; sub = 0.f;
        // unison partners start at scattered phases, so a stack never starts as one loud, phasey wave
        for (int k = 1; k < kUnison; ++k) {
            rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; ph1[k] = (float)(rng & 0xFFFF) / 65536.f;
            rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; ph2[k] = (float)(rng & 0xFFFF) / 65536.f;
        }
        filter.reset(); filter2.reset(); filterR.reset(); filterR2.reset();
    }
    bool active() const { return amp.stage != Adsr::Off; }
};

struct Telemetry {   // written by the audio thread once per block, read by UI (see AudioEngine)
    float lfoValue = 0, lfoPhase = 0;
    float ampLevel = 0, ampStage = 0, ampStageTime = 0;
    float fenvLevel = 0, fenvStage = 0, fenvStageTime = 0;
    float cutoffHz = 0, activeVoices = 0, newestNote = -1;
    uint64_t notes[2] = {0, 0};   // bitmask of sounding MIDI notes
};

class Synth {
public:
    Synth() { for (int i = 0; i < kParamCount; ++i) base[i] = p[i] = kRanges[i].def; }

    void setSampleRate(float sr) { mSr = std::max(8000.f, sr); }

    // A parameter lock: overrides one param until the next unlocked step ("p-lock").
    void lockParam(int id, float v) {
        if (id < 0 || id >= kParamCount) return;
        p[id] = std::clamp(v, kRanges[id].lo, kRanges[id].hi);
        mLocked |= 1ull << id;
        if (id == AmpS) for (auto& vc : voices) vc.amp.setSustain(p[id]);
        if (id == FEnvS) for (auto& vc : voices) vc.fenv.setSustain(p[id]);
    }
    void unlockAll() {
        if (!mLocked) return;
        for (int i = 0; i < kParamCount; ++i) if (mLocked & (1ull << i)) p[i] = base[i];
        mLocked = 0;
    }

    void setParam(int id, float v) {
        if (id < 0 || id >= kParamCount) return;
        v = std::clamp(v, kRanges[id].lo, kRanges[id].hi);
        base[id] = v;
        if (mLocked & (1ull << id)) return;   // a running lock wins until the next unlocked step
        p[id] = v;
        if (id == AmpS) for (auto& vc : voices) vc.amp.setSustain(v);
        if (id == FEnvS) for (auto& vc : voices) vc.fenv.setSustain(v);
    }
    float param(int id) const { return (id >= 0 && id < kParamCount) ? p[id] : 0.f; }

    void noteOn(int note, float vel) {
        if (note < 0 || note > 127) return;
        if (p[Mono] >= 0.5f) { monoOn(note, vel); return; }
        Voice* v = nullptr;
        for (auto& vc : voices) if (vc.active() && vc.note == note) { v = &vc; break; }   // retrigger same note
        if (!v) for (auto& vc : voices) if (!vc.active()) { v = &vc; break; }
        if (!v) {   // steal: oldest releasing voice first, else oldest overall
            for (auto& vc : voices) if (vc.amp.stage == Adsr::Release && (!v || vc.stamp < v->stamp)) v = &vc;
            if (!v) for (auto& vc : voices) if (!v || vc.stamp < v->stamp) v = &vc;
        }
        const bool wasSilent = !anyActive();
        // Stolen/retriggered voices keep their envelope level and phase, so there's no click.
        if (!v->active()) { v->resetOsc(mRng); v->amp.level = 0.f; v->fenv.level = 0.f; }
        // Poly glide slides from the last played note.
        v->pitch = (p[GlideMs] > 0.f && mLastNote >= 0) ? (float)mLastNote : (float)note;
        trigger(*v, note, vel, true);
        if (wasSilent) { mLfoPhase = 0.f; }   // LFO retrigger on the first note
    }

    void noteOff(int note) {
        if (p[Mono] >= 0.5f) { monoOff(note); return; }
        for (auto& vc : voices)
            if (vc.active() && vc.note == note && vc.amp.stage != Adsr::Release) {
                vc.amp.gateOff(p[AmpR], mSr); vc.fenv.gateOff(p[FEnvR], mSr);
            }
    }
    void allNotesOff() { mHeldCount = 0; for (auto& vc : voices) { vc.amp.gateOff(p[AmpR], mSr); vc.fenv.gateOff(p[FEnvR], mSr); } }
    /** ALL SOUND OFF: every voice silent now, no release (the engine fades the output first, so no click). */
    void killAll() { mHeldCount = 0; for (auto& vc : voices) { vc.amp.stage = Adsr::Off; vc.amp.level = 0.f; vc.fenv.stage = Adsr::Off; vc.fenv.level = 0.f; } }
    bool anyActive() const { for (auto& v : voices) if (v.active()) return true; return false; }

    // Adds into interleaved stereo `out`. Writes mono synth output to `mono` (for the scope) if non-null.
    void render(float* out, float* mono, int n) {
        if (mono) std::fill(mono, mono + n, 0.f);
        for (int off = 0; off < n; off += kBlock) {
            const int len = std::min(kBlock, n - off);
            std::fill(mMix, mMix + 2 * len, 0.f);
            renderVoices(mMix, len);
            mChorus.process(mMix, len, p[Chorus], mSr);
            for (int i = 0; i < len; ++i) {
                out[2 * (off + i)] += mMix[2 * i];
                out[2 * (off + i) + 1] += mMix[2 * i + 1];
                if (mono) mono[off + i] = 0.5f * (mMix[2 * i] + mMix[2 * i + 1]);
            }
        }
        updateTelemetry();
    }

    const Telemetry& telemetry() const { return tel; }

private:
    static constexpr int kBlock = 256;
    float mMix[2 * kBlock] = {};
    StereoChorus mChorus;

    void renderVoices(float* out, int n) {
        const float gain = std::exp2(p[GainDb] / 6.0206f) * 0.5f;   // dB → linear, headroom for chords
        const float mixA = std::cos(p[OscMix] * kPi * 0.5f), mixB = std::sin(p[OscMix] * kPi * 0.5f);
        const float dtSec = 1.f / mSr;
        // Drive: 0 keeps the original ×1.2 soft clip; 1 pushes ×19 into it, with level compensation.
        const float drive = 1.2f * std::exp2(p[Drive] * 4.f), driveComp = 1.f / (1.f + 1.6f * p[Drive]);
        const float noiseAmt = p[Noise], subAmt = p[Sub];
        const int fkind = std::clamp((int)std::lround(p[FilterType]), 0, (int)kFilterKinds - 1);
        // UNISON: U oscillator pairs per note, detuned symmetrically (at least a little, so a stack always
        // thickens) and panned across the field by SPREAD; equal-power, level-matched to a single pair.
        const int U = std::clamp((int)std::lround(p[Unison]), 1, kUnison);
        const float spread = p[Spread];
        float uCents[kUnison], uL[kUnison], uR[kUnison];
        for (int k = 0; k < U; ++k) {
            const float pos = U == 1 ? 0.f : (float)k / (float)(U - 1) * 2.f - 1.f;   // −1..1
            uCents[k] = U == 1 ? 0.f : pos * (6.f + 24.f * spread);
            const float pan = pos * spread;
            const float norm = U == 1 ? 1.f : 1.f / std::sqrt((float)U);
            uL[k] = norm * std::sqrt(2.f) * std::cos((pan + 1.f) * kPi * 0.25f);
            uR[k] = norm * std::sqrt(2.f) * std::sin((pan + 1.f) * kPi * 0.25f);
        }
        const bool stereo = U > 1 && spread > 0.001f;

        for (int off = 0; off < n; off += kCtrl) {
            const int len = std::min(kCtrl, n - off);
            const float lfo = advanceLfo(len) * p[LfoDepth];
            const int target = (int)p[LfoTarget];
            const float lfoPitch = target == 0 ? lfo * 2.f : 0.f;          // ±2 semitones
            const float lfoCut   = target == 1 ? lfo * 4.f : 0.f;          // ±4 octaves
            const float lfoAmp   = target == 2 ? 1.f - 0.5f * (p[LfoDepth] - lfo) : 1.f;   // tremolo in [1-depth, 1]
            const float lfoShape = target == 3 ? lfo * 0.5f : 0.f;
            const float sh1 = std::clamp(p[Osc1Shape] + lfoShape, 0.f, 1.f);
            const float sh2 = std::clamp(p[Osc2Shape] + lfoShape, 0.f, 1.f);

            // Glide and pitch-envelope coefficients for this control block ("time to ≈98 %", like the ADSRs).
            const float glideK = p[GlideMs] > 0.f ? 1.f - std::exp(-(float)len * 4.f / (p[GlideMs] * 0.001f * mSr)) : 1.f;
            const float penvK = std::exp(-(float)len * 4.f / (p[PitchEnvDecay] * 0.001f * mSr));
            for (auto& v : voices) {
                if (!v.active()) continue;
                v.pitch += ((float)v.note - v.pitch) * glideK;
                const float note = v.pitch + lfoPitch + p[PitchEnvAmt] * v.penv;
                v.penv *= penvK;
                float dt1[kUnison], dt2[kUnison];
                for (int k = 0; k < U; ++k) {
                    dt1[k] = std::min(0.49f, noteHz(note + 12.f * p[Osc1Octave] + uCents[k] / 100.f) / mSr);
                    dt2[k] = std::min(0.49f, noteHz(note + 12.f * p[Osc2Octave] + (p[Osc2Detune] - uCents[k]) / 100.f) / mSr);
                }
                const float dtSub = std::min(0.49f, noteHz(note + 12.f * p[Osc1Octave] - 12.f) / mSr);

                const float octs = p[FilterEnvAmt] * 5.f * v.fenv.level * (0.6f + 0.4f * v.velocity)
                                 + p[KeyTrack] * (v.pitch - 60.f) / 12.f + lfoCut;
                v.lastCutoff = std::clamp(p[CutoffHz] * std::exp2(octs), 20.f, 0.45f * mSr);
                v.filter.set(v.lastCutoff, p[Resonance], mSr);
                if (fkind == LP24) v.filter2.setG(std::tan(kPi * v.lastCutoff / mSr), 1.414f);
                if (stereo) { v.filterR.setG(std::tan(kPi * v.lastCutoff / mSr), v.filter.k); if (fkind == LP24) v.filterR2.setG(std::tan(kPi * v.lastCutoff / mSr), 1.414f); }
                const float vgain = gain * (0.3f + 0.7f * v.velocity) * lfoAmp;

                for (int i = 0; i < len; ++i) {
                    float l = 0.f, r = 0.f;
                    for (int k = 0; k < U; ++k) {
                        const float s = mixA * oscSample(v.ph1[k], dt1[k], sh1) + mixB * oscSample(v.ph2[k], dt2[k], sh2);
                        v.ph1[k] += dt1[k]; if (v.ph1[k] >= 1.f) v.ph1[k] -= 1.f;
                        v.ph2[k] += dt2[k]; if (v.ph2[k] >= 1.f) v.ph2[k] -= 1.f;
                        l += s * uL[k]; r += s * uR[k];
                    }
                    if (subAmt > 0.f) {
                        float t2 = v.sub + 0.5f; if (t2 >= 1.f) t2 -= 1.f;
                        const float sq = (v.sub < 0.5f ? 1.f : -1.f) + polyBlep(v.sub, dtSub) - polyBlep(t2, dtSub);
                        l += 0.8f * subAmt * sq; r += 0.8f * subAmt * sq;
                    }
                    v.sub += dtSub; if (v.sub >= 1.f) v.sub -= 1.f;
                    if (noiseAmt > 0.f) { const float nz = noiseAmt * nextRandom(); l += nz; r += nz; }
                    v.fenv.tick(dtSec);
                    const float a = v.amp.tick(dtSec) * vgain;
                    if (stereo) {
                        l = v.filter.process(softClip(l * drive) * driveComp, fkind, v.filter2);
                        r = v.filterR.process(softClip(r * drive) * driveComp, fkind, v.filterR2);
                    } else {
                        l = r = v.filter.process(softClip(l * drive) * driveComp, fkind, v.filter2);
                    }
                    out[2 * (off + i)] += l * a;
                    out[2 * (off + i) + 1] += r * a;
                    if (!v.active()) break;
                }
            }
        }
    }

public:

private:
    void trigger(Voice& v, int note, float vel, bool envelopes) {
        v.note = note; v.velocity = std::clamp(vel, 0.f, 1.f); v.stamp = ++mStamp;
        if (envelopes) {
            v.amp.gateOn(p[AmpA], p[AmpD], p[AmpS], mSr);
            v.fenv.gateOn(p[FEnvA], p[FEnvD], p[FEnvS], mSr);
            v.penv = 1.f;
        }
        mLastNote = note;
    }

    // ---- mono: one voice, last-note priority, held-note stack so releasing returns to the previous key ----
    void monoOn(int note, float vel) {
        for (int i = 0; i < mHeldCount; ++i) if (mHeld[i] == note) { std::copy(mHeld + i + 1, mHeld + mHeldCount, mHeld + i); --mHeldCount; break; }
        if (mHeldCount == kHeld) { std::copy(mHeld + 1, mHeld + kHeld, mHeld); --mHeldCount; }
        mHeld[mHeldCount++] = note;
        Voice& v = voices[0];
        for (int i = 1; i < kVoices; ++i) if (voices[i].active()) { voices[i].amp.gateOff(5.f, mSr); voices[i].fenv.gateOff(5.f, mSr); }
        const bool sounding = v.active() && v.amp.stage != Adsr::Release;
        const bool legato = sounding && p[GlideMs] > 0.f;
        if (!v.active()) { v.resetOsc(mRng); v.amp.level = 0.f; v.fenv.level = 0.f; v.pitch = (float)note; mLfoPhase = 0.f; }
        else if (p[GlideMs] <= 0.f) v.pitch = (float)note;
        trigger(v, note, vel, !legato);
    }
    void monoOff(int note) {
        int i = 0;
        for (; i < mHeldCount; ++i) if (mHeld[i] == note) break;
        if (i == mHeldCount) return;
        std::copy(mHeld + i + 1, mHeld + mHeldCount, mHeld + i); --mHeldCount;
        Voice& v = voices[0];
        if (v.note != note) return;                       // a key that wasn't sounding
        if (mHeldCount > 0) {                             // fall back to the previous held key (legato, no retrigger)
            if (p[GlideMs] <= 0.f) v.pitch = (float)mHeld[mHeldCount - 1];
            trigger(v, mHeld[mHeldCount - 1], v.velocity, false);
        } else if (v.amp.stage != Adsr::Release) {
            v.amp.gateOff(p[AmpR], mSr); v.fenv.gateOff(p[FEnvR], mSr);
        }
    }

    float advanceLfo(int len) {
        const float shape = p[LfoShape];
        mLfoPhase += p[LfoRateHz] * (float)len / mSr;
        if (mLfoPhase >= 1.f) { mLfoPhase -= std::floor(mLfoPhase); mShValue = nextRandom(); }
        const float t = mLfoPhase;
        switch ((int)shape) {
            case 0:  mLfoValue = fastSin(kTwoPi * t - kPi) * -1.f; break;
            case 1:  mLfoValue = 1.f - 4.f * std::fabs(t - 0.5f); break;
            case 2:  mLfoValue = 2.f * t - 1.f; break;
            case 3:  mLfoValue = t < 0.5f ? 1.f : -1.f; break;
            default: mLfoValue = mShValue; break;
        }
        return mLfoValue;
    }
    float nextRandom() {   // xorshift32 → [-1, 1]
        mRng ^= mRng << 13; mRng ^= mRng >> 17; mRng ^= mRng << 5;
        return (float)(mRng & 0xFFFFFF) / 8388607.5f - 1.f;
    }
    void updateTelemetry() {
        const Voice* newest = nullptr;
        int count = 0;
        tel.notes[0] = tel.notes[1] = 0;
        for (auto& v : voices) {
            if (!v.active()) continue;
            ++count;
            tel.notes[v.note >> 6] |= (1ull << (v.note & 63));
            if (!newest || v.stamp > newest->stamp) newest = &v;
        }
        tel.lfoValue = mLfoValue * p[LfoDepth];
        tel.lfoPhase = mLfoPhase;
        tel.activeVoices = (float)count;
        if (newest) {
            tel.ampLevel = newest->amp.level; tel.ampStage = (float)newest->amp.stage; tel.ampStageTime = newest->amp.stageTime;
            tel.fenvLevel = newest->fenv.level; tel.fenvStage = (float)newest->fenv.stage; tel.fenvStageTime = newest->fenv.stageTime;
            tel.cutoffHz = newest->lastCutoff; tel.newestNote = (float)newest->note;
        } else {
            tel.ampLevel = tel.fenvLevel = 0.f; tel.ampStage = tel.fenvStage = 0.f;
            tel.cutoffHz = p[CutoffHz]; tel.newestNote = -1.f;
        }
    }

    std::array<float, kParamCount> p{};
    std::array<float, kParamCount> base{};   // the patch as set by the UI; p = base + any active locks
    uint64_t mLocked = 0;
    std::array<Voice, kVoices> voices{};
    Telemetry tel;
    float mSr = 48000.f;
    float mLfoPhase = 0.f, mLfoValue = 0.f, mShValue = 0.f;
    uint32_t mRng = 0x9E3779B9u;
    uint64_t mStamp = 0;
    int mLastNote = -1;
    static constexpr int kHeld = 16;
    int mHeld[kHeld] = {};
    int mHeldCount = 0;
};

} // namespace synth
