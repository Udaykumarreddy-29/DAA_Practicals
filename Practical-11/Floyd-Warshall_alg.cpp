#include <iostream>

using namespace std;

#define V 4
#define INF 1000000000

void floydWarshall(int graph[V][V]) {
    int dist[V][V];

    // Initialize the distance matrix with the initial graph weights
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            dist[i][j] = graph[i][j];
        }
    }

    // Core algorithm: Phase k treats vertex k as an intermediate node
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                // Replace std::min with a standard if statement
                if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    // Check for negative weight cycles
    for (int i = 0; i < V; i++) {
        if (dist[i][i] < 0) {
            cout << "Error: Negative weight cycle detected in the graph!\n";
            return;
        }
    }

    // Print the final shortest path matrix
    cout << "Shortest distance matrix:\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF) {
                cout << "INF\t";
            } else {
                cout << dist[i][j] << "\t";
            }
        }
        cout << "\n";
    }
}

int main() {
    int graph[V][V] = {
        {0,   3,   INF, 5},
        {INF, 0,   INF, 4},
        {INF, 1,   0,   INF},
        {INF, INF, 2,   0}
    };

    floydWarshall(graph);

    return 0;
}
