/*
 * Week 8 - Extracting Clusters (Connected Components) from a Graph Given as an Array
 * Representation: Adjacency Matrix (2D array)
 *
 * Input format:
 *   n
 *   n lines each with n integers (0 or 1)
 *
 * Example input:
 *   6
 *   0 1 0 0 0 0
 *   1 0 1 0 0 0
 *   0 1 0 0 0 0
 *   0 0 0 0 1 0
 *   0 0 0 1 0 0
 *   0 0 0 0 0 0
 *
 * Output:
 *   Cluster 1: 0 1 2
 *   Cluster 2: 3 4
 *   Cluster 3: 5
 *
 * Compile: gcc Week8_Graph_Clustering_From_Array.c -o week8
 * Run:     ./week8
 */

#include <stdio.h>
#include <stdbool.h>

#define MAXN 200

int adj[MAXN][MAXN];
bool visited[MAXN];
int n;

void dfs(int v) {
    visited[v] = true;
    printf("%d ", v);

    for (int u = 0; u < n; u++) {
        if (adj[v][u] == 1 && !visited[u]) {
            dfs(u);
        }
    }
}

int main(void) {
    printf("Enter number of nodes (n): ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAXN) {
        printf("Invalid n.\n");
        return 1;
    }

    printf("Enter adjacency matrix (%d x %d) values (0/1):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &adj[i][j]) != 1) {
                printf("Invalid input.\n");
                return 1;
            }
        }
    }

    for (int i = 0; i < n; i++) visited[i] = false;

    int clusterCount = 0;
    for (int v = 0; v < n; v++) {
        if (!visited[v]) {
            clusterCount++;
            printf("Cluster %d: ", clusterCount);
            dfs(v);
            printf("\n");
        }
    }

    return 0;
}
