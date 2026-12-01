//2 вариант(8, 14, 29)
#include <stdio.h>
#include "matrixfunc.h"

#define MAX 20

static void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    int mat[MAX][MAX];
    int rows = 0, cols = 0;
    int has_size = 0, has_data = 0;
    char cmd;

    while (1) {
        printf("\na - Задать размер матрицы (строки, столбцы)\n");
        printf("b - Заполнить матрицу\n");
        printf("c - Представление матрицы (значения, адреса элементов)\n");
        printf("d - Сумма элементов каждого столбца матрицы\n");
        printf("e - Определение количества элементов, значения которых ниже заданного k\n");
        printf("f - Вычисление суммы элементов столбцов, индексы которых находятся в заданном диапазоне k–m\n");
        printf("g - Выход\n");
        printf("Выберите пункт: ");

        int r = scanf(" %c", &cmd);
        if (r == EOF) {
            break;
        }
        clear_input();

        switch (cmd) {
            case 'a': {
                int x, y;
                printf("Введите строки и столбцы (1..%d): ", MAX);
                r = scanf("%d %d", &x, &y);
                if (r == EOF) {
                    return 0;
                }
                clear_input();
                if (r != 2 || x <= 0 || y <= 0 || x > MAX || y > MAX) {
                    printf("Некорректный размер\n");
                } else {
                    rows = x;
                    cols = y;
                    has_size = 1;
                    has_data = 0;
                }
                break;
            }
            case 'b': {
                if (!has_size) {
                    printf("Необходимо задать размер\n");
                    break;
                }
                printf("Введите %d чисел:\n", rows * cols);
                int ok = 1;
                for (int i = 0; i < rows && ok; i++) {
                    for (int j = 0; j < cols; j++) {
                        r = scanf("%d", &mat[i][j]);
                        if (r == EOF) {
                            return 0;
                        }
                        if (r != 1) {
                            printf("Ошибка\n");
                            clear_input();
                            ok = 0;
                            break;
                        }
                    }
                }
                if (ok) {
                    clear_input();
                    has_data = 1;
                }
                break;
            }
            case 'c': {
                if (!has_data) {
                    printf("Необходимо заполнить матрицу\n");
                    break;
                }
                for (int i = 0; i < rows; i++) {
                    for (int j = 0; j < cols; j++) {
                        printf("%4d (%p)  ", mat[i][j], (void *)&mat[i][j]);
                    }
                    printf("\n");
                }
                break;
            }
            case 'd': {
                if (!has_data) {
                    printf("Необходимо заполнить матрицу\n");
                    break;
                }
                int sums[MAX];
                sum_column(&mat[0][0], rows, cols, sums);
                for (int j = 0; j < cols; j++) {
                    printf("Столбец %d: %d\n", j, sums[j]);
                }
                break;
            }
            case 'e': {
                if (!has_data) {
                    printf("Необходимо заполнить матрицу\n");
                    break;
                }
                int k;
                printf("Введите k: ");
                r = scanf("%d", &k);
                if (r == EOF) {
                    return 0;
                }
                clear_input();
                if (r != 1) {
                    printf("Ошибка\n");
                } else {
                    printf("Количество меньше %d: %d\n", k, count_less(&mat[0][0], rows, cols, k));
                }
                break;
            }
            case 'f': {
                if (!has_data) {
                    printf("Необходимо заполнить матрицу\n");
                    break;
                }
                int k, m, res = 0;
                printf("Введите k и m (0..%d): ", cols - 1);
                r = scanf("%d %d", &k, &m);
                if (r == EOF) {
                    return 0;
                }
                clear_input();
                if (r != 2) {
                    printf("Ошибка\n");
                } else if (sum_range_column(&mat[0][0], rows, cols, k, m, &res) == 0) {
                    printf("Сумма столбцов %d..%d: %d\n", k, m, res);
                } else {
                    printf("Некорректный диапазон\n");
                }
                break;
            }
            case 'g':
                return 0;
            default:
                printf("Ошибка\n");
                break;
        }
    }

    return 0;
}