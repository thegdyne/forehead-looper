#pragma once

#include "../../library/rumination-lab/sound/Capacitors.h"
#include "../../library/rumination-lab/sound/Glide.h"
#include "../../library/rumination-lab/sound/Looper.h"
#include "../../library/rumination-lab/sound/Lorenz.h"
#include "Effects.h"
#include "Parameters.h"
#include <atomic>
#include <chrono>
#include <cstdint>
#include <numbers>
#include <tuple>
#include <type_traits>
#include <utility>

// ForeHead Looper. Input level, the loop and its four heads (Looper.h), the effects (Effects.h),
// the Lorenz modulation of the heads and of F1 to F6 (Lorenz.h), and Monitor Balance. The loop
// records only the input. The effects come after it: they hear the input (Input Send) and each head
// (its FX Send), and are added on top of the output. Each head has a capacitor (Capacitors.h). The page
// (ui/index.html) is the v25 mock-up with an input meter. Mark 2 to 4 set their head to loop what
// was just heard (followMarks).
namespace capsule
{
using rumination::Capacitors, rumination::Looper, rumination::Lorenz;

// The window's opening size, 0.8 of the page's stage (1180 x 990): the page scales itself to fit.
inline constexpr int editorWidth = 944;
inline constexpr int editorHeight = 792;

// How far the Lorenz sources move one head's controls: -1 to 1, 1 being the control's whole range.
struct HeadModulation
{
    float position = 0.0f, size = 0.0f, pitch = 0.0f, volume = 0.0f, pan = 0.0f;
};

struct Settings
{
    float inputDb = 0.0f;
    bool inputMuted = false;   // nothing comes in: to hear, to the effects or to record
    float mix = 1.0f;   // Monitor Balance: 0 input, 0.5 both at full level, 1 loop
    Looper::Settings loop;
    float lorenzSpeed = 0.85f;
    std::array<HeadModulation, Looper::headCount> modulation {};
    std::array<float, Looper::headCount> sends { 1.0f, 1.0f, 1.0f, 1.0f };   // each head to the effects, 0 to 1
    std::array<bool, Looper::headCount> mutes {};
    std::array<bool, Looper::headCount> marks {};   // Mark 2 to 4, pressed; head 1 has none
    float markSeconds = 1.5f;                       // how much a mark takes
    float tempo = 120.0f;                           // when the host has none
    Effects::Settings effects;
    std::array<float, Effects::faderCount> faderModulation {};   // of the mode that is on
    Capacitors::Settings capacitors;
};

class Capsule
{
public:
    // Each copy of the plugin starts the Lorenz at its own place on the attractor, so two copies
    // don't move together (Sloth No More's freshSeed).
    Capsule() : Capsule (freshSeed()) {}
    explicit Capsule (std::uint32_t seed)
    {
        // Up to about 40 s of the attractor's own time, in small steps: it stays on the attractor.
        for (auto step = seed % 4000u; step > 0; --step)
            lorenz.advance (0.01, 1.0);
    }

    // The loop plays on with nothing coming in. An hour, not infinity: release builds use fast maths,
    // where infinity isn't safe to give the VST3 wrapper.
    static constexpr double tailSeconds = 3600.0;
    // The loop itself isn't saved, so a project mustn't come back recording, or pressing buttons.
    static constexpr std::array notSaved {
        param::recToggle.id, param::clearLoop.id,
        param::markHead2.id, param::markHead3.id, param::markHead4.id,
        param::trigHead1.id, param::trigHead2.id, param::trigHead3.id, param::trigHead4.id,
        param::resetKnobs1.id, param::resetKnobs2.id, param::resetKnobs3.id, param::resetKnobs4.id,
        param::resetMods1.id, param::resetMods2.id, param::resetMods3.id, param::resetMods4.id,
        param::capTrig1.id, param::capTrig2.id, param::capTrig3.id, param::capTrig4.id, param::capReset.id,
        param::fine.id, param::fxReset.id, param::fxModReset.id,
    };
    static constexpr const params::BoolParameter* midiFine = &param::fine;

    // One control on the page, three parameters: a CC for any of them moves the one whose mode is
    // on, so F1 to F6, B1 to B3 and Type always do what the page shows.
    static constexpr const params::SteppedParameter* midiSelector = &param::preMode;
    static constexpr std::array<std::array<const char*, Effects::modeCount>, 10> midiShared { {
        { param::revSize.id, param::dlyTime.id, param::slipTime.id },
        { param::revDecay.id, param::dlyFeedback.id, param::slipFeedback.id },
        { param::revPredelay.id, param::dlyPingpong.id, param::slipPitch.id },
        { param::revTone.id, param::dlyDamping.id, param::slipTone.id },
        { param::revShim.id, param::dlyFlutter.id, param::slipHarmony.id },
        { param::revAmt.id, param::dlyAmt.id, param::slipAmt.id },
        { param::revWetOn.id, param::dlyWetOn.id, param::slipWetOn.id },
        { param::revFreeze.id, param::dlyHold.id, param::slipHold.id },
        { param::revRoute.id, param::dlySync.id, param::slipDirection.id },
        { param::revType.id, param::dlyDiv.id, param::slipInterval.id },
    } };

    template <typename Get>
    static Settings read (Get&& get) noexcept
    {
        const auto head = [&] (const auto& pos, const auto& size, const auto& pitch, const auto& vol, const auto& loop, const auto& trig) {
            return Looper::HeadSettings { get (pos) / 100.0f, get (size) / 100.0f, get (pitch), get (vol) / 100.0f, get (loop) >= 0.5f, get (trig) >= 0.5f };
        };
        // As the page does: the middle of an attenuverter is off.
        const auto amount = [&] (const auto& attenuverter) {
            const auto value = get (attenuverter) / 100.0f;
            return std::abs (value) < 0.01f ? 0.0f : value;
        };
        const auto modulation = [&] (const auto& pos, const auto& size, const auto& pitch, const auto& vol, const auto& pan) {
            return HeadModulation { amount (pos), amount (size), amount (pitch), amount (vol), amount (pan) };
        };
        const auto index = [&] (const auto& stepped) { return static_cast<int> (std::lround (get (stepped))); };
        const auto isOn = [&] (const auto& button) { return get (button) >= 0.5f; };
        Effects::Settings fx;
        fx.mode = static_cast<std::size_t> (std::clamp (index (param::preMode), 0, static_cast<int> (Effects::modeCount) - 1));
        for (std::size_t m = 0; m < Effects::modeCount; ++m)
            for (std::size_t f = 0; f < Effects::faderCount; ++f)
                fx.faders[m][f] = get (*faders[m][f]);
        // Wet On is no longer a control: Wet Mix at 0 does the same.
        fx.on = { true, true, true };
        fx.hold = { isOn (param::revFreeze), isOn (param::dlyHold), isOn (param::slipHold) };
        fx.inputSend = get (param::inputSend) / 127.0f;
        fx.revType = index (param::revType);
        // The knob, not where the modulation takes it: at 0 the type keeps its own gap.
        fx.revOwnPreDelay = get (param::revPredelay) < 0.5f;
        fx.dlySync = index (param::dlySync) > 0;
        fx.dlyDivision = index (param::dlyDiv);
        fx.slipDirection = index (param::slipDirection);
        fx.slipInterval = index (param::slipInterval);
        using namespace param;
        return {
            get (inputLevel),
            isOn (inputMute),
            get (param::mix) / 100.0f,
            { get (recToggle) >= 0.5f,
              get (clearLoop) >= 0.5f,
              isOn (recAutoOn) ? Looper::Auto::start : Looper::Auto::off,
              std::pow (10.0f, get (recThreshold) / 20.0f),
              { head (head1Pos, head1Size, head1Pitch, head1Vol, head1Loop, trigHead1),
                head (head2Pos, head2Size, head2Pitch, head2Vol, head2Loop, trigHead2),
                head (head3Pos, head3Size, head3Pitch, head3Vol, head3Loop, trigHead3),
                head (head4Pos, head4Size, head4Pitch, head4Vol, head4Loop, trigHead4) },
              get (param::overdubFade) / 100.0f },
            get (param::lorenzSpeed),
            { modulation (modHead1Pos, modHead1Size, modHead1Pitch, modHead1Vol, modHead1Pan),
              modulation (modHead2Pos, modHead2Size, modHead2Pitch, modHead2Vol, modHead2Pan),
              modulation (modHead3Pos, modHead3Size, modHead3Pitch, modHead3Vol, modHead3Pan),
              modulation (modHead4Pos, modHead4Size, modHead4Pitch, modHead4Vol, modHead4Pan) },
            { get (head1Send) / 127.0f, get (head2Send) / 127.0f, get (head3Send) / 127.0f, get (head4Send) / 127.0f },
            { isOn (head1Mute), isOn (head2Mute), isOn (head3Mute), isOn (head4Mute) },
            { false, isOn (markHead2), isOn (markHead3), isOn (markHead4) },
            get (markTime) / 1000.0f,
            get (param::tempo),
            fx,
            { amount (modF1), amount (modF2), amount (modF3), amount (modF4), amount (modF5), amount (modF6) },
            { { isOn (capTrig1), isOn (capTrig2), isOn (capTrig3), isOn (capTrig4) }, isOn (capReset), get (capMix) / 100.0f }
        };
    }

    void prepare (double sampleRate, const Settings& settings)
    {
        rate = sampleRate;
        looper.prepare (sampleRate);
        effects.prepare (sampleRate);
        if (std::abs (sampleRate - capacitorRate) > 1.0e-6)
        {
            capacitorRate = sampleRate;
            capacitors.prepare (sampleRate);
        }
        glide = static_cast<float> (1.0 - std::exp (-1.0 / (0.01 * sampleRate)));
        gain = gainOf (settings);
        mix = settings.mix;
    }

    // The host's tempo, for a synced delay. Before process. Without one (the standalone app) it is
    // the page's tempo box.
    void setTempo (double beatsPerMinute) noexcept
    {
        tempo = std::clamp (beatsPerMinute, 40.0, 240.0);
        tempoFromHost.store (true, std::memory_order_relaxed);
    }

    // In place, stereo. The loop is mono: both sides of the input go into it.
    void process (float* left, float* right, int samples, const Settings& settings) noexcept
    {
        if (!tempoFromHost.load (std::memory_order_relaxed))
            tempo = static_cast<double> (settings.tempo);
        shownTempo.store (static_cast<float> (tempo), std::memory_order_relaxed);
        const auto gainTo = gainOf (settings);
        float peakL = 0.0f, peakR = 0.0f, outPeakL = 0.0f, outPeakR = 0.0f;
        for (int i = 0; i < samples; ++i)
        {
            // The modulation moves every 32 samples, under a millisecond.
            if (i % modulationSamples == 0)
            {
                const auto seconds = std::min (modulationSamples, samples - i) / rate;
                capacitors.advance (seconds, settings.capacitors, lorenz);
                lorenz.advance (seconds, settings.lorenzSpeed, rho());
                auto moved = modulated (settings);
                // Rec Mode stays as it was when the recording began, until that is a loop.
                if (looper.state() == Looper::State::recording)
                    moved.automatic = recMode;
                recMode = moved.automatic;
                looper.update (moved);
                aimSends (settings, moved);
                effects.set (modulatedEffects (settings));
            }
            gain += (gainTo - gain) * glide;
            mix += (settings.mix - mix) * glide;
            // A broken value (NaN, infinity) is silence, and nothing absurd gets in: neither can
            // reach the loop, where it would stay.
            const auto sane = [] (float x) { return rumination::isSane (x) ? std::clamp (x, -100.0f, 100.0f) : 0.0f; };
            const auto l = sane (left[i]) * gain, r = sane (right[i]) * gain;
            peakL = std::max (peakL, std::abs (l));
            peakR = std::max (peakR, std::abs (r));
            const auto mono = 0.5f * (l + r);
            capacitors.listen (mono);
            Frame sent;
            float burst = 0.0f;
            const auto loop = looper.play ([&] (std::size_t h, float sample, bool wentRound) {
                auto& send = sends[h];
                // Last in the head's path, so a mute stops a burst too. The head keeps its place.
                send.heard += (send.heardTarget - send.heard) * glide;
                const auto shaped = send.heard * capacitors.process (h, sample, wentRound);
                send.level += (send.levelTarget - send.level) * glide;
                send.left += (send.leftTarget - send.left) * glide;
                send.right += (send.rightTarget - send.right) * glide;
                sent.left += shaped * send.level * send.left;
                sent.right += shaped * send.level * send.right;
                burst += send.heard * send.level * capacitors.takeSend();
                return shaped;
            });
            const auto [wet, dry, fromInput] = effects.process ({ l, r }, sent, burst);
            looper.record (mono, std::max (std::abs (l), std::abs (r)));
            // Each half of Monitor Balance only turns the other side down.
            const auto hearInput = std::min (1.0f, 2.0f * (1.0f - mix)), hearLoop = std::min (1.0f, 2.0f * mix);
            // DLY and SLIP turn down only what is sent to them: the rest of the input and of a head
            // stays up.
            const auto inputKept = 1.0f - (1.0f - dry) * fromInput;
            left[i] = ceiling (inputKept * l * hearInput + dry * sent.left * hearLoop + (loop.left - sent.left) * hearLoop + wet.left);
            right[i] = ceiling (inputKept * r * hearInput + dry * sent.right * hearLoop + (loop.right - sent.right) * hearLoop + wet.right);
            // Nothing broken goes out either: the effects could make one. A bit check, for fast maths.
            if (!rumination::isSane (left[i]) || !rumination::isSane (right[i]))
                left[i] = right[i] = 0.0f;
            outPeakL = std::max (outPeakL, std::abs (left[i]));
            outPeakR = std::max (outPeakR, std::abs (right[i]));
        }
        looper.publish();
        followMarks (settings);
        const auto position = lorenz.position();
        for (std::size_t i = 0; i < position.size(); ++i)
            lorenzAt[i].store (position[i], std::memory_order_relaxed);
        shownRho.store (static_cast<float> (rho()), std::memory_order_relaxed);
        for (std::size_t h = 0; h < Capacitors::count; ++h)
        {
            shownCharge[h].store (capacitors.charge (h), std::memory_order_relaxed);
            shownBurst[h].store (capacitors.burst (h), std::memory_order_relaxed);
            const auto t = capacitors.thrown (h);
            const std::array values { t.position, t.size, t.semitones, t.pan };
            for (std::size_t i = 0; i < values.size(); ++i)
                shownThrow[h * values.size() + i].store (values[i], std::memory_order_relaxed);
        }
        raise (inputL, peakL);
        raise (inputR, peakR);
        raise (outputL, outPeakL);
        raise (outputR, outPeakR);
    }

    // After process: the controls a mark moves, for the plugin to set.
    template <typename Out>
    void takeMoves (Out&& out) noexcept
    {
        static constexpr std::array positions { &param::head1Pos, &param::head2Pos, &param::head3Pos, &param::head4Pos };
        static constexpr std::array sizes { &param::head1Size, &param::head2Size, &param::head3Size, &param::head4Size };
        static constexpr std::array volumes { &param::head1Vol, &param::head2Vol, &param::head3Vol, &param::head4Vol };
        static constexpr std::array loops { &param::head1Loop, &param::head2Loop, &param::head3Loop, &param::head4Loop };
        for (std::size_t h = 0; h < marks.size(); ++h)
            if (std::exchange (marks[h].moves, false))
            {
                out (*positions[h], marks[h].position);
                out (*sizes[h], marks[h].size);
                out (*volumes[h], 50.0f);
                out (*loops[h], 1.0f);
            }
    }

    // For the page (onLive in ui/index.html), from the message thread.
    template <typename Out>
    void live (Out&& out)
    {
        // The input's peaks since the last call, after Input.
        const std::array input { inputL.exchange (0.0f, std::memory_order_relaxed), inputR.exchange (0.0f, std::memory_order_relaxed) };
        out ("input", input);
        // The output's peaks since the last call, as the host gets it.
        const std::array output { outputL.exchange (0.0f, std::memory_order_relaxed), outputR.exchange (0.0f, std::memory_order_relaxed) };
        out ("output", output);
        // 0 empty, 1 recording, 2 playing, 3 overdubbing, 4 waiting for the threshold; the loop's length in seconds; the rate.
        const std::array state { static_cast<float> (looper.state()) };
        out ("state", state);
        const std::array length { static_cast<float> (looper.seconds()), static_cast<float> (looper.sampleRate()) };
        out ("length", length);
        std::array<float, Looper::headCount> at {}, on {};
        for (std::size_t h = 0; h < at.size(); ++h)
        {
            at[h] = looper.headAt (h);
            on[h] = looper.headOn (h) ? 1.0f : 0.0f;
        }
        out ("heads", at);
        out ("playing", on);
        std::array<float, Looper::headCount> marked {};
        for (std::size_t h = 0; h < marked.size(); ++h)
            marked[h] = shownMark[h].load (std::memory_order_relaxed) ? 1.0f : 0.0f;
        out ("marks", marked);
        // During the recording, where each mark was pressed, in seconds; -1 for none.
        std::array<float, Looper::headCount> markedAt {};
        for (std::size_t h = 0; h < markedAt.size(); ++h)
            markedAt[h] = shownMarkAt[h].load (std::memory_order_relaxed);
        out ("markedAt", markedAt);
        // The capacitors: charge and burst, each 0 to 1, and for each head how far its position,
        // size, pitch and pan are thrown. Then the attractor's rho, and where it is: x, y, z.
        const auto send = [&] (const char* name, const auto& values) {
            std::array<float, std::tuple_size_v<std::remove_cvref_t<decltype (values)>>> now {};
            for (std::size_t i = 0; i < now.size(); ++i)
                now[i] = values[i].load (std::memory_order_relaxed);
            out (name, now);
        };
        send ("charge", shownCharge);
        send ("burst", shownBurst);
        send ("thrown", shownThrow);
        const std::array rest { shownRho.load (std::memory_order_relaxed) };
        out ("rho", rest);
        std::array<float, 3> attractor {};
        for (std::size_t i = 0; i < attractor.size(); ++i)
            attractor[i] = lorenzAt[i].load (std::memory_order_relaxed);
        out ("lorenz", attractor);
        // Beats a minute, and whether the host says so.
        const std::array beats { shownTempo.load (std::memory_order_relaxed), tempoFromHost.load (std::memory_order_relaxed) ? 1.0f : 0.0f };
        out ("tempo", beats);
        looper.takeWave (wave);
        out ("wave", wave);
    }

private:
    static constexpr int modulationSamples = 32;

    // F1 to F6 in each mode.
    static constexpr std::array<std::array<const params::FloatParameter*, Effects::faderCount>, Effects::modeCount> faders { {
        { &param::revSize, &param::revDecay, &param::revPredelay, &param::revTone, &param::revShim, &param::revAmt },
        { &param::dlyTime, &param::dlyFeedback, &param::dlyPingpong, &param::dlyDamping, &param::dlyFlutter, &param::dlyAmt },
        { &param::slipTime, &param::slipFeedback, &param::slipPitch, &param::slipTone, &param::slipHarmony, &param::slipAmt },
    } };

    // Past an end it turns back, so a control set at its end still moves.
    static void move (float& value, float amount, float source, float minimum, float maximum) noexcept
    {
        if (std::abs (amount) > 0.0f)
        {
            value += source * amount * (maximum - minimum);
            if (value < minimum)
                value = 2.0f * minimum - value;
            else if (value > maximum)
                value = 2.0f * maximum - value;
            value = std::clamp (value, minimum, maximum);
        }
    }

    // The effects' controls: F1 to F6 of the mode that is on are moved by Q1, Q2, Q3, Q4, Q1, Q2.
    Effects::Settings modulatedEffects (const Settings& settings) const noexcept
    {
        const auto sources = lorenz.sources();
        auto moved = settings.effects;
        moved.tempo = tempo;
        for (std::size_t f = 0; f < Effects::faderCount; ++f)
        {
            const auto& p = *faders[moved.mode][f];
            move (moved.faders[moved.mode][f], settings.faderModulation[f], sources[f % sources.size()], p.minimum, p.maximum);
        }
        return moved;
    }

    // The loop's controls with the modulation added. Each head takes the four sources in turn
    // from its own number: H1's Position is moved by Q1, Size by Q2, Pitch by Q3, Volume and Pan
    // by Q4; H2's Position by Q2, and so on round.
    Looper::Settings modulated (const Settings& settings) const noexcept
    {
        static constexpr std::array positions { &param::head1Pos, &param::head2Pos, &param::head3Pos, &param::head4Pos };
        static constexpr std::array pitches { &param::head1Pitch, &param::head2Pitch, &param::head3Pitch, &param::head4Pitch };
        const auto sources = lorenz.sources();
        auto loop = settings.loop;
        for (std::size_t h = 0; h < loop.heads.size(); ++h)
        {
            auto& head = loop.heads[h];
            const auto& by = settings.modulation[h];
            const auto source = [&] (std::size_t i) { return sources[(h + i) % sources.size()]; };
            // A CC has no exact centre: 64 of 127 is a little sharp, and means none. Any other small
            // detune is meant.
            if (std::abs (head.semitones - pitches[h]->maximum / 127.0f) < 0.001f)
                head.semitones = 0.0f;
            move (head.position, by.position, source (0), positions[h]->minimum / 100.0f, positions[h]->maximum / 100.0f);
            move (head.size, by.size, source (1), -1.0f, 1.0f);
            move (head.semitones, by.pitch, source (2), pitches[h]->minimum, pitches[h]->maximum);
            move (head.volume, by.volume, source (3), 0.0f, 1.0f);
            // A burst adds to wherever the modulation has put them.
            const auto thrown = capacitors.thrown (h);
            head.pan = std::clamp (source (3) * by.pan + thrown.pan, -1.0f, 1.0f);
            if (capacitors.burst (h) > 0.0f)
            {
                head.position = std::clamp (head.position + thrown.position, positions[h]->minimum / 100.0f, positions[h]->maximum / 100.0f);
                head.size = std::clamp (head.size + thrown.size, -1.0f, 1.0f);
                head.semitones = std::clamp (head.semitones + thrown.semitones, pitches[h]->minimum, pitches[h]->maximum);
            }
        }
        return loop;
    }

    // Mark, once a block. Pressed during the recording, it keeps the place until there is a loop;
    // pressed while that plays, it takes the place head 1 has got to. Its head then loops what was
    // heard up to there.
    void followMarks (const Settings& settings) noexcept
    {
        const auto state = looper.state();
        const auto total = looper.seconds() * rate;
        const auto nothing = settings.loop.clear || total <= 0.0 || state == Looper::State::empty || state == Looper::State::waiting;
        for (std::size_t h = 0; h < marks.size(); ++h)
        {
            auto& mark = marks[h];
            const auto pressed = settings.marks[h] && !mark.down;
            mark.down = settings.marks[h];
            if (nothing)
            {
                mark.at = -1.0;
                mark.moves = false;
                shownMark[h].store (false, std::memory_order_relaxed);
                shownMarkAt[h].store (-1.0f, std::memory_order_relaxed);
                continue;
            }
            if (pressed)
            {
                mark.at = state == Looper::State::recording ? total : static_cast<double> (looper.headAt (0)) * total;
                shownMark[h].store (true, std::memory_order_relaxed);
            }
            if (mark.at >= 0.0 && state != Looper::State::recording)
            {
                place (mark, total, settings.markSeconds);
                mark.at = -1.0;
            }
            shownMarkAt[h].store (mark.at >= 0.0 ? static_cast<float> (mark.at / rate) : -1.0f, std::memory_order_relaxed);
        }
    }

    struct Mark
    {
        bool down = false, moves = false;
        double at = -1.0;                        // samples into the loop, or -1
        float position = 0.0f, size = 100.0f;    // where the head's controls go
    };

    // Position and Size, the other way round from the Looper (setWindow), for a window ending at
    // the mark: Position is where it starts. Half the loop at most.
    void place (Mark& mark, double total, double seconds) const noexcept
    {
        const auto window = std::min (seconds * rate, 0.5 * total);
        const auto start = std::clamp (mark.at - window, 0.0, total - window);
        const auto smallest = std::min (0.5, Looper::minWindow / total), part = window / total;
        mark.position = static_cast<float> (100.0 * start / total);
        mark.size = part > smallest ? static_cast<float> (100.0 * std::log (part / smallest) / std::log (1.0 / smallest)) : 0.0f;
        mark.moves = true;
    }

    // Where each head's send is going. Its pan is the Looper's (setWindow): constant power, with the
    // centre at full level on both sides.
    void aimSends (const Settings& settings, const Looper::Settings& moved) noexcept
    {
        for (std::size_t h = 0; h < sends.size(); ++h)
        {
            auto& send = sends[h];
            send.heardTarget = settings.mutes[h] ? 0.0f : 1.0f;
            send.levelTarget = settings.sends[h];
            send.leftTarget = send.rightTarget = 1.0f;
            const auto pan = moved.heads[h].pan;
            if (std::abs (pan) > 0.001f)
            {
                const auto angle = (pan + 1.0f) * 0.25f * std::numbers::pi_v<float>;
                send.leftTarget = std::cos (angle) * std::numbers::sqrt2_v<float>;
                send.rightTarget = std::sin (angle) * std::numbers::sqrt2_v<float>;
            }
        }
    }

    static std::uint32_t freshSeed() noexcept
    {
        static std::atomic<std::uint32_t> copies { 0 };
        const auto now = static_cast<std::uint64_t> (std::chrono::steady_clock::now().time_since_epoch().count());
        const auto mixed = (now + 0x9e3779b97f4a7c15u * (copies.fetch_add (1) + 1u)) * 0xbf58476d1ce4e5b9u;
        return static_cast<std::uint32_t> (mixed >> 32);
    }

    // The bursts stir the attractor up.
    double rho() const noexcept { return std::min (48.0, 28.0 + 14.0 * static_cast<double> (capacitors.bursts())); }

    // Untouched up to 0.9, then bent so it never quite reaches 0.99: four heads at full and the
    // effects on top can add up past 0 dB.
    static float ceiling (float value) noexcept
    {
        const auto size = std::abs (value);
        return size <= 0.9f ? value : std::copysign (0.9f + 0.09f * std::tanh ((size - 0.9f) / 0.09f), value);
    }

    static float gainOf (const Settings& s) noexcept { return s.inputMuted ? 0.0f : std::pow (10.0f, s.inputDb / 20.0f); }
    static void raise (std::atomic<float>& peak, float value) noexcept
    {
        auto now = peak.load (std::memory_order_relaxed);
        while (value > now && !peak.compare_exchange_weak (now, value, std::memory_order_relaxed)) {}
    }

    struct Send
    {
        float heard = 1.0f, level = 1.0f, left = 1.0f, right = 1.0f;
        float heardTarget = 1.0f, levelTarget = 1.0f, leftTarget = 1.0f, rightTarget = 1.0f;
    };

    Looper looper;
    std::array<Mark, Looper::headCount> marks {};
    std::array<std::atomic<bool>, Looper::headCount> shownMark {};
    std::array<std::atomic<float>, Looper::headCount> shownMarkAt { -1.0f, -1.0f, -1.0f, -1.0f };
    Looper::Auto recMode = Looper::Auto::off;
    std::array<Send, Looper::headCount> sends {};
    Lorenz lorenz;
    Effects effects;
    Capacitors capacitors;
    double capacitorRate = 0.0;
    std::array<std::atomic<float>, Capacitors::count> shownCharge {}, shownBurst {};
    std::array<std::atomic<float>, Capacitors::count * 4> shownThrow {};
    std::atomic<float> shownRho { 28.0f };
    double tempo = 120.0;
    std::atomic<float> shownTempo { 120.0f };
    std::atomic<bool> tempoFromHost { false };
    double rate = 48000.0;
    float glide = 1.0f, gain = 1.0f, mix = 1.0f;
    std::atomic<float> inputL { 0.0f }, inputR { 0.0f }, outputL { 0.0f }, outputR { 0.0f };
    std::array<std::atomic<float>, 3> lorenzAt {};
    std::array<float, Looper::waveBins> wave {};   // message thread
};
}
