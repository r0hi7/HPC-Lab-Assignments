#include <stdio.h>
#include <omp.h>

int main()
{
    // Step 1: Initialize OpenMP with 4 threads
    omp_set_num_threads(4);

    // Step 2: Declare integer val and initialize
    int val = 1234;

    // Step 3: Print the initial value outside the parallel region
    printf("Initial value of val outside parallel region: %d\n\n", val);

    // Step 4: Enter parallel region with firstprivate(val)
    #pragma omp parallel firstprivate(val)
    {
        int tid = omp_get_thread_num();

        // Step 5: Print current value of val inside parallel region
        printf("Thread %d: Initial value of val = %d\n", tid, val);

        // Increment val by 1
        val++;

        // Print updated value of val
        printf("Thread %d: Updated value of val = %d\n", tid, val);
    }

    // Step 6: Print final value of val outside parallel region
    printf("\nFinal value of val outside parallel region: %d\n", val);

    return 0;
}
