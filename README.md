# C++ Lite Compiler — Compiler Construction Project

A **flex/bison** based compiler that parses a simplified C++ dialect with **Python-style auto type inference**. Variables can be declared without explicit data types — the compiler deduces `int`, `double`, `char`, `string`, or `bool` from the assigned literal and emits proper C++ code into an output `.txt` file.

---

## Project Structure

```
cpp_lite_compiler/
│
├── lexer.l          ← Flex  : tokenizer / lexical analyser
├── parser.y         ← Bison : grammar + type inference + code emitter
├── main.cpp         ← C++ driver: pretty-prints source & output
├── sample.cpl       ← Example input in C++ Lite syntax
├── Makefile         ← Build system
└── README.md        ← This file
```

---

## How to Build

### Prerequisites
```bash
sudo apt-get install flex bison g++   # Debian / Ubuntu
# or
brew install flex bison               # macOS
```

### Build
```bash
make          # builds:  compiler  +  main_driver
make run      # build + run with sample.cpl
make test     # build + run + print output.txt
make clean    # remove all generated files
```

---

## Usage

### Option 1 — Driver (pretty output)
```bash
./main_driver  sample.cpl  output.txt
```

### Option 2 — Compiler directly
```bash
./compiler  input.cpl  output.txt
```

---

## C++ Lite Syntax

### Auto Type Inference (NEW feature)
```
a = 23;           →  int a = 23;
b = "Aziz";       →  string b = "Aziz";
c = 3.14;         →  double c = 3.14;
d = 'X';          →  char d = 'X';
e = true;         →  bool e = true;
```

### Explicit declarations (standard C++)
```
int   count = 0;
float pi    = 3.14;
string name = "hello";
bool  done  = false;
```

### Type inference rules

| Literal pattern         | Inferred Type |
|-------------------------|---------------|
| `42`, `-7`, `100`       | `int`         |
| `3.14`, `-0.5`, `2.0`   | `double`      |
| `'A'`, `'\n'`           | `char`        |
| `"hello"`, `"world"`    | `string`      |
| `true`, `false`         | `bool`        |

### Control flow
```
if (cond) { ... } else if (cond) { ... } else { ... }
while (cond) { ... }
do { ... } while (cond);
for (i = 0; i < 10; i++) { ... }
for (int k = 5; k > 0; k--) { ... }
```

### I/O
```
cout << x << " hello" << endl;
cin >> x >> y;
```

### Operators
- Arithmetic: `+  -  *  /  %`
- Comparison: `<  >  <=  >=  ==  !=`
- Logical:    `&&  ||  !`
- Compound:   `+=  -=  *=  /=`
- Increment:  `++  --`

---

## Pipeline Diagram

```
  input.cpl
     │
     ▼
  ┌─────────┐        tokens         ┌─────────────┐
  │  lexer  │ ─────────────────────▶│   parser    │
  │ (flex)  │                       │  (bison)    │
  └─────────┘                       └──────┬──────┘
                                           │
                              Type Inference Engine
                              Symbol Table (scoped)
                                           │
                                           ▼
                                      output.txt
                                   (valid C++ code)
```

---

## Sample Input / Output

### Input (`sample.cpl`)
```cpp
name = "Aziz";
age  = 21;
gpa  = 3.85;
passed = true;

cout << "Name: " << name << endl;

if (gpa >= 3.5) {
    cout << "Dean's List!" << endl;
}

for (i = 0; i < 3; i++) {
    cout << i << endl;
}
```

### Output (`output.txt`)
```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    string name = "Aziz";
    int age = 21;
    double gpa = 3.85;
    bool passed = true;
    cout << "Name: " << name << endl;
    if (gpa >= 3.5) {
        cout << "Dean's List!" << endl;
    }
    for (int i = 0; i < 3; i++) {
        cout << i << endl;
    }

    return 0;
}
```

---

## Implementation Notes

### Symbol Table
- Flat array with scope level tracking
- Scope pushed on `{`, popped on `}`
- Lookup walks backward for correct shadowing

### Type Inference
`infer_type(val)` in `parser.y`:
1. Checks `true`/`false` → `bool`
2. Checks leading `'` → `char`
3. Checks leading `"` → `string`
4. Contains `.` → `double`
5. All digits → `int`
6. Falls back to symbol table lookup for identifiers
7. Unknown → `auto`

### Code Emission
- Uses a 1 MB in-memory buffer (`code_buf`)
- `emit()` / `emit_indent()` helpers maintain indentation
- Full output written to file at end of parse

---

## Authors
Compiler Construction Project — C++ Lite with Auto Type Inference
