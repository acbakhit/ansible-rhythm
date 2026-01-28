# Rhythm

Rhythm is an app for the Ansible Eurorack module that transforms Arc encoders into a 4-track euclidean rhythm generator. Each of the four Arc rings controls an independent euclidean sequencer, generating gates and pitch CV based on the Bjorklund algorithm — algorithmically distributing hits as evenly as possible across a defined number of steps.

When running Rhythm, an **orange LED** will indicate the mode is active.

This guide covers:
- [Basics](#basics) — Arc encoder and key controls, LED feedback
- [Edit Modes](#edit-modes) — Eight parameter control modes for rhythm design
- [Config](#config) — Tempo, clock division, sync, and mute settings
- [Presets](#presets) — Eight storable patterns with instant recall
- [Clocking](#clocking) — Internal tempo and external clock synchronization
- [Teletype](#teletype) — I2C integration for Teletype control (optional)

---

## Basics

Rhythm uses all four Arc encoders to control four independent rhythm tracks. Each track outputs:
- **CV** (outputs 1-4) — Pitch voltage based on current note and scale settings
- **Gate** (TR 1-4) — Trigger pulse when a euclidean "hit" occurs

### Default Controls

In PLAY mode (the default):
- **Arc encoder 1-4** — Adjust FILL (number of hits in the pattern) for each track
- **`Key 1` press** — Manually advance all patterns by one step
- **`Key 1` long hold** — Cycle through edit modes (FILL → DIVISION → ROTATION → PITCH → GATE → SCALE → OCTAVE → CONFIG)
- **`Key 2` press** — Reset all patterns to step 0 (restart from beginning)
- **`Key 2` long hold** — Cycle through presets (8 stored patterns)

### LED Feedback

The Arc's LED rings provide visual feedback of your euclidean patterns:
- **Brightest dots** (level 15) — Current playback position with a hit
- **Bright dots** (level 8) — Euclidean hits at other positions
- **Dim dots** (level 2) — Empty steps in the pattern
- **Off** — No step at this position (for patterns shorter than the full ring)

Each ring displays its track's euclidean pattern, scaled to fit the 64 LEDs around the ring. As patterns play, the brightest LED rotates around the ring, showing playback position in real-time.

---

## Edit Modes

Rhythm provides eight edit modes, each controlling different parameters of your euclidean rhythms. Cycle through modes by holding `Key 1` until the LED pattern changes, then release. Subsequent short presses of `Key 1` will advance through the modes.

### PLAY Mode (Default)
**Encoders 1-4:** Adjust FILL — the number of hits in each pattern (0-32)

This is the most immediate parameter — turning an encoder up adds more hits to the pattern, turning it down removes hits. A FILL of 0 produces silence, while a FILL equal to DIVISION produces a continuous stream of triggers.

Example patterns:
- Fill 4, Division 16: Four evenly-spaced hits `X...X...X...X...`
- Fill 8, Division 16: Eight evenly-spaced hits `X.X.X.X.X.X.X.X.`
- Fill 5, Division 8: Five hits distributed across eight steps `X.XX.XX.`

### DIVISION Mode
**Encoders 1-4:** Adjust DIVISION — the pattern length in steps (1-32)

Division determines how many steps comprise one complete euclidean pattern. Shorter divisions create faster, more repetitive patterns. Longer divisions allow more complex, evolving rhythms.

### ROTATION Mode
**Encoders 1-4:** Adjust ROTATION — shift the pattern offset (-32 to +32)

Rotation shifts the euclidean pattern forward or backward without changing its structure. This creates variations while maintaining the pattern's essential rhythm. A rotation of 0 keeps the original pattern, while positive/negative values shift it clockwise/counterclockwise.

### PITCH Mode
**Encoders 1-4:** Adjust PITCH — CV output note (0-127 semitones)

Sets the base pitch for each track's CV output. The actual voltage output is affected by the SCALE and OCTAVE settings. PITCH 60 corresponds to middle C, with each increment representing one semitone.

### GATE Mode
**Encoders 1-4:** Adjust GATE LENGTH — trigger duration (1-255 ms)

Controls how long each gate/trigger pulse stays high. Short gates (1-20ms) work well for percussive sounds, while longer gates (50-200ms) suit melodic voices or envelope-heavy patches.

### SCALE Mode
**Encoders 1-4:** Adjust SCALE — musical scale applied to pitch (0-7)

Quantizes the pitch output to specific musical scales:
- **0:** Chromatic (all semitones)
- **1-7:** Various scales (major, minor, pentatonic, etc.)

When a scale is selected, the CV output will snap to scale degrees based on the PITCH setting.

### OCTAVE Mode
**Encoders 1-4:** Adjust OCTAVE — octave offset (0-5)

Shifts the pitch output up in octave increments (0V, 1V, 2V, 3V, 4V, or 5V offset). Useful for creating harmonic layers or ensuring different tracks occupy different pitch registers.

### CONFIG Mode
Entered via `Key 1` long hold after cycling through all edit modes. Provides access to global settings:

- **Encoder 1:** TEMPO (40-300 BPM) — Sets internal clock speed
- **Encoder 2:** CLOCK DIVISION (1, 2, 4, 8, 16, 32) — How many internal ticks per step
- **Encoder 3:** SYNC MODE (Free / Synced) — Whether tracks advance together or independently
- **Encoder 4:** Individual track MUTES — Toggle tracks on/off

In CONFIG mode, the LED rings visualize the current settings:
- **Ring 1:** Tempo position indicator (40-300 BPM range)
- **Ring 2:** Clock division segments (more segments = finer division)
- **Ring 3:** Sync mode (solid ring = synced, dotted = free)
- **Ring 4:** Track mute states (bright = playing, dim = muted)

Press `Key 2` to cycle through which CONFIG parameter is active.

---

## Config

While you can access core settings through CONFIG mode (see above), some parameters benefit from detailed explanation:

### Tempo
When using the internal clock (no external clock connected), TEMPO sets the speed of pattern playback from 40 to 300 BPM. This maps to the speed of the base clock before CLOCK DIVISION is applied.

### Clock Division
Determines the relationship between the internal clock and pattern steps. Higher divisions create slower, more deliberate rhythms:
- **1:** Each internal tick = one step (fastest)
- **2:** Two ticks per step
- **4:** Four ticks per step
- **8:** Eight ticks per step
- **16:** Sixteen ticks per step
- **32:** Thirty-two ticks per step (slowest)

### Sync Mode
Controls how the four tracks relate to each other:
- **Free:** Each track advances at its own DIVISION rate — patterns can be different lengths and drift in/out of phase
- **Synced:** All tracks advance together — patterns stay locked in rhythmic relationship

### Mutes
Individual track mutes allow you to silence specific tracks while keeping their patterns running. Unmuting a track brings it back in, perfectly in sync with where it would have been.

---

## Presets

Rhythm stores **8 complete patterns** in preset slots. Each preset contains all parameters for all four tracks:
- Fill, Division, Rotation for each track
- Pitch, Gate Length, Scale, Octave for each track
- Global Tempo, Clock Division, and Sync Mode settings

### Cycling Presets
**`Key 2` long hold** — Cycle to the next preset (1 → 2 → 3 ... → 8 → 1)

When you switch presets:
- All parameters immediately load from the stored preset
- Step positions reset to 0 (patterns restart)
- All euclidean patterns regenerate based on new Fill/Division/Rotation
- Visual feedback updates on Arc LED rings

### Saving Changes
All parameter changes are **automatically saved** to the current preset. There is no separate "save" operation — if you adjust a FILL value in preset 3, preset 3 now contains that new FILL value.

This auto-save behavior means:
- You can freely experiment knowing changes persist
- Switching presets provides instant undo (return to previous preset to restore old settings)
- Your patterns survive power cycles

### Preset Backup
Presets are stored in Ansible's flash memory (NVRAM). To back up your presets:
1. Connect Ansible to a computer via USB
2. Access the USB disk mode (see [Ansible firmware documentation](https://monome.org/docs/ansible/))
3. Copy the preset file to your computer
4. Restore by copying the file back during USB disk mode

---

## Clocking

Rhythm supports both internal and external clock sources.

### Internal Clock
By default, Rhythm generates its own clock based on the TEMPO setting (40-300 BPM). The internal clock provides stable, precise timing and allows you to adjust tempo in real-time using CONFIG mode.

Clock division (set in CONFIG mode) determines how many internal ticks occur before each pattern step advances.

### External Clock
Connect a clock source to Ansible's **`In 1`** input. Rhythm automatically detects external clock and disables the internal tempo generator.

When clocked externally:
- Each rising edge on `In 1` advances all patterns by one step (if SYNC MODE is enabled)
- TEMPO parameter has no effect (external clock sets the speed)
- CLOCK DIVISION still applies — higher divisions mean more clock pulses required per step
- Manual step advance via `Key 1` still functions

### TR Input Functions
- **`In 1`** — External clock input (rising edge = advance patterns)
- **`In 2`** — Reset input (rising edge = reset all patterns to step 0)

Reset is particularly useful for synchronizing Rhythm with other sequencers or starting patterns from a known position.

### Editing While Clocked
All parameter changes take effect immediately, even while patterns are running:
- Adjusting FILL adds/removes hits from the pattern in real-time
- Changing DIVISION restructures the pattern length on the fly
- Modifying ROTATION shifts the pattern while it plays
- Pitch and gate changes affect the next triggered step

This allows for live performance and dynamic pattern evolution.

---

## Teletype

Rhythm can be controlled via I2C from Teletype, allowing complex sequencing and parameter automation.

When Ansible is in Rhythm mode, it responds to I2C commands at address **0x75** (II_RH_ADDR).

### Connection
Connect Ansible's I²C jack to Teletype (or other I²C controller) using a standard stereo cable.

### Teletype Operators
Rhythm implements operators for controlling all major parameters:

**Pattern Control**
- `RH.PRESET x` — Load preset x (0-7)
- `RH.RESET` — Reset all patterns to step 0
- `RH.CLK` — Manually advance patterns by one step

**Track Parameters** (track = 0-3)
- `RH.FILL track x` — Set fill (0-32) for track
- `RH.DIV track x` — Set division (1-32) for track
- `RH.ROT track x` — Set rotation (-32 to 32) for track
- `RH.PITCH track x` — Set pitch (0-127) for track
- `RH.GATE track x` — Set gate length (1-255ms) for track
- `RH.MUTE track x` — Set mute (0=unmuted, 1=muted) for track

**Global Parameters**
- `RH.TEMPO x` — Set tempo (40-300 BPM)
- `RH.DIV.CLK x` — Set clock division (1/2/4/8/16/32)
- `RH.SYNC x` — Set sync mode (0=free, 1=synced)

### Example Scripts

**Basic pattern variation:**
```
SCRIPT 1
RH.FILL 0 RRAND 0 16
RH.ROT 0 RRAND -8 8
```
Randomly vary the fill and rotation of track 1.

**Generative rhythm:**
```
INIT
RH.PRESET 0
RH.TEMPO 120

SCRIPT M
RH.DIV M RRAND 8 16
RH.FILL M RRAND 3 8
```
On each metro tick, randomize division and fill for track 1-4 based on metro count.

**Performance macro:**
```
SCRIPT 1: RH.PRESET 0; RH.TEMPO 140
SCRIPT 2: RH.PRESET 1; RH.TEMPO 100
SCRIPT 3: RH.PRESET 2; RH.TEMPO 180
```
Create instant preset+tempo snapshots for live performance.

---

## Tips & Techniques

### Euclidean Rhythm Classics
Certain fill/division combinations produce well-known rhythmic patterns:
- **E(3,8)** — Tresillo: The fundamental Latin rhythm `X..X..X.`
- **E(5,8)** — Cinquillo: Cuban rhythm `X.XX.XX.`
- **E(5,12)** — Venda clapping pattern
- **E(7,16)** — West African bell pattern
- **E(5,9)** — Arab rhythm

Experiment with these ratios as starting points for your patterns.

### Polyrhythms
Set different DIVISION lengths for each track to create polyrhythmic relationships:
- Track 1: Division 16, Fill 4 (quarter notes)
- Track 2: Division 12, Fill 3 (triplets)
- Track 3: Division 7, Fill 3 (odd meter)

The patterns cycle independently, creating complex evolving rhythmic textures.

### Generative Workflows
Use ROTATION to create variations without disrupting the core rhythm. Save these variations as different presets for instant recall during performance.

### CV Sequencing
Even if you're primarily interested in rhythm, don't ignore the PITCH parameter — use Rhythm's CV outputs to create evolving melodic sequences. The euclidean algorithm can generate interesting melodic patterns when combined with musical scales.

### Clocking Strategy
- Use **internal clock + high clock division** for deliberate, evolving patterns
- Use **external clock + low clock division** for tight rhythmic lock with the rest of your system
- Use **`In 2` reset** to create phrase boundaries and keep patterns synchronized with longer musical structures

---

*More documentation at [monome.org/docs/ansible](https://monome.org/docs/ansible/)*

[**back to top**](#rhythm)
