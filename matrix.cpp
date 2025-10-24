#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

using Matrix = vector<vector<int>>;

// Function prototypes
Matrix readMatrixFromFile(const string &filename, Matrix &A, Matrix &B);
void printMatrix(const Matrix &mat, const string &name);
Matrix addMatrices(const Matrix &A, const Matrix &B);
Matrix multiplyMatrices(const Matrix &A, const Matrix &B);
int sumMainDiagonal(const Matrix &mat);
int sumSecondaryDiagonal(const Matrix &mat);
void swapRows(Matrix &mat, int row1, int row2);
void swapColumns(Matrix &mat, int col1, int col2);
void updateElement(Matrix &mat, int row, int col, int newVal);

int main() {
    string filename;
    cout << "Enter matrix file name: ";
    cin >> filename;

    Matrix A, B;
    readMatrixFromFile(filename, A, B);

    cout << "\nMatrix A:\n";
    printMatrix(A, "A");
    cout << "\nMatrix B:\n";
    printMatrix(B, "B");

    cout << "\nMatrix A + B:\n";
    printMatrix(addMatrices(A, B), "A + B");

    cout << "\nMatrix A * B:\n";
    printMatrix(multiplyMatrices(A, B), "A * B");

    cout << "\nSum of main diagonal of A: " << sumMainDiagonal(A) << endl;
    cout << "Sum of secondary diagonal of A: " << sumSecondaryDiagonal(A) << endl;

    cout << "\nSwapping row 0 and 1 of A:\n";
    swapRows(A, 0, 1);
    printMatrix(A, "A (rows swapped)");

    cout << "\nSwapping column 0 and 1 of A:\n";
    swapColumns(A, 0, 1);
    printMatrix(A, "A (columns swapped)");

    cout << "\nUpdating A[0][0] = 99:\n";
    updateElement(A, 0, 0, 99);
    printMatrix(A, "A (updated)");

    return 0;
}

// ---------------- Function Definitions ---------------- //

Matrix readMatrixFromFile(const string &filename, Matrix &A, Matrix &B) {
    ifstream file(filename);
    if (!file) {
        cerr << "Error opening file: " << filename << endl;
        exit(1);
    }

    int N;
    file >> N;

    A.resize(N, vector<int>(N));
    B.resize(N, vector<int>(N));

    // Read matrix A
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            file >> A[i][j];

    // Read matrix B
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            file >> B[i][j];

    file.close();
    return A;
}

void printMatrix(const Matrix &mat, const string &name) {
    int N = mat.size();
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            cout << setw(4) << mat[i][j];
        cout << endl;
    }
}

Matrix addMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix result(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            result[i][j] = A[i][j] + B[i][j];
    return result;
}

Matrix multiplyMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix result(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            for (int k = 0; k < N; ++k)
                result[i][j] += A[i][k] * B[k][j];
    return result;
}

int sumMainDiagonal(const Matrix &mat) {
    int sum = 0;
    for (int i = 0; i < mat.size(); ++i)
        sum += mat[i][i];
    return sum;
}

int sumSecondaryDiagonal(const Matrix &mat) {
    int sum = 0;
    int N = mat.size();
    for (int i = 0; i < N; ++i)
        sum += mat[i][N - i - 1];
    return sum;
}

void swapRows(Matrix &mat, int row1, int row2) {
    int N = mat.size();
    if (row1 >= 0 && row2 >= 0 && row1 < N && row2 < N)
        swap(mat[row1], mat[row2]);
    else
        cout << "Invalid row indices.\n";
}

void swapColumns(Matrix &mat, int col1, int col2) {
    int N = mat.size();
    if (col1 >= 0 && col2 >= 0 && col1 < N && col2 < N) {
        for (int i = 0; i < N; ++i)
            swap(mat[i][col1], mat[i][col2]);
    } else
        cout << "Invalid column indices.\n";
}

void updateElement(Matrix &mat, int row, int col, int newVal) {
    int N = mat.size();
    if (row >= 0 && col >= 0 && row < N && col < N)
        mat[row][col] = newVal;
    else
        cout << "Invalid row/column index.\n";
}
