#include <stdio.h>
#include <stdlib.h>
#include <mkl.h>
float sum = 0;

int main() {
    int n = 4000;
    float alpha = 1.0, beta = 0.0;
    float *A, *B, *C;
    double start, end, duration, gflops;

    // MKL用のメモリ確保（アライメント調整済み）
    A = (float *)mkl_malloc(n * n * sizeof(float), 64);
    B = (float *)mkl_malloc(n * n * sizeof(float), 64);
    C = (float *)mkl_malloc(n * n * sizeof(float), 64);

    if (A == NULL || B == NULL || C == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // 行列の初期化（適当な値）
    #pragma omp parallel for
    for (int i = 0; i < n * n; i++) {
        A[i] = 1.0f;
        B[i] = 2.0f;
        C[i] = 0.0f;
    }

    // ウォームアップ（初回呼び出しのオーバーヘッドを排除）
    cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, 
                n, n, n, alpha, A, n, B, n, beta, C, n);

    // 計測開始
    start = dsecnd();
    cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, 
                n, n, n, alpha, A, n, B, n, beta, C, n);
    end = dsecnd();

    duration = end - start;

    // 行列積の演算数：2 * n^3
    // GFLOPS = (演算数 / 10^9) / 秒
    gflops = (2.0 * (double)n * n * n * 1e-9) / duration;

    printf("Matrix Size: %d x %d\n", n, n);
    printf("Time: %.5f seconds\n", duration);
    printf("Performance: %.2f GFLOPS\n", gflops);

    for(int i=0;i<n*n;i++)
        sum+=C[i];
    printf("sum= %f\n",sum);

    mkl_free(A);
    mkl_free(B);
    mkl_free(C);

    return 0;
}