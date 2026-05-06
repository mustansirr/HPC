#include <omp.h>
#include <iostream>
#include <vector>
#include <queue>
#include <chrono>

using namespace std;
using namespace chrono;

// GENERATE RANDOM GRAPH
vector<int>* generateGraph(int n, int edges) {

    vector<int>* adj = new vector<int>[n];

    for (int i = 0; i < edges; i++) {

        int u = rand() % n;
        int v = rand() % n;

        if (u != v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    return adj;
}

// SERIAL BFS
vector<int> serialBFS(int n, vector<int> adj[]) {

    vector<int> visited(n, 0);
    vector<int> res;

    queue<int> q;

    q.push(0);
    visited[0] = 1;

    while (!q.empty()) {

        int node = q.front();
        q.pop();

        res.push_back(node);

        for (int neighbor : adj[node]) {

            if (!visited[neighbor]) {

                visited[neighbor] = 1;
                q.push(neighbor);
            }
        }
    }

    return res;
}

// PARALLEL BFS
vector<int> parallelBFS(int n, vector<int> adj[]) {

    vector<int> visited(n, 0);
    vector<int> res;

    queue<int> q;

    q.push(0);
    visited[0] = 1;

    while (!q.empty()) {

        vector<int> current;

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            res.push_back(node);
            current.push_back(node);
        }

        #pragma omp parallel for
        for (int i = 0; i < current.size(); i++) {

            int node = current[i];

            for (int neighbor : adj[node]) {

                if (!visited[neighbor]) {

                    #pragma omp critical
                    {
                        if (!visited[neighbor]) {

                            visited[neighbor] = 1;
                            q.push(neighbor);
                        }
                    }
                }
            }
        }
    }

    return res;
}

// SERIAL DFS
void serialDFSUtil(int node, vector<int> adj[], vector<int>& visited, vector<int>& res) {

    visited[node] = 1;
    res.push_back(node);

    for (int neighbor : adj[node]) {

        if (!visited[neighbor])
            serialDFSUtil(neighbor, adj, visited, res);
    }
}

vector<int> serialDFS(int n, vector<int> adj[]) {

    vector<int> visited(n, 0);
    vector<int> res;

    serialDFSUtil(0, adj, visited, res);

    return res;
}

// PARALLEL DFS
void parallelDFSUtil(int node, vector<int> adj[], vector<int>& visited, vector<int>& res) {

    visited[node] = 1;

    #pragma omp critical
    res.push_back(node);

    #pragma omp parallel for
    for (int i = 0; i < adj[node].size(); i++) {

        int neighbor = adj[node][i];

        if (!visited[neighbor]) {

            #pragma omp task
            parallelDFSUtil(neighbor, adj, visited, res);
        }
    }
}

vector<int> parallelDFS(int n, vector<int> adj[]) {

    vector<int> visited(n, 0);
    vector<int> res;

    #pragma omp parallel
    {
        #pragma omp single
        parallelDFSUtil(0, adj, visited, res);
    }

    return res;
}

int main() {

    int n = 1000;
    int edges = 5000;

    vector<int>* adj = generateGraph(n, edges);

    // SERIAL BFS
    auto start1 = high_resolution_clock::now();
    vector<int> bfs1 = serialBFS(n, adj);
    auto end1 = high_resolution_clock::now();

    // PARALLEL BFS
    auto start2 = high_resolution_clock::now();
    vector<int> bfs2 = parallelBFS(n, adj);
    auto end2 = high_resolution_clock::now();

    // SERIAL DFS
    auto start3 = high_resolution_clock::now();
    vector<int> dfs1 = serialDFS(n, adj);
    auto end3 = high_resolution_clock::now();

    // PARALLEL DFS
    auto start4 = high_resolution_clock::now();
    vector<int> dfs2 = parallelDFS(n, adj);
    auto end4 = high_resolution_clock::now();

    // PRINT RESULTS
    cout << "Serial BFS Nodes: " << bfs1.size() << endl;
    cout << "Parallel BFS Nodes: " << bfs2.size() << endl;

    cout << "Serial DFS Nodes: " << dfs1.size() << endl;
    cout << "Parallel DFS Nodes: " << dfs2.size() << endl;

    // PRINT TIMINGS
    cout << "\nSerial BFS Time: "
         << duration<double>(end1 - start1).count() << " sec" << endl;

    cout << "Parallel BFS Time: "
         << duration<double>(end2 - start2).count() << " sec" << endl;

    cout << "Serial DFS Time: "
         << duration<double>(end3 - start3).count() << " sec" << endl;

    cout << "Parallel DFS Time: "
         << duration<double>(end4 - start4).count() << " sec" << endl;

    return 0;
}