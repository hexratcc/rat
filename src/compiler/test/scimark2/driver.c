#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "FFT.h"
#include "LU.h"
#include "MonteCarlo.h"
#include "Random.h"
#include "SOR.h"
#include "SparseCompRow.h"
#include "Stopwatch.h"
#include "array.h"
#include "constants.h"

// index-weighted, so swapped elements change it too
static double vector_checksum(int length, const double *values) {
    double checksum = 0.0;
    for (int i = 0; i < length; i++)
        checksum += values[i] * (i + 1);
    return checksum;
}

static double matrix_checksum(int rows, int cols, double **values) {
    double checksum = 0.0;
    for (int i = 0; i < rows; i++)
        checksum += vector_checksum(cols, values[i]) * (i + 1);
    return checksum;
}

static double run_fft(int cycles, Random random, Stopwatch timer) {
    int length = 2 * FFT_SIZE;
    double *data = RandomVector(length, random);
    Stopwatch_start(timer);
    for (int i = 0; i < cycles; i++) {
        FFT_transform(length, data);
        FFT_inverse(length, data);
    }
    Stopwatch_stop(timer);
    return vector_checksum(length, data);
}

static double run_sor(int cycles, Random random, Stopwatch timer) {
    double **grid = RandomMatrix(SOR_SIZE, SOR_SIZE, random);
    Stopwatch_start(timer);
    SOR_execute(SOR_SIZE, SOR_SIZE, 1.25, grid, cycles);
    Stopwatch_stop(timer);
    return matrix_checksum(SOR_SIZE, SOR_SIZE, grid);
}

static double run_montecarlo(int cycles, Random random, Stopwatch timer) {
    Stopwatch_start(timer);
    double pi = MonteCarlo_integrate(cycles);
    Stopwatch_stop(timer);
    return pi;
}

static double run_sparse(int cycles, Random random, Stopwatch timer) {
    int rows = SPARSE_SIZE_M;
    int per_row = SPARSE_SIZE_nz / rows;
    double *x = RandomVector(rows, random);
    double *y = calloc(rows, sizeof(double));
    double *val = RandomVector(per_row * rows, random);
    int *col = malloc(sizeof(int) * per_row * rows);
    int *row_start = malloc(sizeof(int) * (rows + 1));
    for (int r = 0; r <= rows; r++)
        row_start[r] = r * per_row;
    // each row spreads its nonzeros from column 0 to the diagonal
    for (int r = 0; r < rows; r++) {
        int step = r < per_row ? 1 : r / per_row;
        for (int i = 0; i < per_row; i++)
            col[row_start[r] + i] = i * step;
    }
    Stopwatch_start(timer);
    SparseCompRow_matmult(rows, y, val, row_start, col, x, cycles);
    Stopwatch_stop(timer);
    return vector_checksum(rows, y);
}

static double run_lu(int cycles, Random random, Stopwatch timer) {
    double **matrix = RandomMatrix(LU_SIZE, LU_SIZE, random);
    double **lu = new_Array2D_double(LU_SIZE, LU_SIZE);
    int *pivot = malloc(sizeof(int) * LU_SIZE);
    Stopwatch_start(timer);
    for (int i = 0; i < cycles; i++) {
        Array2D_double_copy(LU_SIZE, LU_SIZE, lu, matrix);
        LU_factor(LU_SIZE, LU_SIZE, lu, pivot);
    }
    Stopwatch_stop(timer);
    double checksum = matrix_checksum(LU_SIZE, LU_SIZE, lu);
    for (int i = 0; i < LU_SIZE; i++)
        checksum += pivot[i] * (i + 1);
    return checksum;
}

static const struct {
    const char *name;
    double (*run)(int cycles, Random random, Stopwatch timer);
} kernels[] = {{"fft", run_fft}, {"sor", run_sor}, {"montecarlo", run_montecarlo}, {"sparse", run_sparse}, {"lu", run_lu}};

int main(int argc, char **argv) {
    Stopwatch timer = new_Stopwatch();
    for (int k = 0; k < 5; k++) {
        if (strcmp(argv[1], kernels[k].name) == 0) {
            double checksum = kernels[k].run(atoi(argv[2]), new_Random_seed(RANDOM_SEED), timer);
            printf("%.17g\n%.6f\n", checksum, Stopwatch_read(timer));
        }
    }
}
