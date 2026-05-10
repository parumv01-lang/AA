// reduction.cpp
#include <iostream>
#include <omp.h>

using namespace std;

int main() {

    int arr[] = {10, 20, 30, 40, 50};
    int n = 5;

    int sum = 0;
    int min = arr[0];
    int max = arr[0];

    #pragma omp parallel for reduction(+:sum) reduction(min:min) reduction(max:max)
    for (int i = 0; i < n; i++) {

        sum += arr[i];

        if (arr[i] < min)
            min = arr[i];

        if (arr[i] > max)
            max = arr[i];
    }

    double avg = (double)sum / n;

    cout << "Sum = " << sum << endl;
    cout << "Minimum = " << min << endl;
    cout << "Maximum = " << max << endl;
    cout << "Average = " << avg << endl;

    return 0;
}










// PS C:\Users\Aniket> cmd /c "call `"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat`" -arch=x64 && cd /d `"c:\Engineering_Notes\BE\8th-Sem\HPC\PR`" && cl /EHsc /openmp:llvm PR3_Parallel_Reduction.cpp /Fe:PR3_Parallel_Reduction.exe && PR3_Parallel_Reduction.exe"
// **********************************************************************
// ** Visual Studio 2022 Developer Command Prompt v17.11.2
// ** Copyright (c) 2022 Microsoft Corporation
// **********************************************************************
// Microsoft (R) C/C++ Optimizing Compiler Version 19.41.34120 for x64
// Copyright (C) Microsoft Corporation.  All rights reserved.

// PR3_Parallel_Reduction.cpp
// Microsoft (R) Incremental Linker Version 14.41.34120.0
// Copyright (C) Microsoft Corporation.  All rights reserved.

// /out:PR3_Parallel_Reduction.exe
// PR3_Parallel_Reduction.obj
// Sum = 150
// Minimum = 10
// Maximum = 50
// Average = 30