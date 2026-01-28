# Rhythm Quick Reference Card

## Basic Controls

| Control | Action | Result |
|---------|--------|--------|
| **Arc Encoder 1-4** | Turn | Adjust current parameter for each track |
| **`Key 1` press** | Short | Advance all patterns one step |
| **`Key 1` hold** | Long | Cycle edit modes |
| **`Key 2` press** | Short | Reset patterns to step 0 |
| **`Key 2` hold** | Long | Cycle presets (1-8) |

## Edit Modes

Press and hold `Key 1` to cycle through modes:

| Mode | Parameter | Range | Description |
|------|-----------|-------|-------------|
| **1. PLAY** | Fill | 0-32 | Number of hits in pattern |
| **2. DIVISION** | Division | 1-32 | Pattern length in steps |
| **3. ROTATION** | Rotation | -32 to +32 | Shift pattern offset |
| **4. PITCH** | Pitch | 0-127 | Base note (60 = middle C) |
| **5. GATE** | Gate Length | 1-255ms | Trigger duration |
| **6. SCALE** | Scale | 0-7 | Musical scale (0=chromatic) |
| **7. OCTAVE** | Octave | 0-5 | Octave offset (+0V to +5V) |
| **8. CONFIG** | Various | — | Global settings (see below) |

## Config Mode Parameters

In CONFIG mode, `Key 2` press cycles between:

| Encoder | Parameter | Range | Visual |
|---------|-----------|-------|--------|
| **1** | Tempo | 40-300 BPM | Moving dot on ring 1 |
| **2** | Clock Division | 1, 2, 4, 8, 16, 32 | Segments on ring 2 |
| **3** | Sync Mode | Free / Synced | Dotted / Solid ring 3 |
| **4** | Track Mutes | On / Off | Brightness on ring 4 |

## Outputs

| Output | Function |
|--------|----------|
| **CV 1-4** | Pitch voltage (quantized to scale) |
| **TR 1-4** | Gate/trigger (fires on euclidean hits) |
| **`In 1`** | External clock input |
| **`In 2`** | Reset input (restart patterns) |

## LED Feedback

| Brightness | Meaning |
|------------|---------|
| **15** (Brightest) | Current step + hit |
| **8** (Bright) | Hit at other position |
| **2** (Dim) | Empty step |
| **0** (Off) | No step |

## Classic Euclidean Patterns

Quick reference for well-known rhythms:

| Pattern | Name | Style |
|---------|------|-------|
| **E(3,8)** | Tresillo | `X..X..X.` Latin |
| **E(5,8)** | Cinquillo | `X.XX.XX.` Cuban |
| **E(5,12)** | Venda | `X..X.X..X.X.` African |
| **E(7,16)** | Bossa Nova | West African bell |
| **E(5,9)** | — | Arab rhythm |
| **E(2,5)** | — | `X.X..` Basic |
| **E(3,4)** | — | `XXX.` Almost full |
| **E(4,7)** | — | `X.X.X.X` Sparse |

## Preset Workflow

- **8 presets** available
- **Auto-save** — all changes save immediately
- **`Key 2` hold** — cycle through presets
- Each preset stores: all track parameters + global settings

## Teletype Integration

I2C address: **0x75** (II_RH_ADDR)

**Essential Commands:**
```
RH.PRESET x          # Load preset (0-7)
RH.FILL track x      # Set fill for track (0-3)
RH.DIV track x       # Set division for track
RH.ROT track x       # Set rotation for track
RH.PITCH track x     # Set pitch (0-127)
RH.TEMPO x           # Set tempo (40-300)
RH.RESET             # Reset patterns
RH.CLK               # Manual advance
```

## Tips

**Polyrhythms:** Different division lengths = complex rhythms
**Rotation:** Quick variations without changing pattern structure
**Mutes:** Solo/group tracks for arrangement
**External Clock:** `In 1` auto-detected, disables internal tempo
**Reset:** `In 2` for phrase boundaries

---

**Full documentation:** `RHYTHM_GUIDE.md`
**monome.org/docs/ansible**
