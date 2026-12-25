# Changelog

## Unreleased

- **A MIDI channel of its own:** right-click the panel, MIDI Channel, so that another plugin's controller beside it moves nothing here. All
  channels until you choose one, and saved with the project. A control you have learned keeps the channel it was learned on.

## 1.2.1

- **Light on Linux:** the panel is drawn with far less work. On Linux it could lag, and take most of a processor core.
- **The panel redraws only what has changed.** It drew everything again for every frame, even with nothing playing.

## 1.2.0

Projects saved with 1.0.0 and 1.1.0 open, with Auto off.

- **The loop records only what comes in.** The effects come after the loop: you hear them on top,
  and they are never recorded, so overdubs stay as clear as what you played. A project that relied
  on REV or SLIP being recorded will now sound drier.
- **The effects are a bus.** **In → FX** (CC 50) and each head's FX Send feed them; **Return** (F6,
  was Wet Mix) is how loud they come back. A new copy starts at Return 100 % with every send at
  halfway. REV, DLY and SLIP all hear the same, and none of them turns the dry sound down any more:
  DLY above 50 % and SLIP used to. A 1.0 or 1.1 project keeps its old Wet Mix setting as its
  Return, so its effects come back quieter (DLY at 35 % was full level before, and is now 35 %), and
  one with no In → FX saved starts it at 64: turn Return or the sends up to taste.
- **Auto** (CC 96) in place of Rec Mode: press REC and it records when you play. Press REC again to
  set the loop.
- **Reset** (CC 100) and **Reset Mods** (CC 101) for the effect on screen.
- **A head's window opens to the right:** Position is where it starts, and Size grows it from
  there, as in Sloth No More and Hold Music. Near the loop's end it is squeezed. Before, Size grew
  it at both ends.
- **Smoother joins:** a head's window goes round with a 20 ms crossfade (equal power on a smaller
  window, as in Hold Music; straight on the whole loop, where both sides are the same sound), and a
  head fades in over 15 ms.
- **Safer:** a broken value coming in (as some audio drivers send) is treated as silence, so it can
  never get into the loop; the output is bent gently above 0.9 so four heads and the effects can't
  go past 0 dB; and the tail is an hour, not infinite, which some VST3 hosts mishandled.
- **Each copy has its own Lorenz:** two ForeHeads in a project start at different places on the
  attractor, so their modulation doesn't move together.
- **Linux app:** it starts at 48000 Hz and 512 samples. It used to start at 8000 and 16, which sounded dull and could stop with an error.
- **Output meter** beside the input meter.
- **Fewer switches:** Wet On is gone (Return at 0 does it, and CC 77 is free), and so is Rev Route
  (In → FX does it). CC 102 is still Sync on DLY and Direction on SLIP, and does nothing on REV.
  A 1.1 project saved with a mode's Wet On off now has that effect on: pull its Return down. MIDI
  you learned to Wet On, Rev Route or Rec Mode still loads but does nothing: learn it again on
  Return, In → FX or Auto.

## 1.1.0

Projects saved with 1.0.0 open as they were.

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
