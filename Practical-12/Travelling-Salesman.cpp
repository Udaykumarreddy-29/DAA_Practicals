#include <iostream>

using namespace std;

#define N 4
#define INF 1000000000

int dp[1 << N][N];
int parent[1 << N][N]; // Stores the next optimal city to reconstruct the path

int tsp(int mask, int pos, int graph[N][N]) {
    // Base case: all cities visited, return to starting city 0
    if (mask == (1 << N) - 1) {
        return graph[pos][0];
    }

    if (dp[mask][pos] != -1) {
        return dp[mask][pos];
    }

    int ans = INF;
    int bestNextCity = -1;

    for (int city = 0; city < N; city++) {
        if ((mask & (1 << city)) == 0) {
            int newAns = graph[pos][city] + tsp(mask | (1 << city), city, graph);
            
            if (newAns < ans) {
                ans = newAns;
                bestNextCity = city; // Record the city that gave the best cost
            }
        }
    }

    parent[mask][pos] = bestNextCity;
    return dp[mask][pos] = ans;
}

void printResults(int graph[N][N], int minCost) {
    cout << "=========================================\n";
    cout << "      TRAVELLING SALESMAN SOLUTION       \n";
    cout << "=========================================\n\n";

    // 1. Display the Distance Matrix
    cout << "Distance Matrix:\n\t";
    for (int i = 0; i < N; i++) cout << "C" << i << "\t";
    cout << "\n";

    for (int i = 0; i < N; i++) {
        cout << "C" << i << "\t";
        for (int j = 0; j < N; j++) {
            cout << graph[i][j] << "\t";
        }
        cout << "\n";
    }

    // 2. Reconstruct and display the optimal path
    cout << "\nOptimal Route:\n";
    int mask = 1;
    int pos = 0;
    cout << "City 0";

    while (true) {
        int nextCity = parent[mask][pos];
        if (nextCity == -1) break;
        cout << " -> City " << nextCity;
        mask = mask | (1 << nextCity);
        pos = nextCity;
    }
    cout << " -> City 0\n";

    // 3. Display Step-by-Step Cost Breakdown
    cout << "\nCost Breakdown:\n";
    mask = 1;
    pos = 0;
    while (true) {
        int nextCity = parent[mask][pos];
        if (nextCity == -1) break;
        cout << "  City " << pos << " to City " << nextCity 
             << " \t: +" << graph[pos][nextCity] << "\n";
        mask = mask | (1 << nextCity);
        pos = nextCity;
    }
    cout << "  City " << pos << " to City 0 \t: +" << graph[pos][0] << "\n";

    // 4. Final Total
    cout << "\n-----------------------------------------\n";
    cout << "Minimum Total Tour Cost : " << minCost << "\n";
    cout << "=========================================\n";
}

int main() {
    int graph[N][N] = {
        {0,  10, 15, 20},
        {10, 0,  35, 25},
        {15, 35, 0,  30},
        {20, 25, 30, 0}
    };

    // Initialize tables with -1
    for (int i = 0; i < (1 << N); i++) {
        for (int j = 0; j < N; j++) {
            dp[i][j] = -1;
            parent[i][j] = -1;
        }
    }

    int minCost = tsp(1, 0, graph);
    printResults(graph, minCost);

    return 0;
}
