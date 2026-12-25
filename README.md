# C Lexical Analyzer

![Language](https://img.shields.io/badge/Language-C-blue)
![Compiler](https://img.shields.io/badge/Compiler-GCC-orange)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)
![Project Type](https://img.shields.io/badge/Project-Compiler%20Design-purple)

A modular, command-line lexical analyzer built from scratch in C to explore the first phase of compiler design. It scans source code, classifies tokens, and reports lexical errors with line numbers.

---

## Overview

Before a compiler can understand the structure of a program, it must identify its individual tokens.

This project implements that process using character-by-character scanning, token classification, file handling, and error detection.

## Key Features

- Keyword and identifier recognition
- Integer and floating-point constant detection
- Character and string constant recognition
- Arithmetic, relational, logical and bitwise operators
- Compound operator detection
- Preprocessor directive recognition
- Single-line and multi-line comment handling
- Line-number tracking
- Lexical error reporting
- Modular implementation using separate functions
- Readable control flow without do-while loops

## Project Structure

```text
C-Lexical-Analyzer/
├── main.c          # Program entry point
├── lexer.c         # Token recognition logic
├── lexer.h         # Token definitions and declarations
├── test.c          # Valid source code for testing
├── test_error.c    # Lexical error test cases
├── .gitignore      # Git exclusion rules
└── README.md       # Project documentation
```

## Working Process

```text
    Source Code
         |
         v
  Character Scanner
         |
         v
  Lexeme Recognition
         |
         v
  Token Classification
         |
         v
  Token Output / Error Reporting
```

## Token Classification

| Token Type | Examples |
|---|---|
| Keyword | `int`, `float`, `return` |
| Identifier | `main`, `count`, `result` |
| Integer constant | `10`, `100` |
| Float constant | `3.14`, `20.5` |
| Character constant | `'A'`, `'B'` |
| String constant | `"Hello World"` |
| Operator | `+`, `==`, `&&`, `<<=` |
| Delimiter | `;`, `(`, `)`, `{`, `}` |
| Preprocessor | `#include`, `#define` |
| Comment | `//`, `/* */` |

## Getting Started

### Prerequisites

- GCC compiler
- Terminal or command-line interface
- Git (optional)

### Clone the Repository

```bash
git clone https://github.com/Harshamgoudar/C-Lexical-Analyzer.git
cd C-Lexical-Analyzer
```

### Compile

```bash
gcc main.c lexer.c
```

### Execute

```bash
./a.out
```

The analyzer reads `test.c` by default.

To test lexical errors, change the input filename in `main.c`:

```c
fp = fopen("test_error.c", "r");
```

Recompile and run the program after changing the filename.

## Sample Input

```c
int a = 10;
float b = 20.5;
char ch = 'A';
```

## Sample Output

```text
========== LEXICAL ANALYZER ==========
INFO: Line 1: Keyword: int
INFO: Line 1: Identifier: a
INFO: Line 1: Operator: =
INFO: Line 1: Integer constant: 10
INFO: Line 1: Delimiter: ;
INFO: Line 2: Keyword: float
INFO: Line 2: Identifier: b
INFO: Line 2: Operator: =
INFO: Line 2: Float constant: 20.5
INFO: Line 2: Delimiter: ;
INFO: Line 3: Keyword: char
INFO: Line 3: Identifier: ch
INFO: Line 3: Operator: =
INFO: Line 3: Character constant: 'A'
INFO: Line 3: Delimiter: ;
```

## Error Handling

The analyzer identifies and reports common lexical errors, including:

- Invalid characters
- Unterminated string constants
- Unterminated character constants
- Unterminated block comments

### Example Error Output

```text
ERROR: Line 4: Invalid character: @
ERROR: Line 21: Unterminated string constant
ERROR: Line 23: Unterminated character constant
ERROR: Line 25: Unterminated block comment
```

## Testing

| Test Case | Status |
|---|---|
| Keyword recognition | Passed |
| Identifier recognition | Passed |
| Numeric constants | Passed |
| String and character constants | Passed |
| Compound operators | Passed |
| Comment handling | Passed |
| Preprocessor directives | Passed |
| Line-number tracking | Passed |
| Lexical error detection | Passed |

## Technologies Used

- **Language:** C
- **Compiler:** GCC
- **IDE:** Visual Studio Code
- **Version Control:** Git and GitHub

## Learning Outcomes

- Compiler design fundamentals
- Lexical analysis and tokenization
- Character-level processing
- Structures and enumerations
- File handling in C
- Modular programming
- Error detection and reporting

## Future Enhancements

- Hexadecimal and octal constant support
- Scientific notation recognition
- Numeric suffix handling
- Extended C token coverage
- Command-line input file selection

---

## Author

**Harsha M Goudar**

Electrical and Electronics Engineering Graduate  
Aspiring Embedded Systems & Firmware Engineer

---

*Built from scratch in C — exploring the foundations of compiler design, one token at a time.*