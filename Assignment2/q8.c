/*

   EEE335 Assignment 2
   OCdt Syed, 30774

   Q8:  MPI program that calculates π using several processes to speed up calculation. (4 processes)

*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>
#define NUM_STEPS 1000

int main(int argc, char *argv[]) {
    int n, myid, numprocs, i;
    double PI25DT = 3.141592653589793238462643;
    double mypi, pi, h, x, sum;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myid);

    // Determine number of steps from arguments
    if (argc == 2) {
        n = atoi(argv[1]);
    } else {
        n = NUM_STEPS;
    }

    h = 1.0 / (double) n;
    sum = 0.0;
    for (i = myid; i < n; i += numprocs) {
        x = h * ((double)i + 0.5);
        sum += 4.0 / (1.0 + x*x);
    }

    mypi = h * sum;
    MPI_Reduce(&mypi, &pi, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    if (myid == 0) {
        printf("The calculated value of pi is: %20.16f, Error is %20.16f\n",
               pi, fabs(pi - PI25DT));
        printf("Number of steps used: %d\n", n);
    }

    MPI_Finalize();
    return 0;
}
