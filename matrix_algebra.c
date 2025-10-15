
#include "matrix_algebra.h"
#include <stdlib.h>

//define a struct to represent an n by m matrix. 
// the entries of this matrix should be doubles.
struct matrix 
{
    int rows;  
    int cols;   
    double** entries; 
};

mat* create_matrix(int n, int m)
{
	//Fill this function to return an n x m matrix of zeros.
	//The matrix should be allocated on the heap (that is, you return a mat* pointer)
    if (n <= 0 || m <= 0) {
        return NULL;
    }
    
    mat* new_matrix = (mat*)malloc(sizeof(mat));
    if (new_matrix == NULL) {
        return NULL;
    }
    
    new_matrix->rows = n;
    new_matrix->cols = m;
   
    new_matrix->entries = (double**)malloc(n * sizeof(double*));
    if (new_matrix->entries == NULL) {
        free(new_matrix);
        return NULL;
    }
    
    for (int i = 0; i < n; i++) {
        new_matrix->entries[i] = (double*)calloc(m, sizeof(double));
        if (new_matrix->entries[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(new_matrix->entries[j]);
            }
            free(new_matrix->entries);
            free(new_matrix);
            return NULL;
        }
    }
    
    return new_matrix;
}

mat* matrix_read(char* filename)
{
	//given a filename, read the next matrix stored in that file.
	// remember, matrices are stored in binary files in the following format: 
	//int n, int m, nxm doubles, where n is the num of rows, m the 
	//num of columns and the following doubles are the n rows of m elements in the matrix. 
	//if reading the matrix fails for whatever reason, you should return NULL.
    if (filename == NULL) {
        return NULL;
    }
    
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        return NULL;
    }
    
    int n, m;
    
    if (fread(&n, sizeof(int), 1, file) != 1) {
        fclose(file);
        return NULL;
    }
    
    if (fread(&m, sizeof(int), 1, file) != 1) {
        fclose(file);
        return NULL;
    }
 
    if (n <= 0 || m <= 0) {
        fclose(file);
        return NULL;
    }
    
    mat* A = create_matrix(n, m);
    if (A == NULL) {
        fclose(file);
        return NULL;
    }
    
    for (int i = 0; i < n; i++) {
        if (fread(A->entries[i], sizeof(double), m, file) != m) {
            matrix_free(A);
            fclose(file);
            return NULL;
        }
    }
    
    fclose(file);
    return A;
}

mat* matrix_multiply(mat* A, mat* B)
{
	//fill this function to return a new matrix AB, the product of A and B. Return NULL if the product does not exist.
    if (A == NULL || B == NULL) {
        return NULL;
    }

    if (A->cols != B->rows) {
        return NULL;
    }
   
    mat* result = create_matrix(A->rows, B->cols);
    if (result == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->cols; j++) {
            result->entries[i][j] = 0.0;
            for (int k = 0; k < A->cols; k++) {
                result->entries[i][j] += A->entries[i][k] * B->entries[k][j];
            }
        }
    }
    
    return result;
}

mat* matrix_add(mat* A, mat* B)
{
    //fill this function to return the matrix A+B, the addition of A and B. Return NULL if the addition does not exist.
    if (A == NULL || B == NULL) {
        return NULL;
    }
    
    if (A->rows != B->rows || A->cols != B->cols) {
        return NULL;
    }
    
    mat* result = create_matrix(A->rows, A->cols);
    if (result == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->cols; j++) {
            result->entries[i][j] = A->entries[i][j] + B->entries[i][j];
        }
    }
    
    return result;
}

void matrix_free(mat* A)
{
	// fill in this function to free the matrix A
    if (A == NULL) {
        return;
    }
    
    if (A->entries != NULL) {
        for (int i = 0; i < A->rows; i++) {
            if (A->entries[i] != NULL) {
                free(A->entries[i]);
            }
        }
        free(A->entries);
    }
    
    free(A);
}

int matrix_write(char* filename, mat* A)
{
	// write A to the binary file filename. If this fails for whatever reason, return 0.
    if (filename == NULL || A == NULL) {
        return 0;
    }
    
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        return 0;
    }
    
    if (fwrite(&A->rows, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    
    if (fwrite(&A->cols, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    
    for (int i = 0; i < A->rows; i++) {
        if (fwrite(A->entries[i], sizeof(double), A->cols, file) != A->cols) {
            fclose(file);
            return 0;
        }
    }
    
    fclose(file);
    return 1;
}

// fill this function to modify A into cA, that is, to multiply each entry of A by c.
mat* matrix_scale(double c, mat* A)
{
    if (A == NULL) {
        return NULL;
    }
    
    mat* result = create_matrix(A->rows, A->cols);
    if (result == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->cols; j++) {
            result->entries[i][j] = c * A->entries[i][j];
        }
    }
    
    return result;
}