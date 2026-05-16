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

    // Sequential BFS
    void bfs(int i) {

        queue<int> q;

        q.push(i);
        visited[i] = true;

        while(!q.empty()) {

            int current = q.front();
            q.pop();

            cout << current << " ";

            for(auto j = graph[current].begin(); j != graph[current].end(); j++) {

                if(!visited[*j]) {

                    q.push(*j);
                    visited[*j] = true;
                }
            }
        }
    }

    // Parallel BFS
    void parallel_bfs(int i) {

        queue<int> q;

        q.push(i);
        visited[i] = true;

        while(!q.empty()) {

            int current = q.front();

            #pragma omp critical
            q.pop();

            cout << current << " ";

            #pragma omp parallel for
            for(int k = 0; k < graph[current].size(); k++) {

                int node = graph[current][k];

                if(!visited[node]) {

                    #pragma omp critical
                    {
                        if(!visited[node]) {
                            q.push(node);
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

    // Sequential BFS
    g.initialize_visited();

    cout << "\nBreadth First Search:\n";

    auto start = chrono::high_resolution_clock::now();

    g.bfs(0);

    auto end = chrono::high_resolution_clock::now();

    cout << "\nTime Taken: "
         << chrono::duration_cast<chrono::microseconds>(end - start).count()
         << " microseconds\n";

    // Parallel BFS
    g.initialize_visited();

    cout << "\nParallel Breadth First Search:\n";

    start = chrono::high_resolution_clock::now();

    g.parallel_bfs(0);

    end = chrono::high_resolution_clock::now();

    cout << "\nTime Taken: "
         << chrono::duration_cast<chrono::microseconds>(end - start).count()
         << " microseconds\n";

    return 0;
}
