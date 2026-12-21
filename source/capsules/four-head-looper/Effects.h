#pragma once

#include "../../library/rumination-lab/sound/Echo.h"
#include "../../library/rumination-lab/sound/Reverb.h"
#include "../../library/rumination-lab/sound/Slip.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

// REV, DLY and SLIP: what they hear, how they sound, and how the one that is on is mixed in. All
// three run all the time, so a tail is still there when its mode comes back.
namespace capsule
{
using rumination::Echo, rumination::Frame, rumination::Reverb, rumination::Slip;

class Effects
{
public:
    static constexpr std::size_t modeCount = 3, faderCount = 6;
    enum Mode : std::size_t { rev = 0, dly = 1, slip = 2 };

    struct Settings
    {
        std::size_t mode = rev;
        // F1 to F6 for each mode, in their parameters' units. F6 is the amount.
        std::array<std::array<float, faderCount>, modeCount> faders { {
            { 1.0f, 1.0f, 0.0f, 50.0f, 40.0f, 0.0f },
            { 340.0f, 52.0f, 55.0f, 82.0f, 18.0f, 0.0f },
            { 80.0f, 30.0f, 0.0f, 82.0f, 60.0f, 0.0f },
        } };
        std::array<bool, modeCount> on {}, hold {};
        int revRoute = 1, revType = 3;             // Input, Both, Loop
        bool revOwnPreDelay = true;                // Pre-Delay at 0: the type's own
        bool dlySync = false;
        int dlyDivision = 1;
        int slipDirection = 0, slipInterval = 4;
        double tempo = 120.0;
    };

    void prepare (double newRate)
    {
        if (std::abs (newRate - rate) < 1.0e-6)
            return;
        rate = newRate;
        reverb.prepare (rate);
        echo.prepare (rate);
        follower.prepare (rate);
        modeStep = static_cast<float> (1.0 / (0.020 * rate));
        glide = static_cast<float> (1.0 - std::exp (-1.0 / (0.01 * rate)));
    }

    // Every few samples.
    void set (const Settings& s) noexcept
    {
        mode = s.mode;
        const auto& r = s.faders[rev];
        reverb.set ({ r[0], r[1], s.revOwnPreDelay ? -1.0f : r[2], r[3] / 100.0f, r[4] / 100.0f, s.revType, s.hold[rev] });

        const auto& d = s.faders[dly];
        static constexpr std::array beats { 0.25, 0.5, 0.75, 1.0, 2.0 };
        const auto division = static_cast<std::size_t> (std::clamp (s.dlyDivision, 0, static_cast<int> (beats.size()) - 1));
        const auto seconds = s.dlySync ? static_cast<float> (60.0 / s.tempo * beats[division]) : d[0] / 1000.0f;
        echo.set ({ seconds, d[1] / 100.0f, d[2] / 100.0f, d[3] / 100.0f, d[4] / 100.0f, s.hold[dly] });

        const auto& p = s.faders[slip];
        follower.set ({ p[0] / 1000.0f, p[1] / 100.0f, p[2], p[3] / 100.0f, p[4] / 100.0f, s.slipDirection, s.slipInterval, s.hold[slip] });

        for (std::size_t m = 0; m < modeCount; ++m)
        {
            amountTarget[m] = s.faders[m][5] / 100.0f;
            onTarget[m] = s.on[m] ? 1.0f : 0.0f;
        }
        inputTarget = s.revRoute < 2 ? 1.0f : 0.0f;
        loopTarget = s.revRoute > 0 ? 1.0f : 0.0f;
    }

    struct Out
    {
        Frame wet;
        Frame recorded;   // the part that goes into the loop: not DLY, which hears the loop again
        float dry = 1.0f;         // DLY and SLIP turn the input and the loop down as they come up
    };

    // `burst` is what the capacitors send: it goes in whatever Wet On says.
    Out process (Frame input, Frame loop, float burst = 0.0f) noexcept
    {
        for (std::size_t m = 0; m < modeCount; ++m)
        {
            weight[m] += std::clamp ((m == mode ? 1.0f : 0.0f) - weight[m], -modeStep, modeStep);
            amount[m] += (amountTarget[m] - amount[m]) * glide;
            on[m] += (onTarget[m] - on[m]) * glide;
        }
        toReverb += (inputTarget - toReverb) * glide;
        loopToReverb += (loopTarget - loopToReverb) * glide;

        // Wet On stops what goes in, so the tail rings out.
        const auto send = [&] (Mode m, float inputLevel, float loopLevel) {
            return Frame { on[m] * (inputLevel * input.left + loopLevel * loop.left) + burst,
                                   on[m] * (inputLevel * input.right + loopLevel * loop.right) + burst };
        };
        const auto toSlip = send (slip, 1.0f, 0.65f);
        const std::array<Frame, modeCount> returns {
            reverb.tick (send (rev, toReverb, loopToReverb)),
            echo.tick (send (dly, 1.0f, 1.0f)),
            follower.tick (0.5f * (toSlip.left + toSlip.right)),
        };

        Out out;
        for (std::size_t m = 0; m < modeCount; ++m)
        {
            // DLY's Wet Mix brings the repeats up over the dry sound to half way, then takes the
            // dry sound down.
            const auto level = weight[m] * (m == dly ? std::min (1.0f, 2.0f * amount[m]) : amount[m]);
            out.wet.left += level * returns[m].left;
            out.wet.right += level * returns[m].right;
            if (m == dly)
            {
                out.dry -= weight[m] * on[m] * std::max (0.0f, 2.0f * amount[m] - 1.0f);
                continue;
            }
            out.recorded.left += level * returns[m].left;
            out.recorded.right += level * returns[m].right;
            if (m == slip)
                out.dry -= 0.88f * level * on[m];
        }
        return out;
    }

private:
    double rate = 0.0;
    Reverb reverb;
    Echo echo;
    Slip follower;
    std::size_t mode = rev;
    float modeStep = 0.001f, glide = 0.002f;
    std::array<float, modeCount> weight { 1.0f, 0.0f, 0.0f }, amount {}, amountTarget {}, on {}, onTarget {};
    float inputTarget = 1.0f, loopTarget = 1.0f, toReverb = 1.0f, loopToReverb = 1.0f;
};
}
