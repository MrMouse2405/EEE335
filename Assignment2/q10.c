/*
    EEE335 Assignment 2
    OCdt Syed, 30774

    Q10: Calculating Average of Large array using MPI
        (the most inefficient way... just use threads.....)
        (gpu is better apparently, but you can't fix this)
        (actually you can, GTA6 textures are probably bigger than this)
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

#define TOTAL_NUMBERS 1000000

int main(int argc, char** argv) {
    int myid, numprocs;
    double *random_nums = NULL;
    double local_sum = 0.0;
    double total_sum = 0.0;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myid);

    // Each process will handle a subset of the total numbers
    int num_per_proc = TOTAL_NUMBERS / numprocs;
    double *sub_rand_nums = (double *)malloc(sizeof(double) * num_per_proc);

    if (myid == 0) {
        random_nums = (double *)malloc(sizeof(double) * TOTAL_NUMBERS);
        srand(time(NULL));
        for (int i = 0; i < TOTAL_NUMBERS; i++) {
            random_nums[i] = ((double)rand() / (double)RAND_MAX) * 100.0;
        }
    }

    // Distribute numbers to worker processes
    MPI_Scatter(random_nums, num_per_proc, MPI_DOUBLE, sub_rand_nums,
                num_per_proc, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // Calculate "local sums"
    for (int i = 0; i < num_per_proc; i++) {
        local_sum += sub_rand_nums[i];
    }

    // Collect local sums to compute final sum
    MPI_Reduce(&local_sum, &total_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (myid == 0) {
        double average = total_sum / TOTAL_NUMBERS;
        printf("The average of %d random numbers is: %f\n", TOTAL_NUMBERS, average);
        free(random_nums);
    }

    free(sub_rand_nums);
    MPI_Finalize();
    return 0;
}
