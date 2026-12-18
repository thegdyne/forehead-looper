#pragma once

#include "../../library/timelooper/ReverbSlot.h"
#include "../../library/timelooper/reverbs/ReverbTypes.h"
#include "Looper.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

// REV, DLY and SLIP: what they hear, how they sound, and how the one that is on is mixed in. All
// three run all the time, so a tail is still there when its mode comes back.
namespace capsule
{
// A smoothing or filter coefficient given at 48 kHz, for another rate.
inline float at48k (float coefficient, double rate) noexcept
{
    return static_cast<float> (1.0 - std::pow (1.0 - static_cast<double> (coefficient), 48000.0 / rate));
}

// REV: Time Looper's Dattorro plate with its types, run at the 62,500 ticks a second it is tuned
// for. The input and output are interpolated between host samples and ticks.
class Reverb
{
public:
    static constexpr double ticksPerSecond = 62500.0;

    struct Settings
    {
        float size = 1.0f, decay = 1.0f;   // times the type's own
        float preDelayMs = 25.6f;
        float highCut = 0.7f;              // 0 darkest to 1 brightest, 0.5 the type's own
        float shimmer = 0.4f;              // the Shimmer type only
        int type = 3;
        bool freeze = false;
    };

    void prepare (double rate) noexcept
    {
        increment = ticksPerSecond / rate;
        phase = 0.0;
        slot.setSpread (true, 1.0f);
    }

    void set (const Settings& s) noexcept
    {
        namespace types = timelooper::reverbtype;
        constexpr std::size_t shimmerType = 6;
        const auto type = static_cast<std::size_t> (std::clamp (s.type, 0, static_cast<int> (types::count) - 1));
        auto voicing = types::preset (type);
        voicing.reverb.size *= s.size;
        voicing.reverb.decay *= s.decay;
        voicing.reverb.brightness *= types::brightnessFactor (s.highCut);
        voicing.preDelayTicks = s.preDelayMs * static_cast<float> (ticksPerSecond / 1000.0);
        voicing.earlySpanTicks *= s.size;
        if (type == shimmerType)
            voicing.shimmer = s.shimmer;
        slot.setVoicing (voicing);
        // Time Looper's Time and Modify, at their defaults: the types are voiced for these.
        slot.set (0.5f, 0.5f, s.freeze);
    }

    Looper::Frame tick (Looper::Frame in) noexcept
    {
        const auto before = phase;
        phase += increment;
        const auto due = static_cast<int> (phase);
        phase -= due;
        for (int k = 1; k <= due; ++k)
        {
            const auto along = static_cast<float> ((k - before) / increment);
            previous = latest;
            slot.tick (last.left + along * (in.left - last.left), last.right + along * (in.right - last.right), latest.left, latest.right);
        }
        last = in;
        const auto since = static_cast<float> (phase);
        return { previous.left + since * (latest.left - previous.left), previous.right + since * (latest.right - previous.right) };
    }

private:
    timelooper::ReverbSlotOf<timelooper::DattorroReverb> slot;
    double increment = 1.0, phase = 0.0;
    Looper::Frame last, previous, latest;
};

// DLY: a stereo delay. Ping-Pong 0 repeats the input where it is; 100 sends the repeats left,
// right, left. Three lines make that: what is in the middle, what is at the sides, and a part
// that swaps sides each time round.
class Echo
{
public:
    static constexpr double longestSeconds = 3.0;

    struct Settings
    {
        float seconds = 0.34f;
        float feedback = 0.52f, pingPong = 0.55f, tone = 0.82f, flutter = 0.18f;
        bool hold = false;
    };

    void prepare (double newRate)
    {
        rate = newRate;
        const auto length = static_cast<int> ((longestSeconds + 0.05) * rate);
        for (auto& part : parts)
            part = Part { timelooper::TickLine (length), 0.0f };
        glide = 1.0 / (0.05 * rate);
        smoothing = at48k (0.002f, rate);
        starting = true;
    }

    void set (const Settings& s) noexcept
    {
        settings = s;
        target = std::clamp (static_cast<double> (s.seconds), 0.002, longestSeconds) * rate;
        damping = at48k (0.08f + 0.88f * s.tone, rate);
        if (starting)
        {
            delay = target;
            across = s.pingPong;
            starting = false;
        }
    }

    Looper::Frame tick (Looper::Frame in) noexcept
    {
        // A new time is reached like tape changing speed: never by more than half, so turning
        // Time bends the repeats instead of tearing through them.
        delay += std::clamp ((target - delay) * glide, -0.5, 0.5);
        across += (settings.pingPong - across) * smoothing;
        wobble += 1.375 / rate;
        wobble -= std::floor (wobble);
        const auto flutter = std::sin (2.0 * std::numbers::pi * wobble) * static_cast<double> (settings.flutter) * 0.001 * rate;
        const auto at = std::max (2.0, delay + flutter);

        const auto middle = 0.5f * (in.left + in.right), side = 0.5f * (in.left - in.right);
        const auto a = turn (parts[0], at, middle, 1.0f);
        const auto b = turn (parts[1], at, side * (1.0f - across), 1.0f);
        const auto c = turn (parts[2], at, middle * across, -1.0f);
        // As loud in all, however far apart the repeats are.
        const auto level = 1.0f / std::sqrt (1.0f + across * across);
        return { level * (a + b + c), level * (a - b - c) };
    }

private:
    struct Part
    {
        timelooper::TickLine line { 1 };
        float low = 0.0f;
    };

    // One part, once: its repeat, and what goes round again. `sign` -1 swaps sides.
    float turn (Part& part, double at, float in, float sign) noexcept
    {
        const auto tap = read (part.line, at);
        if (settings.hold)
        {
            // Round and round as it is: nothing in, nothing lost.
            part.low = tap;
            part.line.write (sign * tap);
        }
        else
        {
            part.low += (tap - part.low) * damping;
            part.line.write (std::tanh (in + sign * settings.feedback * part.low));
        }
        return tap;
    }

    // `at` samples ago, before this sample is written.
    static float read (const timelooper::TickLine& line, double at) noexcept
    {
        const auto whole = static_cast<int> (at);
        const auto a = line.read (whole - 1), b = line.read (whole);
        return a + (b - a) * static_cast<float> (at - whole);
    }

    double rate = 48000.0, delay = 16320.0, target = 16320.0, wobble = 0.0, glide = 0.0004;
    Settings settings;
    std::array<Part, 3> parts;
    float smoothing = 0.002f, damping = 0.8f, across = 0.55f;
    bool starting = true;
};

// SLIP: the v25 page's pitch shifter and phrase follower, after Time Looper's WetSlip. Each voice
// is two taps half a window apart, crossfaded with weights that sum to one, sliding through the
// input so it is heard at another speed. Two voices, the main one and the harmony an interval
// from it, each readable forwards and backwards. Mono in.
class Slip
{
public:
    static constexpr double longestWindow = 0.5;

    struct Settings
    {
        float seconds = 0.08f;
        float feedback = 0.3f, semitones = 0.0f, tone = 0.82f, harmony = 0.6f;
        int direction = 0;   // forward, both, reverse
        int interval = 4;
        bool hold = false;
    };

    void prepare (double newRate)
    {
        rate = newRate;
        line = timelooper::TickLine (static_cast<int> ((1.5 * longestWindow + 0.01) * rate));
        glide = at48k (0.002f, rate);
        window = 0.08 * rate;
        low = 0.0f;
    }

    void set (const Settings& s) noexcept
    {
        settings = s;
        target = std::clamp (static_cast<double> (s.seconds), 0.0027, longestWindow) * rate;
        damping = at48k (0.08f + 0.88f * s.tone, rate);
        // Whole semitones, so modulation plays notes.
        static constexpr std::array intervals { -12.0, 3.0, 4.0, 5.0, 7.0, 12.0, 0.12 };
        const auto semitones = std::round (static_cast<double> (s.semitones));
        const auto interval = static_cast<std::size_t> (std::clamp (s.interval, 0, static_cast<int> (intervals.size()) - 1));
        mainSpeed = std::pow (2.0, semitones / 12.0);
        harmonySpeed = std::pow (2.0, (semitones + intervals[interval]) / 12.0);
    }

    Looper::Frame tick (float in) noexcept
    {
        window += (target - window) * static_cast<double> (glide);
        forward += ((settings.direction < 2 ? 1.0f : 0.0f) - forward) * glide;
        backward += ((settings.direction > 0 ? 1.0f : 0.0f) - backward) * glide;

        const auto mainForward = read (0, mainSpeed), mainBackward = read (1, -mainSpeed);
        const auto harmonyForward = read (2, harmonySpeed), harmonyBackward = read (3, -harmonySpeed);
        // Both: forwards towards the left, backwards towards the right.
        const auto both = forward * backward;
        const auto narrow = 1.0f - 0.7f * both;
        const auto trim = 1.4f * (1.0f - 0.25f * both) / (1.0f + 0.4f * settings.harmony);
        const auto f = (mainForward + harmonyForward * settings.harmony) * forward;
        const auto b = (mainBackward + harmonyBackward * settings.harmony) * backward;

        if (!settings.hold)
        {
            const auto back = (mainForward * forward + mainBackward * backward) / std::max (1.0f, forward + backward);
            low += (back - low) * damping;
            line.write (std::tanh (in + low * settings.feedback));
        }
        return { std::tanh ((f + b * narrow) * trim), std::tanh ((f * narrow + b) * trim) };
    }

private:
    float read (std::size_t voice, double speed) noexcept
    {
        auto& phase = phases[voice];
        const auto other = phase >= 0.5 ? phase - 0.5 : phase + 0.5;
        const auto s = std::sin (std::numbers::pi * phase);
        const auto weight = static_cast<float> (s * s);
        const auto span = window - 2.0;
        const auto out = weight * tap (0.5 * window + phase * span) + (1.0f - weight) * tap (0.5 * window + other * span);

        // While writing, the input moves on a sample each sample; held, it stands still.
        const auto advance = settings.hold ? -speed : 1.0 - speed;
        if (std::abs (advance) < 1.0e-9)
        {
            // At normal speed the taps would stand still: settle on one of them.
            const auto step = 0.0594630944 / span;
            phase += std::clamp (0.5 - phase, -step, step);
        }
        else
        {
            phase += advance / span;
            phase -= std::floor (phase);
        }
        return out;
    }

    float tap (double at) const noexcept
    {
        const auto whole = static_cast<int> (at);
        const auto a = line.read (whole), b = line.read (whole + 1);
        return a + (b - a) * static_cast<float> (at - whole);
    }

    double rate = 48000.0, window = 3840.0, target = 3840.0, mainSpeed = 1.0, harmonySpeed = 1.5;
    std::array<double, 4> phases { 0.5, 0.5, 0.5, 0.5 };
    Settings settings;
    timelooper::TickLine line { 1 };
    float glide = 0.002f, damping = 0.8f, low = 0.0f, forward = 1.0f, backward = 0.0f;
};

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
            { 1.0f, 1.0f, 25.6f, 70.0f, 40.0f, 0.0f },
            { 340.0f, 52.0f, 55.0f, 82.0f, 18.0f, 0.0f },
            { 80.0f, 30.0f, 0.0f, 82.0f, 60.0f, 0.0f },
        } };
        std::array<bool, modeCount> on {}, hold {};
        int revRoute = 1, revType = 3;             // Input, Both, Loop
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
        reverb.set ({ r[0], r[1], r[2], r[3] / 100.0f, r[4] / 100.0f, s.revType, s.hold[rev] });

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
        Looper::Frame wet;
        Looper::Frame recorded;   // the part that goes into the loop: not DLY, which hears the loop again
        float dry = 1.0f;         // DLY and SLIP turn the input and the loop down as they come up
    };

    // `burst` is what the capacitors send: it goes in whatever Wet On says.
    Out process (Looper::Frame input, Looper::Frame loop, float burst = 0.0f) noexcept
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
            return Looper::Frame { on[m] * (inputLevel * input.left + loopLevel * loop.left) + burst,
                                   on[m] * (inputLevel * input.right + loopLevel * loop.right) + burst };
        };
        const auto toSlip = send (slip, 1.0f, 0.65f);
        const std::array<Looper::Frame, modeCount> returns {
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
