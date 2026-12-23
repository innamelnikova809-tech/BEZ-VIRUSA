#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
int **create_matrix(int rows, int cols);
void free_matrix(int **mat, int rows);
void fill_matrix(int **mat, int rows, int cols, const char *name);
void print_matrix(int **mat, int rows, int cols, const char *name);

void max_min(int **A, int n_a, int *max_a, int *min_a, int variant);
int **transpose_b(int **B, int n_b, int m_b, int *new_n, int *new_m);
int **mult_a_b(int **A, int n_a, int **B, int n_b, int m_b);
void sort_matrix(int **A, int n_a, int mode, int row);
void row_col_sums(int **A, int n_a, int **B, int n_b, int m_b);

void menu(void);

int main(void)
{
    int na, nb, mb;
    int **A = NULL;
    int **B = NULL;
    int **C = NULL;
    int transposed = 0;
    int variant = 1;
    int choice;
    int cont = 1;

    srand((unsigned)time(NULL));
printf("\nENTER THE DIMENSION OF A (na x na) AND B (na x mb) \n");

    printf("Enter the dimension of square matrix A (na): ");
    if (scanf("%d", &na) != 1 || na <= 0) {
        printf("Invalid value!\n");
        return 1;
    }

    nb = na;

    printf("Enter the number of columns for matrix B (mb): ");
    if (scanf("%d", &mb) != 1 || mb <= 0) {
        printf("Invalid value!\n");
        return 1;
    }

    A = create_matrix(na, na);
    B = create_matrix(nb, mb);

    fill_matrix(A, na, na, "A");
    fill_matrix(B, nb, mb, "B");

print_matrix(A, na, na, "Matrix A");
    print_matrix(B, nb, mb, "Matrix B");

    while (cont) {
        menu();
        printf("Your choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                int max_a, min_a;
                max_min(A, na, &max_a, &min_a, variant);
                if (variant == 0)
                    printf("Maximum and minimum of elements BELOW the main diagonal:\n");
                else
                    printf("Maximum and minimum of elements ABOVE the main diagonal:\n");
                printf("  max = %d\n  min = %d\n", max_a, min_a);
                break;
            }

            case 2: {
                int new_n, new_m;
                int **Bt = transpose_b(B, nb, mb, &new_n, &new_m);
                free_matrix(B, nb);
                B = Bt;
                nb = new_n;
                mb = new_m;
                transposed = 1;
                printf("Matrix B has been transposed. New dimensions: %d x %d\n", nb, mb);
                print_matrix(B, nb, mb, "Transposed matrix B");
                break;
            }

            case 3: {
                if (transposed) {
                    printf("Error: after transposing matrix B, the multiplication A×B is not possible (the dimensions no longer match).\n");
                    break;
                }
                if (na != nb) {
                    printf("Dimension mismatch for multiplication!\n");
                    break;
                }
                if (C) free_matrix(C, na);
                C = mult_a_b(A, na, B, nb, mb);
                print_matrix(C, na, mb, "Result of A × B (matrix C)");
                break;
            }

            case 4: {
                int mode, row = -1;
                printf("1 – sort the entire matrix A\n");
                printf("2 – sort only one row\n");
                printf("Your choice: ");
                scanf("%d", &mode);
                if (mode == 2) {
                    printf("Enter the row number (0..%d): ", na - 1);
                    scanf("%d", &row);
                    if (row < 0 || row >= na) {
                        printf("Invalid line number!\n");
                        break;
                    }
                }
                sort_matrix(A, na, mode, row);
                print_matrix(A, na, na, "Matrix A after sorting");
                break;
            }

            case 5: {
                row_col_sums(A, na, B, nb, mb);
                break;
            }

            case 0:
                cont = 0;
                break;

            default:
                printf("Unknown menu item.\n");
        }

        if (cont) {
            printf("\nContinue? (1 – yes, 0 – no): ");
            scanf("%d", &cont);
        }
    }
    free_matrix(A, na);
    free_matrix(B, nb);
    if (C) free_matrix(C, na);

    printf("Memory freed. Program completed..\n");
    return 0;
}

int **create_matrix(int rows, int cols)
{
    int **mat = (int **)malloc(rows * sizeof(int *));
    if (!mat) {
        perror("malloc");
        exit(1);
    }
    for (int i = 0; i < rows; i++) {
        mat[i] = (int *)malloc(cols * sizeof(int));
        if (!mat[i]) {
            perror("malloc");
            exit(1);
        }
    }
    return mat;
}

void free_matrix(int **mat, int rows)
{
    if (!mat) return;
    for (int i = 0; i < rows; i++)
        free(mat[i]);
    free(mat);
}

void fill_matrix(int **mat, int rows, int cols, const char *name)
{
    int method;
printf("\nMethod for populating matrix %s:\n", name);
    printf("  1 - from the keyboard\n");
    printf("  2 - random numbers\n");
    printf("  3 - using a formula (e.g., A[i][j] = i + j)\n");
    printf("Your choice: ");
    scanf("%d", &method);
    switch (method) {
        case 1:
            printf("Enter the matrix elements %s (%d x %d):\n", name, rows, cols);
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++) {
                    printf("[%d][%d] = ", i, j);
                    scanf("%d", &mat[i][j]);
                }
            break;

        case 2:
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    mat[i][j] = rand() % 100 - 20;
            break;

        case 3:
        default:
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    mat[i][j] = i + j;
            break;
    }
}

void print_matrix(int **mat, int rows, int cols, const char *name)
{
    printf("\n%s (%d x %d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%5d ", mat[i][j]);
        printf("\n");
    }
    printf("\n");
}
void max_min(int **A, int n_a, int *max_a, int *min_a, int variant)
{
    int found = 0;
    *max_a = *min_a = 0;

    for (int i = 0; i < n_a; i++) {
        for (int j = 0; j < n_a; j++) {
            int take = 0;
            if (variant == 0) {
                if (i > j) take = 1;
            } else {
                if (i < j) take = 1;
            }
            if (take) {
                if (!found) {
                    *max_a = *min_a = A[i][j];
                    found = 1;
                } else {
                    if (A[i][j] > *max_a) *max_a = A[i][j];
                    if (A[i][j] < *min_a) *min_a = A[i][j];
                }
            }
        }
    }
    if (!found) {
        printf("There are no elements in the selected area (is the diagonal empty?).\n");
        *max_a = *min_a = 0;
    }
}

int **transpose_b(int **B, int n_b, int m_b, int *new_n, int *new_m)
{
    *new_n = m_b;
    *new_m = n_b;
    int **Bt = create_matrix(*new_n, *new_m);
    for (int i = 0; i < n_b; i++)
        for (int j = 0; j < m_b; j++)
            Bt[j][i] = B[i][j];
    return Bt;
}
int **mult_a_b(int **A, int n_a, int **B, int n_b, int m_b)
{
    int **C = create_matrix(n_a, m_b);
    for (int i = 0; i < n_a; i++) {
        for (int j = 0; j < m_b; j++) {
            C[i][j] = 0;
            for (int k = 0; k < n_b; k++)
                C[i][j] += A[i][k] * B[k][j];
        }
    }
    return C;
}
void sort_matrix(int **A, int n_a, int mode, int row)
{
    if (mode == 2) {
        for (int i = 0; i < n_a - 1; i++)
            for (int j = 0; j < n_a - 1 - i; j++)
                if (A[row][j] > A[row][j + 1]) {
                    int t = A[row][j];
                    A[row][j] = A[row][j + 1];
                    A[row][j + 1] = t;
                }
    } else {
        int total = n_a * n_a;
        for (int p = 0; p < total - 1; p++) {
            for (int q = 0; q < total - 1 - p; q++) {
                int i1 = q / n_a, j1 = q % n_a;
                int i2 = (q + 1) / n_a, j2 = (q + 1) % n_a;
                if (A[i1][j1] > A[i2][j2]) {
                    int t = A[i1][j1];
                    A[i1][j1] = A[i2][j2];
                    A[i2][j2] = t;
                }
            }
        }
    }
}
void row_col_sums(int **A, int n_a, int **B, int n_b, int m_b)
{
    printf("\nSums of the elements of matrix rows A:\n");
    for (int i = 0; i < n_a; i++) {
        long sum = 0;
        for (int j = 0; j < n_a; j++)
            sum += A[i][j];
        printf("  Row %d: %ld\n", i, sum);
    }

    printf("\nSums of the elements of matrix columns B:\n");
    for (int j = 0; j < m_b; j++) {
        long sum = 0;
        for (int i = 0; i < n_b; i++)
            sum += B[i][j];
        printf("  Column %d: %ld\n", j, sum);
    }
}

void menu(void)
{
printf("\n========== MENU ==========\n");
    printf("1. Max and min elements (below/above the diagonal) of matrix A\n");
    printf("2. Transpose matrix B\n");
    printf("3. Matrix product A x B\n");
    printf("4. Sort matrix A (entire matrix / a single row)\n");
    printf("5. Sums of rows of A and columns of B\n");
    printf("0. Exit\n");
    printf("==========================\n");
}
