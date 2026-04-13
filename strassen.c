#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int **alloc_m(int n) {
    int **m = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
        m[i] = (int *)malloc(n * sizeof(int));
    return m;
}

void init_rand(int **m, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            m[i][j] = rand() % 10;
}

void print_m(int **m, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%4d", m[i][j]);
        printf("\n");
    }
}

void add(int **A, int **B, int **C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

void sub(int **A, int **B, int **C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}

void strassen(int **A, int **B, int **C, int n) {
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;

    int **A11 = alloc_m(k), **A12 = alloc_m(k), **A21 = alloc_m(k), **A22 = alloc_m(k);
    int **B11 = alloc_m(k), **B12 = alloc_m(k), **B21 = alloc_m(k), **B22 = alloc_m(k);
    int **M1 = alloc_m(k), **M2 = alloc_m(k), **M3 = alloc_m(k), **M4 = alloc_m(k);
    int **M5 = alloc_m(k), **M6 = alloc_m(k), **M7 = alloc_m(k);
    int **T1 = alloc_m(k), **T2 = alloc_m(k);

    // Bagi matriks
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    // M1
    add(A11, A22, T1, k);
    add(B11, B22, T2, k);
    strassen(T1, T2, M1, k);

    // M2
    add(A21, A22, T1, k);
    strassen(T1, B11, M2, k);

    // M3
    sub(B12, B22, T2, k);
    strassen(A11, T2, M3, k);

    // M4
    sub(B21, B11, T2, k);
    strassen(A22, T2, M4, k);

    // M5
    add(A11, A12, T1, k);
    strassen(T1, B22, M5, k);

    // M6
    sub(A21, A11, T1, k);
    add(B11, B12, T2, k);
    strassen(T1, T2, M6, k);

    // M7
    sub(A12, A22, T1, k);
    add(B21, B22, T2, k);
    strassen(T1, T2, M7, k);

    // Gabung hasil
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = M1[i][j] + M4[i][j] - M5[i][j] + M7[i][j];
            C[i][j + k] = M3[i][j] + M5[i][j];
            C[i + k][j] = M2[i][j] + M4[i][j];
            C[i + k][j + k] = M1[i][j] - M2[i][j] + M3[i][j] + M6[i][j];
        }
    }
}

int main() {
    srand(time(NULL));

    int n = 2; // ukuran matriks (2x2, 4x4, dst)

    int **A = alloc_m(n);
    int **B = alloc_m(n);
    int **C = alloc_m(n);

    init_rand(A, n);
    init_rand(B, n);

    printf("Matriks A:\n");
    print_m(A, n);

    printf("\nMatriks B:\n");
    print_m(B, n);

    strassen(A, B, C, n);

    printf("\nHasil Perkalian:\n");
    print_m(C, n);

    return 0;
}