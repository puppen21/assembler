# Two Pass Assembler

A custom two-pass assembler written in **ANSI C**, built according to the project specification of course **20465 (Systems Programming Laboratory)** at **The Open University of Israel** (semester 2026b).

**Author:** Ben Pasternak

---

## Table of Contents

- [Overview](#overview)
- [Architecture](#architecture)
  - [1. Pre-Assembler](#1-pre-assembler)
  - [2. First Pass](#2-first-pass)
  - [3. Second Pass](#3-second-pass)
- [Output Files](#output-files)
- [Building and Running](#building-and-running)
- [Repository Layout](#repository-layout)
- [Design Notes](#design-notes)
- [Error Handling](#error-handling)
- [Documentation](#documentation)

---

## Overview

The assembler converts assembly source files (`.as`) into hexadecimal machine code. Processing is split into three distinct phases; when all three succeed without errors, up to four output files are generated:

`.am` · `.ext` · `.ent` · `.ob`

---

## Architecture

The project is organized into modular C source and header files, each responsible for a well-defined stage or data structure.

### 1. Pre-Assembler
Examines the original `.as` input file, parses macro definitions, validates macro syntax and naming rules, and expands all macro invocations into a generated `.am` file.

### 2. First Pass
Scans the expanded `.am` file, builds the symbol table, encodes directives and resolvable instruction words, and computes instruction/data memory addresses.

### 3. Second Pass
Resolves remaining symbol references (labels, entries, and externals) and completes binary encoding before writing the output files.

---

## Output Files

| File   | Contents |
|--------|----------|
| `.am`  | The original source with all macros expanded |
| `.ext` | External symbol references and the memory addresses where they are used |
| `.ent` | Entry symbols and their resolved memory addresses |
| `.ob`  | Encoded instructions and directives as hexadecimal machine code |

---

## Building and Running

Compile with the included `makefile` (`gcc -Wall -ansi -pedantic -g`):

```bash
make
```

Run the assembler with one or more `.as` file base names (without extension):

```bash
./assembler file1 file2 ...
```

Remove build artifacts:

```bash
make clean
```

> **Note:** Input files must use the `.as` extension. Running `./assembler` without arguments exits cleanly without error.

---

## Repository Layout

```text
assembler/
├── include/               # Header files (.h) with module interfaces and documentation
│   ├── bitwise_ops.h
│   ├── directives.h
│   ├── errors.h
│   ├── filecreator.h
│   ├── firstpass.h
│   ├── globals.h
│   ├── instructions.h
│   ├── mcrohelpers.h
│   ├── preassembler.h
│   ├── secondpass.h
│   ├── symboltable.h
│   └── utils.h
├── src/                   # ANSI C implementation files (.c)
│   ├── bitwise_ops.c
│   ├── directives.c
│   ├── errors.c
│   ├── filecreator.c
│   ├── firstpass.c
│   ├── instructions.c
│   ├── main.c
│   ├── mcrohelpers.c
│   ├── preassembler.c
│   ├── secondpass.c
│   ├── symboltable.c
│   └── utils.c
├── .gitignore
├── LICENSE
├── makefile
└── README.md
```

---

## Design Notes

- **Data structures:** Custom linked lists are used throughout the project for macros, symbols, and memory images.
- **Pointer-to-pointer vs. pointer:** A `**` (pointer to the list head) is passed when a function modifies the list; a single `*` is passed for read-only traversal.
- **Line endings:** All `strtok` calls include `" \r"` as delimiters so input files created on different operating systems (CRLF or LF) parse reliably.
- **Dynamic file names:** No fixed maximum file path length is assumed; output file names are allocated dynamically to support arbitrary paths.
- **32-bit words:** `unsigned long` is used to guarantee at least 32-bit width under ANSI C.
- **Algorithm order:** Follows the course specification while reordering select checks for cleaner validation (e.g., validating labels early and ordering first-pass step 13 before step 12).
- **Identifier rules:**
  - Macro names may contain `_`, but not as the first character.
  - Labels may not contain `_`.
- **Comma validation:** Multi-operand instructions use a dedicated `commas` validator to catch consecutive, leading, trailing, or missing commas; zero/single-operand instructions naturally reject misplaced commas during operand validation.

---

## Error Handling

- Each phase scans the entire file even after encountering an error so that as many diagnostics as possible are reported in one run.
- If a phase detects errors, execution halts before entering the next phase.
- Errors detected during the **pre-assembler** report line numbers relative to the original `.as` file.
- Errors detected during the **first or second pass** report line numbers relative to the macro-expanded `.am` file, and all partial output files are cleaned up on failure.

---

## Documentation

Function-level documentation and contracts are provided in the header files under `include/`, with inline implementation notes in `src/`.

## License

[MIT](LICENSE)
