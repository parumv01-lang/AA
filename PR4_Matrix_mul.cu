// matrix_mul.cu
#include <iostream>

using namespace std;

#define N 2

__global__ void matrixMul(int A[N][N], int B[N][N], int C[N][N]) {

    int row = threadIdx.y;
    int col = threadIdx.x;

    C[row][col] = 0;

    for (int k = 0; k < N; k++) {
        C[row][col] += A[row][k] * B[k][col];
    }
}

int main() {

    int A[N][N] = {{1, 2}, {3, 4}};
    int B[N][N] = {{5, 6}, {7, 8}};
    int C[N][N];

    int (*d_A)[N], (*d_B)[N], (*d_C)[N];

    cudaMalloc(&d_A, sizeof(int) * N * N);
    cudaMalloc(&d_B, sizeof(int) * N * N);
    cudaMalloc(&d_C, sizeof(int) * N * N);

    cudaMemcpy(d_A, A, sizeof(int) * N * N, cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, B, sizeof(int) * N * N, cudaMemcpyHostToDevice);

    dim3 threads(N, N);

    matrixMul<<<1, threads>>>(d_A, d_B, d_C);

    cudaMemcpy(C, d_C, sizeof(int) * N * N, cudaMemcpyDeviceToHost);

    cout << "Matrix Multiplication Result:\n";

    for (int i = 0; i < N; i++) {

        for (int j = 0; j < N; j++) {
            cout << C[i][j] << " ";
        }

        cout << endl;
    }

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}












// PS C:\Users\Aniket> & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -products * -format json | ConvertFrom-Json | Format-List displayName, installationPath


// displayName      : Visual Studio Build Tools 2022
// installationPath : C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools



// PS C:\Users\Aniket> cmd /c "call `"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat`" -arch=x64 && cd /d `"c:\Engineering_Notes\BE\8th-Sem\HPC\PR`" && nvcc PR4_Matrix_mul.cu -o PR4_Matrix_mul.exe && PR4_Matrix_mul.exe"
// **********************************************************************
// ** Visual Studio 2022 Developer Command Prompt v17.11.2
// ** Copyright (c) 2022 Microsoft Corporation
// **********************************************************************
// PR4_Matrix_mul.cu
// tmpxft_000057a0_00000000-10_PR4_Matrix_mul.cudafe1.cpp
//    Creating library PR4_Matrix_mul.lib and object PR4_Matrix_mul.exp
// Matrix Multiplication Result:
// 19 22
// 43 50
// PS C:\Users\Aniket>