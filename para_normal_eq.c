#include <stdio.h>
#include <omp.h>

#define N 4   // samples
#define M 3   // features

int main() {
    double X[N][M] = {{1,2,3},{4,5,6},{7,8,9},{10,11,12}};
    double y[N] = {1,2,3,4};
    double XT[M][N];
    double XTX[M][M];
    double XTy[M];

    // Transpose X -> XT
    #pragma omp parallel for collapse(2)
    for(int i=0;i<M;i++)
        for(int j=0;j<N;j++)
            XT[i][j] = X[j][i];

    // XTX = XT * X
    #pragma omp parallel for collapse(2)
    for(int i=0;i<M;i++){
        for(int j=0;j<M;j++){
            XTX[i][j] = 0.0;
            for(int k=0;k<N;k++)
                XTX[i][j] += XT[i][k] * X[k][j];
        }
    }

    // XTy = XT * y
    #pragma omp parallel for
    for(int i=0;i<M;i++){
        XTy[i] = 0.0;
        for(int k=0;k<N;k++)
            XTy[i] += XT[i][k] * y[k];
    }

    printf("X^T * X:\n");
    for(int i=0;i<M;i++){
        for(int j=0;j<M;j++) printf("%8.2f ", XTX[i][j]);
        printf("\n");
    }

    printf("\nX^T * y:\n");
    for(int i=0;i<M;i++) printf("%8.2f\n", XTy[i]);

    return 0;
}