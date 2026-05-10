// vector_add.cu
#include <iostream>

using namespace std;

__global__ void vectorAdd(int *A, int *B, int *C, int n) {

    int i = threadIdx.x;

    if (i < n)
        C[i] = A[i] + B[i];
}

int main() {

    int n = 5;
    int size = n * sizeof(int);

    int h_A[] = {1, 2, 3, 4, 5};
    int h_B[] = {10, 20, 30, 40, 50};
    int h_C[5];

    int *d_A, *d_B, *d_C;

    cudaMalloc(&d_A, size);
    cudaMalloc(&d_B, size);
    cudaMalloc(&d_C, size);

    cudaMemcpy(d_A, h_A, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, h_B, size, cudaMemcpyHostToDevice);

    vectorAdd<<<1, n>>>(d_A, d_B, d_C, n);

    cudaMemcpy(h_C, d_C, size, cudaMemcpyDeviceToHost);

    cout << "Vector Addition Result:\n";

    for (int i = 0; i < n; i++)
        cout << h_C[i] << " ";

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}





// PS C:\Users\Aniket> cmd /c "call `"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat`" -arch=x64 && cd /d `"c:\Engineering_Notes\BE\8th-Sem\HPC\PR`" && nvcc PR4_Vector_add.cu -o PR4_Vector_add.exe && PR4_Vector_add.exe"
// **********************************************************************
// ** Visual Studio 2022 Developer Command Prompt v17.11.2
// ** Copyright (c) 2022 Microsoft Corporation
// **********************************************************************
// PR4_Vector_add.cu
// tmpxft_00003644_00000000-10_PR4_Vector_add.cudafe1.cpp
//    Creating library PR4_Vector_add.lib and object PR4_Vector_add.exp
// Vector Addition Result:
// 11 22 33 44 55
// PS C:\Users\Aniket>









// Windows (CMD)
// Run from your project folder:
// c:\Engineering_Notes\BE\8th-Sem\HPC\PR

// 0) Load MSVC environment once
// call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=x64
// cd /d c:\Engineering_Notes\BE\8th-Sem\HPC\PR
// 1) OpenMP C++ files
// cl /EHsc /openmp PR1_Parallel_BFS.cpp /Fe:PR1_Parallel_BFS.exe && PR1_Parallel_BFS.exe
// cl /EHsc /openmp PR1_Parallel_DFS.cpp /Fe:PR1_Parallel_DFS.exe && PR1_Parallel_DFS.exe
// cl /EHsc /openmp PR2_Parallel_bubble_sort.cpp /Fe:PR2_Parallel_bubble_sort.exe && PR2_Parallel_bubble_sort.exe
// cl /EHsc /openmp PR2_Parallel_Merge_sort.cpp /Fe:PR2_Parallel_Merge_sort.exe && PR2_Parallel_Merge_sort.exe
// cl /EHsc /openmp:llvm PR3_Parallel_Reduction.cpp /Fe:PR3_Parallel_Reduction.exe && PR3_Parallel_Reduction.exe
// 2) CUDA files
// nvcc PR4_Vector_add.cu -o PR4_Vector_add.exe && PR4_Vector_add.exe
// nvcc PR4_Matrix_mul.cu -o PR4_Matrix_mul.exe && PR4_Matrix_mul.exe









// Ubuntu Terminal
// Run from project folder:

// cd /path/to/HPC/PR
// 1) OpenMP C++ files (g++)
// g++ -fopenmp PR1_Parallel_BFS.cpp -o PR1_Parallel_BFS && ./PR1_Parallel_BFS
// g++ -fopenmp PR1_Parallel_DFS.cpp -o PR1_Parallel_DFS && ./PR1_Parallel_DFS
// g++ -fopenmp PR2_Parallel_bubble_sort.cpp -o PR2_Parallel_bubble_sort && ./PR2_Parallel_bubble_sort
// g++ -fopenmp PR2_Parallel_Merge_sort.cpp -o PR2_Parallel_Merge_sort && ./PR2_Parallel_Merge_sort
// g++ -fopenmp PR3_Parallel_Reduction.cpp -o PR3_Parallel_Reduction && ./PR3_Parallel_Reduction
// 2) CUDA files
// nvcc PR4_Vector_add.cu -o PR4_Vector_add && ./PR4_Vector_add
// nvcc PR4_Matrix_mul.cu -o PR4_Matrix_mul && ./PR4_Matrix_mul



// If command not found
// cl not found (Windows): open Developer Command Prompt or run VsDevCmd.bat first.
// g++ not found (Ubuntu): sudo apt update && sudo apt install -y g++
// OpenMP headers missing (Ubuntu): sudo apt install -y libomp-dev (usually not needed with GCC)
// nvcc not found: CUDA toolkit is not installed/configured.
// If you want, I can give you one single run_all.cmd and one run_all.sh to execute everything in one shot.