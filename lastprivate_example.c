#include <stdio.h>
#include <omp.h>

int main() {
    const int N = 10;
    int result = 0;

    #pragma omp parallel for lastprivate(result)
    for (int i = 1; i <= N; i++) {
        result = i * i;  // compute square
        printf("Thread %d computing i=%d, result=%d\n",
               omp_get_thread_num(), i, result);
    }

    printf("After loop: result = %d\n", result);
    return 0;
}
