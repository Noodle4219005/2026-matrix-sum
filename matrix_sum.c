#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <mpi.h>

#define MATRIX_SIZE 16362
#define ITERATIONS 3
#define MASTER 0

void InitMatrix(double *matrix, int rows) {
    for (int i = 0; i < rows * MATRIX_SIZE; i++) {
        matrix[i] = (double)rand() / RAND_MAX;
    }
}

double ComputePartialSum(double *matrix, int rows) {
    double sum = 0.0;
    for (int i = 0; i < rows * MATRIX_SIZE; i++) {
        double val = matrix[i];
        val = val * val + 1.0;
        val = sin(val) * cos(val) + val * 0.5;
        sum += val;
    }
    return sum;
}

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int myrank, nprocs;
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    srand(time(NULL) + myrank);

    int rows_per_proc = MATRIX_SIZE / nprocs;

    double *matrix_a = (double *)malloc(MATRIX_SIZE * rows_per_proc * sizeof(double));
    double *matrix_b = (double *)malloc(MATRIX_SIZE * rows_per_proc * sizeof(double));

    InitMatrix(matrix_a, rows_per_proc);
    InitMatrix(matrix_b, rows_per_proc);

    MPI_Barrier(MPI_COMM_WORLD);
    double total_time = 0.0;

    if (myrank == MASTER) {
        printf("===============================================\n");
        printf("       MPI Strong Scaling Benchmark\n");
        printf("          Matrix Sum (N = %d)\n", MATRIX_SIZE);
        printf("===============================================\n\n");
    }

    for (int iter = 0; iter < ITERATIONS; iter++) {
        double startTime = MPI_Wtime();

        double sum_a = ComputePartialSum(matrix_a, rows_per_proc);
        double sum_b = ComputePartialSum(matrix_b, rows_per_proc);
        double local_sum = sum_a + sum_b;

        double global_sum;
        MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

        double endTime = MPI_Wtime();
        total_time += endTime - startTime;

        if (myrank == MASTER) {
            printf("Iteration %d: %.6f seconds\n", iter + 1 ,endTime - startTime);
        }
    }

   double avg_time = total_time / ITERATIONS;

   MPI_Barrier(MPI_COMM_WORLD);

   if (myrank == MASTER) {
       printf("Average Time: %.6f seconds\n", avg_time);
	 }

    free(matrix_a);
    free(matrix_b);

    MPI_Finalize();
    return 0;
}
