/*
 * Week 9 - DFS & BFS Application (C)
 * Graph representation: Adjacency Matrix (2D array)
 *
 * Input:
 *   n
 *   n x n adjacency matrix (0/1)
 *   start node s
 *
 * Compile: gcc Week9_DFS_BFS_Application.c -o week9
 * Run:     ./week9
 */

#include <stdio.h>
#include <stdbool.h>

#define MAXN 200

int adj[MAXN][MAXN];
bool visited[MAXN];
int n;

/* ---------- DFS (recursive) ---------- */
void dfs(int v) {
    visited[v] = true;
    printf("%d ", v);

    for (int u = 0; u < n; u++) {
        if (adj[v][u] == 1 && !visited[u]) {
            dfs(u);
        }
    }
}

/* ---------- BFS (queue) ---------- */
void bfs(int start) {
    int queue[MAXN];
    int front = 0, rear = 0;

    for (int i = 0; i < n; i++) visited[i] = false;

    visited[start] = true;
    queue[rear++] = start;

    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v);

        for (int u = 0; u < n; u++) {
            if (adj[v][u] == 1 && !visited[u]) {
                visited[u] = true;
                queue[rear++] = u;
            }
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

    int start;
    printf("Enter start node (0..%d): ", n - 1);
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) {
        printf("Invalid start node.\n");
        return 1;
    }

    /* DFS */
    for (int i = 0; i < n; i++) visited[i] = false;
    printf("\nDFS traversal from %d: ", start);
    dfs(start);
    printf("\n");

    /* BFS */
    printf("BFS traversal from %d: ", start);
    bfs(start);
    printf("\n");

    return 0;
}
