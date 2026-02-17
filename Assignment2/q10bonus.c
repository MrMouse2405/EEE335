/*

    EEE335 Assignment 2
    OCdt Syed, 30774

    Q10: Calculating standard deviation in a distributed environment

*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <mpi.h>

#define TOTAL_NUMBERS 1000000

int main(int argc, char** argv) {
    int myid, numprocs;
    double *random_nums = NULL;
    double local_sum = 0.0, total_sum = 0.0;
    double local_sq_diff_sum = 0.0, total_sq_diff_sum = 0.0;
    double mean, std_dev;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myid);

    int num_per_proc = TOTAL_NUMBERS / numprocs;
    double *sub_rand_nums = (double *)malloc(sizeof(double) * num_per_proc);

    if (myid == 0) {
        random_nums = (double *)malloc(sizeof(double) * TOTAL_NUMBERS);
        srand(time(NULL));
        for (int i = 0; i < TOTAL_NUMBERS; i++) {
            random_nums[i] = ((double)rand() / (double)RAND_MAX) * 100.0;
        }
    }

    // Distribute data and calculate the Mean
    MPI_Scatter(random_nums, num_per_proc, MPI_DOUBLE, sub_rand_nums,
                num_per_proc, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    for (int i = 0; i < num_per_proc; i++) {
        local_sum += sub_rand_nums[i];
    }

    MPI_Allreduce(&local_sum, &total_sum, 1, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);
    mean = total_sum / TOTAL_NUMBERS;

    // Calculate sum of squared differences (xi - mean)^2
    for (int i = 0; i < num_per_proc; i++) {
        double diff = sub_rand_nums[i] - mean;
        local_sq_diff_sum += diff * diff;
    }

    // Compute Variance and Std Dev
    MPI_Reduce(&local_sq_diff_sum, &total_sq_diff_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    if (myid == 0) {
        std_dev = sqrt(total_sq_diff_sum / TOTAL_NUMBERS);
        printf("Mean: %f\n", mean);
        printf("Standard Deviation (sigma): %f\n", std_dev);
        free(random_nums);
    }

    free(sub_rand_nums);
    MPI_Finalize();
    return 0;
}
