# RV32I Processor Simulator

A cycle-accurate **RV32I processor simulator** written in C++17. The program models two implementations of the same instruction set:

1. **Single-Stage Core** — fetch, decode, and execute happen in one cycle.
2. **Five-Stage Pipelined Core** — a classic IF → ID → EX → MEM → WB pipeline with hazard detection, operand forwarding, and stalls.

Both cores share the same instruction memory and run sequentially on the same program. The simulator reads binary machine code from text files, executes the program, and writes detailed state traces and performance metrics to disk.

---

## Table of Contents

- [Overview](#overview)
- [Supported Instructions](#supported-instructions)
- [Architecture](#architecture)
- [Project Structure](#project-structure)
- [Requirements](#requirements)
- [Building](#building)
- [Running](#running)
- [Input Format](#input-format)
- [Output Files](#output-files)
- [Performance Metrics](#performance-metrics)
- [Implementation Details](#implementation-details)

---

## Overview

This simulator is designed for computer architecture coursework and autograder-style evaluation. It accepts a directory of input files (`imem.txt`, `dmem.txt`), runs both processor models, and produces human-readable trace files that match a fixed output format.

**Key characteristics:**

- 32-bit, byte-addressable instruction and data memory
- 32 general-purpose registers (`x0`–`x31`), with **writes to `x0` ignored**
- Data memory padded to **1000 bytes** if the input file is shorter
- Pipeline halts on a custom **HALT** instruction (opcode `1111111`) in single-stage mode, or when all pipeline stages are idle in five-stage mode

---

## Supported Instructions

| Category | Instructions |
|----------|-------------|
| **R-type** | `add`, `sub`, `xor`, `or`, `and` |
| **I-type** | `addi`, `xori`, `ori`, `andi` |
| **Load / Store** | `lw`, `sw` |
| **Branch** | `beq`, `bne` |
| **Jump** | `jal` |
| **Control** | `HALT` |

Immediate values are interpreted using two's complement. Branch and jump targets are resolved according to the RV32I encoding rules used in the original lab specification.

---

## Architecture

### Single-Stage Core

Each cycle performs the full instruction lifecycle in one step:

```
PC → Fetch (imem) → Decode → Execute → Update RF / DMEM → PC update
```

When the HALT instruction is executed, the core sets `IF.nop = True` and stops on the next cycle.

### Five-Stage Pipelined Core

Stages execute in **reverse order** each cycle (WB → MEM → EX → ID → IF), matching the reference implementation:

```
┌────┐   ┌────┐   ┌────┐   ┌─────┐   ┌────┐
│ IF │ → │ ID │ → │ EX │ → │ MEM │ → │ WB │
└────┘   └────┘   └────┘   └─────┘   └────┘
           ↑                    ↑
     Hazard detect        Operand forward
     + decode             from MEM / WB
```

**Hazard handling (`detectHazard`):**

| Return value | Meaning | Action |
|-------------|---------|--------|
| `0` | No hazard | Read register file normally |
| `1` | EX/MEM forwarding | Use `MEM.ALUresult` |
| `2` | MEM/WB forwarding | Use `WB.Wrt_data` |
| `3` | Load-use hazard | Stall pipeline (`EX.nop = True`, `ID.is_hazard = True`) |

Branch decisions (`beq`, `bne`) and jump target updates (`jal`) are resolved during the **ID stage** in the five-stage core.

---

## Project Structure

```
.
├── CMakeLists.txt              # CMake build configuration
├── README.md                   # This file
├── main.cpp                    # Entry point, core classes, performance reporting
├── types.hpp                   # Pipeline state structs and shared types
├── conversion.hpp / .cpp       # Binary/decimal conversion, hazard detection
├── memory.hpp / .cpp           # Instruction memory, data memory, register file
├── SingleStageDecode.hpp / .cpp
├── SingleStageExecution.hpp / .cpp
├── FiveStageDecode.hpp / .cpp
└── FiveStageExecution.hpp / .cpp
```

| Module | Responsibility |
|--------|---------------|
| `types.hpp` | `PipelineState`, `DecodedInst`, and stage structs (`IF`, `ID`, `EX`, `MEM`, `WB`) |
| `conversion` | `decimalToBinary`, `binaryToDecimal`, `twosCompliment`, `reset`, `detectHazard` |
| `memory` | Load/store for `imem.txt` / `dmem.txt`, register file read/write and dumps |
| `SingleStageDecode` | Parse a 32-bit instruction string into a `DecodedInst` |
| `SingleStageExecution` | Execute a decoded instruction on the single-stage core |
| `FiveStageDecode` | ID-stage decode with forwarding and hazard logic |
| `FiveStageExecution` | Pipeline stage functions: `IF`, `ID`, `EX`, `Mem`, `WB` |
| `main.cpp` | Orchestrates both cores, CLI parsing, and metric output |

---

## Requirements

- **C++17** or later (uses `<filesystem>`)
- **CMake 3.16+** (recommended), or any C++17 compiler (`g++`, `clang++`)

---

## Building

### Option 1: CMake (recommended)

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

The executable is created at `build/rv32i_sim`.

### Option 2: Direct compilation

If CMake is not available:

```bash
g++ -std=c++17 -O0 -o rv32i_sim \
    main.cpp \
    conversion.cpp \
    memory.cpp \
    SingleStageDecode.cpp \
    SingleStageExecution.cpp \
    FiveStageDecode.cpp \
    FiveStageExecution.cpp
```

---

## Running

Provide the path to a directory containing the input files:

```bash
./build/rv32i_sim --iodir /path/to/testcase
```

Or, if compiled directly:

```bash
./rv32i_sim --iodir /path/to/testcase
```

The `--iodir` argument must point to a folder that contains at least:

- `imem.txt` — instruction memory (required)
- `dmem.txt` — initial data memory (required)

All output files are written back into the same directory.

---

## Input Format

### `imem.txt`

One **8-character binary string per line**, representing one byte of instruction memory. Bytes are stored in **MSB-first order** within each 32-bit word: the first line of a four-byte instruction is bits `[31:24]`, the last line is bits `[7:0]`.

Four consecutive lines form one 32-bit instruction. The program counter advances by **4 bytes** per instruction.

**Example** — `addi x1, x0, 5` (`0x00500093`):

```
00000000
01010000
00000000
10010011
```

### `dmem.txt`

Same format as `imem.txt`: one 8-character binary string per line, one byte per line. If fewer than 1000 lines are provided, the remaining bytes are zero-padded (`00000000`).

---

## Output Files

After a successful run, the following files appear in the `--iodir` directory:

| File | Description |
|------|-------------|
| `StateResult_SS.txt` | Single-stage pipeline state trace per cycle |
| `StateResult_FS.txt` | Five-stage pipeline state trace per cycle |
| `SS_RFResult.txt` | Single-stage register file dump after each cycle |
| `FS_RFResult.txt` | Five-stage register file dump after each cycle |
| `SS_DMEMResult.txt` | Final single-stage data memory contents |
| `FS_DMEMResult.txt` | Final five-stage data memory contents |
| `PerformanceMetrics_Result.txt` | CPI, IPC, cycle count, and instruction count |

### Trace format notes

- Each cycle block begins with a 70-character `-` separator line.
- Boolean fields are printed as `True` / `False` (matching the original Python reference output).
- Register values are printed as 32-bit zero-padded binary strings.
- Cycle 0 output files are opened with truncate mode; subsequent cycles append.

---

## Performance Metrics

`PerformanceMetrics_Result.txt` reports statistics for both cores:

| Metric | Single-Stage | Five-Stage |
|--------|-------------|------------|
| `#Cycles` | `ssCore.cycle` | `fsCore.cycle` |
| `#Instructions` | `ssCore.cycle - 1` | same (derived from SS) |
| `IPC` | `(cycle - 1) / cycle`, rounded to 6 decimal places | `(ssCore.cycle - 1) / fsCore.cycle`, rounded to 6 dp |
| `CPI` | `1 / IPC`, rounded to 5 decimal places | `1 / IPC`, rounded to 5 dp |

The instruction count is inferred from the single-stage run, which executes exactly one instruction per cycle until HALT.

---

## Implementation Details

### Memory model

- **Instruction memory** is read-only during simulation. Instructions are fetched as a 32-character binary string formed by concatenating four byte lines.
- **Data memory** is byte-addressable. Reads return a 32-bit signed value (two's complement). Writes decompose a 32-bit value into four big-endian byte strings.
- **Register file** holds 32 signed 32-bit values. Register `x0` is hardwired to zero on writes.

### Five-stage pipeline update order

Within each `FiveStageCore::step()` call, stages run in this order:

1. **WB** — write back to register file
2. **MEM** — load/store on data memory
3. **EX** — ALU operations
4. **ID** — decode, hazard detection, forwarding
5. **IF** — fetch next instruction (with stall logic)

This reverse-order update ensures that pipeline registers reflect the correct values at the end of each simulated cycle.

### Single-stage vs. five-stage differences

- **JAL immediate**: single-stage shifts the immediate left by 1 (`PC += imm << 1`); five-stage includes the LSB during decode.
- **Branch handling**: resolved during execute in single-stage; resolved during ID in five-stage.
- **HALT**: explicit HALT opcode in single-stage; five-stage stops when all stages are `nop` (including detection of an all-ones instruction word in IF).

---

## Example Session

```bash
# Build
cmake -S . -B build && cmake --build build

# Run against a testcase directory
./build/rv32i_sim --iodir ../testcase0

# Inspect outputs
ls ../testcase0/*Result*.txt
cat ../testcase0/PerformanceMetrics_Result.txt
```

---

## License

This project was developed as part of a Computer Systems Architecture (CSA) course assignment. Use and distribution are subject to your institution's academic integrity policies.
