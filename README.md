# B0002 Magellan ISA

An 8-bit CPU and instruction set, designed in Logisim Evolution and partly prototyped on a breadboard.

## Instruction set

- 8-bit opcodes, 109 of 256 defined (`0x00` to `0x6C`)
- Registers: `A`, `B`, `RPT` (RAM address), plus a stack pointer
- Operands: registers, RAM, or an immediate byte (`$`)

| Type | Operations |
|---|---|
| Arithmetic | add, subtract, shift left, shift right |
| Logic | AND, OR, XOR |
| Data | moves between registers, RAM and immediates; clear |
| Stack | `PUSH` A, B, RPT; `POP` A, B, RPT, PC |
| Jumps | unconditional; `A = B`; `A` or `B` equal to 0; `A + B > 255`; `A >= B`; `B >= A`; `A` or `B` `>= 0` |
| Other | `NO OPP`, `HALT` |

The full table is in `Magellan Instructions V4.csv`. Each row lists an opcode and its 23 control signals.

## Microcode

`microcode_output.mem` is the control ROM image for that table. It holds 1024 words, four per opcode. The four words are the same except on conditional jumps, where they select either the jump or the next instruction.

## Files

| Path | Contents |
|---|---|
| `Magellan_Mk_I.circ` to `Magellan_Mk_IV.circ` | CPU versions. Mk IV is the latest. |
| `PrototypeBreadBoard.circ` | Breadboard version using 74LS-series parts |
| `BackUpMagellan.circ` | Backup of the breadboard version |
| `Magellan Instructions V4.csv` | Opcode and control signal table |
| `microcode_output.mem` | Control ROM image |
| `output.mem` | Program image |
| `Logisim Circuits/` | Earlier 8-bit computers (V10, V11) |
| `Logisim Memory Saves/` | ROM images for the earlier designs |
| `MagellanInstructionHandler/` | Arduino sketch that drives the breadboard A and B registers from serial commands |
| `MagellanDebugger/` | Arduino LED blink test |

## Breadboard control sketch

`MagellanInstructionHandler` runs at 9600 baud and takes one command per line:

- `INCA`, `DECA`, `CLRA`, `INCB`, `DECB`, `CLRB`
- `LDAA`, `LDAB`, `LDAADD`, `LDAAND`: load A from A, B, A + B, or A & B
- `LDBA`, `LDBB`, `LDBADD`, `LDBAND`: the same for B

## Requirements

Logisim Evolution 3.7.2 or later, and the Arduino IDE for the sketches.

## License

GPL-3.0. See [LICENSE](LICENSE).
