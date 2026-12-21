# Controls reference

**Generated from the plugin. Do not edit by hand.** It is regenerated when someone runs this, not on every build, so it can be behind the code:

```bash
scripts/run-in-container.sh ./build-linux/Tests "[.write-controls-doc]"
```

How the signal path works: [ARCHITECTURE.md](ARCHITECTURE.md). Default MIDI CCs: the capsule's `midi-map.json` (`source/capsules/<name>/midi-map.json`).

## Every parameter

| Control | Id | Type | Range | Default |
|---|---|---|---|---|
| Rev Size | `rev_size` | Knob | 0.5 to 2 x | 1.3 x |
| Rev Decay | `rev_decay` | Knob | 0.5 to 2 x | 1 x |
| Rev Pre-Delay | `rev_predelay` | Knob | 0 to 100 ms | 0 ms |
| Rev Hi Cut | `rev_tone` | Knob | 0 to 100 % | 50 % |
| Rev Shimmer | `rev_shim` | Knob | 0 to 100 % | 50 % |
| Rev Wet Mix | `rev_amt` | Knob | 0 to 100 % | 50 % |
| Dly Time | `dly_time` | Knob | 20 to 1500 ms | 340 ms |
| Dly Feedback | `dly_feedback` | Knob | 0 to 95 % | 52 % |
| Dly Ping-Pong | `dly_pingpong` | Knob | 0 to 100 % | 55 % |
| Dly Damping | `dly_damping` | Knob | 0 to 100 % | 82 % |
| Dly Flutter | `dly_flutter` | Knob | 0 to 100 % | 18 % |
| Dly Wet Mix | `dly_amt` | Knob | 0 to 100 % | 35 % |
| Slip Time | `slip_time` | Knob | 3 to 500 ms | 120 ms |
| Slip Feedback | `slip_feedback` | Knob | 0 to 95 % | 20 % |
| Slip Pitch | `slip_pitch` | Knob | -12 to 12 st | 0 st |
| Slip Tone | `slip_tone` | Knob | 0 to 100 % | 82 % |
| Slip Harmony | `slip_harmony` | Knob | 0 to 100 % | 70 % |
| Slip Wet Mix | `slip_amt` | Knob | 0 to 100 % | 40 % |
| H1 Pos | `head1_pos` | Knob | 0 to 100 % | 0 % |
| H2 Pos | `head2_pos` | Knob | 0 to 100 % | 0 % |
| H3 Pos | `head3_pos` | Knob | 0 to 100 % | 0 % |
| H4 Pos | `head4_pos` | Knob | 0 to 100 % | 0 % |
| H1 Size | `head1_size` | Knob | -100 to 100 % | 100 % |
| H2 Size | `head2_size` | Knob | -100 to 100 % | 100 % |
| H3 Size | `head3_size` | Knob | -100 to 100 % | 100 % |
| H4 Size | `head4_size` | Knob | -100 to 100 % | 100 % |
| H1 Pitch | `head1_pitch` | Knob | -12 to 12 st | 0 st |
| H2 Pitch | `head2_pitch` | Knob | -24 to 24 st | 0 st |
| H3 Pitch | `head3_pitch` | Knob | -24 to 24 st | 0 st |
| H4 Pitch | `head4_pitch` | Knob | -24 to 24 st | 0 st |
| H1 Vol | `head1_vol` | Knob | 0 to 100 % | 100 % |
| H2 Vol | `head2_vol` | Knob | 0 to 100 % | 100 % |
| H3 Vol | `head3_vol` | Knob | 0 to 100 % | 100 % |
| H4 Vol | `head4_vol` | Knob | 0 to 100 % | 100 % |
| Monitor Balance | `mix` | Knob | 0 to 100 % | 50 % |
| Lorenz Speed | `lorenz_speed` | Knob | 0 to 4 x | 0.4 x |
| Capacitor Mix | `cap_mix` | Knob | 0 to 100 % | 0 % |
| F1 Mod | `mod_f1` | Knob | -100 to 100 % | 0 % |
| F2 Mod | `mod_f2` | Knob | -100 to 100 % | 0 % |
| F3 Mod | `mod_f3` | Knob | -100 to 100 % | 0 % |
| F4 Mod | `mod_f4` | Knob | -100 to 100 % | 0 % |
| F5 Mod | `mod_f5` | Knob | -100 to 100 % | 0 % |
| F6 Mod | `mod_f6` | Knob | -100 to 100 % | 0 % |
| H1 Pos Mod | `mod_head1_pos` | Knob | -100 to 100 % | 0 % |
| H2 Pos Mod | `mod_head2_pos` | Knob | -100 to 100 % | 0 % |
| H3 Pos Mod | `mod_head3_pos` | Knob | -100 to 100 % | 0 % |
| H4 Pos Mod | `mod_head4_pos` | Knob | -100 to 100 % | 0 % |
| H1 Size Mod | `mod_head1_size` | Knob | -100 to 100 % | 0 % |
| H2 Size Mod | `mod_head2_size` | Knob | -100 to 100 % | 0 % |
| H3 Size Mod | `mod_head3_size` | Knob | -100 to 100 % | 0 % |
| H4 Size Mod | `mod_head4_size` | Knob | -100 to 100 % | 0 % |
| H1 Pitch Mod | `mod_head1_pitch` | Knob | -100 to 100 % | 0 % |
| H2 Pitch Mod | `mod_head2_pitch` | Knob | -100 to 100 % | 0 % |
| H3 Pitch Mod | `mod_head3_pitch` | Knob | -100 to 100 % | 0 % |
| H4 Pitch Mod | `mod_head4_pitch` | Knob | -100 to 100 % | 0 % |
| H1 Vol Mod | `mod_head1_vol` | Knob | -100 to 100 % | 0 % |
| H2 Vol Mod | `mod_head2_vol` | Knob | -100 to 100 % | 0 % |
| H3 Vol Mod | `mod_head3_vol` | Knob | -100 to 100 % | 0 % |
| H4 Vol Mod | `mod_head4_vol` | Knob | -100 to 100 % | 0 % |
| H1 Pan Mod | `mod_head1_pan` | Knob | -100 to 100 % | 0 % |
| H2 Pan Mod | `mod_head2_pan` | Knob | -100 to 100 % | 0 % |
| H3 Pan Mod | `mod_head3_pan` | Knob | -100 to 100 % | 0 % |
| H4 Pan Mod | `mod_head4_pan` | Knob | -100 to 100 % | 0 % |
| Input | `input_level` | Knob | -24 to 24 dB | 0 dB |
| Rec Threshold | `rec_threshold` | Knob | -60 to 0 dB | -36 dB |
| H1 FX Send | `head1_send` | Knob | 0 to 127 | 127 |
| H2 FX Send | `head2_send` | Knob | 0 to 127 | 127 |
| H3 FX Send | `head3_send` | Knob | 0 to 127 | 127 |
| H4 FX Send | `head4_send` | Knob | 0 to 127 | 127 |
| Mark Length | `mark_time` | Knob | 10 to 5000 ms | 1500 ms |
| Tempo | `tempo` | Knob | 40 to 240 | 120 |
| Overdub Fade | `overdub_fade` | Knob | 0 to 100 % | 0 % |
| In FX Send | `input_send` | Knob | 0 to 127 | 127 |
| Rev Route | `rev_route` | Steps | Input, Both, Loop | Both |
| Rev Type | `rev_type` | Steps | Pedal, Room, Chamber, Hall, Plate, Spring, Shimmer, Space | Hall |
| Dly Sync | `dly_sync` | Steps | Free, Sync | Free |
| Dly Division | `dly_div` | Steps | 1/16, 1/8, 1/8D, 1/4, 1/2 | 1/8 |
| Slip Direction | `slip_direction` | Steps | Forward, Both, Reverse | Forward |
| Slip Interval | `slip_interval` | Steps | Oct Dn, Min 3rd, Maj 3rd, 4th, 5th, Oct Up, Detune | Oct Up |
| Mode | `pre_mode` | Steps | REV, DLY, SLIP | REV |
| Rec Mode | `rec_auto` | Steps | Manual, Auto Start, Auto Start + Stop | Manual |
| Rev Wet On | `rev_wet_on` | Switch | Off, On | On |
| Rev Freeze | `rev_freeze` | Switch | Off, On | Off |
| Dly Wet On | `dly_wet_on` | Switch | Off, On | On |
| Dly Hold | `dly_hold` | Switch | Off, On | Off |
| Slip Wet On | `slip_wet_on` | Switch | Off, On | On |
| Slip Hold | `slip_hold` | Switch | Off, On | Off |
| H1 Loop | `head1_loop` | Switch | Off, On | On |
| H2 Loop | `head2_loop` | Switch | Off, On | Off |
| H3 Loop | `head3_loop` | Switch | Off, On | Off |
| H4 Loop | `head4_loop` | Switch | Off, On | Off |
| Rec | `rec_toggle` | Switch | Off, On | Off |
| Mark 2 | `mark_head_2` | Switch | Off, On | Off |
| Mark 3 | `mark_head_3` | Switch | Off, On | Off |
| Mark 4 | `mark_head_4` | Switch | Off, On | Off |
| Trig 1 | `trig_head_1` | Switch | Off, On | Off |
| Trig 2 | `trig_head_2` | Switch | Off, On | Off |
| Trig 3 | `trig_head_3` | Switch | Off, On | Off |
| Trig 4 | `trig_head_4` | Switch | Off, On | Off |
| H1 Reset Knobs | `reset_knobs_1` | Switch | Off, On | Off |
| H2 Reset Knobs | `reset_knobs_2` | Switch | Off, On | Off |
| H3 Reset Knobs | `reset_knobs_3` | Switch | Off, On | Off |
| H4 Reset Knobs | `reset_knobs_4` | Switch | Off, On | Off |
| H1 Reset Mods | `reset_mods_1` | Switch | Off, On | Off |
| H2 Reset Mods | `reset_mods_2` | Switch | Off, On | Off |
| H3 Reset Mods | `reset_mods_3` | Switch | Off, On | Off |
| H4 Reset Mods | `reset_mods_4` | Switch | Off, On | Off |
| Clear | `clear_loop` | Switch | Off, On | Off |
| C1 Trig | `cap_trig_1` | Switch | Off, On | Off |
| C2 Trig | `cap_trig_2` | Switch | Off, On | Off |
| C3 Trig | `cap_trig_3` | Switch | Off, On | Off |
| C4 Trig | `cap_trig_4` | Switch | Off, On | Off |
| Cap Reset | `cap_reset` | Switch | Off, On | Off |
| H1 Mute | `head1_mute` | Switch | Off, On | Off |
| H2 Mute | `head2_mute` | Switch | Off, On | Off |
| H3 Mute | `head3_mute` | Switch | Off, On | Off |
| H4 Mute | `head4_mute` | Switch | Off, On | Off |
| Fine | `fine` | Switch | Off, On | Off |
| Input Mute | `input_mute` | Switch | Off, On | Off |
| Auto | `rec_auto_on` | Switch | Off, On | Off |
| FX Reset Knobs | `fx_reset` | Switch | Off, On | Off |
| FX Reset Mods | `fx_mod_reset` | Switch | Off, On | Off |
