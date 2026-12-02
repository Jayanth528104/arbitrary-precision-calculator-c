# Arbitrary Precision Calculator (APC)

A C console application that performs arithmetic on integers of **any size**.
Standard C types such as `int` and `long long` overflow on large values, so APC
stores each number as a **doubly linked list of digits** and does the
arithmetic digit by digit, the way it is done on paper.

## Features
- Addition, subtraction, multiplication and division of arbitrarily large integers
- Positive and negative operands, with correct sign handling
- Leading zeros removed and `-0` converted to `0`
- Validation of argument count, operands and operator
- Division-by-zero detection
- Dynamic memory allocation, with all lists freed before exit

## Supported Operators
| Operator | Operation      |
|----------|----------------|
| `+`      | Addition       |
| `-`      | Subtraction    |
| `x`, `X`, `*` | Multiplication |
| `/`      | Division (integer quotient) |

## Tech Stack
- Language: C
- Build tool: GNU Make, GCC

## Getting Started

### Prerequisites
- GCC
- Make

### Build
```bash
make
```
This produces the executable `cal.exe`.

### Run
```bash
./cal.exe <operand1> <operator> <operand2>
```

> In a shell, use `x` or quote the multiplication sign (`'*'`), because an
> unquoted `*` expands to filenames.

### Clean
```bash
make clean
```

## Examples
```bash
./cal.exe 99999999999999999999 + 1
Result : 100000000000000000000

./cal.exe 500 - 1200
Result : -700

./cal.exe 123456789123456789 x 987654321987654321
Result : 121932631356500531347203169112635269

./cal.exe -100 / 7
Result : -14

./cal.exe 10 / 0
Error: Division by zero
```

## Error Handling
```bash
./cal.exe 12 + 
Error: Invalid number of arguments.
Usage: ./a.out operand1 operator operand2

./cal.exe 12a + 5
Error: Invalid first operand.
Please enter a valid integer.
```

## Project Structure
```
arbitrary-precision-calculator-c/
├── main.c      # entry point, sign handling and operator dispatch
├── apc.c       # validation and linked-list utility functions
├── apc.h       # structure definition and function prototypes
├── add.c       # addition
├── sub.c       # subtraction
├── mul.c       # multiplication
├── div.c       # long division
├── makefile
└── README.md
```

## How It Works
1. **Validate** the command-line arguments (count, operands, operator).
2. **Convert** each operand into a doubly linked list, one digit per node, and
   remember its sign.
3. **Clean up** leading zeros and turn `-0` into `0`.
4. **Compare** the operands' magnitudes to decide the operation and result sign.
5. **Compute** digit by digit with carry or borrow:
   - Addition and subtraction work from the tail (least significant digit).
   - Multiplication builds a partial product for each digit and adds the shifted results.
   - Division uses long division, repeated subtraction on a running remainder.
6. **Print** the result with its sign and free all allocated memory.

## Node Structure
```c
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} node;
```

## Future Improvements
- Print the remainder (modulus) for division
- Support decimal numbers
- Add power and factorial operations
- Speed up division

Author

M. K. Jayanth Kumar

C Programming | Embedded Systems Enthusiast

Developed as part of my C programming learning journey.

## Author
**M K Jayanth Kumar**
