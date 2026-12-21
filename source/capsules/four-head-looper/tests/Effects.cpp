#include <Capsule.h>
#include <PluginProcessor.h>
#include <algorithm>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <span>
#include <string_view>

// REV, DLY and SLIP through the capsule, and CCs that follow the mode.

namespace
{
constexpr double rate = 48000.0;

struct Rig
{
    capsule::Capsule capsule { 1u };   // a fixed seed: the same Lorenz every run
    capsule::Settings settings;
    std::vector<float> left, right;

    explicit Rig (std::size_t mode)
    {
        settings.mix = 0.0f;   // the input, with the effect on top
        settings.effects.mode = mode;
        settings.effects.on[mode] = true;
        settings.effects.faders[mode][5] = 100.0f;
        capsule.prepare (rate, settings);
        run (4800, 0.0f);   // the mode has faded in
    }

    void run (int samples, float level)
    {
        left.assign (static_cast<std::size_t> (samples), level);
        right = left;
        capsule.process (left.data(), right.data(), samples, settings);
    }
};

float biggest (const std::vector<float>& v, std::size_t from = 0)
{
    float most = 0.0f;
    for (auto i = from; i < v.size(); ++i)
        most = std::max (most, std::abs (v[i]));
    return most;
}
}

TEST_CASE ("Effects: DLY repeats the input at its time, and Wet On stops it hearing more", "[capsule][effects]")
{
    Rig rig (capsule::Effects::dly);
    rig.settings.effects.faders[capsule::Effects::dly] = { 100.0f, 50.0f, 0.0f, 100.0f, 0.0f, 100.0f };
    rig.run (48000, 0.0f);   // the time gets there like tape
    rig.run (480, 0.25f);
    rig.run (9600, 0.0f);
    CHECK (std::abs (rig.left[2000]) < 0.01f);
    CHECK (rig.left[4800 - 240] > 0.2f);
    CHECK (rig.left[9600 - 240] > 0.08f);   // and again, quieter
    CHECK (rig.left[9600 - 240] < rig.left[4800 - 240]);

    rig.settings.effects.on[capsule::Effects::dly] = false;
    rig.run (192000, 0.0f);
    rig.run (480, 0.25f);
    rig.run (9600, 0.0f);
    CHECK (biggest (rig.left) < 0.01f);
}

TEST_CASE ("Effects: DLY's repeats go left, right at full Ping-Pong, under the dry sound", "[capsule][effects]")
{
    Rig rig (capsule::Effects::dly);
    rig.settings.effects.faders[capsule::Effects::dly] = { 100.0f, 50.0f, 100.0f, 100.0f, 0.0f, 35.0f };
    rig.run (48000, 0.0f);
    rig.run (480, 0.25f);
    CHECK (rig.left[240] == Catch::Approx (0.25f).margin (0.001));   // the dry sound isn't turned down
    rig.run (9600, 0.0f);
    const auto first = static_cast<std::size_t> (4800 - 240), second = static_cast<std::size_t> (9600 - 240);
    CHECK (rig.left[first] > 0.1f);
    CHECK (std::abs (rig.right[first]) < 0.01f);
    CHECK (rig.right[second] > 0.05f);
    CHECK (std::abs (rig.left[second]) < 0.01f);
}

TEST_CASE ("Effects: a synced delay follows the host's tempo", "[capsule][effects]")
{
    Rig rig (capsule::Effects::dly);
    rig.settings.effects.faders[capsule::Effects::dly] = { 20.0f, 0.0f, 0.0f, 100.0f, 0.0f, 100.0f };
    rig.settings.effects.dlySync = true;
    rig.settings.effects.dlyDivision = 0;   // 1/16 at 150: 100 ms
    rig.capsule.setTempo (150.0);
    rig.run (48000, 0.0f);
    rig.run (480, 0.25f);
    rig.run (9600, 0.0f);
    CHECK (rig.left[4800 - 240] > 0.2f);
}

TEST_CASE ("Effects: with no host tempo, a synced delay follows the tempo box", "[capsule][effects]")
{
    Rig rig (capsule::Effects::dly);
    rig.settings.effects.faders[capsule::Effects::dly] = { 20.0f, 0.0f, 0.0f, 100.0f, 0.0f, 100.0f };
    rig.settings.effects.dlySync = true;
    rig.settings.effects.dlyDivision = 0;
    rig.settings.tempo = 150.0f;
    rig.run (48000, 0.0f);
    rig.run (480, 0.25f);
    rig.run (9600, 0.0f);
    CHECK (rig.left[4800 - 240] > 0.2f);
}

TEST_CASE ("Effects: REV has a stereo tail that dies away, and Freeze holds it", "[capsule][effects]")
{
    Rig rig (capsule::Effects::rev);
    rig.run (4800, 0.25f);
    rig.run (24000, 0.0f);
    const auto early = biggest (rig.left);
    CHECK (early > 0.001f);
    CHECK (rig.left != rig.right);
    rig.settings.effects.hold[capsule::Effects::rev] = true;
    rig.run (48000, 0.0f);
    const auto held = biggest (rig.left, 24000);
    rig.run (480000, 0.0f);
    CHECK (biggest (rig.left, 432000) > 0.3f * held);
    rig.settings.effects.hold[capsule::Effects::rev] = false;
    rig.run (960000, 0.0f);
    CHECK (biggest (rig.left, 912000) < 0.01f * early);
}

TEST_CASE ("Effects: SLIP plays the input back a window later", "[capsule][effects]")
{
    Rig rig (capsule::Effects::slip);
    rig.settings.effects.faders[capsule::Effects::slip] = { 100.0f, 0.0f, 0.0f, 100.0f, 0.0f, 100.0f };
    rig.run (48000, 0.0f);
    rig.run (480, 0.25f);
    rig.run (9600, 0.0f);
    CHECK (std::abs (rig.left[2000]) < 0.01f);
    CHECK (rig.left[4800 - 240] > 0.2f);
}

TEST_CASE ("Effects: with Input Send at 0 they don't hear the input, and the input isn't turned down", "[capsule][effects]")
{
    Rig rig (capsule::Effects::dly);
    rig.settings.effects.faders[capsule::Effects::dly] = { 100.0f, 50.0f, 0.0f, 100.0f, 0.0f, 100.0f };
    rig.settings.effects.inputSend = 0.0f;
    rig.run (48000, 0.0f);
    rig.run (480, 0.25f);
    CHECK (rig.left[240] == Catch::Approx (0.25f).margin (0.001));   // Wet Mix at 100 turns down only what DLY hears
    rig.run (9600, 0.0f);
    CHECK (biggest (rig.left) < 0.001f);
}

TEST_CASE ("Effects: the loop records only the input, never the effects", "[capsule][effects][looper]")
{
    Rig rig (capsule::Effects::rev);   // REV at full Wet Mix
    rig.settings.loop.heads[0].loop = true;
    rig.settings.loop.heads[0].volume = 1.0f;
    rig.settings.loop.record = true;
    rig.run (480, 0.25f);
    rig.run (23520, 0.0f);   // the reverb's tail rings on while it records
    rig.settings.loop.record = false;
    rig.settings.effects.faders[capsule::Effects::rev][5] = 0.0f;
    rig.settings.mix = 1.0f;   // the loop only
    rig.run (48000, 0.0f);
    rig.run (24000, 0.0f);   // one time round
    // The click and the crossfades at the loop's ends; a recorded tail would be thousands more.
    const auto heard = std::count_if (rig.left.begin(), rig.left.end(), [] (float x) { return std::abs (x) > 0.003f; });
    CHECK (heard > 400);
    CHECK (heard < 1200);
}

TEST_CASE ("ForeHead Looper: holding CC 99 makes the other CCs fine", "[capsule][midi]")
{
    PluginProcessor plugin;
    plugin.prepareToPlay (rate, 64);
    const auto mix = [&] {
        for (const auto* p : plugin.getParameters())
            if (dynamic_cast<const juce::RangedAudioParameter*> (p)->getParameterID() == "mix")
                return p->getValue();
        return -1.0f;
    };
    const auto send = [&] (int cc, int value) {
        juce::AudioBuffer<float> audio (2, 64);
        audio.clear();
        juce::MidiBuffer midi;
        midi.addEvent (juce::MidiMessage::controllerEvent (16, cc, value), 0);
        plugin.processBlock (audio, midi);
    };
    send (107, 64);
    send (99, 127);
    send (107, 76);
    CHECK (mix() == Catch::Approx (65.0f / 127.0f));
    send (99, 0);
    send (107, 77);
    CHECK (mix() == Catch::Approx (66.0f / 127.0f));
}

TEST_CASE ("Effects: a CC for F1 moves the mode that is on", "[capsule][effects][midi]")
{
    PluginProcessor plugin;
    plugin.prepareToPlay (rate, 64);
    const auto parameter = [&] (const juce::String& id) -> juce::AudioProcessorParameter& {
        for (auto* p : plugin.getParameters())
            if (dynamic_cast<juce::RangedAudioParameter*> (p)->getParameterID() == id)
                return *p;
        throw std::logic_error ("no such parameter");
    };
    const auto send = [&] (int cc, int value) {
        juce::AudioBuffer<float> audio (2, 64);
        audio.clear();
        juce::MidiBuffer midi;
        midi.addEvent (juce::MidiMessage::controllerEvent (16, cc, value), 0);
        plugin.processBlock (audio, midi);
    };
    const auto revBefore = parameter ("rev_size").getValue();
    parameter ("pre_mode").setValueNotifyingHost (0.5f);
    send (112, 127);
    CHECK (parameter ("dly_time").getValue() == Catch::Approx (1.0f));
    CHECK (parameter ("rev_size").getValue() == Catch::Approx (revBefore));
    // Two positions, not REV Route's three.
    send (102, 127);
    CHECK (parameter ("dly_sync").getValue() == Catch::Approx (1.0f));
    send (102, 0);
    send (102, 127);
    CHECK (parameter ("dly_sync").getValue() == Catch::Approx (0.0f));
    parameter ("pre_mode").setValueNotifyingHost (1.0f);
    send (112, 0);
    CHECK (parameter ("slip_time").getValue() == Catch::Approx (0.0f));
    CHECK (parameter ("dly_time").getValue() == Catch::Approx (1.0f));
}

TEST_CASE ("Capacitors: charge as the head goes round, fire, throw the head about and settle", "[capsule][capacitors]")
{
    capsule::Capsule capsule { 1u };   // a fixed seed: the same Lorenz every run
    capsule::Settings settings;
    settings.loop.heads[0].loop = true;
    capsule.prepare (rate, settings);
    const auto run = [&] (int samples, float level) {
        std::vector<float> l (static_cast<std::size_t> (samples), level), r = l;
        capsule.process (l.data(), r.data(), samples, settings);
    };
    const auto live = [&] (std::string_view wanted) {
        std::vector<float> found;
        capsule.live ([&] (const char* name, std::span<const float> list) {
            if (wanted == name)
                found.assign (list.begin(), list.end());
        });
        return found;
    };
    settings.loop.record = true;
    run (9600, 0.5f);
    settings.loop.record = false;
    run (9600 + 4800, 0.0f);
    const auto once = live ("charge")[0];
    CHECK (once > 0.16f);
    CHECK (once < 0.6f);
    CHECK (live ("charge")[1] < 0.001f);

    // Full within six times round; nothing has fired by hand.
    auto highest = 0.0f;
    for (int i = 0; i < 70; ++i)
    {
        run (960, 0.0f);
        highest = std::max (highest, live ("burst")[0]);
    }
    CHECK (highest > 0.8f);

    settings.capacitors.reset = true;
    run (480, 0.0f);
    CHECK (live ("burst")[0] < 0.001f);

    settings.capacitors.reset = false;
    settings.capacitors.fire[2] = true;
    run (480, 0.0f);
    CHECK (live ("burst")[2] > 0.9f);
    CHECK (live ("rho")[0] > 35.0f);
    run (192000, 0.0f);
    CHECK (live ("burst")[2] < 0.01f);

    // Mix at 0 is off: nothing charges or fires, and the attractor isn't stirred.
    settings.capacitors.mix = 0.0f;
    settings.capacitors.fire = { true, true, false, true };
    for (int i = 0; i < 100; ++i)
    {
        run (960, 0.0f);
        REQUIRE (live ("charge")[0] < 0.6f);
        REQUIRE (live ("burst")[0] + live ("burst")[1] + live ("burst")[3] < 0.001f);
        REQUIRE (live ("rho")[0] < 28.001f);
    }
}
