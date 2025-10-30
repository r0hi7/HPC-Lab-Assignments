#include <stdio.h>
#include <omp.h>

int main() {
    int t = -1; // Declared outside the parallel region

    #pragma omp parallel private(t)
    {
        t = omp_get_thread_num(); // Each thread sets its own private copy
        printf("Thread %d: t = %d\n", omp_get_thread_num(), t);
    }

    // Outside the parallel region, t refers to the original variable
    printf("After parallel region: t = %d\n", t);
    return 0;
}
