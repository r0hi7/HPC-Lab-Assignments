#include <stdio.h>
#include <omp.h>
int main() 
{
    omp_set_num_threads(4);               // Request 4 threads
    #pragma omp parallel                 // Forks a team of threads
    {
        int tid  = omp_get_thread_num(); // Thread’s own ID
        int tcnt = omp_get_num_threads(); // Total threads in this team
        printf("Hello from thread %d of %d\n", tid, tcnt);
    }
    return 0;
}