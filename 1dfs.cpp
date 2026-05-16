#include <iostream>
#include <omp.h>
#include <bits/stdc++.h>

using namespace std;

class Graph {
public:
    int vertices = 6;

    vector<vector<int>> graph = {
        {1},
        {0,2,3},
        {1,4,5},
        {1,4},
        {2,3},
        {2}
    };

    vector<bool> visited;

    void initialize_visited() {
        visited.assign(vertices, false);
    }

    void printGraph() {
        for(int i = 0; i < vertices; i++) {
            cout << i << " -> ";
            for(auto j = graph[i].begin(); j != graph[i].end(); j++) {
                cout << *j << " ";
            }
            cout << endl;
        }
    }

    // Sequential DFS
    void dfs(int i) {
        stack<int> s;
        s.push(i);
        visited[i] = true;

        while(!s.empty()) {
            int current = s.top();
            s.pop();

            cout << current << " ";

            for(auto j = graph[current].begin(); j != graph[current].end(); j++) {
                if(!visited[*j]) {
                    s.push(*j);
                    visited[*j] = true;
                }
            }
        }
    }

    // Parallel DFS
    void parallel_dfs(int i) {
        stack<int> s;
        s.push(i);
        visited[i] = true;

        while(!s.empty()) {

            int current = s.top();

            #pragma omp critical
            s.pop();

            cout << current << " ";

            #pragma omp parallel for
            for(int k = 0; k < graph[current].size(); k++) {

                int node = graph[current][k];

                if(!visited[node]) {

                    #pragma omp critical
                    {
                        if(!visited[node]) {
                            s.push(node);
                            visited[node] = true;
                        }
                    }
                }
            }
        }
    }
};

int main() {

    Graph g;

    cout << "Adjacency List:\n";
    g.printGraph();

    // Sequential DFS
    g.initialize_visited();

    cout << "\nDepth First Search:\n";

    auto start = chrono::high_resolution_clock::now();

    g.dfs(0);

    auto end = chrono::high_resolution_clock::now();

    cout << "\nTime Taken: "
         << chrono::duration_cast<chrono::microseconds>(end - start).count()
         << " microseconds\n";

    // Parallel DFS
    g.initialize_visited();

    cout << "\nParallel Depth First Search:\n";

    start = chrono::high_resolution_clock::now();

    g.parallel_dfs(0);

    end = chrono::high_resolution_clock::now();

    cout << "\nTime Taken: "
         << chrono::duration_cast<chrono::microseconds>(end - start).count()
         << " microseconds\n";

    return 0;
}
