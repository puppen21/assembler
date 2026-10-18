# Two Pass Assembler

A custom two-pass assembler written in C, built according to the project manual of course **20465** at **The Open University of Israel** (semester 2026b).

**Author:** Ben Pasternak

---

## Table of Contents

- [Overview](#overview)
- [Project Structure](#project-structure)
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

The assembler converts assembly source code (`.as` files) into hexadecimal machine code. The work is split into three stages; if all three succeed, four files are produced:

`.am` · `.ext` · `.ent` · `.ob`

## Project Structure

The project is made up of multiple C source and header files, each with a distinct purpose.

### 1. Pre-Assembler

Examines the original input file, parses macros and validates their integrity. On success, a new `.am` file is created: the original source with all macros expanded.

### 2. First Pass

Builds the symbol table and performs the initial calculations wherever possible.

### 3. Second Pass

Completes the translation of everything the first pass could not resolve on its own.

## Output Files

| File   | Contents |
|--------|----------|
| `.am`  | The original source with macros expanded |
| `.ext` | All external symbol usages and the memory addresses where they are used |
| `.ent` | All entry symbols and their memory addresses |
| `.ob`  | All instructions and directives as machine code, in hexadecimal |

## Building and Running

Compile with the included makefile:

```bash
make
```

Then run the assembler followed by one or more file names:

```bash
./assembler file1 file2 ...
```

> **Note:** Input files must be in `.as` format, otherwise the program will not work.
> Running the assembler without any file names is not treated as an error; nothing will happen.

## Repository Layout

- `Inputs/` – sample input files
- `Outputs/` – sample outputs
- `Dailylog.txt` – a development diary with tasks left for next sessions
- Progress pictures showing how the project looked at different stages

## Design Notes

- **Data structures:** Linked lists are used throughout the project.
- **Pointer-to-pointer vs. pointer:** A `**` (pointer to the head) is passed when a function needs to modify the list; a single `*` is passed when the list only needs to be examined.
- **Line endings:** All `strtok` calls include `" \r"` as delimiters, since files created on other operating systems may contain carriage returns.
- **File names:** No maximum file name length is assumed. File names are allocated dynamically to support long paths.
- **32-bit words:** `unsigned long` is used to guarantee 32 bits.
- **Algorithm order:** The algorithm in the course manual is followed for the most part, but some steps were reordered. For example, in the first pass, step 13 comes before step 12, and label validity is checked in the first few steps of the program.
- **Valid names:**
  - Macro names may contain `_`, but not as the first character.
  - Labels may not contain `_`.
- **Comma validation:** Operators that take more than one parameter use a helper function, `commas`, to check comma placement (double commas, trailing commas, missing commas between parameters). Operators that take one parameter or fewer don't use it, since a misplaced comma will already fail validation with an invalid name or format error.

## Error Handling

- Each phase keeps running until it finishes, even after an error is found, so that as many errors as possible are reported.
- If a phase finds errors, the program does not continue to the next phase.
- If errors occur in the **pre-assembler**, they are reported with regard to the `.as` file.
- If the pre-assembler succeeds and errors are found later, they are reported with regard to the generated `.am` file (line numbers refer to the `.am` file), even though that file will no longer exist, since all created files are deleted when errors occur.


## Documentation

Documentation is available in the header files attached to the C files, and there are notes about the functions in the C files themselves.
