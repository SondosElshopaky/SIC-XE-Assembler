# SIC/XE Two-Pass Assembler

A complete C++ implementation of a Two-Pass Assembler for the SIC/XE (Simplified Instructional Computer Extra Version) architecture. This project processes SIC/XE assembly source code, resolves symbolic addresses, calculates instruction displacements across multiple formatting boundaries, and outputs both a formatted program tracking table and executable HTE/M object records.

---

## Architecture & Features

This assembler is built to handle the complex architectural design choices of the SIC/XE machine, including:
* **Instruction Formats:** Full parsing support for Format 1 (1 byte), Format 2 (2 bytes), Format 3 (3 bytes), and Format 4 (4 bytes, prefixed with `+`).
* **Addressing Modes:** Dynamic evaluation of Simple (`n=1, i=1`), Immediate (`#`, `n=0, i=1`), and Indirect (`@`, `n=1, i=0`) addressing flags.
* **Displacement Calculation:** Automatic handling of PC-Relative (-2048 to 2047 range) and Base-Relative (0 to 4095 range) displacement constraints using the `BASE` and `NOBASE` assembler directives.
* **Memory Reservation:** Smart tracking of program generation boundaries across `RESW` and `RESB` memory block gaps.

---

## Pipeline Implementation

The codebase is organized into five sequential processing steps to translate raw assembly text into an executable format:

### 1. File Parsing & Tokenization
Reads the raw source input file line-by-line, ignores comment rows (`.`), and isolates individual components into three clean operational tokens:
* **Symbols / Labels:** Identifiers marking strategic points in memory.
* **Instructions:** Opcode mnemonics or specific pseudo-directives.
* **References / Operands:** Target labels, literal metrics, or register configurations (including `,X` index markers).

### 2. Pass One (Location Counter & SYMTAB)
Iterates through tokenized lines to establish structural memory placement.
* Maintains the global **Location Counter (LOCCTR)** by incrementing addresses based on instruction formats or byte/word reservation declarations.
* Constructs the primary **Symbol Table (SYMTAB)** by mapping label identifiers to their exact hexadecimal memory addresses.
* Catches duplicate symbol definition errors early in execution.

### 3. Pass Two (Object Code Generation)
Performs the core translation work using the infrastructure established during Pass One.
* Translates mnemonics into their binary machine equivalents using a built-in Operation Table (OPTAB).
* Dynamically builds the 12-bit or 20-bit displacement metrics by evaluating target positions relative to the current Program Counter or base value.
* Calculates and packs specific bitflags (`n`, `i`, `x`, `b`, `p`, `e`) directly into the final instruction frames.

### 4. Formatted Terminal Output
Generates a structured visual grid layout within the system console showing the precise state of the compiled binary line-by-line. The output layout explicitly correlates:
* Memory Location Counter (`LOC`)
* Source code Label (`LABEL`)
* Instruction Mnemonic (`OPCODE`)
* Operand Parameters (`OPERAND`)
* Resulting Hexadecimal Machine Bytes (`OBJ CODE`)

### 5. HTE & Modification Record Generation
Outputs the final syntactically valid object file stream used by systems loaders:
* **Header (H) Record:** Declares program name, execution entry point, and aggregate footprint size.
* **Text (T) Records:** Groups object code chunks into standardized 30-byte transmission lines.
* **Modification (M) Records:** Generates precise half-byte adjustments for all Format 4 instructions to ensure proper relocatability.
* **End (E) Record:** Closes the block and defines the initial executable address target.

---

## Technical Specifications & Environment

* **Language Standard:** C++11 or newer (utilizes modern standard library maps and iterative data loops).
