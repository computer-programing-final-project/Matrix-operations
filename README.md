# Matrix Operations

A C++20 command-line matrix calculator that supports real and complex numbers.
It reads a matrix and operation from standard input and prints the result in a
single-line matrix format.

## Features

- Complex number parsing and formatting
- Matrix addition and subtraction
- Matrix multiplication
- Matrix division using the inverse of the right-hand matrix
- Positive integer matrix powers
- Matrix transpose
- Determinant calculation
- Matrix inverse calculation
- Input and dimension validation
- Matrices up to 100 x 100

-Students
-Omar Hatem Emam 2500474
-Hassan Wael Mahmoud Elmor 2500246
-Omar Mahmoud Ahmed Araby 2500539
-Mohammed Sayed AbdEllatef 2500770
-Ahmed Mohmed Hasan 2500079
-Abd El-Rahman Sheref Mohammad 2500351

## Matrix and Complex Number Format

Matrices use bracket notation. Separate columns with spaces and rows with
semicolons:

```text
[1 2;3 4]
```

Numbers may be real or complex:

| Value | Format |
| --- | --- |
| Real | `3.5` |
| Pure imaginary | `2i`, `-i`, `i` |
| Complex | `1+2i`, `-3-4i` |

Each matrix must contain rectangular rows; every row must have the same number
of columns.

## Build

### Linux/macOS

```bash
g++ -std=c++20 -Wall -Wextra -pedantic \
  main.cpp Complex.cpp Matrix.cpp LinAlg.cpp validation.cpp \
  -o matrix_operations
```

### Windows

Open `Matrix operations.slnx` or `Matrix operations.vcxproj` in Visual Studio,
set C++20 as the language standard if needed, and build the project.

## Usage

Binary operations use this input order:

```text
<first matrix>
<operator>
<second matrix>
```

Unary operations use:

```text
<matrix>
<operator>
```

For powers, add the exponent after `^`:

```text
<square matrix>
^
<positive integer exponent>
```

## Supported Operations

| Operator | Operation | Requirements |
| --- | --- | --- |
| `+` | Addition | Matrices have identical dimensions |
| `-` | Subtraction | Matrices have identical dimensions |
| `*` | Multiplication | Columns in the left matrix equal rows in the right matrix |
| `/` | Division | Right matrix is square and dimensions are compatible |
| `^` | Power | Matrix is square; exponent is a positive integer |
| `T` | Transpose | Any valid matrix |
| `D` | Determinant | Matrix is square |
| `I` | Inverse | Matrix is square and nonsingular |

## Examples

### Addition

```bash
printf '[1 2;3 4]\n+\n[5 6;7 8]\n' | ./matrix_operations
```

Output:

```text
[6 8;10 12]
```

### Multiplication

```bash
printf '[1 2;3 4]\n*\n[5 6;7 8]\n' | ./matrix_operations
```

Output:

```text
[19 22;43 50]
```

### Complex Transpose

```bash
printf '[1+i 2;3-i 4]\nT\n' | ./matrix_operations
```

Output:

```text
[1+i 3-i;2 4]
```

### Determinant

```bash
printf '[1 2;3 4]\nD\n' | ./matrix_operations
```

Output:

```text
-2
```

### Power

```bash
printf '[1 1;1 0]\n^\n5\n' | ./matrix_operations
```

Output:

```text
[8 5;5 3]
```

## Error Handling

Invalid syntax, incompatible dimensions, unknown operators, non-square matrices
where required, singular inverses, and invalid powers produce:

```text
ERROR
```

## Project Files

- `main.cpp` - command-line input and operation routing
- `Complex.cpp` / `Complex.h` - complex number operations and formatting
- `Matrix.cpp` / `Matrix.h` - matrix storage, parsing, arithmetic, and power
- `LinAlg.cpp` / `LinAlg.h` - determinant, inverse, and division
- `validation.cpp` / `validation.h` - shared validation and error handling
- `test files/` - standalone C++ test/demo programs
