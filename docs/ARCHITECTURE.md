# How it works

What the code does today, briefly. Agent-maintained: update it on the same branch when the
code it describes changes. Behaviour the plugin must have is in [SPEC.md](SPEC.md); each
parameter's range and default is in [CONTROLS.md](CONTROLS.md) (generated).

## Framework and capsule

`source/capsules/<name>/` holds everything specific to one plugin, in files with the same names
in every capsule, all in namespace `capsule`: its parameter lists (`Parameters.h`), its DSP
(`Capsule.h`: a `Capsule` class with `read`, `prepare` and `process`), its default MIDI map
(`midi-map.json`), its page or its controls, with its images and fonts (`ui/`), and its own tests (`tests/`). Everything else
in `source/` is the framework. `CAPSULE_DIR` in CMakeLists.txt picks the capsule: it is on the
include path, so the framework includes `<Capsule.h>` and `<Parameters.h>` by name, and CMake
builds only that capsule's sources, `ui/` folder, map and tests. The capsules are `example` and
`four-head-looper` (built here).

## Signal path

Stereo out; the input is mono or stereo. In `PluginProcessor::processBlock`:

1. MIDI CCs are applied to parameters (`receiveMidi`, see SPEC.md "MIDI control").
2. A mono input is copied to the right channel.
3. The capsule's `process`, in place. The example capsule applies Output Gain
   (`OutputGain.h` in the capsule): -60 to 0 dB, ramped over 20 ms to each new value, linear in
   amplitude. At its default (0 dB) the plugin passes audio through unchanged.

No latency. The tail is none unless the capsule has `tailSeconds`. Bypassed (`processBlockBypassed`), MIDI is still applied and a mono input
is still copied to both sides; the capsule's `process` is not called. (The example's gain, on
re-enable, ramps from the last gain it rendered.)

## Parameters

`params/Params.h` has the parameter types; the capsule declares every host parameter in three
lists (floats, stepped, bools), in host order. The processor builds its parameter layout, its
state validation and the values it hands the capsule's `read` from those lists, and
`params/MidiMap.h` checks them against the capsule's `midi-map.json` at compile time. A capsule can have up to
512 parameters (`MidiLearn::maxControls`); `"cc": null` in the map means no default CC.

## State

`getStateInformation` saves the parameter tree (root tag `PluginState`, `schemaVersion` 1)
plus the learned MIDI mappings. `setStateInformation` rejects the whole state, keeping the
current values, if the tag or schema version differs, a parameter appears twice, or a value
is not a finite number in range. Unknown parameter ids are dropped. Controls in the capsule's
optional `notSaved` list (a record button, triggers) are neither saved nor loaded.

## ForeHead Looper

`Capsule::process`: Input (-24 to +24 dB), then the input meter's peaks, then the loop, which
records only the input, then the effects, a bus after the loop: they hear the input (Input Send)
and each head (its FX Send, after the head's Volume, Pan and Mute), all three alike, and nothing
from them is recorded. Then Monitor Balance between the input and the loop (both at full level in
the middle, each side turning only the other down) with the effects' Return added on top, then the
ceiling and the output meter's peaks. No effect turns the dry sound down. Rev Route, each mode's
Wet On and Rec Mode are kept as parameters so older projects load, but the sound doesn't use them:
Input Send, Return and Auto (`rec_auto_on`, `Looper::Auto::start`) replace them. The sound blocks are
in `source/library/rumination-lab/sound/`; `Effects.h` joins REV (`Reverb.h`: Room, Chamber,
Hall, Plate, Spring, Shimmer and Space are the Dattorro-based spaces in `Spaces.h`; Pedal is Time
Looper's Dattorro, `source/library/timelooper/`, run at its own 62,500 ticks a second), DLY and
SLIP; all three always run. Rev Pre-Delay at 0 and Rev Hi Cut at 50 % give each type its own gap
and brightness. The library is copied from open-starter's `source/library`; refresh it from there
rather than editing it here. `Looper.h` here differs from open-starter's: Position is where a
head's window starts and Size grows it to the right; joins are 20 ms, equal power on a smaller
window and straight on the whole loop, and a head fades in over 15 ms (less on a shorter window). The input is checked (`isSane`, clamped
to 100) before anything else, and the output goes through a ceiling, untouched up to 0.9. `Looper.h` has the loop (mono, up to 300 s, allocated in
`prepare`, kept when the rate doesn't change) and its four heads; its opening comment says how
REC, overdub, Clear, Loop, Trig and Auto (recording that starts, and can end, by the input's level) behave; the plugin uses only Auto's start. `Lorenz.h` is the four modulation sources, run in audio
time; `Capsule::modulated` and `modulatedEffects` add them to the heads' controls and to F1 to F6
every 32 samples. `Capacitors.h` is the four capacitors, which shape each head inside
`Looper::play`. Mark 2 to 4 (`Capsule::followMarks`) set their head's Position, Size, Vol and Loop to
loop what came just before the press, Mark Length long, as soon as there is a loop. Until then
the page draws each mark where it was pressed (`markedAt`). The loop's audio is not saved.

## MIDI

`engine/MidiLearn.h` holds the default map (from the JSON, via the generated
`MidiMapData.inc`) and the learned mappings, published to the audio thread as one bit mask of
controls per channel and CC. `PluginProcessor` owns it, calls `handle` for each CC on the
audio thread, and `takeLearned` on a 10 ms message-thread timer.

A capsule whose page shows one control for several parameters lists them in `midiShared`, with the
stepped parameter that picks between them in `midiSelector`: a CC for any of them then moves the
one that is picked. A capsule with `setTempo` is given the host's tempo before each `process`.
One with `takeMoves` is asked after each `process` which parameters it wants set, and the plugin
sets them as it does for a CC. While a capsule's `midiFine` parameter is on, CCs move knobs finely
(`MidiLearn::turn`).

## UI

`PluginEditor` is a `WebBrowserComponent` serving pages from binary data. The build embeds every
file in the capsule's `ui/` folder with its path (`source/ui/PageFiles.cmake`), and
`source/PageFiles.h` finds them by address. A capsule's page comes in one of two forms:

| `ui/` holds | The page is |
|---|---|
| `index.html` | That file, whole: any HTML, any number of controls. Nothing of the framework's is on it |
| `capsule.js`, no `index.html` | The framework's (`source/ui/index.html`), where `app.js` calls `capsule.js` to build the controls |

Either way, `ui/images/dial.png` is at `./images/dial.png` on the page and fonts work the same.
The framework's own files are always at `./plugin/` (so `ui/plugin/` is not allowed); without an
`index.html` they are at `./` too, after the capsule's.

### A page of its own

The page loads `<script type="module" src="./plugin/plugin.js"></script>` in its `<head>` (the
configure stops if it doesn't). From `DOMContentLoaded` on it has `window.plugin`:

- `plugin.link(id, control, element)` keeps a control and parameter `id` at the same value.
  `control` is any object with `getNormalisedValue()`, `setNormalisedValue(0..1)` and
  `valueChangedEvent.addListener(fn)`; `element` is what to right-click for MIDI learn (it
  needs a CSS position, for the badge).
- `plugin.tag(id, element)` changes which parameter an element stands for.
- `plugin.text(id)` gives the plugin's readout and its reading of typed text.
- Text marked `data-value`, inside its control's `data-param` element or naming a parameter itself
  (`data-value="mix"`), takes a typed value: double-click it (`typing.js`).
- `plugin.parameters` (every id) and `plugin.productName`.

The rules are in `page-link.js`: the plugin's value wins when the window opens, a change on
either side goes to the other without echoing, and changes made while the mouse button is down
are one gesture. Opened in a browser as a mock-up, the same file finds no `plugin.js` and
`window.plugin` is undefined, so it runs alone. `plugin.js` also sets up MIDI learn (with its
styles, `midi.css`) and the frame handshake. The page scales itself to the window.

### Every page

Each float parameter gets a `WebSliderRelay` (the framework's page gives it a rotary knob, `rotary.js`);
each bool parameter gets a `WebToggleButtonRelay` (the framework's page draws none). Parameter values
reach the page through `WebParameterSync`, at most once a frame per control, and the next
frame waits for the page's `pluginFrameHandled`. MIDI learn is native functions (`midiLearn`,
`midiCancelLearn`, `midiForget`, `midiForgetAll`, `midiState`) called from `midi.js`. The
framework's page is drawn at the capsule's size (`capsule::editorWidth` and `editorHeight` in `Capsule.h`; 360 x 280
for the example), the window opens at that size, and it scales and resizes at that aspect ratio.

### Live values

A capsule can show more than its controls (meters, a waveform, playheads) by having
`live (out)` in its `Capsule`: it calls `out (name, span of floats)` for each list, on the
message thread, reading atomics its `process` writes. `WebParameterSync` asks for them with
each frame (30 a second), and `PluginEditor::sendLive` sends the lists that changed, rounded to
4 decimals. The page gets them with `plugin.onLive((values, changed) => ...)`. Nothing is sent
until the page asks, and everything is sent again after a frame the page never answered.

## Typed values

Every knob (float or stepped parameter) has a readout, and a value can be typed into it in
the readout's own terms. `params/TypedValue.h` gives each parameter a default readout from
its table entry (`readout`: "340 ms", "1.20 s", "12.0 kHz", "+6.0 dB", a step's name;
decimal places follow the range), and reads typed text back (`typed::positionFor`: sweeps
the control end to end, describes each position, narrows in round the nearest match and
puts the control in the middle of that readout's span, so units convert, a step's name
selects it, and every readout types back to itself). A capsule may describe controls itself with
`static std::string describe (std::string_view id, const Settings&)` in its `Capsule`,
returning "" for the default; the example doesn't. `PluginProcessor::describeParameter`
and `positionForText` do this on the message thread, and the editor exposes them to the page
as native functions `describeParameters` and `positionForText`. On the page,
`plugin-text.js` (`pluginText(id)`) wraps the two calls, and `value-entry.js`
(`createValueEntry`) is the typing box for any readout: double-click, Enter, Escape, invalid
text marked. `rotary.js` uses it, and the example capsule hands its knobs `pluginText`.

JUCE's slider and toggle states call their listeners only for values the plugin sends, and
`WebParameterSync` doesn't send back a change the page made. `rotary.js` redraws itself
after its own changes; a capsule's own controls wrap their states with `announceLocal`
(`local-state.js`) so they can redraw from listeners alone. `value-entry.js`'s default setter
calls the listeners itself.
