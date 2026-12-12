#include "mat/mat.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    Mat a = {.rows = 2, .cols = 2, .data = (float[]){1, 2, 3, 4}};
    Mat b = {.rows = 2, .cols = 2, .data = (float[]){4, 3, 2, 1}};
    Mat c = {.rows = 2, .cols = 2, .data = (float[4]){0}};

    mat_mul(c, a, b);
    mat_print(c);

    return 0;
}