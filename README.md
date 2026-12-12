![Arbitrary Precision Calculator Banner](docs/images/project-banner.jpg)

# Arbitrary Precision Calculator (APC)

A command-line **Arbitrary Precision Calculator** written in C11 that performs signed addition (`+`), subtraction (`-`), multiplication (`x` / `X` / `*`), and integer division (`/`) on arbitrarily large integers beyond native 64-bit integer limits using **Doubly Linked Lists**.

---

## Table of Contents

- [1. Project Title](#1-project-title)
- [2. Project Overview](#2-project-overview)
- [3. Key Features](#3-key-features)
- [4. Illustrations, Charts & Demonstrations](#4-illustrations-charts--demonstrations)
- [5. Technology Stack](#5-technology-stack)
- [6. Project Architecture](#6-project-architecture)
- [7. Project Folder Structure](#7-project-folder-structure)
- [8. Installation and Setup](#8-installation-and-setup)
- [9. How to Run](#9-how-to-run)
- [10. Usage Guide](#10-usage-guide)
- [11. Working Methodology](#11-working-methodology)
- [12. Testing](#12-testing)
- [13. Future Improvements](#13-future-improvements)
- [14. Author](#14-author)
- [15. License](#15-license)

---

## 1. Project Title

**Arbitrary Precision Calculator (APC)** — Big-Integer CLI Arithmetic Engine (`arbitrary-precision-calculator`)

---

## 2. Project Overview

Standard C integer types (`int`, `long long`, `uint64_t`) overflow once operands exceed 19–20 decimal digits. **APC** eliminates fixed-width overflow by representing every base-10 digit of an operand as a `node` in a doubly linked list (`prev`, `data`, `next`). Traversing from `tail` to `head` enables arbitrary-length carry propagation, borrow chains, partial-product accumulation, and long-division subtraction across numbers of arbitrary size constrained only by system heap memory.

---

## 3. Key Features

- **Four Core Arbitrary-Precision Operations**:
  - **Addition (`addition` in `add.c`)**: Digit-by-digit tail-to-head addition with carry propagation.
  - **Subtraction (`subtraction` in `sub.c`)**: Magnitude-ordered subtraction with borrow propagation and leading-zero stripping.
  - **Multiplication (`multiplication` in `mul.c`)**: Grade-school partial product calculation with positional zero padding and iterative list addition.
  - **Division (`division` in `div.c`)**: Long-division digit-by-digit quotient extraction via repeated subtraction, with divide-by-zero protection.
- **Full Signed Operand Support**: Correctly handles `+` and `-` prefixes on both operands across all four operations, suppressing signed zero (`-0`) via `is_zero_result()`.
- **Strict CLI Input Validation (`cla_validation`)**: Verifies argument count (`argc == 4`), rejects bare signs (`+` / `-`) without digits, and validates every digit character.
- **Dynamic Memory Cleanup**: Strips leading zeros (`remove_pre_zeros`) and frees all operand, intermediate, and result lists (`delete_list`) before exiting.

---

## 4. Illustrations, Charts & Demonstrations

### Doubly Linked List Arithmetic Illustration

![Doubly Linked List Big-Integer Arithmetic Diagram](docs/images/dll-arithmetic-diagram.jpg)

### Decimal Digit Capacity Comparison Chart

Whereas native C integer types cap at 5 to 20 decimal digits, APC scales dynamically with linked-list nodes (verified with 30- and 31-digit inputs in CLI tests):

```mermaid
xychart-beta
    title "Maximum Decimal Digits Supported (Native Types vs. APC Test)"
    x-axis ["16-bit int", "32-bit int", "64-bit uint64_t", "APC (Verified 31+ Digits)"]
    y-axis "Decimal Digits" 0 --> 35
    bar [5, 10, 20, 31]
```

### Verified CLI Outputs

```text
> .\apc.exe 999999999999999999999999999999 + 1
Addition : 1000000000000000000000000000000

> .\apc.exe -50 + 20
Addition : -30

> .\apc.exe -5 - -3
Substraction : -2

> .\apc.exe 12345678901234567890 x 9876543210
Multplication : 121932631124828532111263526900

> .\apc.exe -100000000000000000000 / 25
Division : -4000000000000000000

> .\apc.exe 10 / 0
Division : ERROR : Divide by Zero
```

---

## 5. Technology Stack

| Category | Technology | Purpose |
| :--- | :--- | :--- |
| **Language** | C (`-std=c11`) | Doubly linked list nodes, big-integer algorithms, CLI parser |
| **Compiler** | GCC (`gcc`, verified with MinGW GCC 6.3.0) | Compilation and linking |
| **Build Automation** | GNU Make (`mingw32-make` / `make`) | Cross-platform build via `Makefile` |
| **Standard Libraries** | `stdio.h`, `stdlib.h`, `string.h`, `ctype.h` | Console output, `malloc`/`free`, string length, `isdigit` checks |

---

## 6. Project Architecture

```mermaid
flowchart TD
    Main["main.c<br/>CLI Entry, Sign Logic & Dispatch"] --> Val["apc.c<br/>cla_validation(), create_list(),<br/>compare_list(), remove_pre_zeros()"]
    Main -->|"'+' Same Sign / '-' Diff Sign"| Add["add.c<br/>addition()"]
    Main -->|"'-' Same Sign / '+' Diff Sign"| Sub["sub.c<br/>subtraction()"]
    Main -->|"'x' / 'X' / '*'"| Mul["mul.c<br/>multiplication()"]
    Main -->|" '/' "| Div["div.c<br/>division()"]
    Mul --> Add
    Div --> Sub
    Add --> Res["Result DLL (headR..tailR) -> print_list() -> delete_list()"]
    Sub --> Res
    Mul --> Res
    Div --> Res
```

---

## 7. Project Folder Structure

```text
arbitrary-precision-calculator/
├── .gitignore                          # Excludes compiled binaries, object files, IDE/OS metadata
├── CHANGELOG.md                        # Version history and bug fixes
├── CONTRIBUTING.md                     # Build, test, and PR guidelines
├── LICENSE                             # MIT License
├── Makefile                            # Cross-platform GCC C11 build rules
├── README.md                           # Project documentation with illustrations and charts
├── SECURITY.md                         # Security scope and reporting policy
├── add.c                               # Arbitrary-precision addition
├── apc.c                               # CLI validation and doubly linked list utilities
├── apc.h                               # Node struct, constants, and function prototypes
├── div.c                               # Long-division algorithm via repeated subtraction
├── docs/
│   └── images/
│       ├── dll-arithmetic-diagram.jpg  # Doubly linked list arithmetic illustration
│       └── project-banner.jpg          # Repository hero banner
├── main.c                              # Argument parsing, sign normalization, operation dispatch
├── mul.c                               # Partial-product multiplication
└── sub.c                               # Magnitude-ordered subtraction with borrow handling
```

---

## 8. Installation and Setup

### Prerequisites

- **C Compiler**: GCC (`gcc`) supporting C11
- **Build Tool**:
  - **Windows**: MinGW with `mingw32-make` (verified on MinGW GCC 6.3.0)
  - **Linux / macOS**: `make` and `gcc`

### Build Steps

1. **Clone the repository**:
   ```bash
   git clone https://github.com/PreetiMaile/arbitrary-precision-calculator.git
   cd arbitrary-precision-calculator
   ```

2. **Compile the executable**:
   - **Windows (PowerShell / CMD with MinGW)**:
     ```powershell
     mingw32-make
     ```
     Produces `apc.exe`.
   - **Linux / macOS**:
     ```bash
     make
     ```
     Produces `apc`.

3. **Environment Variables & Configuration**:
   - No `.env` file, API keys, or external services are required.

---

## 9. How to Run

Pass `<operand1> <operator> <operand2>` as command-line arguments:

- **Windows**:
  ```powershell
  .\apc.exe 999999999999999999999999999999 + 1
  .\apc.exe 12345678901234567890 x 9876543210
  ```
- **Linux / macOS**:
  ```bash
  ./apc 999999999999999999999999999999 + 1
  ./apc 12345678901234567890 x 9876543210
  ```

> [!TIP]
> Use `x` or `X` for multiplication in shells where `*` triggers filename globbing (or quote `'*'` in bash/PowerShell).

Clean build artifacts with `mingw32-make clean` (Windows) or `make clean` (Linux/macOS).

---

## 10. Usage Guide

| Operator | Syntax Example | Notes |
| :---: | :--- | :--- |
| `+` | `.\apc.exe -50 + 20` | Resolves mixed signs via `compare_list` + `subtraction` |
| `-` | `.\apc.exe -5 - -3` | Resolves mixed signs via `addition` and same signs via `subtraction` |
| `x` / `X` / `*` | `.\apc.exe 12345 x 0` | Computes partial products and trims leading zeros |
| `/` | `.\apc.exe 100 / 25` | Integer quotient; prints `ERROR : Divide by Zero` if divisor is `0` |

---

## 11. Working Methodology

```mermaid
flowchart LR
    Arg["CLI Args: op1 op op2"] --> Val["Validate Signs & Digits"]
    Val --> Build["Create DLLs (head1, head2)<br/>Strip Sign & Leading Zeros"]
    Build --> Sign["Evaluate Effective Operation & Sign"]
    Sign --> Algo["Execute Tail-to-Head / Long-Division"]
    Algo --> Print["Print Sign + Result List -> Free Lists"]
```

1. **Validation & Parsing**: `cla_validation()` confirms 4 arguments and valid optional `+`/`-` + digits; `create_list()` converts each digit character (`opr[i] - '0'`) into a `node`, `delete_first()` strips sign nodes, and `remove_pre_zeros()` trims leading zeros.
2. **Sign & Operation Resolution**: `main()` compares signs (`sign1`, `sign2`) and magnitudes (`compare_list`) to route `+`/`-` cleanly to `addition()` or `subtraction(greater, smaller)`.
3. **Arithmetic**:
   - `addition()` and `subtraction()` walk backward from `tail1`/`tail2` to `head`, inserting digits into `headR` via `insert_first()`.
   - `multiplication()` computes row products into alternating lists (`rhead1`, `rhead2`), pads trailing zeros, accumulates sums with `addition()`, and trims leading zeros.
   - `division()` brings down digits from `head1` into `head_op1`, counts repeated subtractions of `head_op2`, and appends quotient digits via `insert_last()`.
4. **Cleanup**: `delete_list()` frees `head1`, `head2`, and `headR` before returning `0`.

---

## 12. Testing

Verified under `gcc -Wall -Wextra -std=c11` with `0` warnings and `9` CLI test cases:

- `999999999999999999999999999999 + 1` → `1000000000000000000000000000000`
- `-50 + 20` → `-30`
- `-5 - -3` → `-2`
- `-3 - -5` → `2`
- `12345678901234567890 x 9876543210` → `121932631124828532111263526900`
- `12345 x 0` → `0`
- `-100000000000000000000 / 25` → `-4000000000000000000`
- `10 / 0` → `Division : ERROR : Divide by Zero`
- `+ - 5` → `Invalid Operand1` / `CLA Validation....[Failed]`

---

## 13. Future Improvements

- Add modulo (`%`) and power (`^`) operators, plus optional decimal/floating-point precision support.
- Optimize `division()` for very large divisors and support interactive REPL mode alongside CLI arguments.
- Add an automated C test suite and GitHub Actions CI workflow.

---

## 14. Author

**Mahesh Sindam**

*(Original source header comments in `main.c` are preserved as provided.)*

---

## 15. License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for full details.
