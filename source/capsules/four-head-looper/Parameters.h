#pragma once

#include "../../params/Params.h"

// ForeHead Looper's parameters: every control on the page (ui/index.html). The page sends and shows positions (0 to 1), so a percentage is 0 to 100 here and 0 to 1 in
// the page's own table. F1 to F6, B1 to B3 and Type are one control each on the page and three
// parameters here, one per mode (REV, DLY, SLIP), so each mode keeps its own settings.
namespace capsule::param
{
inline constexpr params::FloatParameter revSize { "rev_size", "Rev Size", 0.5f, 2.0f, 1.25f, 1.0f, "x", 1 };
inline constexpr params::FloatParameter revDecay { "rev_decay", "Rev Decay", 0.5f, 2.0f, 1.0f, 1.0f, "x", 1 };
inline constexpr params::FloatParameter revPredelay { "rev_predelay", "Rev Pre-Delay", 0.0f, 100.0f, 0.0f, 1.0f, "ms", 1 };
inline constexpr params::FloatParameter revTone { "rev_tone", "Rev Hi Cut", 0.0f, 100.0f, 50.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter revShim { "rev_shim", "Rev Shimmer", 0.0f, 100.0f, 50.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter revAmt { "rev_amt", "Rev Wet Mix", 0.0f, 100.0f, 50.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter dlyTime { "dly_time", "Dly Time", 20.0f, 1500.0f, 340.0f, 1.0f, "ms", 1 };
inline constexpr params::FloatParameter dlyFeedback { "dly_feedback", "Dly Feedback", 0.0f, 95.0f, 52.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter dlyPingpong { "dly_pingpong", "Dly Ping-Pong", 0.0f, 100.0f, 55.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter dlyDamping { "dly_damping", "Dly Damping", 0.0f, 100.0f, 82.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter dlyFlutter { "dly_flutter", "Dly Flutter", 0.0f, 100.0f, 18.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter dlyAmt { "dly_amt", "Dly Wet Mix", 0.0f, 100.0f, 35.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter slipTime { "slip_time", "Slip Time", 3.0f, 500.0f, 120.0f, 1.0f, "ms", 1 };
inline constexpr params::FloatParameter slipFeedback { "slip_feedback", "Slip Feedback", 0.0f, 95.0f, 20.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter slipPitch { "slip_pitch", "Slip Pitch", -12.0f, 12.0f, 0.0f, 1.0f, "st", 1 };
inline constexpr params::FloatParameter slipTone { "slip_tone", "Slip Tone", 0.0f, 100.0f, 82.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter slipHarmony { "slip_harmony", "Slip Harmony", 0.0f, 100.0f, 70.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter slipAmt { "slip_amt", "Slip Wet Mix", 0.0f, 100.0f, 40.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head1Pos { "head1_pos", "H1 Pos", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head2Pos { "head2_pos", "H2 Pos", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head3Pos { "head3_pos", "H3 Pos", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head4Pos { "head4_pos", "H4 Pos", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head1Size { "head1_size", "H1 Size", -100.0f, 100.0f, 100.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head2Size { "head2_size", "H2 Size", -100.0f, 100.0f, 100.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head3Size { "head3_size", "H3 Size", -100.0f, 100.0f, 100.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head4Size { "head4_size", "H4 Size", -100.0f, 100.0f, 100.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head1Pitch { "head1_pitch", "H1 Pitch", -12.0f, 12.0f, 0.0f, 1.0f, "st", 1 };
inline constexpr params::FloatParameter head2Pitch { "head2_pitch", "H2 Pitch", -24.0f, 24.0f, 0.0f, 1.0f, "st", 1 };
inline constexpr params::FloatParameter head3Pitch { "head3_pitch", "H3 Pitch", -24.0f, 24.0f, 0.0f, 1.0f, "st", 1 };
inline constexpr params::FloatParameter head4Pitch { "head4_pitch", "H4 Pitch", -24.0f, 24.0f, 0.0f, 1.0f, "st", 1 };
inline constexpr params::FloatParameter head1Vol { "head1_vol", "H1 Vol", 0.0f, 100.0f, 100.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head2Vol { "head2_vol", "H2 Vol", 0.0f, 100.0f, 100.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head3Vol { "head3_vol", "H3 Vol", 0.0f, 100.0f, 100.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter head4Vol { "head4_vol", "H4 Vol", 0.0f, 100.0f, 100.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter mix { "mix", "Monitor Balance", 0.0f, 100.0f, 50.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter lorenzSpeed { "lorenz_speed", "Lorenz Speed", 0.001f, 4.0f, 0.4f, 0.25f, "x", 1 };
inline constexpr params::FloatParameter capMix { "cap_mix", "Capacitor Mix", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modF1 { "mod_f1", "F1 Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modF2 { "mod_f2", "F2 Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modF3 { "mod_f3", "F3 Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modF4 { "mod_f4", "F4 Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modF5 { "mod_f5", "F5 Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modF6 { "mod_f6", "F6 Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead1Pos { "mod_head1_pos", "H1 Pos Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead2Pos { "mod_head2_pos", "H2 Pos Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead3Pos { "mod_head3_pos", "H3 Pos Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead4Pos { "mod_head4_pos", "H4 Pos Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead1Size { "mod_head1_size", "H1 Size Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead2Size { "mod_head2_size", "H2 Size Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead3Size { "mod_head3_size", "H3 Size Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead4Size { "mod_head4_size", "H4 Size Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead1Pitch { "mod_head1_pitch", "H1 Pitch Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead2Pitch { "mod_head2_pitch", "H2 Pitch Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead3Pitch { "mod_head3_pitch", "H3 Pitch Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead4Pitch { "mod_head4_pitch", "H4 Pitch Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead1Vol { "mod_head1_vol", "H1 Vol Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead2Vol { "mod_head2_vol", "H2 Vol Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead3Vol { "mod_head3_vol", "H3 Vol Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead4Vol { "mod_head4_vol", "H4 Vol Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead1Pan { "mod_head1_pan", "H1 Pan Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead2Pan { "mod_head2_pan", "H2 Pan Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead3Pan { "mod_head3_pan", "H3 Pan Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter modHead4Pan { "mod_head4_pan", "H4 Pan Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter inputLevel { "input_level", "Input", -24.0f, 24.0f, 0.0f, 1.0f, "dB", 1 };
inline constexpr params::FloatParameter recThreshold { "rec_threshold", "Rec Threshold", -60.0f, 0.0f, -36.0f, 1.0f, "dB", 1 };
inline constexpr params::FloatParameter head1Send { "head1_send", "H1 FX Send", 0.0f, 127.0f, 127.0f, 1.0f, "", 1 };
inline constexpr params::FloatParameter head2Send { "head2_send", "H2 FX Send", 0.0f, 127.0f, 127.0f, 1.0f, "", 1 };
inline constexpr params::FloatParameter head3Send { "head3_send", "H3 FX Send", 0.0f, 127.0f, 127.0f, 1.0f, "", 1 };
inline constexpr params::FloatParameter head4Send { "head4_send", "H4 FX Send", 0.0f, 127.0f, 127.0f, 1.0f, "", 1 };
inline constexpr params::FloatParameter markTime { "mark_time", "Mark Length", 10.0f, 5000.0f, 1500.0f, 0.5f, "ms", 1 };
inline constexpr params::FloatParameter tempo { "tempo", "Tempo", 40.0f, 240.0f, 120.0f, 1.0f, "", 1 };   // when the host has none
inline constexpr params::FloatParameter overdubFade { "overdub_fade", "Overdub Fade", 0.0f, 100.0f, 0.0f, 1.0f, "%", 2 };   // added in 1.1: see fine
// How much of the input goes to the effects, beside the heads' FX Sends. Added in 1.2.
inline constexpr params::FloatParameter inputSend { "input_send", "In FX Send", 0.0f, 127.0f, 127.0f, 1.0f, "", 3 };

// Rev Route, Wet On (each mode) and Rec Mode are no longer on the page and the sound doesn't use
// them; they stay so that projects saved with 1.0 and 1.1 still load. Input Send and Auto replace them.
inline constexpr params::SteppedParameter revRoute { "rev_route", "Rev Route", { "Input", "Both", "Loop" }, 3, 1, 1 };
inline constexpr params::SteppedParameter revType { "rev_type", "Rev Type", { "Pedal", "Room", "Chamber", "Hall", "Plate", "Spring", "Shimmer", "Space" }, 8, 3, 1 };
inline constexpr params::SteppedParameter dlySync { "dly_sync", "Dly Sync", { "Free", "Sync" }, 2, 0, 1 };
inline constexpr params::SteppedParameter dlyDiv { "dly_div", "Dly Division", { "1/16", "1/8", "1/8D", "1/4", "1/2" }, 5, 1, 1 };
inline constexpr params::SteppedParameter slipDirection { "slip_direction", "Slip Direction", { "Forward", "Both", "Reverse" }, 3, 0, 1 };
inline constexpr params::SteppedParameter slipInterval { "slip_interval", "Slip Interval", { "Oct Dn", "Min 3rd", "Maj 3rd", "4th", "5th", "Oct Up", "Detune" }, 7, 5, 1 };
inline constexpr params::SteppedParameter preMode { "pre_mode", "Mode", { "REV", "DLY", "SLIP" }, 3, 0, 1 };
inline constexpr params::SteppedParameter recAuto { "rec_auto", "Rec Mode", { "Manual", "Auto Start", "Auto Start + Stop" }, 3, 0, 1 };

inline constexpr params::BoolParameter revWetOn { "rev_wet_on", "Rev Wet On", true, 1 };
inline constexpr params::BoolParameter revFreeze { "rev_freeze", "Rev Freeze", false, 1 };
inline constexpr params::BoolParameter dlyWetOn { "dly_wet_on", "Dly Wet On", true, 1 };
inline constexpr params::BoolParameter dlyHold { "dly_hold", "Dly Hold", false, 1 };
inline constexpr params::BoolParameter slipWetOn { "slip_wet_on", "Slip Wet On", true, 1 };
inline constexpr params::BoolParameter slipHold { "slip_hold", "Slip Hold", false, 1 };
inline constexpr params::BoolParameter head1Loop { "head1_loop", "H1 Loop", true, 1 };
inline constexpr params::BoolParameter head2Loop { "head2_loop", "H2 Loop", false, 1 };
inline constexpr params::BoolParameter head3Loop { "head3_loop", "H3 Loop", false, 1 };
inline constexpr params::BoolParameter head4Loop { "head4_loop", "H4 Loop", false, 1 };
inline constexpr params::BoolParameter recToggle { "rec_toggle", "Rec", false, 1 };
inline constexpr params::BoolParameter markHead2 { "mark_head_2", "Mark 2", false, 1 };
inline constexpr params::BoolParameter markHead3 { "mark_head_3", "Mark 3", false, 1 };
inline constexpr params::BoolParameter markHead4 { "mark_head_4", "Mark 4", false, 1 };
inline constexpr params::BoolParameter trigHead1 { "trig_head_1", "Trig 1", false, 1 };
inline constexpr params::BoolParameter trigHead2 { "trig_head_2", "Trig 2", false, 1 };
inline constexpr params::BoolParameter trigHead3 { "trig_head_3", "Trig 3", false, 1 };
inline constexpr params::BoolParameter trigHead4 { "trig_head_4", "Trig 4", false, 1 };
inline constexpr params::BoolParameter resetKnobs1 { "reset_knobs_1", "H1 Reset Knobs", false, 1 };
inline constexpr params::BoolParameter resetKnobs2 { "reset_knobs_2", "H2 Reset Knobs", false, 1 };
inline constexpr params::BoolParameter resetKnobs3 { "reset_knobs_3", "H3 Reset Knobs", false, 1 };
inline constexpr params::BoolParameter resetKnobs4 { "reset_knobs_4", "H4 Reset Knobs", false, 1 };
inline constexpr params::BoolParameter resetMods1 { "reset_mods_1", "H1 Reset Mods", false, 1 };
inline constexpr params::BoolParameter resetMods2 { "reset_mods_2", "H2 Reset Mods", false, 1 };
inline constexpr params::BoolParameter resetMods3 { "reset_mods_3", "H3 Reset Mods", false, 1 };
inline constexpr params::BoolParameter resetMods4 { "reset_mods_4", "H4 Reset Mods", false, 1 };
inline constexpr params::BoolParameter clearLoop { "clear_loop", "Clear", false, 1 };
inline constexpr params::BoolParameter capTrig1 { "cap_trig_1", "C1 Trig", false, 1 };
inline constexpr params::BoolParameter capTrig2 { "cap_trig_2", "C2 Trig", false, 1 };
inline constexpr params::BoolParameter capTrig3 { "cap_trig_3", "C3 Trig", false, 1 };
inline constexpr params::BoolParameter capTrig4 { "cap_trig_4", "C4 Trig", false, 1 };
inline constexpr params::BoolParameter capReset { "cap_reset", "Cap Reset", false, 1 };
inline constexpr params::BoolParameter head1Mute { "head1_mute", "H1 Mute", false, 1 };
inline constexpr params::BoolParameter head2Mute { "head2_mute", "H2 Mute", false, 1 };
inline constexpr params::BoolParameter head3Mute { "head3_mute", "H3 Mute", false, 1 };
inline constexpr params::BoolParameter head4Mute { "head4_mute", "H4 Mute", false, 1 };
// Held: CCs move knobs finely, as Shift does a drag. Added in 1.1, so its version is 2, which keeps
// the older parameters in their places in an AU.
inline constexpr params::BoolParameter fine { "fine", "Fine", false, 2 };
inline constexpr params::BoolParameter inputMute { "input_mute", "Input Mute", false, 2 };
// Added in 1.2. Auto: REC waits for the input to pass Rec Threshold, then records.
inline constexpr params::BoolParameter recAutoOn { "rec_auto_on", "Auto", false, 3 };
inline constexpr params::BoolParameter fxReset { "fx_reset", "FX Reset Knobs", false, 3 };
inline constexpr params::BoolParameter fxModReset { "fx_mod_reset", "FX Reset Mods", false, 3 };

// Host parameter order: floats, then stepped, then bools.
inline constexpr std::array floats {
    &revSize, &revDecay, &revPredelay, &revTone, &revShim, &revAmt,
    &dlyTime, &dlyFeedback, &dlyPingpong, &dlyDamping, &dlyFlutter, &dlyAmt,
    &slipTime, &slipFeedback, &slipPitch, &slipTone, &slipHarmony, &slipAmt,
    &head1Pos, &head2Pos, &head3Pos, &head4Pos, &head1Size, &head2Size,
    &head3Size, &head4Size, &head1Pitch, &head2Pitch, &head3Pitch, &head4Pitch,
    &head1Vol, &head2Vol, &head3Vol, &head4Vol, &mix, &lorenzSpeed,
    &capMix, &modF1, &modF2, &modF3, &modF4, &modF5,
    &modF6, &modHead1Pos, &modHead2Pos, &modHead3Pos, &modHead4Pos, &modHead1Size,
    &modHead2Size, &modHead3Size, &modHead4Size, &modHead1Pitch, &modHead2Pitch, &modHead3Pitch,
    &modHead4Pitch, &modHead1Vol, &modHead2Vol, &modHead3Vol, &modHead4Vol, &modHead1Pan,
    &modHead2Pan, &modHead3Pan, &modHead4Pan, &inputLevel, &recThreshold,
    &head1Send, &head2Send, &head3Send, &head4Send, &markTime, &tempo,
    &overdubFade, &inputSend,
};
inline constexpr std::array stepped {
    &revRoute, &revType, &dlySync, &dlyDiv, &slipDirection, &slipInterval,
    &preMode, &recAuto,
};
inline constexpr std::array bools {
    &revWetOn, &revFreeze, &dlyWetOn, &dlyHold, &slipWetOn, &slipHold,
    &head1Loop, &head2Loop, &head3Loop, &head4Loop, &recToggle, &markHead2,
    &markHead3, &markHead4, &trigHead1, &trigHead2, &trigHead3, &trigHead4,
    &resetKnobs1, &resetKnobs2, &resetKnobs3, &resetKnobs4, &resetMods1, &resetMods2,
    &resetMods3, &resetMods4, &clearLoop, &capTrig1, &capTrig2,
    &capTrig3, &capTrig4, &capReset, &head1Mute, &head2Mute, &head3Mute,
    &head4Mute, &fine, &inputMute, &recAutoOn, &fxReset, &fxModReset,
};
}
