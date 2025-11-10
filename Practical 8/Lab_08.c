#include <stdio.h>
#include <stdlib.h>
struct Edge {
    int src, dest, weight;
};
int findParent(int parent[], int v) {
    if (parent[v] == v)
        return v;
    return parent[v] = findParent(parent, parent[v]);
}
void unionSet(int parent[], int rank[], int x, int y) {
    int xroot = findParent(parent, x);
    int yroot = findParent(parent, y);

    if (rank[xroot] < rank[yroot])
        parent[xroot] = yroot;
    else if (rank[xroot] > rank[yroot])
        parent[yroot] = xroot;
    else {
        parent[yroot] = xroot;
        rank[xroot]++;
    }
}
int compare(const void* a, const void* b) {
    struct Edge* A = (struct Edge*)a;
    struct Edge* B = (struct Edge*)b;
    return A->weight - B->weight;
}
int main() {
    int V, E;
    printf("Enter number of vertices: ");
    scanf("%d", &V);
    printf("Enter number of edges: ");
    scanf("%d", &E);
    struct Edge edges[E];
    printf("Enter each edge as: source destination weight\n");
    for (int i = 0; i < E; i++) {
        scanf("%d %d %d", &edges[i].src, &edges[i].dest, &edges[i].weight);
    }
    qsort(edges, E, sizeof(struct Edge), compare);
    int parent[V], rank[V];
    for (int i = 0; i < V; i++) {
        parent[i] = i;
        rank[i] = 0;
    }
    printf("\nEdges in Minimum Spanning Tree:\n");
    int totalWeight = 0;
    int count = 0;
    for (int i = 0; i < E && count < V - 1; i++) {
        int srcParent = findParent(parent, edges[i].src);
        int destParent = findParent(parent, edges[i].dest);

        if (srcParent != destParent) {
            printf("%d -- %d  weight: %d\n", edges[i].src, edges[i].dest, edges[i].weight);
            totalWeight += edges[i].weight;
            unionSet(parent, rank, srcParent, destParent);
            count++;
        }
    }
    printf("\nTotal weight of MST: %d\n", totalWeight);
    return 0;
}
