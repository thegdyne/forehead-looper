# Changelog

## 1.1.0

Projects saved with 1.0.0 open as they were. They keep their own MIDI map, so to get the new CCs in
one, right-click a control and choose "Forget all learned mappings".

- **Fine MIDI control:** hold FINE (CC 99) and your controller's knobs move 12 times less. The
  computer's Shift does it too, while the plugin's window has the keyboard.
- **See which heads are on:** each head has a Loop button, lit in its own colour, in place of the
  small light. A head that is off is dim and has no box on the screen. Mute lights red.
- **Head 2 is green,** so it no longer looks like modulation, which is light blue.
- **See your marks:** press Mark during a recording and its box appears on the screen straight away,
  around the moment it will loop.
- **Input Mute** (CC 48), beside the input level. The loop plays on.
- **Overdub Fade** (CC 49): each pass of overdubbing turns down what was there, from not at all
  (the default) to replacing it.
- **Type a value:** double-click a control's name or number, type what you want ("1.5 s", "-6") and
  press Enter. Double-clicking the control itself still resets it.

## 1.0.0

First release.

- **Looper:** records up to 5 minutes, with overdub, and hands-free recording that starts when you
  play and can end when you stop.
- **Four heads** on the one loop, each with its own position, size, direction, pitch, volume, pan,
  mute and effects send.
- **Mark:** press during a recording, just after something you like, and that head loops it.
- **Effects:** reverb, ping-pong delay or slip harmoniser.
- **Movement:** a Lorenz attractor can move the heads and the effects, and a capacitor on each head
  charges as it plays and fires bursts.
- **MIDI:** a default CC for nearly every control, and MIDI learn.
- **Windows** is new and lightly tested: please report what you find.
- The loop's audio isn't saved with the project. Its settings and MIDI mappings are.

Parameter IDs are final from this release.
