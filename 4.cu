#include <iostream>
#include <vector>
#include <cuda_runtime.h>
#include "../utils.hpp"

using namespace std;

// VECTOR ADDITION KERNEL
__global__ void add(int *a, int *b, int *c, int N) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;

    if (idx < N)
        c[idx] = a[idx] + b[idx];
}

// MATRIX MULTIPLICATION KERNEL
__global__ void matrixMul(int *a, int *b, int *c, int m, int n) {

    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    if (row < m && col < m) {

        int sum = 0;

        for (int i = 0; i < n; i++)
            sum += a[row * n + i] * b[i * m + col];

        c[row * m + col] = sum;
    }
}

// CONVERT 2D MATRIX TO 1D
vector<int> flatten(vector<vector<int>>& mat) {

    int rows = mat.size();
    int cols = mat[0].size();

    vector<int> flat(rows * cols);

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            flat[i * cols + j] = mat[i][j];

    return flat;
}

// VECTOR ADDITION USING CUDA
void cudaAddition(vector<int>& a, vector<int>& b, vector<int>& c) {

    int N = a.size();

    int *d_a, *d_b, *d_c;

    cudaMalloc(&d_a, N * sizeof(int));
    cudaMalloc(&d_b, N * sizeof(int));
    cudaMalloc(&d_c, N * sizeof(int));

    cudaMemcpy(d_a, a.data(), N * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, b.data(), N * sizeof(int), cudaMemcpyHostToDevice);

    int threads = 256;
    int blocks = (N + threads - 1) / threads;

    add<<<blocks, threads>>>(d_a, d_b, d_c, N);

    cudaDeviceSynchronize();

    cudaMemcpy(c.data(), d_c, N * sizeof(int), cudaMemcpyDeviceToHost);

    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);
}

// MATRIX MULTIPLICATION USING CUDA
void cudaMatrixMul(
    vector<vector<int>>& A,
    vector<vector<int>>& B,
    vector<vector<int>>& C,
    int m,
    int n
) {

    vector<int> flatA = flatten(A);
    vector<int> flatB = flatten(B);
    vector<int> flatC(m * m);

    int *d_a, *d_b, *d_c;

    cudaMalloc(&d_a, m * n * sizeof(int));
    cudaMalloc(&d_b, n * m * sizeof(int));
    cudaMalloc(&d_c, m * m * sizeof(int));

    cudaMemcpy(d_a, flatA.data(), m * n * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, flatB.data(), n * m * sizeof(int), cudaMemcpyHostToDevice);

    dim3 threads(16, 16);
    dim3 blocks((m + 15) / 16, (m + 15) / 16);

    matrixMul<<<blocks, threads>>>(d_a, d_b, d_c, m, n);

    cudaDeviceSynchronize();

    cudaMemcpy(flatC.data(), d_c, m * m * sizeof(int), cudaMemcpyDeviceToHost);

    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++)
            C[i][j] = flatC[i * m + j];

    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);
}

int main(int argc, char* argv[]) {

    if (argc != 5) {
        cout << "USAGE: ./out <flag> <N> <m> <n>\n";
        return 1;
    }

    string flag = argv[1];

    int N = stoi(argv[2]);
    int m = stoi(argv[3]);
    int n = stoi(argv[4]);

    vector<int> a = getRandomVector(N);
    vector<int> b = getRandomVector(N);
    vector<int> c(N);

    vector<vector<int>> A = getRandomMatrix(m, n);
    vector<vector<int>> B = getRandomMatrix(n, m);
    vector<vector<int>> C(m, vector<int>(m));

    cudaAddition(a, b, c);

    cudaMatrixMul(A, B, C, m, n);

    if (flag == "-y") {

        cout << "\nVECTOR ADDITION RESULT:\n";
        printVector(c);

        cout << "\nMATRIX MULTIPLICATION RESULT:\n";
        printMatrix(C);
    }

    return 0;
}