#include <stdio.h>
#include <omp.h>
#define N 4     // samples
#define M 3     // features
#define ITER 10000
#define ALPHA 0.01

int main() {
    // Dataset (same as before, 3 features: x, x^2, bias)
    double X[N][M] = {
        {1, 1, 1},
        {2, 4, 1},
        {3, 9, 1},
        {4,16, 1}
    };
    double y[N] = {6, 5, 7, 10};

    double theta[M] = {0,0,0}; // initial parameters

    for(int it=0; it<ITER; it++){
        double grad[M] = {0};

        #pragma omp parallel
        {
            double local_grad[M] = {0};
            #pragma omp for
            for(int i=0;i<N;i++){
                double pred = 0.0;
                for(int j=0;j<M;j++)
                    pred += X[i][j]*theta[j];
                double error = pred - y[i];
                for(int j=0;j<M;j++)
                    local_grad[j] += error * X[i][j];
            }
            #pragma omp critical
            for(int j=0;j<M;j++)
                grad[j] += local_grad[j];
        }

        // Update step
        for(int j=0;j<M;j++)
            theta[j] -= (ALPHA/N) * grad[j];
    }

    printf("Theta (Gradient Descent): ");
    for(int j=0;j<M;j++) printf("%f ", theta[j]);
    printf("\n");
    return 0;
}