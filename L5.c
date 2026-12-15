#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8 
#define D(a, k) (a[N - 1 - (k)][(k)])

static long comparisons, swaps;
void bubble_flag_skew_diagonal(int a[N][N]) {
    comparisons = 0;
    swaps = 0;
    for (int pass = 0; pass < N - 1; pass++) {
        int swapped = 0;                     
        for (int k = 0; k < N - 1 - pass; k++) {
            comparisons++;
            if (D(a, k) < D(a, k + 1)) {      
                int t = D(a, k);
                D(a, k) = D(a, k + 1);
                D(a, k + 1) = t;
                swaps++;
                swapped = 1;
            }
        }
        if (!swapped) break;                 
    }
}

void print_matrix(int a[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) printf("%4d", a[i][j]);
        printf("\n");
    }
}

void print_diagonal(int a[N][N]) {
    printf("Skew diagonal (bottom-left to top-right): ");
    for (int k = 0; k < N; k++) printf("%d ", D(a, k));
    printf("\n");
}
void fill(int a[N][N], int mode) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            a[i][j] = rand() % 10;

    if (mode == 2) {
        for (int k = 0; k < N; k++) D(a, k) = rand() % 90 + 10;
    }
    else if (mode == 4) {
        for (int k = 0; k < N; k++) D(a, k) = (rand() % 3 + 1) * 10;
    }
    else {
        int v = 99;
        for (int k = 0; k < N; k++) {
            D(a, k) = v;
            v -= rand() % 9 + 1;
        }
        if (mode == 3) {                       
            for (int k = 0; k < N / 2; k++) {
                int t = D(a, k);
                D(a, k) = D(a, N - 1 - k);
                D(a, N - 1 - k) = t;
            }
        }
    }
}

long diagonal_sum(int a[N][N]) {
    long s = 0;
    for (int k = 0; k < N; k++) s += D(a, k);
    return s;
}

long other_sum(int a[N][N]) {
    long s = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (i + j != N - 1) s += a[i][j];
    return s;
}

int is_non_increasing(int a[N][N]) {
    for (int k = 0; k < N - 1; k++)
        if (D(a, k) < D(a, k + 1)) return 0;
    return 1;
}

void run_test(int mode, const char *title) {
    int a[N][N];
    fill(a, mode);

    long diag_before = diagonal_sum(a);
    long other_before = other_sum(a);

    printf("\n==================================================\n");
    printf("%s\n", title);
    printf("==================================================\n");
    printf("\nMatrix BEFORE sorting:\n");
    print_matrix(a);
    print_diagonal(a);

    bubble_flag_skew_diagonal(a);

    printf("\nMatrix AFTER sorting:\n");
    print_matrix(a);
    print_diagonal(a);

    printf("\nComparisons: %ld, swaps: %ld\n", comparisons, swaps);
    printf("Diagonal is non-increasing:       %s\n", is_non_increasing(a) ? "yes" : "NO (ERROR)");
    printf("Diagonal elements preserved:      %s\n", diagonal_sum(a) == diag_before ? "yes" : "NO (ERROR)");
    printf("Other elements not changed:       %s\n", other_sum(a) == other_before ? "yes" : "NO (ERROR)");
}

int main(void) {
    srand((unsigned)time(NULL));
    printf("Lab 5, variant 10\n");
    printf("Sorting the skew diagonal of matrix A[%d][%d]\n", N, N);
    printf("Algorithm: exchange method No.2 (bubble sort with a flag), non-increasing order\n");
    run_test(1, "TEST 1: diagonal is initially SORTED");
    run_test(2, "TEST 2: diagonal is initially RANDOM (unsorted)");
    run_test(3, "TEST 3: diagonal is initially REVERSE SORTED");
    run_test(4, "EXTRA TEST: diagonal with duplicate elements");
    printf("\n");
    system("pause");   
    return 0;
}
