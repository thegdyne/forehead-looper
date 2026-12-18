#pragma once

#include "Looper.h"
#include "Parameters.h"
#include <limits>

// Four Head Looper. Input level, the loop and its four heads (Looper.h), and the In/Buf mix.
// The page (ui/index.html) is the v25 mock-up with an input meter. Its effects (REV, DLY, SLIP),
// the Lorenz modulation and the capacitors are on the page but make no sound yet.
namespace capsule
{
// The window's opening size, 0.8 of the page's stage (1180 x 980): the page scales itself to fit.
inline constexpr int editorWidth = 944;
inline constexpr int editorHeight = 784;

struct Settings
{
    float inputDb = 0.0f;
    float mix = 1.0f;   // 0 input, 1 loop
    Looper::Settings loop;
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
        using namespace param;
        return {
            get (inputLevel),
            get (param::mix) / 100.0f,
            { get (recToggle) >= 0.5f,
              get (clearLoop) >= 0.5f,
              { head (head1Pos, head1Size, head1Pitch, head1Vol, head1Loop, trigHead1),
                head (head2Pos, head2Size, head2Pitch, head2Vol, head2Loop, trigHead2),
                head (head3Pos, head3Size, head3Pitch, head3Vol, head3Loop, trigHead3),
                head (head4Pos, head4Size, head4Pitch, head4Vol, head4Loop, trigHead4) } }
        };
    }

    void prepare (double sampleRate, const Settings& settings)
    {
        looper.prepare (sampleRate);
        glide = static_cast<float> (1.0 - std::exp (-1.0 / (0.01 * sampleRate)));
        gain = gainOf (settings);
        mix = settings.mix;
    }

    // In place, stereo. The loop is mono: both sides of the input go into it.
    void process (float* left, float* right, int samples, const Settings& settings) noexcept
    {
        looper.update (settings.loop);
        const auto gainTo = gainOf (settings);
        float peakL = 0.0f, peakR = 0.0f;
        for (int i = 0; i < samples; ++i)
        {
            gain += (gainTo - gain) * glide;
            mix += (settings.mix - mix) * glide;
            const auto l = left[i] * gain, r = right[i] * gain;
            peakL = std::max (peakL, std::abs (l));
            peakR = std::max (peakR, std::abs (r));
            const auto loop = looper.process (0.5f * (l + r));
            left[i] = l * (1.0f - mix) + loop * mix;
            right[i] = r * (1.0f - mix) + loop * mix;
        }
        looper.publish();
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
        looper.takeWave (wave);
        out ("wave", wave);
    }

private:
    static float gainOf (const Settings& s) noexcept { return std::pow (10.0f, s.inputDb / 20.0f); }
    static void raise (std::atomic<float>& peak, float value) noexcept
    {
        auto now = peak.load (std::memory_order_relaxed);
        while (value > now && !peak.compare_exchange_weak (now, value, std::memory_order_relaxed)) {}
    }

    Looper looper;
    float glide = 1.0f, gain = 1.0f, mix = 1.0f;
    std::atomic<float> inputL { 0.0f }, inputR { 0.0f };
    std::array<float, Looper::waveBins> wave {};   // message thread
};
}
