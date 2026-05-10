// dfs_parallel.cpp
#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

void parallelDFS(vector<vector<int>>& graph, int node, vector<bool>& visited) {

    bool take = false;

    #pragma omp critical
    {
        if (!visited[node]) {
            visited[node] = true;
            cout << node << " ";
            take = true;
        }
    }

    if (!take)
        return;

    #pragma omp parallel for
    for (int i = 0; i < graph[node].size(); i++) {
        int neighbor = graph[node][i];

        if (!visited[neighbor]) {
            parallelDFS(graph, neighbor, visited);
        }
    }
}

int main() {
    int V = 6;
    vector<vector<int>> graph(V);

    graph[0] = {1, 2};
    graph[1] = {0, 3, 4};
    graph[2] = {0, 5};
    graph[3] = {1};
    graph[4] = {1};
    graph[5] = {2};

    vector<bool> visited(V, false);

    cout << "Parallel DFS: ";
    parallelDFS(graph, 0, visited);

    return 0;
}























// PS C:\Users\Aniket> cmd /c "call `"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat`" -arch=x64 && cd /d `"c:\Engineering_Notes\BE\8th-Sem\HPC\PR`" && cl /EHsc /openmp PR1_Parallel_DFS.cpp /Fe:PR1_Parallel_DFS.exe && PR1_Parallel_DFS.exe"
// **********************************************************************
// ** Visual Studio 2022 Developer Command Prompt v17.11.2
// ** Copyright (c) 2022 Microsoft Corporation
// **********************************************************************
// Microsoft (R) C/C++ Optimizing Compiler Version 19.41.34120 for x64
// Copyright (C) Microsoft Corporation.  All rights reserved.

// PR1_Parallel_DFS.cpp
// Microsoft (R) Incremental Linker Version 14.41.34120.0
// Copyright (C) Microsoft Corporation.  All rights reserved.

// /out:PR1_Parallel_DFS.exe
// PR1_Parallel_DFS.obj
// Parallel DFS: 0 1 3 4 2 5