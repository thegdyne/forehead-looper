# Rumination Lab

What Rumination Lab pedals are made of. Four Head Looper uses all of it.

## Sound (`sound/`)

Header-only C++, namespace `rumination`. Each has `prepare (sampleRate)` and can be used alone.

| File | What it is |
|---|---|
| `Reverb.h` | Time Looper's Dattorro plate and its seven types (`../timelooper/`), at any sample rate |
| `Echo.h` | Stereo delay: ping-pong, tone, flutter, hold, tape-like time changes |
| `Slip.h` | Pitch shifter with a harmony voice, forwards and backwards |
| `Looper.h` | Record, overdub and four playback heads with position, size, pitch, level and pan |
| `Lorenz.h` | Four slow chaotic modulation sources |
| `Capacitors.h` | Charge up as heads go round, then burst: fold, ring, throw the head and kick the Lorenz |

## Panel (`page/`)

`lab.js` makes the controls, `lab.css` draws the rest, `parts/` has the rendered pictures.
Open `parts.html` in a browser to see every part working; its script is the example to copy.

A pedal's `ui/index.html` loads them as `../../../library/rumination-lab/page/...`, which works
opened from disk and in the plugin. The build embeds the library only for pages that load it.

## Pictures (`blender/`)

`theme.json` has the colours and `parts.json` the shared parts. A pedal only renders its own
panel, from the boxes in its `panel.json`. `build_library.py` says how at the top.

## A new pedal

1. `source/capsules/<name>/`: `Parameters.h`, `midi-map.json` and `Capsule.h`, which includes the
   sound blocks it wants and says how they are joined.
2. `panel.json`, then render it.
3. `ui/index.html`: place the parts over the boxes, and `plugin.link(id, state, el)` each one.
4. Its name, codes and `CAPSULE_DIR` at the top of `CMakeLists.txt`.
