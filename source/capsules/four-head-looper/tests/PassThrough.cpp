#include <PluginProcessor.h>
#include <catch2/catch_test_macros.hpp>

TEST_CASE ("Four Head Looper: audio passes through unchanged until the looper is built", "[capsule]")
{
    PluginProcessor processor;
    processor.prepareToPlay (48000.0, 64);
    juce::AudioBuffer<float> audio (2, 64);
    juce::MidiBuffer midi;
    for (int i = 0; i < 64; ++i)
    {
        audio.setSample (0, i, static_cast<float> (i) / 64.0f);
        audio.setSample (1, i, static_cast<float> (-i) / 64.0f);
    }
    const auto before = audio;
    processor.processBlock (audio, midi);
    for (int channel = 0; channel < 2; ++channel)
        for (int i = 0; i < 64; ++i)
            CHECK (juce::exactlyEqual (audio.getSample (channel, i), before.getSample (channel, i)));
}
