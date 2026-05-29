/*
 * ============================================
 * CodeAlpha C Programming Internship
 * Task 2: Matrix Operations
 * ============================================
 * Features:
 *   - Matrix Addition
 *   - Matrix Multiplication
 *   - Matrix Transpose
 *   - Modular design using functions
 *   - Supports up to 5x5 matrices
 * ============================================
 */

#include <stdio.h>

#define MAX 5

/* ---- Function Prototypes ---- */
void inputMatrix(int matrix[MAX][MAX], int rows, int cols, char name);
void displayMatrix(int matrix[MAX][MAX], int rows, int cols);
void addMatrices(int A[MAX][MAX], int B[MAX][MAX], int result[MAX][MAX], int rows, int cols);
void multiplyMatrices(int A[MAX][MAX], int B[MAX][MAX], int result[MAX][MAX], int rowsA, int colsA, int colsB);
void transposeMatrix(int matrix[MAX][MAX], int transposed[MAX][MAX], int rows, int cols);

/* ---- Input a Matrix ---- */
void inputMatrix(int matrix[MAX][MAX], int rows, int cols, char name) {
    printf("\nEnter elements of Matrix %c (%dx%d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("  [%d][%d]: ", i + 1, j + 1);
            scanf("%d", &matrix[i][j]);
        }
    }
}

/* ---- Display a Matrix ---- */
void displayMatrix(int matrix[MAX][MAX], int rows, int cols) {
    printf("\n");
    for (int i = 0; i < rows; i++) {
        printf("  | ");
        for (int j = 0; j < cols; j++) {
            printf("%5d ", matrix[i][j]);
        }
        printf("|\n");
    }
}

/* ---- Matrix Addition ---- */
void addMatrices(int A[MAX][MAX], int B[MAX][MAX], int result[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result[i][j] = A[i][j] + B[i][j];
}

/* ---- Matrix Multiplication ---- */
void multiplyMatrices(int A[MAX][MAX], int B[MAX][MAX], int result[MAX][MAX], int rowsA, int colsA, int colsB) {
    /* Initialize result matrix to 0 */
    for (int i = 0; i < rowsA; i++)
        for (int j = 0; j < colsB; j++)
            result[i][j] = 0;

    for (int i = 0; i < rowsA; i++)
        for (int j = 0; j < colsB; j++)
            for (int k = 0; k < colsA; k++)
                result[i][j] += A[i][k] * B[k][j];
}

/* ---- Matrix Transpose ---- */
void transposeMatrix(int matrix[MAX][MAX], int transposed[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            transposed[j][i] = matrix[i][j];
}

/* ---- Main Function ---- */
int main() {
    int choice;
    int A[MAX][MAX], B[MAX][MAX], result[MAX][MAX], transposed[MAX][MAX];
    int rows, cols, rowsA, colsA, rowsB, colsB;

    printf("\n==========================================\n");
    printf("    CodeAlpha — Matrix Operations Menu   \n");
    printf("==========================================\n");

    int running = 1;
    while (running) {
        printf("\n------------------------------------------\n");
        printf("  1. Matrix Addition\n");
        printf("  2. Matrix Multiplication\n");
        printf("  3. Matrix Transpose\n");
        printf("  4. Exit\n");
        printf("------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            /* ---------- ADDITION ---------- */
            case 1:
                printf("\n--- Matrix Addition ---\n");
                printf("Enter number of rows (max %d): ", MAX);
                scanf("%d", &rows);
                printf("Enter number of columns (max %d): ", MAX);
                scanf("%d", &cols);

                if (rows > MAX || cols > MAX || rows <= 0 || cols <= 0) {
                    printf("Invalid dimensions!\n");
                    break;
                }

                inputMatrix(A, rows, cols, 'A');
                inputMatrix(B, rows, cols, 'B');
                addMatrices(A, B, result, rows, cols);

                printf("\nMatrix A:");
                displayMatrix(A, rows, cols);
                printf("\nMatrix B:");
                displayMatrix(B, rows, cols);
                printf("\nResult (A + B):");
                displayMatrix(result, rows, cols);
                break;

            /* ---------- MULTIPLICATION ---------- */
            case 2:
                printf("\n--- Matrix Multiplication ---\n");
                printf("Enter rows of Matrix A: ");
                scanf("%d", &rowsA);
                printf("Enter columns of Matrix A (= rows of B): ");
                scanf("%d", &colsA);
                printf("Enter columns of Matrix B: ");
                scanf("%d", &colsB);
                rowsB = colsA;

                if (rowsA > MAX || colsA > MAX || colsB > MAX || rowsA <= 0 || colsA <= 0 || colsB <= 0) {
                    printf("Invalid dimensions!\n");
                    break;
                }

                inputMatrix(A, rowsA, colsA, 'A');
                inputMatrix(B, rowsB, colsB, 'B');
                multiplyMatrices(A, B, result, rowsA, colsA, colsB);

                printf("\nMatrix A:");
                displayMatrix(A, rowsA, colsA);
                printf("\nMatrix B:");
                displayMatrix(B, rowsB, colsB);
                printf("\nResult (A x B):");
                displayMatrix(result, rowsA, colsB);
                break;

            /* ---------- TRANSPOSE ---------- */
            case 3:
                printf("\n--- Matrix Transpose ---\n");
                printf("Enter number of rows (max %d): ", MAX);
                scanf("%d", &rows);
                printf("Enter number of columns (max %d): ", MAX);
                scanf("%d", &cols);

                if (rows > MAX || cols > MAX || rows <= 0 || cols <= 0) {
                    printf("Invalid dimensions!\n");
                    break;
                }

                inputMatrix(A, rows, cols, 'A');
                transposeMatrix(A, transposed, rows, cols);

                printf("\nOriginal Matrix A (%dx%d):", rows, cols);
                displayMatrix(A, rows, cols);
                printf("\nTranspose of A (%dx%d):", cols, rows);
                displayMatrix(transposed, cols, rows);
                break;

            /* ---------- EXIT ---------- */
            case 4:
                printf("\nExiting Matrix Operations. Goodbye!\n");
                running = 0;
                break;

            default:
                printf("Invalid choice! Please enter 1-4.\n");
        }
    }

    return 0;
}