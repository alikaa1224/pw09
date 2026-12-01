#include "matrixfunc.h"

void sum_column(const int *matptr, int rows, int cols, int *col_sums) {
    for (int j = 0; j < cols; j++) {
        int sum = 0;
        for (int i = 0; i < rows; i++) {
            sum += *(matptr + i * cols + j);
        }
        *(col_sums + j) = sum;
    }
}

int count_less(const int *matptr, int rows, int cols, int k) {
    int count = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (*(matptr + i * cols + j) < k) {
                count++;
            }
        }
    }
    return count;
}

int sum_range_column(const int *matptr, int rows, int cols, int k, int m, int *result) {
    if (k < 0 || m < 0 || k > m || m >= cols) {
        return -1;
    }

    int sum = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = k; j <= m; j++) {
            sum += *(matptr + i * cols + j);
        }
    }
    *result = sum;
    return 0;
}