#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H

void sum_column(const int *matptr, int rows, int cols, int *col_sums);
int count_less(const int *matptr, int rows, int cols, int k);
int sum_range_column(const int *matptr, int rows, int cols, int k, int m, int *result);

#endif