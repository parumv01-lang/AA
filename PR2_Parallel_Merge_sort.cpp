// parallel_merge_sort.cpp
#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

void merge(int arr[], int l, int m, int r) {

    int n1 = m - l + 1;
    int n2 = r - m;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for (int i = 0; i < n2; i++)
        R[i] = arr[m + 1 + i];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {

        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSort(int arr[], int l, int r) {

    if (l < r) {

        int m = (l + r) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            mergeSort(arr, l, m);

            #pragma omp section
            mergeSort(arr, m + 1, r);
        }

        merge(arr, l, m, r);
    }
}

int main() {

    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = 6;

    double start = omp_get_wtime();

    mergeSort(arr, 0, n - 1);

    double end = omp_get_wtime();

    cout << "Sorted Array: ";

    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    cout << "\nExecution Time: " << end - start << " seconds";

    return 0;
}













// PS C:\Users\Aniket> cmd /c "call `"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat`" -arch=x64 && cd /d `"c:\Engineering_Notes\BE\8th-Sem\HPC\PR`" && cl /EHsc /openmp PR2_Parallel_Merge_sort.cpp /Fe:PR2_Parallel_Merge_sort.exe && PR2_Parallel_Merge_sort.exe"
// **********************************************************************
// ** Visual Studio 2022 Developer Command Prompt v17.11.2
// ** Copyright (c) 2022 Microsoft Corporation
// **********************************************************************
// Microsoft (R) C/C++ Optimizing Compiler Version 19.41.34120 for x64
// Copyright (C) Microsoft Corporation.  All rights reserved.

// PR2_Parallel_Merge_sort.cpp
// Microsoft (R) Incremental Linker Version 14.41.34120.0
// Copyright (C) Microsoft Corporation.  All rights reserved.

// /out:PR2_Parallel_Merge_sort.exe
// PR2_Parallel_Merge_sort.obj
// Sorted Array: 5 6 7 11 12 13
// Execution Time: 0.0005292 seconds