# Arbitrary Precision Calculator (APC) in C

A command-line big-integer calculator written in C that performs fundamental arithmetic operations (`+`, `-`, `*`, `/`) on numbers of **virtually unlimited digit length** using **Doubly Linked Lists**.

## 📌 Overview

Standard C data types such as `int` and `long long int` overflow when handling numbers beyond 64 bits (roughly 19 decimal digits). This project overcomes hardware integer limits by storing each digit of an operand as an individual node in a **Doubly Linked List (DLL)** and implementing digit-by-digit arithmetic algorithms with carry, borrow, and sign management.

## ✨ Features

* **Arbitrary Length Operands:** Computes results for integers containing hundreds or thousands of digits without overflow.
* **Four Core Operations:** Supports **Addition (`+`)**, **Subtraction (`-`)**, **Multiplication (`x` / `*`)**, and **Integer Division (`/`)**.
* **Full Sign Handling:** Accurately evaluates positive and negative operands across all four operations (e.g., `-a + b`, `a - (-b)`, `-a * b`).
* **Input Sanitization:** Validates command-line arguments, strips leading zeros, and prevents division-by-zero errors.
* **Dynamic Memory Management:** Allocates and frees doubly linked list nodes cleanly during intermediate and final calculations.

## 🛠️ Tech Stack & Concepts

* **Language:** C (C99/C11)
* **Compiler:** GCC
* **Core Concepts:** Doubly Linked Lists (DLL), Dynamic Memory Allocation (`malloc`, `free`), Pointer Manipulation, Big-Number Arithmetic Algorithms, Sign & Magnitude Logic, CLI Argument Parsing (`argc`/`argv`).

## 📂 Project Structure

```text
├── src/
│   ├── main.c             # CLI argument parsing, sign normalization, and operator routing
│   ├── addition.c         # Digit-by-digit addition with carry propagation
│   ├── subtraction.c      # Magnitude comparison and subtraction with borrow handling
│   ├── multiplication.c   # Partial product generation and cumulative list addition
│   ├── division.c         # Repeated subtraction / long-division quotient calculation
│   ├── list_ops.c         # DLL helper functions (insert first/last, delete list, print)
│   └── apc.h              # Node struct definitions, status enums, and function prototypes
```

## 🚀 Getting Started

### Prerequisites

* GCC compiler installed on Linux, macOS, or Windows (MinGW/WSL).

### Compilation

Compile all `.c` source files into an executable:

```bash
gcc src/*.c -o apc
```

## 💻 Usage

Pass two large integers and an operator directly as command-line arguments:

```bash
./apc <operand1> <operator> <operand2>
```

> **Note:** In Linux/macOS shells, wrap `*` in quotes (`"*"`) or use `x` so the shell does not expand `*` as a wildcard.

### Examples

```bash
# Addition
./apc 987654321987654321987654321 + 123456789123456789123456789

# Subtraction (including negative results)
./apc 100000000000000000000 - 999999999999999999999

# Multiplication
./apc 12345678901234567890 "*" 98765432109876543210

# Division
./apc 1000000000000000000000000 / 250000000000
```

## 🧠 How It Works

1. **String-to-DLL Conversion:** Reads input numbers as strings from `argv`, extracts optional `+`/`-` signs, and stores each digit in a doubly linked list node (`prev`, `data`, `next`) so traversal works seamlessly from both Most Significant Digit (head) and Least Significant Digit (tail).
2. **Sign & Magnitude Routing:** Normalizes operator and operand signs before execution—for example, redirecting `A + (-B)` to subtraction after comparing operand magnitudes.
3. **Tail-to-Head Computation:** Performs addition, subtraction, and multiplication starting from the tail pointers (least significant digits) while propagating carries or borrows backward toward the head.
4. **Result Formatting:** Trims redundant leading zeros from the result list, attaches the final sign if negative, and prints the output.
