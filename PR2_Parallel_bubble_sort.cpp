// parallel_bubble_sort.cpp
#include <iostream>
#include <omp.h>

using namespace std;

void bubbleSort(int arr[], int n) {

    for (int i = 0; i < n; i++) {

        #pragma omp parallel for
        for (int j = 0; j < n - i - 1; j++) {

            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

int main() {

    int arr[] = {5, 1, 4, 2, 8};
    int n = 5;

    double start = omp_get_wtime();

    bubbleSort(arr, n);

    double end = omp_get_wtime();

    cout << "Sorted Array: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    cout << "\nExecution Time: " << end - start << " seconds";

    return 0;
}












// PS C:\Users\Aniket> cmd /c "call `"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat`" -arch=x64 && cd /d `"c:\Engineering_Notes\BE\8th-Sem\HPC\PR`" && cl /EHsc /openmp PR2_Parallel_bubble_sort.cpp /Fe:PR2_Parallel_bubble_sort.exe && PR2_Parallel_bubble_sort.exe"
// **********************************************************************
// ** Visual Studio 2022 Developer Command Prompt v17.11.2
// ** Copyright (c) 2022 Microsoft Corporation
// **********************************************************************
// Microsoft (R) C/C++ Optimizing Compiler Version 19.41.34120 for x64
// Copyright (C) Microsoft Corporation.  All rights reserved.

// PR2_Parallel_bubble_sort.cpp
// Microsoft (R) Incremental Linker Version 14.41.34120.0
// Copyright (C) Microsoft Corporation.  All rights reserved.

// /out:PR2_Parallel_bubble_sort.exe
// PR2_Parallel_bubble_sort.obj
// Sorted Array: 1 2 4 5 8
// Execution Time: 0.0003912 seconds