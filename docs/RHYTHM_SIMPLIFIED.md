# Rhythm (Simplified)

A streamlined 4-track euclidean rhythm generator for Ansible + Arc.

**Key differences from full Rhythm:**
- External clock only (no internal tempo)
- 3 edit modes: FILL, DIVISION, ROTATION
- Fixed pitch (middle C) and gate length (50ms)
- No presets or flash storage
- CV outputs show pattern density (fill/division ratio)

---

## Controls

| Control | Action |
|---------|--------|
| **Arc Encoders 1-4** | Adjust current parameter per track |
| **Key 1 short press** | Advance all patterns one step |
| **Key 1 long hold** | Cycle edit mode (FILL → DIV → ROT) |
| **Key 2 short press** | Reset all patterns to step 0 |

### Edit Modes

Hold Key 1 to cycle. LED feedback shows 1/2/3 dots at ring top:

| Mode | LEDs | Parameter | Range |
|------|------|-----------|-------|
| **FILL** | 1 dot | Hits in pattern | 0-32 |
| **DIV** | 2 dots | Pattern length | 1-32 |
| **ROT** | 3 dots | Pattern offset | -16 to +16 |

---

## Inputs/Outputs

| Jack | Function |
|------|----------|
| **In 1 (TR1)** | External clock - rising edge advances patterns |
| **In 2 (TR2)** | Reset - rising edge resets to step 0 |
| **TR 1-4** | Gate outputs (50ms pulse on euclidean hits) |
| **CV 1-4** | Pattern density (0-10V based on fill/division) |

---

## LED Display

Each Arc ring shows its track's euclidean pattern:

| Brightness | Meaning |
|------------|---------|
| **15** (brightest) | Current step + hit |
| **8** | Hit at other position |
| **2** (dim) | Empty step |

---

## Classic Patterns

| Fill | Div | Name | Pattern |
|------|-----|------|---------|
| 3 | 8 | Tresillo | `X..X..X.` |
| 5 | 8 | Cinquillo | `X.XX.XX.` |
| 4 | 16 | Four-on-floor | `X...X...X...X...` |
| 7 | 16 | West African | Complex bell pattern |

---

## Building

```bash
cd ~/ansible
./docker-build.sh
```

Output: `src/ansible.hex`

## Flashing

Use dfu-programmer or monome's flash tool to upload `ansible.hex` to your module.

---

## Tips

- **Polyrhythms**: Set different divisions per track (e.g., 16, 12, 7, 5)
- **Variations**: Use rotation to shift patterns without changing structure
- **CV modulation**: Patch density CV to filter cutoff for pattern-reactive timbres
- **Sync**: Use In 2 reset for phrase boundaries with your master sequencer
