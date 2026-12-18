#pragma once

#include "Looper.h"
#include "Lorenz.h"
#include "Parameters.h"
#include <limits>

// Four Head Looper. Input level, the loop and its four heads (Looper.h), the Lorenz modulation of
// the heads (Lorenz.h), and the In/Buf mix. The page (ui/index.html) is the v25 mock-up with an
// input meter. Its effects (REV, DLY, SLIP), so F1 to F6's modulation too, and the capacitors are
// on the page but make no sound yet.
namespace capsule
{
// The window's opening size, 0.8 of the page's stage (1180 x 980): the page scales itself to fit.
inline constexpr int editorWidth = 944;
inline constexpr int editorHeight = 784;

// How far the Lorenz sources move one head's controls: -1 to 1, 1 being the control's whole range.
struct HeadModulation
{
    float position = 0.0f, size = 0.0f, pitch = 0.0f, volume = 0.0f, pan = 0.0f;
};

struct Settings
{
    float inputDb = 0.0f;
    float mix = 1.0f;   // 0 input, 1 loop
    Looper::Settings loop;
    float lorenzSpeed = 0.85f;
    std::array<HeadModulation, Looper::headCount> modulation {};
};

class Capsule
{
public:
    // The loop plays on with nothing coming in.
    static constexpr double tailSeconds = std::numeric_limits<double>::infinity();
    // The loop itself isn't saved, so a project mustn't come back recording, or pressing buttons.
    static constexpr std::array notSaved {
        param::recToggle.id, param::clearLoop.id,
        param::markHead2.id, param::markHead3.id, param::markHead4.id,
        param::trigHead1.id, param::trigHead2.id, param::trigHead3.id, param::trigHead4.id,
        param::resetKnobs1.id, param::resetKnobs2.id, param::resetKnobs3.id, param::resetKnobs4.id,
        param::resetMods1.id, param::resetMods2.id, param::resetMods3.id, param::resetMods4.id,
    };

    template <typename Get>
    static Settings read (Get&& get) noexcept
    {
        const auto head = [&] (const auto& pos, const auto& size, const auto& pitch, const auto& vol, const auto& loop, const auto& trig) {
            return Looper::HeadSettings { get (pos) / 100.0f, get (size) / 100.0f, get (pitch), get (vol) / 100.0f, get (loop) >= 0.5f, get (trig) >= 0.5f };
        };
        // As the page does: the middle of an attenuverter is off.
        const auto amount = [&] (const auto& attenuverter) {
            const auto value = get (attenuverter) / 100.0f;
            return std::abs (value) < 0.03f ? 0.0f : value;
        };
        const auto modulation = [&] (const auto& pos, const auto& size, const auto& pitch, const auto& vol, const auto& pan) {
            return HeadModulation { amount (pos), amount (size), amount (pitch), amount (vol), amount (pan) };
        };
        using namespace param;
        return {
            get (inputLevel),
            get (param::mix) / 100.0f,
            { get (recToggle) >= 0.5f,
              get (clearLoop) >= 0.5f,
              { head (head1Pos, head1Size, head1Pitch, head1Vol, head1Loop, trigHead1),
                head (head2Pos, head2Size, head2Pitch, head2Vol, head2Loop, trigHead2),
                head (head3Pos, head3Size, head3Pitch, head3Vol, head3Loop, trigHead3),
                head (head4Pos, head4Size, head4Pitch, head4Vol, head4Loop, trigHead4) } },
            get (param::lorenzSpeed),
            { modulation (modHead1Pos, modHead1Size, modHead1Pitch, modHead1Vol, modHead1Pan),
              modulation (modHead2Pos, modHead2Size, modHead2Pitch, modHead2Vol, modHead2Pan),
              modulation (modHead3Pos, modHead3Size, modHead3Pitch, modHead3Vol, modHead3Pan),
              modulation (modHead4Pos, modHead4Size, modHead4Pitch, modHead4Vol, modHead4Pan) }
        };
    }

    void prepare (double sampleRate, const Settings& settings)
    {
        rate = sampleRate;
        looper.prepare (sampleRate);
        glide = static_cast<float> (1.0 - std::exp (-1.0 / (0.01 * sampleRate)));
        gain = gainOf (settings);
        mix = settings.mix;
    }

    // In place, stereo. The loop is mono: both sides of the input go into it.
    void process (float* left, float* right, int samples, const Settings& settings) noexcept
    {
        const auto gainTo = gainOf (settings);
        float peakL = 0.0f, peakR = 0.0f;
        for (int i = 0; i < samples; ++i)
        {
            // The modulation moves every 32 samples, under a millisecond.
            if (i % modulationSamples == 0)
            {
                lorenz.advance (std::min (modulationSamples, samples - i) / rate, settings.lorenzSpeed);
                looper.update (modulated (settings));
            }
            gain += (gainTo - gain) * glide;
            mix += (settings.mix - mix) * glide;
            const auto l = left[i] * gain, r = right[i] * gain;
            peakL = std::max (peakL, std::abs (l));
            peakR = std::max (peakR, std::abs (r));
            const auto loop = looper.process (0.5f * (l + r));
            left[i] = l * (1.0f - mix) + loop.left * mix;
            right[i] = r * (1.0f - mix) + loop.right * mix;
        }
        looper.publish();
        const auto position = lorenz.position();
        for (std::size_t i = 0; i < position.size(); ++i)
            lorenzAt[i].store (position[i], std::memory_order_relaxed);
        raise (inputL, peakL);
        raise (inputR, peakR);
    }

    // For the page (onLive in ui/index.html), from the message thread.
    template <typename Out>
    void live (Out&& out)
    {
        // The input's peaks since the last call, after Input.
        const std::array input { inputL.exchange (0.0f, std::memory_order_relaxed), inputR.exchange (0.0f, std::memory_order_relaxed) };
        out ("input", input);
        // 0 empty, 1 recording, 2 playing, 3 overdubbing; the loop's length in seconds; the rate.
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
        // Where the attractor is: x, y, z.
        std::array<float, 3> attractor {};
        for (std::size_t i = 0; i < attractor.size(); ++i)
            attractor[i] = lorenzAt[i].load (std::memory_order_relaxed);
        out ("lorenz", attractor);
        looper.takeWave (wave);
        out ("wave", wave);
    }

private:
    static constexpr int modulationSamples = 32;

    // The loop's controls with the modulation added. Each head takes the four sources in turn
    // from its own number: H1's Position is moved by Q1, Size by Q2, Pitch by Q3, Volume and Pan
    // by Q4; H2's Position by Q2, and so on round.
    Looper::Settings modulated (const Settings& settings) const noexcept
    {
        static constexpr std::array positions { &param::head1Pos, &param::head2Pos, &param::head3Pos, &param::head4Pos };
        static constexpr std::array pitches { &param::head1Pitch, &param::head2Pitch, &param::head3Pitch, &param::head4Pitch };
        const auto sources = lorenz.sources();
        const auto move = [] (float& value, float amount, float source, float minimum, float maximum) {
            if (std::abs (amount) > 0.0f)
                value = std::clamp (value + source * amount * (maximum - minimum), minimum, maximum);
        };
        auto loop = settings.loop;
        for (std::size_t h = 0; h < loop.heads.size(); ++h)
        {
            auto& head = loop.heads[h];
            const auto& by = settings.modulation[h];
            const auto source = [&] (std::size_t i) { return sources[(h + i) % sources.size()]; };
            // A CC has no exact centre: 64 of 127 is a little sharp. Near enough to none is none.
            if (std::abs (head.semitones) < 0.2f)
                head.semitones = 0.0f;
            move (head.position, by.position, source (0), positions[h]->minimum / 100.0f, positions[h]->maximum / 100.0f);
            move (head.size, by.size, source (1), -1.0f, 1.0f);
            move (head.semitones, by.pitch, source (2), pitches[h]->minimum, pitches[h]->maximum);
            move (head.volume, by.volume, source (3), 0.0f, 1.0f);
            head.pan = std::clamp (source (3) * by.pan, -1.0f, 1.0f);
        }
        return loop;
    }

    static float gainOf (const Settings& s) noexcept { return std::pow (10.0f, s.inputDb / 20.0f); }
    static void raise (std::atomic<float>& peak, float value) noexcept
    {
        auto now = peak.load (std::memory_order_relaxed);
        while (value > now && !peak.compare_exchange_weak (now, value, std::memory_order_relaxed)) {}
    }

    Looper looper;
    Lorenz lorenz;
    double rate = 48000.0;
    float glide = 1.0f, gain = 1.0f, mix = 1.0f;
    std::atomic<float> inputL { 0.0f }, inputR { 0.0f };
    std::array<std::atomic<float>, 3> lorenzAt {};
    std::array<float, Looper::waveBins> wave {};   // message thread
};
}
