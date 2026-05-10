// bfs_parallel.cpp
#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

void parallelBFS(vector<vector<int>>& graph, int start, int V) {
    vector<bool> visited(V, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int node;

        #pragma omp critical
        {
            node = q.front();
            q.pop();
        }

        cout << node << " ";

        #pragma omp parallel for
        for (int i = 0; i < graph[node].size(); i++) {
            int neighbor = graph[node][i];

            if (!visited[neighbor]) {
                #pragma omp critical
                {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        q.push(neighbor);
                    }
                }
            }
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

    cout << "Parallel BFS: ";
    parallelBFS(graph, 0, V);

    return 0;
}















// PS C:\Users\Aniket> cmd /c "call `"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat`" -arch=x64 && cd /d `"c:\Engineering_Notes\BE\8th-Sem\HPC\PR`" && cl /EHsc /openmp PR1_Parallel_BFS.cpp /Fe:PR1_Parallel_BFS.exe && PR1_Parallel_BFS.exe"
// **********************************************************************
// ** Visual Studio 2022 Developer Command Prompt v17.11.2
// ** Copyright (c) 2022 Microsoft Corporation
// **********************************************************************
// Microsoft (R) C/C++ Optimizing Compiler Version 19.41.34120 for x64
// Copyright (C) Microsoft Corporation.  All rights reserved.

// PR1_Parallel_BFS.cpp
// Microsoft (R) Incremental Linker Version 14.41.34120.0
// Copyright (C) Microsoft Corporation.  All rights reserved.

// /out:PR1_Parallel_BFS.exe
// PR1_Parallel_BFS.obj
// Parallel BFS: 0 1 2 4 3 5