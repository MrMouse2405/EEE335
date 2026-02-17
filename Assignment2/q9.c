/**
   EEE335 Assignment 2
   OCdt Syed, 30774

   Q9: Barrier synchronization implemented via MPI_Send/MPI_Recv

 */
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int myid, numprocs;
    struct timeval now;
    int dummy = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myid);

    gettimeofday(&now, NULL);
    printf("[%d.%06d] I am process %2d of %2d - BEFORE\n", (int)now.tv_sec, (int)now.tv_usec, myid, numprocs);

    if (myid == 0) {
        // Master process: Wait for a message from every worker process
        for (int i = 1; i < numprocs; i++) {
            MPI_Recv(&dummy, 1, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        // Once all received, tell every worker process to proceed
        for (int i = 1; i < numprocs; i++) {
            MPI_Send(&dummy, 1, MPI_INT, i, 0, MPI_COMM_WORLD);
        }
    } else {
        // Worker processes: Tell the master you have reached the barrier
        MPI_Send(&dummy, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
        // Wait for the master's "go" signal
        MPI_Recv(&dummy, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }
    // -------------------------------------

    // Message after synchronization
    gettimeofday(&now, NULL);
    printf("[%d.%06d] I am process %2d of %2d - AFTER\n", (int)now.tv_sec, (int)now.tv_usec, myid, numprocs);

    MPI_Finalize();
    return 0;
}
