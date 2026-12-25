# ForeHead Looper

A looper with four playback heads, by Rumination Lab. Record one loop, then let four heads read it
at once, each from its own place, at its own length, speed and direction. A Lorenz attractor can
push them about.

For macOS (AU and VST3), Windows and Linux (VST3 and a standalone app). Free and open source.

## Install

### macOS 11 or newer, Apple Silicon or Intel

Paste this into Terminal, then quit and reopen your DAW:

```bash
curl -fsSL https://raw.githubusercontent.com/thegdyne/forehead-looper/main/scripts/install-mac.sh | bash
```

It installs the AU and the VST3 for you only, with no password. The plugin isn't signed by Apple. If
you download the zip with a browser instead, macOS will block it until you clear that.

### Windows 10 or 11, 64-bit

Windows is still on 1.1.0, so some of the controls below differ.

1. Download the Windows zip from the
   [1.1.0 release](https://github.com/thegdyne/forehead-looper/releases/tag/v1.1.0). Right-click it,
   Properties, tick Unblock, then extract it.
2. Copy `ForeHead Looper.vst3` into `C:\Program Files\Common Files\VST3` and rescan in your DAW, or
   run `ForeHead Looper.exe` on its own.

It isn't signed. If Windows warns you, press More info, then Run anyway. The window needs Microsoft's
WebView2, which Windows 11 includes.

### Linux (x86_64, glibc 2.38 or newer: Ubuntu 24.04, Mint 22, Fedora 40)

From the [latest release](https://github.com/thegdyne/forehead-looper/releases/latest):

- **Ubuntu and Mint:** install the `.deb`, which has the standalone app and the VST3:
  `sudo apt install ./forehead-looper_1.2.1_amd64.deb`
- **Other systems:** unpack the VST3 into `~/.vst3`:
  `mkdir -p ~/.vst3 && tar -xzf forehead-looper-1.2.1-vst3-linux.tar.gz -C ~/.vst3`.
  The window needs WebKitGTK 4.1 (`webkit2gtk4.1` on Fedora).

## Start

1. Put it on a track with sound coming in.
2. Press **REC**, play, then press it again (**SET LOOP**). Head 1 plays the loop straight away.
3. Press a head's **LOOP** button to start it looping. A head that is off is dim.
4. Turn its **Size** down to just right of noon for a short piece of the loop, and move **Pos** to
   choose which piece. Left of noon plays backwards.

There is a full guide, from first loop to what every part does: [docs/GUIDE.md](docs/GUIDE.md).

## The controls

- **Auto:** press REC and it waits for you to play, then records. Press REC again to set the loop.
  The red line on the input meter is the level it waits for.
- **The loop records only what comes in.** The effects come after it: you hear them, but they are
  never recorded.
- **Mark 2, 3, 4:** press just after something you like. That head loops the moment before your
  press, as soon as there is a loop. **Mark length** sets how much it takes.
- **Overdub fade:** while you overdub, how much of the loop each pass takes away. Off, layers add up.
- **Input mute,** beside the input level: the loop plays on.
- **FINE:** while it is held, the knobs on your MIDI controller move 12 times less.
- **The effects are a bus.** **FX**, beside each head's Pan, is how much of that head goes to them,
  after its Volume, Pan and Mute. **In → FX**, above the effects, is how much of the input goes to
  them. **Return** (F6) is how loud they come back. They start at Return 100 % with every send at
  halfway: set the sends to taste.
- **Reset** and **Reset Mods**, above the effects: the effect on screen's F1 to F6 and type, or
  their modulation, back to where they start.
- **Freeze** (REV) and **Hold** (DLY, SLIP) keep what the effect has and take nothing new in. Return
  at 0 turns the effect off.
- **Monitor Balance:** what you hear, from your live playing to the loop. In the middle both are at
  full level. If the plugin is on a send, set it to LOOP ONLY, or you will hear your live sound
  twice.
- **The small black knobs** set how far the Lorenz attractor moves the control beside them.
- **Capacitor Mix** starts at 0, which is off. Turn it up and each head charges as it goes round,
  then fires a burst.
- **SLIP** adds a copy of the sound at an interval. Octaves stay in key; the other intervals are
  fixed, so they may not.

Hold Shift while dragging for fine control, and double-click to reset. Double-click a control's
name or number to type a value. Right-click a control to learn a MIDI CC. Every control: [docs/CONTROLS.md](docs/CONTROLS.md).

The loop's audio isn't saved with your project, only the settings.

## Build it

It is a JUCE plugin made from [Pamplejuce](https://github.com/sudara/pamplejuce).

- macOS: `scripts/build-local.sh` builds and installs the AU and the VST3, and validates the AU.
- Linux: [docs/LINUX.md](docs/LINUX.md).
- Windows: `.github/workflows/windows.yml` has the steps.
- How the code works: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md). Contributing:
  [CONTRIBUTING.md](CONTRIBUTING.md).

## Licence

[AGPL-3.0](LICENSE).
