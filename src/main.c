#define _POSIX_C_SOURCE 199309L

#include "mat/mat.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAT_SIZE 512
#define BEST_OF_N 8

static inline uint64_t now_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

float random_float(void) {
    return (float)rand() / (float)RAND_MAX;
}

int main(void)
{
    float *mat_data = malloc(MAT_SIZE * MAT_SIZE * 3 * sizeof(*mat_data));
    if (!mat_data) {
        return 1;
    }

    Mat a = {
        .rows = MAT_SIZE,
        .cols = MAT_SIZE,
        .data = mat_data + 0 * MAT_SIZE * MAT_SIZE,
    };
    Mat b = {
        .rows = MAT_SIZE,
        .cols = MAT_SIZE,
        .data = mat_data + 1 * MAT_SIZE * MAT_SIZE,
    };
    Mat c = {
        .rows = MAT_SIZE,
        .cols = MAT_SIZE,
        .data = mat_data + 2 * MAT_SIZE * MAT_SIZE,
    };

    srand((unsigned int)time(NULL));

    mat_fun(a, &random_float);
    mat_fun(b, &random_float);

    uint64_t fastest_ns = UINT64_MAX;
    for (size_t i = 0; i < BEST_OF_N; i++) {
        uint64_t start_ns = now_ns();
        mat_mul(c, a, b);
        uint64_t dur_ns = now_ns() - start_ns;

        if (dur_ns < fastest_ns) {
            fastest_ns = dur_ns;
        }
    }
    double fastest_ms = (double)(fastest_ns) / 1e6;

    printf("Fastest ms of %d rounds: %.3f ms!\n", BEST_OF_N, fastest_ms);

    free(mat_data);

    return 0;
}