#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20000
#define RUNS 10
#define COUNT 7

// Вариант 15
void sort_comb(int *ptrarr, int n, double factor);
int* full_array(int *ptrarr, int n);
int is_sorted(int *ptrarr, int n);

int main() {
    double factors[COUNT] = {1.1, 1.2, 1.247, 1.3, 1.5, 2.0, 3.0};
    double avg[COUNT];
    int ok[COUNT];
    int *arr;
    clock_t t;
    double time, base;

    arr = (int*)malloc(N * sizeof(int));
    if (arr == NULL) {
        puts("error");
        return -1;
    }

    printf("Сортировка расчёской, N = %d, запусков на каждый коэффициент: %d\n", N, RUNS);
    for (int f = 0; f < COUNT; f++) {
        double sum = 0;
        ok[f] = 1;
        for (int r = 0; r < RUNS; r++) {
            srand(r + 1);
            full_array(arr, N);
            t = clock();
            sort_comb(arr, N, factors[f]);
            time = (clock() - t) * 1. / CLOCKS_PER_SEC;
            sum += time;
            if (!is_sorted(arr, N))
                ok[f] = 0;
        }
        avg[f] = sum / RUNS;
    }
    base = avg[2];

    puts("Коэффициент | Среднее время, с | Относительно 1.247 | Отсортировано");
    for (int f = 0; f < COUNT; f++) {
        printf("%11.3f | %16.5f | %18.2f | ", factors[f], avg[f], avg[f] / base);
        if (ok[f])
            puts("да");
        else
            puts("нет");
    }

    free(arr);

    return 0;
}

void sort_comb(int *ptrarr, int n, double factor) {
    int gap = n;
    int swapped = 1;
    while (gap > 1 || swapped) {
        gap = (int)(gap / factor);
        if (gap < 1)
            gap = 1;
        swapped = 0;
        for (int i = 0; i + gap < n; i++) {
            if (ptrarr[i] > ptrarr[i + gap]) {
                int tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i + gap];
                ptrarr[i + gap] = tmp;
                swapped = 1;
            }
        }
    }
}

int* full_array(int *ptrarr, int n) {
    for (int i = 0; i < n; i++)
        ptrarr[i] = rand() % 1000;
    return ptrarr;
}

int is_sorted(int *ptrarr, int n) {
    for (int i = 1; i < n; i++)
        if (ptrarr[i - 1] > ptrarr[i])
            return 0;
    return 1;
}
