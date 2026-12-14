Link of the tutorial

https://youtu.be/zJ4y_JNBRKg?si=4iSmTO9UEt1llL0e


## Compiling and executing

```bash
clang src/main.c src/mat/mat.c -o main && ./main
```

### Optimization flags

```bash
clang -O0 src/main.c src/mat/mat.c -o main && ./main
clang -O1 src/main.c src/mat/mat.c -o main && ./main
clang -O2 src/main.c src/mat/mat.c -o main && ./main
clang -O3 src/main.c src/mat/mat.c -o main && ./main
```

### Making the executable file

```bash
clang src/main.c src/mat/mat.c -o main
```

### Executing main

```bash
./main
```