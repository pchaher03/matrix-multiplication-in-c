# C Matrix Multiplication Benchmark

A lightweight, dependency-free C project for benchmarking dense floating-point matrix multiplication ($C = A \times B$). Built to explore CPU cache locality, memory layout, and compiler optimization levels (`-O0` through `-O3`).

## Key Technical Features

* **Cache-Friendly Loop Ordering (`i-k-j`):** Instead of the naive `i-j-k` approach, `mat_mul` iterates in `i-k-j` order. This allows sequential memory access across rows of both matrix $B$ and matrix $C$, maximizing spatial locality and enabling auto-vectorization under higher optimization flags.
* **Contiguous Memory Allocation:** Matrices $A$, $B$, and $C$ are backed by a single `malloc` call, reducing heap fragmentation and keeping allocation overhead minimal.
* **High-Resolution Timing:** Uses POSIX `clock_gettime(CLOCK_MONOTONIC, ...)` for nanosecond-precision benchmarking, reporting the best runtime across multiple iterations to minimize OS scheduling noise.
* **Modular Design:** Clean separation between the benchmark harness (`src/main.c`) and the matrix library (`src/mat/`).

## Project Structure

```text
├── src/
│   ├── mat/
│   │   ├── mat.c    # Matrix operations (initialization, multiplication, printing)
│   │   └── mat.h    # Mat struct definition and public API
│   └── main.c       # Benchmark harness and timing logic
├── .gitignore
└── README.md
```

## Getting Started

### Prerequisites

* A C compiler supporting C99+ (e.g., `clang` or `gcc`)
* A POSIX-compliant environment (Linux/macOS) for `clock_gettime`

### Quick Start

Compile and run with default settings:

```bash
clang src/main.c src/mat/mat.c -o main && ./main
```

### Benchmarking Optimization Flags

Compare performance across different compiler optimization levels:

```bash
clang -O0 src/main.c src/mat/mat.c -o main && ./main
clang -O1 src/main.c src/mat/mat.c -o main && ./main
clang -O2 src/main.c src/mat/mat.c -o main && ./main
clang -O3 src/main.c src/mat/mat.c -o main && ./main
```

### Separate Build & Run

```bash
# Build executable
clang src/main.c src/mat/mat.c -o main

# Execute
./main
```

## Configuration

You can adjust the benchmark parameters directly in `src/main.c`:

| Macro | Default | Description |
| :--- | :--- | :--- |
| `MAT_SIZE` | `512` | Dimensions ($N \times N$) for square matrices $A$, $B$, and $C$ |
| `BEST_OF_N` | `8` | Number of benchmark rounds executed to find the fastest time |

## Acknowledgements

This project was inspired by and follows concepts from [this tutorial](https://youtu.be/zJ4y_JNBRKg?si=4iSmTO9UEt1llL0e).