// race_sum.c
#include <stdio.h>
#include <omp.h>

int main() 
{
    int sum = 0;

    #pragma omp parallel for reduction (+:sum)
    // #pragma omp critical
    for (int i = 0; i < 1000; ++i) {
        sum += i;     // <-- data race: multiple threads update sum unsafely
    }

    printf("Computed sum = %d\n", sum);
    return 0;
}