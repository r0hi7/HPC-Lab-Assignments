#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int num, sum;
    int next, prev;
    int tag = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Each process uses its rank as its number
    num = rank + 1;
    sum = num;

    next = (rank + 1) % size;
    prev = (rank - 1 + size) % size;

    if (rank == 0) {
        MPI_Send(&sum, 1, MPI_INT, next, tag, MPI_COMM_WORLD);
        MPI_Recv(&sum, 1, MPI_INT, prev, tag, MPI_COMM_WORLD);
        printf("\nTotal sum = %d\n", sum);
    } else {
        MPI_Recv(&sum, 1, MPI_INT, prev, tag, MPI_COMM_WORLD);
        sum += num;
        MPI_Send(&sum, 1, MPI_INT, next, tag, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}




// mpicc ring_sum_cmd.c -o ring_sum_cmd
// mpirun -np 4 ./ring_sum_cmd
