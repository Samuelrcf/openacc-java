#include <openacc.h> 

void multiplyMatrices(const float* a, const float* b, float* result, int n) {
    #pragma acc data copyin(a[0:n*n], b[0:n*n]) copyout(result[0:n*n])
    {
        #pragma acc parallel loop collapse(2)
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                float sum = 0.0f;
                for (int k = 0; k < n; k++) {
                    sum += a[i * n + k] * b[k * n + j];
                }
                result[i * n + j] = sum;
            }
        }
    }
}
