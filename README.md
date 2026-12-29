# B0002 · Magellan ISA

A CPU designed from scratch — instruction set, microcode and datapath — simulated in
Logisim and then driven on real hardware.

**The ISA:** 109 opcodes defined in a 256-entry space (`Magellan Instructions V4.csv`).
Registers are `A`, `B` and `RPT`, backed by RAM, an immediate operand (`$`), and a stack:

| Class | Examples |
|---|---|
| Arithmetic / logic | `A = A + B`, `B = A ^ RAM`, `RPT = RPT + $` |
| Moves | `A = RAM`, `RAM = RPT`, `B = $` |
| Stack | `PUSH A`, `POP PC`, `POP RPT` |
| Clears | `A = 0`, `RAM = 0` |
| Branches | `JMP NC`, `JMP A = B`, `JMP A + B > 255`, `JMP B >= A` |

The CSV doubles as the **microcode source** — 24 control columns (`LDA`, `LDB`, `LDRAM`,
`SPTINC`, `PC+2`, `NEGY`, `OPP0-2`, …) that assemble into `microcode_output.mem` for the
instruction-decode ROM.

- `Magellan_Mk_I` → `Mk_IV.circ` — four generations; Mk IV splits out `ALU`, `IDU` and `CombinationalAdders` subcircuits
- `Logisim Circuits/` — the earlier `8bit_Computer_V10/V11` line the design grew out of, with its instruction-set spreadsheet
- `Logisim Memory Saves/` — decode matrices (8-bit and two 32-bit marks), cycle-timer memory, binary-to-decimal converter, keystroke read
- `MagellanInstructionHandler/` — AVR firmware (Timer1 CTC at 1 Hz, direct register control) that clocks and drives the breadboard prototype's control lines
- `PrototypeBreadBoard.circ` — the physical build's schematic

<sub>Logisim Evolution · Arduino/AVR · Oct 2021 – May 2025</sub>

## License

GPL-3.0. See [LICENSE](LICENSE).
