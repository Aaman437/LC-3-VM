# LC-3 Emulator

A simple LC-3 emulator written in C++. This started as a personal project to learn how a CPU actually works at the instruction level — fetch, decode, execute, repeat. It's not a perfect simulation of the LC-3, but it handles all the core instructions and can run real `.obj` files assembled from LC-3 assembly.

---

## What is the LC-3?

The LC-3 (Little Computer 3) is a simple educational 16-bit computer architecture designed by Yale Patt and Sanjay Patel. It's commonly used in university computer architecture courses to teach students how a CPU works from the ground up — registers, memory, condition codes, the whole deal.

It has:
- 8 general-purpose registers (R0–R7)
- 65536 memory locations (16-bit addressable)
- A program counter (PC), processor status register (PSR)
- A small but complete instruction set

---

## Building & Running

### Requirements
- C++17 or later
- A C++ compiler (g++, clang++)
- An LC-3 `.obj` file to run (assembled from `.asm` source)

### Build
```bash
g++ -std=c++17 -o lc3 src/*.cpp -I include/
```

### Run
```bash
./lc3 path/to/your_program.obj
```

The emulator reads the `.obj` file, loads it into memory starting at the `.ORIG` address, and begins execution from there.

---

## Opcodes Implemented

All 15 LC-3 opcodes are present:

| Opcode | Status | Notes |
|--------|--------|-------|
| `BR` | Working | All condition variants (n, z, p, nzp) |
| `ADD` | Working | Both register and immediate mode |
| `AND` | Working | Both register and immediate mode |
| `NOT` | Working | |
| `LD` | Working | PC-relative |
| `LDI` | Working | Indirect |
| `LDR` | Working | Base + offset |
| `LEA` | Working | Does not set condition codes (per spec) |
| `ST` | Working | |
| `STI` | Working | Indirect |
| `STR` | Working | Base + offset |
| `JMP` | Working | Includes RET (JMP R7) |
| `JSR` / `JSRR` | Working | Saves return address to R7 |
| `TRAP` | Partial | See below |
| `RTI` | Not implemented | See below |

---

## TRAP Routines

The TRAP routines are implemented directly in C++ rather than being vectored through the trap table like on a real LC-3. This means:

- There is no trap vector table in memory at `x0000–x00FF`
- `TRAP` does not do `PC = memory[trap_vector]` — it just switches on the trap code directly
- R7 is still saved before the trap executes, but returning via `JMP R7` from user code after a trap won't work as expected

The following traps are implemented:

| Trap | Vector | Behaviour |
|------|--------|-----------|
| `GETC` | x20 | Reads one char from stdin into R0 (no echo) |
| `OUT` | x21 | Prints the character in R0 |
| `PUTS` | x22 | Prints a null-terminated string starting at address in R0 |
| `IN` | x23 | Prompts user, reads one char into R0, sets condition codes |
| `PUTSP` | x24 | Prints packed string (two chars per word) |
| `HALT` | x25 | Stops execution |

---

## What's Not Implemented / Known Limitations

### RTI (Return from Interrupt)
`RTI` is defined but does nothing. Implementing it properly would require:
- A supervisor stack
- Privilege mode switching (user mode vs supervisor mode)
- The PSR being saved and restored correctly on the stack
- Interrupt vector handling

This is OS-level territory and was intentionally left out since the goal was a user-mode emulator.

### No Interrupt System
There's no interrupt controller, no device status registers, no keyboard interrupt — nothing at `xFE00` and above. A real LC-3 has memory-mapped I/O in the upper address space for things like the keyboard status register (KBSR) and display status register (DSR). None of that is simulated here.

### TRAP doesn't simulate the real mechanism
On a real LC-3, `TRAP` does this:
1. Saves PC to R7
2. Looks up `memory[zero-extended trap vector]` to get the service routine address
3. Sets PC to that address
4. The OS routine runs and eventually does `RET` (JMP R7) to return

Here, the trap just calls a C++ function directly. It works for basic programs but it means:
- You can't write your own trap routines in assembly and have them called
- The trap vector table in memory is never consulted
- Any program that depends on the real trap mechanism will behave differently

### Condition codes on LEA
Fixed to match the spec — `LEA` does **not** set condition codes, even though it loads a value into a register.

### No `.obj` validation
The loader doesn't check if the file is a valid LC-3 object file. It just reads 16-bit big-endian words starting from the origin address. A malformed file will load garbage into memory silently.

---

## Project Structure

```
.
├── code/
│   ├── include/
│   │   ├── constants.h     # Type aliases, enums, trap vectors, condition flags
│   │   ├── memory.h        # Memory array, mem_init, loader declarations
│   │   ├── registers.h     # Register file, PSR, PC declarations
│   │   └── opcode.h        # Instruction helper functions (SEXT, ZEXT, R_DR, etc.)
│   └── src/
│       ├── main.cpp        # Entry point, fetch-decode-execute loop
│       ├── opcode.cpp      # All instruction implementations
│       └── memory.cpp      # Memory init, file loader, swap16
├── assembly/
│   ├── hello/              # Hello world — first test program
│   └── test_assembly_programs/
│       ├── ADD/            # Tests ADD immediate and register mode
│       ├── AND_NOT/        # Tests AND and NOT bitwise ops
│       ├── JSR_JMP/        # Tests subroutine calls and jumps
│       ├── LDI_STI/        # Tests indirect load and store
│       ├── LDR_STR/        # Tests base + offset load and store
│       ├── LD_ST/          # Tests PC-relative load and store
│       └── TRAPS/          # Tests TRAP routines (PUTS, OUT, GETC, HALT)
└── README.md
```
---

## What I Learned

Building this made a lot of things click that were abstract before — why sign extension matters, how condition codes flow through instructions, why the PC is already incremented before an instruction executes (which is why PC-relative offsets feel off by one at first), and how something as simple as a missing `+1` in a negation sequence completely breaks a palindrome check.

The LC-3 is small enough to hold in your head but complete enough to actually feel like a real machine. Would recommend building one if you're trying to understand how CPUs work.

---

## References

- *Introduction to Computing Systems: From Bits & Gates to C/C++ & Beyond* — Patt & Patel
- [LC-3 ISA Reference](https://en.wikipedia.org/wiki/LC-3)

---
*README written with the help of AI. The emulator was built and debugged by me.*
