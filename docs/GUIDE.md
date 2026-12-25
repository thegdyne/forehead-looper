# ForeHead Looper: how to play it, and how it works

It’s a looper with four playback heads. You record one loop, and four heads read it at once, each from its own place, at its own length, speed and direction.

![The ForeHead Looper panel](images/panel.jpg)

The left side is effects. The right side is the heads, with the record buttons under them. The strip across the middle moves things by itself, and does nothing until you turn it up, so leave it until you get there.

- **To turn a knob or fader,** drag it up or down. The sliders that lie flat drag sideways. Hold Shift for fine movement. Double-click a knob or fader to put it back where it started.
- **To type a value,** double-click the control’s name, or the number beside it if it shows one. Type, and press Enter.
- **The name turns into the value** while you move a control.
- **The small “CC” numbers** are the MIDI controls each one answers to. To change one, right-click the control and pick **MIDI Learn**. While **FINE** is held, a MIDI knob moves 12 times less.

## Get a loop

1. **Put headphones on.** Through speakers, a microphone records the loop as well as you, and it can feed back.
2. In the standalone app the microphone starts muted. Go to **Options**, then **Audio/MIDI Settings**, and untick **Mute audio input**. In a DAW, put the plugin on a track with sound coming in.
3. Press **REC** and say a sentence or two, about 12 seconds. The button now reads **SET LOOP**.
4. Press it again. Your sentence comes straight back, and keeps coming.

That’s head 1. It starts at the beginning, plays all of it, and goes round. The other three are off, which is why they’re dim.

There’s a hall reverb on you and on the loop from the start. For both dry, pull **RETURN**, on the left, to the bottom.

If the input meter hardly moves, turn **INPUT** up. If **CLIP** lights, turn it down.

## Make it four

Turn **Vol** on all four heads down to about halfway first, to leave room. Then add the others one at a time:

1. **A phrase, slow and low.** Press **LOOP** beside **H2 Pos**. Double-click the name **H2 Pitch** and type -12. Head 2 says the same words an octave down, at half the speed. Turn **H2 Size** down to about a quarter past three, and **H2 Pos** up until the green box on the screen sits on a phrase. The box is the part it plays.
2. **A phrase, backwards.** Press head 3’s **LOOP**. Turn **H3 Size** left, past noon, to about a quarter to nine. It buzzes on the way through. Now sweep **H3 Pos** slowly to choose which phrase.
3. **A phrase, fast.** Press head 4’s **LOOP**. Turn **H4 Size** to about a quarter past three, **H4 Pos** to a different phrase, and type 12 into **H4 Pitch**.

There is still only one recording. Nothing was copied or changed.

<img src="images/guide-heads.svg" width="400" alt="One 12 second recording with four windows on it, and below, what each head plays over the next 12 seconds: all of it once, a phrase at half speed, a phrase backwards, and a phrase at double speed">

The four go round at different rates, so they keep meeting in new places.

## Catch the moment just gone

This is what **MARK 2**, **MARK 3** and **MARK 4** are for. By the time you know a line is good, it’s over. Press a Mark then. It takes what came just before your press.

<img src="images/guide-mark.svg" width="400" alt="Mark 2 is pressed just after a phrase, and takes the stretch before the press. Once the loop is set, head 2 plays it round and round">

If you’ve just done the exercise above, first press **CLEAR**, turn **LOOP** off on heads 2 to 4, and press **H2 KNOBS**, **H3 KNOBS** and **H4 KNOBS** to put their knobs back.

1. Press **REC** as they begin.
2. When a line lands, press **MARK 2** as it ends. A green box appears on the screen, over what it took. You won’t hear it until the loop is set.
3. Use **MARK 3** and **MARK 4** for two more. Pressed the wrong moment? Press the same Mark again on a better one, and the box moves.
4. Press **SET LOOP**. All three start together, each going round its own phrase.

When the loop is set, a Mark does four things to its head: sets **Pos**, sets **Size**, turns its **LOOP** on, and puts its **Vol** at halfway. You can carry on from there by hand. The speaker can carry on too, and nothing more goes into the loop.

### Getting it right live

- **Set Mark length for the lines you expect.** It runs from 10 ms to 5 seconds and starts at 1.5, which is a short phrase. It can’t be more than half the loop.
- **You can still change it after marking,** up to the moment you press **SET LOOP**. The boxes on the screen show what you’ll get. After that, use **Size**.
- **Too much on the end?** Your reaction time is in there. Turn **Size** down a little. The start stays put and the end comes in.
- **Missed the start?** Turn **Pos** down a little. The whole window slides back.
- **You may not want the whole reading back.** Head 1 plays all of it, at whatever **H1 Vol** is, the instant you set the loop. Turn **H1 Vol** down beforehand, or press its **Mute**.
- **Pitch isn’t touched.** Set head 2 to -12 before the reading, and the line you catch arrives an octave down.

### Marking a loop that’s already playing

Mark works here too, but it follows **head 1**, whatever else you’re listening to: it takes the stretch of the loop that ends where head 1 is reading. So keep head 1 going, forwards, with its **Pos** at 0 and **Size** full, or you’ll catch something you didn’t hear. A Mark can’t reach back past the loop’s beginning: press just after head 1 has gone round and you get the opening, not the ending.

### For the next reading

Press **CLEAR**. It empties the loop and the marks, but no knob moves: heads 2 to 4 stay on, pointing at the same places. Mark them again, or turn their **LOOP** off, or they’ll join in when you next set a loop.

## How it’s built

Read it from the top down.

<img src="images/guide-signal-flow.svg" width="400" alt="Signal flow: the input goes to the loop, to Monitor Balance and to the effects. The loop feeds four heads, which go to Monitor Balance and to the effects. The effects come back after Monitor Balance">

**The loop only records what comes in.** The effects are further down, so you can drown a voice in reverb while you record it and the loop stays dry.

### The loop

It’s one stretch of memory, in mono, up to five minutes long. At five minutes it sets itself. **REC is still on at that point, so it goes straight on to overdubbing,** and you’re speaking over your own beginning. For anything long, watch the time beside **Stage**.

- **REC** changes its name to say what the next press does: **REC**, **SET LOOP**, **OVERDUB**, **STOP DUB**.
- **Auto** is for starting with your hands full. Turn it on: a red line appears on the input meter, and **REC** becomes **ARM**. Press that, and it waits. Recording starts when the sound passes the line, and keeps the hundredth of a second before it, so the first consonant survives. Drag the line to suit the room. You still press **SET LOOP** yourself.
- **CLEAR** while you’re recording or overdubbing starts a new recording at once. With **Auto** on, it waits for the red line first.

**Overdubbing** adds a new layer to the loop. All four heads read that same loop, so all four get the new layer. It goes in where head 1 is reading, then runs on at normal speed. With head 1 on the whole loop at its own pitch, what you add lands on what you hear. If head 1 is pitched, reversed or on a small window, it won’t.

**Overdub fade** turns the old layers down as the new one goes in. At **OFF** they pile up. At 100% each pass replaces what was there. In between, old layers sink away over several passes. It works for as long as you’re overdubbing, whether you’re making a sound or not, so stop dubbing when you stop playing. There’s no undo.

### The heads

On a tape machine, the head is the part that reads the tape. Four heads on one tape loop would play four parts from one strip. Here each head can also move, turn round and change speed.

Each one plays a **window**: a stretch of the loop, round and round.

- **Pos** is where the window starts, from the beginning of the loop to its end.
- **Size** is how far it reaches from there, always to the right. Fully right is all of it, noon is the smallest, and left of noon is the same again but played backwards.
- **Pitch** is the speed it reads at. As with tape, pitch and time go together: 12 semitones up is an octave higher and over in half the time. Head 1 goes 12 either way, the others 24.
- **Vol** is its level, and it also turns down what the head sends to the effects.

**Size isn’t an even scale.** Most of its travel is for short windows. For a 10 second loop:

| Size knob | Window |
| --- | --- |
| **Fully right** | 10 s |
| **Twenty past three** | 1.4 s |
| **Quarter to three** | 0.5 s |
| **Quarter past two** | 0.23 s |
| **One o’clock** | 0.03 s |
| **Noon** | 0.005 s |

Turn it down slowly from the right and listen to a sentence become a word, then a stutter, then a buzz. Below about a twentieth of a second, the repeats come too fast to count and you hear them as a note. At noon it goes round 187 times a second (with the audio at 48 kHz), and **Pitch** tunes it.

**Pos and Size share the space.** A window can’t go past the loop’s end, so with **Size** fully right, turning **Pos** up makes the window shorter. At the far right it’s down to that buzz.

**LOOP** and **TRIG** start a head from the beginning of its window. **TRIG** plays it once, if **LOOP** is off. Turning **LOOP** off doesn’t cut a head short: it plays to the end of its window, then stops. For silence now, use **Mute**. A muted head keeps moving, so it comes back wherever it has got to.

**H1 KNOBS** and its neighbours put a head’s four big knobs back. **H1 MODS** zeroes its small black ones, which come [later](#let-it-move-by-itself).

### The effects

These work as a bus does on a mixing desk. Everything has a **send**, which is how much of it goes in. The effect has one **Return**, which is how loud it comes back. The dry sound carries on alongside, untouched.

- **In → FX** is the send for your live sound.
- **FX**, on the green strip, is each head’s send. All five sends start at 64, which is halfway.
- **Return** starts at 100%. At 0, the effect is off.

So a dry voice over a drowned loop is **In → FX** at 0 and the heads’ **FX** up. For one distant head among three close ones, turn that head’s **FX** up and the other three down to 0.

There are three effects, and you hear one at a time. All three are always listening, though, so when you switch, the new one arrives with its tail already going.

- **REV** is a reverb with eight types. With **Pre-Dly** at 0, each type uses its own gap before the reverb starts. The **Shimmer** fader only does something on the **SHIMMER** type.
- **DLY** repeats. **Ping-Png** sends the repeats from side to side, and **Flutter** makes them waver. Press **FREE** and it changes to **SYNC**: the time now comes from the row of divisions and the **BPM**, which is your DAW’s tempo if you’re in one, so **Time/Div** stops doing anything.
- **SLIP** plays a copy of the last moment, at **Pitch**. **Harmony** adds a second copy at the interval you pick, an octave up to begin with. The **FORWARD** button turns it round: press it to step on to **BOTH**, then **REVERSE**.

**RESET** puts the faders and type of the effect on screen back where they started.

**Hi Cut**, **Damping** and **Tone** all work the same way: up is brighter, down is darker.

**FREEZE**, called **HOLD** on the other two, keeps what the effect has and lets nothing new in. Freeze a reverb on one long vowel and it hangs there while you play over it.

### Monitor Balance

In the middle, your live sound and the loop are both at full level. Moving it only turns one of them down. It doesn’t change what’s recorded, and it doesn’t touch the effects, which come back after it.

**If the plugin is on a send,** your live sound is already reaching the mixer by its own route. Slide this fully right, to **LOOP ONLY**, or you’ll hear yourself twice. Your voice still goes to the effects, so set **In → FX** to 0 as well if you want only the loop.

Last of all is a soft ceiling. It leaves the sound alone up to about 1 dB below full, then rounds off the peaks. Four heads playing the same thing at full **Vol** will be well into it, so turn them down if it sounds squashed.

## Let it move by itself

The strip in the middle has two parts. The Lorenz moves knobs smoothly. The capacitors throw them about.

### One route first

1. Set head 2 on a phrase, with **LOOP** on.
2. Beside **H2 Pos** is a small black knob, tagged **Q2**. Turn it up to about 20%.
3. Watch head 2’s box on the screen. It drifts from side to side, and the phrase changes as it goes. A dashed outline shows where you set it.
4. Move **SPEED** on the Lorenz panel.

Every small black knob works that way. It sets how far the control beside it gets moved, and turning it left of noon moves it the opposite way. They all start at 0%, which is off. **ALL ZERO** puts them back.

100% is the control’s whole range, so a little goes a long way. On **H2 Pitch**, 5% is already up to 2.4 semitones each way. At the end of its travel a control turns back, so a **Vol** set at full only dips.

### Where the movement comes from

It’s the Lorenz system: three equations from weather modelling, and one dot that follows them. The dot circles one side for a while, crosses to the other, and never repeats. Nothing in it is random. At the speed it starts with, 0.40x, a circle takes about two and a half seconds.

Four readings are taken from that one dot:

- **Q1** is how far left or right it is. It stays on one side while the dot does, then swaps.
- **Q2** is nearly the same movement as Q1, a touch ahead.
- **Q3** is how high it is. It goes up and down once every circle.
- **Q4** is highest when the dot swings out wide, on either side.

<img src="images/guide-lorenz.svg" width="400" alt="The four Lorenz sources over 24 seconds. Q1 and Q2 follow almost the same path. Q3 and Q4 go their own ways">

### Different on every head

You can’t choose which reading goes where. They’re wired in, each head starting one further along than the last:

| Head | Pos, Size, Pitch, Vol and Pan |
| --- | --- |
| **H1** | Q1, Q2, Q3, Q4 |
| **H2** | Q2, Q3, Q4, Q1 |
| **H3** | Q3, Q4, Q1, Q2 |
| **H4** | Q4, Q1, Q2, Q3 |

So turn up the same small knob on all four heads and you get related movements, not one movement four times. Where two heads are on **Q1** and **Q2** they’ll nearly match. Set one of them to a minus amount and they’ll go opposite ways instead.

The six faders have small knobs as well. Those stay where they are when you change effect. An amount you set for reverb **Size** will be moving the delay’s **Time/Div** the moment you press **DLY**.

**Pan** has no big knob. A head sits in the middle until something moves it.

### The capacitors

Each head has one. It charges a little every time the head gets to the end of its window, and charges more when the head or your live sound is loud. When it’s full it fires, empties, and starts again. That takes between two and seven passes.

For the two or three seconds after it fires, the head:

- goes through a **wavefolder**, which bends the tops of the wave back down and adds overtones
- rings through two very short echoes, tuned differently on each head, and some of that ringing goes to the effects through the head’s **FX**
- has its **Pos**, **Size**, **Pitch** and **Pan** thrown somewhere else, then settles back

It also kicks the Lorenz dot, so everything on a small black knob feels it too.

**MIX** is how much of all that you get. **It starts at 0, which is off,** and then the **TRIG** buttons under the lamps do nothing either. Turn it up to about 30% and press one. A long window rarely gets to the end, so it rarely fires. A short one can go off about once a second.

### Patches to try

Press **ALL ZERO** before each one, and turn **LOOP** off on any head it doesn’t use.

**A room of voices.** Mark three phrases, or set three by hand. Turn up **PAN** on heads 2, 3 and 4 to about 60%, but make head 3’s minus. Put **SPEED** at about 0.15x. The voices change places slowly.

**Reading in the wrong order.** **Mute** head 1. On head 2, turn **LOOP** on, set **Size** to a window of a word or two and **Pos** to the middle. Turn its **Pos** amount to 50%, with **SPEED** at 0.10x. It wanders through the reading, picking up words as it finds them.

**A chord from one vowel.** Be on **REV**, with **RETURN** up. Find a long vowel with head 2, its **Pitch** at 0, and turn **Size** down until it’s a steady note. Double-click head 2’s **Pos** and **Size** to read them, and type the same numbers into all three heads, with **LOOP** on. Type 7 into **H3 Pitch** and 12 into **H4 Pitch**. Press **FREEZE**, then **Mute** all the heads. The reverb holds the chord.

**Something in the wiring.** Mark three phrases, with **Mark length** under a second. Turn the capacitor **MIX** to 40%. The phrases hold steady, then one breaks up and pulls itself together.

## Reading the screen

| What you see | What it is |
| --- | --- |
| **Four rows** | The same loop four times, once for each head. A head that’s off leaves its row blank |
| **A box** | That head’s window |
| **The upright line in it** | Where the head is reading now |
| **A dashed box** | Where you set the window, when something is moving it |
| **A box labelled MARK 2** | What head 2 will take when you set the loop |
| **C, L40 or R40** | Where the head is, left to right |
| **0.0s**, top right | Where the window starts |
| **F or R** | Forwards or backwards |
| **72.0ks** | How long the window is, in thousands of samples. At 48 kHz, 48ks is one second |
| **-12st** | Pitch in semitones, to the nearest whole one |

## If you get lost

- **Nothing records:** check **Mute audio input** is unticked, and that **MUTE** beside **INPUT** isn’t lit red. If the button says **CANCEL**, **Auto** is still waiting for you to pass the red line.
- **A head is silent:** is its **LOOP** lit? Heads 2 to 4 start off. Then check **Vol**, **Mute**, and that **Monitor Balance** isn’t at **LIVE ONLY**.
- **A head is only a buzz:** **Size** is near noon, or **Pos** is near the end.
- **Two heads are slightly out of tune:** the screen rounds **Pitch**, so 6.7 reads as +7. Type the number instead.
- **MARK did nothing:** there was no recording or loop to mark.
- **MARK took the wrong bit:** see [Marking a loop that’s already playing](#marking-a-loop-thats-already-playing).
- **It’s all one big smear:** turn **Return** down, then the sends.
- **It’s a mess:** press **ALL ZERO** and **CAP RESET**, put the capacitor **MIX** at 0, then use **KNOBS** on each head.
- **The loop has gone:** the settings are saved with your project, but **the loop’s audio isn’t**. Closing the app or the project loses it, and so does changing the sample rate. If you want to keep one, record the output while it plays.
