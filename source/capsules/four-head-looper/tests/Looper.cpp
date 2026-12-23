#include <Capsule.h>
#include <PluginProcessor.h>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <map>
#include <numbers>

// The looper through its Capsule: input level, recording, overdubs, the four heads, and what the
// page is told. Volumes are set to 1 so a head plays exactly what was recorded.

namespace
{
constexpr double rate = 48000.0;

struct Rig
{
    capsule::Capsule capsule { 1u };   // a fixed seed: the same Lorenz every run
    capsule::Settings settings;
    std::vector<float> out;

    Rig()
    {
        for (auto& head : settings.loop.heads)
            head = { 0.0f, 1.0f, 0.0f, 1.0f, false, false };
        settings.loop.heads[0].loop = true;
        settings.capacitors.reset = true;   // held: no bursts
        capsule.prepare (rate, settings);
    }

    // Runs `count` samples of in (n), in blocks, n counting from the rig's start.
    template <typename In>
    void run (int count, In&& in)
    {
        out.clear();
        while (count > 0)
        {
            const auto block = std::min (count, 100);
            std::vector<float> l (static_cast<std::size_t> (block));
            for (auto& x : l)
                x = in (now++);
            auto r = l;
            capsule.process (l.data(), r.data(), block, settings);
            CHECK (l == r);
            out.insert (out.end(), l.begin(), l.end());
            count -= block;
        }
    }
    void quiet (int count) { run (count, [] (int) { return 0.0f; }); }

    std::map<std::string, std::vector<float>> live()
    {
        std::map<std::string, std::vector<float>> values;
        capsule.live ([&] (const char* name, std::span<const float> list) { values[name].assign (list.begin(), list.end()); });
        return values;
    }
    int now = 0;
};

float sine (int n, double hz = 220.0) { return 0.5f * static_cast<float> (std::sin (2.0 * std::numbers::pi * hz * n / rate)); }
// A slow ramp: each sample says where in the recording it came from.
float ramp (int n) { return static_cast<float> (n) / 100000.0f; }

float biggest (const std::vector<float>& v, std::size_t from = 0)
{
    float most = 0.0f;
    for (auto i = from; i < v.size(); ++i)
        most = std::max (most, std::abs (v[i]));
    return most;
}
float biggestStep (const std::vector<float>& v)
{
    float most = 0.0f;
    for (std::size_t i = 1; i < v.size(); ++i)
        most = std::max (most, std::abs (v[i] - v[i - 1]));
    return most;
}
}

TEST_CASE ("Looper: REC records the input, and REC again plays it back round and round", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.record = true;
    rig.run (9600, ramp);
    CHECK (biggest (rig.out) == 0.0f);   // Monitor Balance is at Loop, and there is no loop yet
    rig.settings.loop.record = false;
    rig.quiet (9600 * 3);
    // After the 15 ms fade in, every sample is the one recorded, on every pass, up to the 20 ms
    // join at the end.
    for (std::size_t pass = 0; pass < 3; ++pass)
        for (std::size_t i = 800; i < 9600 - 1000; i += 7)
            REQUIRE (juce::exactlyEqual (rig.out[pass * 9600 + i], ramp (static_cast<int> (i))));
}

TEST_CASE ("Looper: the first beat keeps its attack each time round, and the join doesn't click", "[capsule][looper]")
{
    Rig rig;
    rig.run (4800, [] (int) { return 0.0f; });
    rig.settings.loop.record = true;
    const auto start = rig.now;
    // A hard note on the first sample of the loop.
    rig.run (12000, [&] (int n) { return n - start < 2000 ? 0.8f : 0.0f; });
    rig.settings.loop.record = false;
    rig.quiet (24000);
    CHECK (rig.out[11990] == 0.0f);
    CHECK (juce::exactlyEqual (rig.out[12000], 0.8f));

    // A steady tone that doesn't fit the loop: the crossfade adds no jump.
    Rig tone;
    tone.run (4800, [] (int n) { return sine (n); });
    tone.settings.loop.record = true;
    tone.run (10007, [] (int n) { return sine (n); });
    tone.settings.loop.record = false;
    tone.run (48000, [] (int n) { return sine (n); });
    CHECK (biggestStep (tone.out) < 0.03f);   // the tone's own steepest step is 0.0144
}

TEST_CASE ("Looper: overdubs land on what is heard and come back every pass", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.record = true;
    rig.quiet (9600);
    rig.settings.loop.record = false;
    rig.quiet (9600 + 3000);   // a pass and a bit: head 1 is at 3000
    rig.settings.loop.record = true;
    rig.run (1000, [] (int) { return 0.25f; });
    rig.settings.loop.record = false;
    rig.quiet (9600 - 1000);
    rig.quiet (9600 * 2);
    for (std::size_t pass = 0; pass < 2; ++pass)
    {
        CHECK (rig.out[pass * 9600 + 500] == Catch::Approx (0.25f));   // 3500 in the loop
        CHECK (rig.out[pass * 9600 + 2000] == 0.0f);
    }

    // A second layer adds to the first.
    rig.settings.loop.record = true;
    rig.run (1000, [] (int) { return 0.25f; });
    rig.settings.loop.record = false;
    rig.quiet (9600 - 1000);
    rig.quiet (9600);
    CHECK (rig.out[500] == Catch::Approx (0.5f));
}

TEST_CASE ("Looper: Overdub Fade turns the loop down each pass, and only while overdubbing", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.record = true;
    rig.run (9600, [] (int) { return 0.5f; });
    rig.settings.loop.record = false;
    rig.settings.loop.overdubFade = 0.5f;
    rig.quiet (9600);
    rig.quiet (9600);
    CHECK (rig.out[5000] == Catch::Approx (0.5f));

    rig.settings.loop.record = true;
    rig.quiet (9600);
    CHECK (rig.out[5000] == Catch::Approx (0.5f));   // what was there is heard, then turned down
    rig.settings.loop.record = false;
    rig.quiet (9600);
    CHECK (rig.out[5000] == Catch::Approx (0.25f).epsilon (0.001));
    CHECK (biggest (rig.live()["wave"]) < 0.35f);    // and the page shows it

    // All the way: what is played replaces it.
    rig.settings.loop.overdubFade = 1.0f;
    rig.quiet (9600);
    rig.settings.loop.record = true;
    rig.run (9600, [] (int) { return 0.125f; });
    rig.settings.loop.record = false;
    rig.quiet (9600);
    CHECK (rig.out[5000] == Catch::Approx (0.125f).epsilon (0.001));
}

TEST_CASE ("Looper: an overdub across the join is whole", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.record = true;
    rig.quiet (9600);
    rig.settings.loop.record = false;
    rig.quiet (9000);
    rig.settings.loop.record = true;
    rig.run (1200, [] (int) { return 0.25f; });   // 9000 to 600
    rig.settings.loop.record = false;
    rig.quiet (9600 - 1200);
    rig.quiet (9600);   // from 9000
    for (std::size_t i = 300; i < 1200; ++i)
        REQUIRE (rig.out[i] == Catch::Approx (0.25f));
}

TEST_CASE ("Looper: pitch, reverse and size", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.record = true;
    rig.run (48000, ramp);
    auto& head = rig.settings.loop.heads[0];

    SECTION ("an octave up reads twice as fast")
    {
        head.semitones = 12.0f;
        rig.settings.loop.record = false;
        rig.quiet (10000);
        CHECK (rig.out[5000] == Catch::Approx (ramp (10000)).margin (1e-5));
    }
    SECTION ("just off the centre is the centre")
    {
        head.semitones = 12.0f * (2.0f * 64.0f / 127.0f - 1.0f);   // CC 64, in H1's range
        rig.settings.loop.record = false;
        rig.quiet (10000);
        CHECK (juce::exactlyEqual (rig.out[9000], ramp (9000)));
    }
    SECTION ("a negative size plays backwards")
    {
        head.size = -1.0f;
        rig.settings.loop.record = false;
        rig.quiet (10000);
        CHECK (rig.out[5000] == Catch::Approx (ramp (48000 - 1 - 5000)).margin (1e-5));
    }
    SECTION ("a smaller size goes round a shorter window, starting where Position puts it, on any head")
    {
        // 256 * (48000 / 256) ^ 0.5
        const auto window = 256.0 * std::sqrt (48000.0 / 256.0);
        const auto start = static_cast<int> (0.1 * 48000.0);
        head.loop = false;
        auto& second = rig.settings.loop.heads[1];
        second.loop = true;
        second.size = 0.5f;
        second.position = 0.1f;
        rig.settings.loop.record = false;
        rig.quiet (40000);
        for (std::size_t i = 1000; i < rig.out.size(); ++i)
        {
            REQUIRE (rig.out[i] >= ramp (start - 400));
            // Its joins are equal power, so where both sides are near the same, up to root 2 more.
            REQUIRE (rig.out[i] <= std::numbers::sqrt2_v<float> * ramp (start + static_cast<int> (window) + 1));
        }
    }
    SECTION ("near the end, a bigger size squeezes against the loop's end and the start stays put")
    {
        head.loop = false;
        auto& second = rig.settings.loop.heads[1];
        second.loop = true;
        second.size = 1.0f - 1.0e-3f;   // nearly the whole loop
        second.position = 0.9f;
        rig.settings.loop.record = false;
        rig.quiet (40000);
        for (std::size_t i = 1000; i < rig.out.size(); ++i)
            REQUIRE (rig.out[i] >= ramp (43200 - 400));
    }
    SECTION ("Size full with Position moved on is a smaller window, with an equal-power join")
    {
        head.loop = false;
        auto& second = rig.settings.loop.heads[1];
        second.loop = true;
        second.size = 1.0f;
        second.position = 0.5f;
        rig.settings.loop.record = false;
        rig.quiet (40000);
        for (std::size_t i = 1000; i < rig.out.size(); ++i)
            REQUIRE (rig.out[i] >= ramp (24000 - 1000));
        // The join from the end (0.48) back to the middle (0.24): straight, it would stay between
        // them; equal power rises above both half way through.
        const auto highest = *std::ranges::max_element (rig.out.begin() + 1000, rig.out.end());
        CHECK (highest > ramp (48000));
        CHECK (highest <= std::numbers::sqrt2_v<float> * ramp (48000));
    }
    SECTION ("sizes, positions and pitches swept while playing stay in bounds")
    {
        rig.settings.loop.record = false;
        for (auto& h : rig.settings.loop.heads)
            h.loop = true;
        for (int step = 0; step < 400; ++step)
        {
            for (std::size_t h = 0; h < 4; ++h)
            {
                auto& s = rig.settings.loop.heads[h];
                const auto wave = [&] (double speed) { return static_cast<float> (std::sin (step * speed + static_cast<double> (h))); };
                s.position = wave (0.31);
                s.size = wave (0.17);
                s.semitones = 24.0f * wave (0.07);
            }
            rig.quiet (300);
            REQUIRE (biggest (rig.out) <= 4.0f * 1.2f * ramp (48000));
        }
    }
}

TEST_CASE ("Looper: Loop and Trig start the other heads", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.heads[0].loop = false;
    // 0.4, so two heads together stay under the output ceiling.
    rig.settings.loop.record = true;
    rig.run (9600, [] (int) { return 0.4f; });
    rig.settings.loop.record = false;
    rig.quiet (5000);
    CHECK (biggest (rig.out) == 0.0f);

    auto& third = rig.settings.loop.heads[2];
    third.trigger = true;
    rig.quiet (4800);
    CHECK (rig.out[1000] == Catch::Approx (0.4f));
    third.trigger = false;
    rig.quiet (9600);
    CHECK (biggest (rig.out, 6000) == 0.0f);   // once only

    rig.settings.loop.heads[1].loop = third.loop = true;
    rig.quiet (30000);
    CHECK (rig.out[29000] == Catch::Approx (0.8f));
    third.loop = false;   // finishes its pass
    rig.quiet (9600 + 100);
    CHECK (rig.out.back() == Catch::Approx (0.4f));
}

TEST_CASE ("Looper: Clear, a mis-press, and five minutes", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.record = true;
    rig.run (9600, ramp);
    rig.settings.loop.record = false;
    rig.quiet (1000);
    rig.settings.loop.clear = true;
    rig.quiet (1000);
    rig.settings.loop.clear = false;
    CHECK (biggest (rig.out) == 0.0f);
    CHECK (rig.live()["state"][0] == 0.0f);
    CHECK (biggest (rig.live()["wave"]) == 0.0f);

    rig.settings.loop.record = true;
    rig.run (1000, ramp);
    rig.settings.loop.record = false;
    rig.quiet (100);
    CHECK (rig.live()["state"][0] == 0.0f);

    // Clear with REC on starts again at once.
    rig.settings.loop.record = true;
    rig.run (9600, ramp);
    rig.settings.loop.clear = true;
    rig.run (4800, [] (int) { return 0.5f; });
    rig.settings.loop.clear = false;
    CHECK (rig.live()["state"][0] == 1.0f);
    CHECK (rig.live()["length"][0] == Catch::Approx (0.1f));

    rig.run (static_cast<int> (rate * 301.0), [] (int) { return 0.0f; });
    CHECK (rig.live()["state"][0] == 3.0f);
    CHECK (rig.live()["length"][0] == Catch::Approx (300.0f));
}

TEST_CASE ("Looper: Input sets the level, and the page hears about it", "[capsule][looper]")
{
    Rig rig;
    rig.settings.inputDb = 6.0f;
    rig.settings.mix = 0.0f;
    rig.run (9600, [] (int) { return 0.25f; });
    CHECK (rig.out.back() == Catch::Approx (0.25f * 1.9953f).epsilon (0.001));
    rig.live();
    rig.run (1000, [] (int) { return 0.25f; });
    auto values = rig.live();
    CHECK (values["input"][0] == Catch::Approx (0.4988f).epsilon (0.001));
    CHECK (rig.live()["input"][0] == 0.0f);   // since the last time

    rig.settings.inputMuted = true;
    rig.run (9600, [] (int) { return 0.25f; });
    CHECK (rig.out.back() == Catch::Approx (0.0f).margin (0.001));
    rig.settings.inputMuted = false;
    rig.run (9600, [] (int) { return 0.25f; });
    CHECK (rig.out.back() == Catch::Approx (0.25f * 1.9953f).epsilon (0.001));

    rig.settings.loop.record = true;
    rig.run (24000, [] (int n) { return (n / 6000) % 2 == 0 ? 0.0f : 0.25f; });
    rig.run (24000, [] (int) { return 0.0f; });
    rig.settings.loop.record = false;
    rig.quiet (12000);
    values = rig.live();
    CHECK (values["state"][0] == 2.0f);
    CHECK (values["length"][0] == Catch::Approx (1.0f));
    CHECK (values["length"][1] == 48000.0f);
    CHECK (values["heads"][0] == Catch::Approx (0.25f).margin (0.001));
    CHECK (values["playing"] == std::vector<float> { 1.0f, 0.0f, 0.0f, 0.0f });
    CHECK (biggest (values["wave"]) == Catch::Approx (0.4988f).epsilon (0.001));
    CHECK (biggest (values["wave"], 150) == 0.0f);   // the second half is silent
}

TEST_CASE ("Looper: the Lorenz sources move a head's controls only where its attenuverters say", "[capsule][looper]")
{
    Rig rig;
    rig.settings.lorenzSpeed = 4.0f;
    rig.run (4800, [] (int) { return 0.5f; });   // so the join is steady too
    rig.settings.loop.record = true;
    rig.run (9600, [] (int) { return 0.5f; });
    rig.settings.loop.record = false;
    rig.quiet (9600);
    rig.quiet (96000);
    CHECK (*std::ranges::min_element (rig.out) == Catch::Approx (0.5f));

    rig.settings.modulation[0].volume = -1.0f;
    rig.quiet (960000);
    const auto [low, high] = std::ranges::minmax_element (rig.out);
    CHECK (*high - *low > 0.1f);

    // Pan moves the head from side to side.
    rig.settings.modulation[0] = {};
    rig.settings.modulation[0].pan = 1.0f;
    float apart = 0.0f;
    for (int i = 0; i < 2000; ++i)
    {
        std::array<float, 480> l {}, r {};
        rig.capsule.process (l.data(), r.data(), 480, rig.settings);
        apart = std::max (apart, std::abs (l.back() - r.back()));
    }
    CHECK (apart > 0.1f);
}

TEST_CASE ("Looper: the loop survives a prepare at the same rate", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.record = true;
    rig.run (9600, [] (int) { return 0.5f; });
    rig.settings.loop.record = false;
    rig.quiet (100);
    rig.capsule.prepare (rate, rig.settings);
    rig.quiet (1000);
    CHECK (rig.out[900] == Catch::Approx (0.5f));
}

TEST_CASE ("Looper: Auto waits for the threshold, and keeps the moment before it", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.automatic = capsule::Looper::Auto::start;
    rig.settings.loop.threshold = 0.1f;
    rig.settings.loop.record = true;
    rig.run (20000, [] (int) { return 0.05f; });
    CHECK (rig.live()["state"][0] == 4.0f);
    CHECK (rig.live()["length"][0] == 0.0f);
    rig.run (10000, [] (int) { return 0.5f; });
    CHECK (rig.live()["state"][0] == 1.0f);
    // Quiet doesn't end it: REC does.
    rig.quiet (150000);
    CHECK (rig.live()["state"][0] == 1.0f);
    rig.settings.loop.record = false;
    rig.quiet (960);
    CHECK (rig.live()["state"][0] == 2.0f);
    CHECK (rig.live()["length"][0] == Catch::Approx (160480.0 / rate).margin (0.001));
    // 10 ms of what came before, then the note: on the next pass, past the first one's fade in.
    rig.quiet (160480 - 960);
    rig.quiet (960);
    CHECK (rig.out[400] == Catch::Approx (0.05f));
    CHECK (rig.out[560] == Catch::Approx (0.5f));
    // REC off while it waits: nothing is recorded.
    rig.settings.loop.clear = rig.settings.loop.record = true;
    rig.quiet (100);
    CHECK (rig.live()["state"][0] == 4.0f);
    rig.settings.loop.clear = rig.settings.loop.record = false;
    rig.run (1000, [] (int) { return 0.5f; });
    CHECK (rig.live()["state"][0] == 0.0f);
}

TEST_CASE ("Looper: Mark sets its head to loop the moment before it, once there is a loop", "[capsule][looper]")
{
    Rig rig;
    std::map<std::string, float> moves;
    const auto take = [&] { rig.capsule.takeMoves ([&] (const auto& p, float value) { moves[p.id] = value; }); };
    rig.settings.loop.record = true;
    rig.run (144000, ramp);
    rig.settings.marks[1] = true;
    rig.run (100, ramp);
    rig.settings.marks[1] = false;
    rig.run (192000 - 144100, ramp);
    take();
    CHECK (moves.empty());
    CHECK (rig.live()["marks"][1] == 1.0f);
    CHECK (rig.live()["markedAt"][1] * rig.live()["length"][1] == Catch::Approx (144100.0f).margin (100.0));
    CHECK (rig.live()["markedAt"][2] < 0.0f);

    rig.settings.loop.record = false;
    rig.quiet (100);
    CHECK (rig.live()["markedAt"][1] < 0.0f);
    take();
    REQUIRE (moves.size() == 4);
    CHECK (moves["head2_vol"] == 50.0f);
    CHECK (moves["head2_loop"] == 1.0f);

    // With the controls there, head 2 goes from 72100 to 144100.
    auto& head = rig.settings.loop.heads[1];
    head.position = moves["head2_pos"] / 100.0f;
    head.size = moves["head2_size"] / 100.0f;
    head.loop = true;
    rig.quiet (100);
    CHECK (rig.live()["heads"][1] * 192000.0f == Catch::Approx (72200.0f).margin (100.0));
    rig.quiet (70000);   // short of the 20 ms join before the end
    CHECK (rig.live()["heads"][1] * 192000.0f == Catch::Approx (142200.0f).margin (100.0));

    rig.settings.loop.clear = true;
    rig.quiet (100);
    CHECK (rig.live()["marks"][1] == 0.0f);
}

TEST_CASE ("Looper: Rec Mode can't change during a recording", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.record = true;
    rig.run (9600, [] (int n) { return sine (n); });
    rig.settings.loop.automatic = capsule::Looper::Auto::startStop;
    rig.quiet (120000);   // longer than the quiet that ends an automatic one
    CHECK (rig.live()["state"][0] == 1.0f);
}

TEST_CASE ("Looper: Auto start and stop ends the loop where the sound did, and Clear waits for the next", "[capsule][looper]")
{
    Rig rig;
    rig.settings.loop.automatic = capsule::Looper::Auto::startStop;
    rig.settings.loop.threshold = 0.1f;
    rig.settings.loop.record = true;
    rig.quiet (5000);
    // A knock is too short for a loop.
    rig.run (1000, [] (int) { return 0.5f; });
    rig.quiet (100000);
    CHECK (rig.live()["state"][0] == 4.0f);
    // A rest shorter than two seconds is part of the loop.
    rig.run (24000, [] (int n) { return sine (n); });
    rig.quiet (48000);
    rig.run (24000, [] (int n) { return sine (n); });
    rig.quiet (97000);
    CHECK (rig.live()["state"][0] == 2.0f);
    CHECK (rig.live()["length"][0] == Catch::Approx (96480.0 / rate).margin (0.003));
    // REC is still on, and nothing more is recorded.
    rig.run (200000, [] (int) { return 0.9f; });
    CHECK (biggest (rig.out) < 0.51f);
    rig.settings.loop.clear = true;
    rig.quiet (100);
    rig.settings.loop.clear = false;
    CHECK (rig.live()["state"][0] == 4.0f);
    rig.run (9600, [] (int n) { return sine (n); });
    CHECK (rig.live()["state"][0] == 1.0f);
}

TEST_CASE ("Looper: in the plugin, with the input from the host and REC from a MIDI button", "[capsule][looper]")
{
    PluginProcessor plugin;
    for (auto* p : plugin.getParameters())
        if (dynamic_cast<juce::RangedAudioParameter*> (p)->getParameterID() == "rev_amt")
            p->setValueNotifyingHost (0.0f);
    plugin.prepareToPlay (rate, 480);
    CHECK (plugin.getTailLengthSeconds() == 3600.0);   // an hour: infinity isn't safe in a VST3 with fast maths
    juce::AudioBuffer<float> audio (2, 480);
    const auto block = [&] (float level, int press) {
        for (int c = 0; c < 2; ++c)
            juce::FloatVectorOperations::fill (audio.getWritePointer (c), level, 480);
        juce::MidiBuffer midi;
        if (press >= 0)
            midi.addEvent (juce::MidiMessage::controllerEvent (16, 103, press), 0);
        plugin.processBlock (audio, midi);
    };
    block (0.5f, 127);
    block (0.5f, 0);
    for (int i = 0; i < 48; ++i)
        block (0.5f, -1);
    block (0.0f, 127);
    block (0.0f, 0);
    block (0.0f, -1);
    CHECK (audio.getSample (0, 240) == Catch::Approx (0.5f).epsilon (0.001));
    CHECK (audio.getSample (1, 240) == Catch::Approx (0.5f).epsilon (0.001));
}
