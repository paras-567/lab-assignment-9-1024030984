#include <iostream>
using namespace std;

#define MAX 20
#define INF 9999

struct Edge {
    int src, dest, weight;
};

int minVertex(int key[], bool set[], int n) {
    int min = INF, min_index;
    for(int v=0;v<n;v++)
        if(set[v]==false&&key[v]<min)
            min = key[v], min_index = v;
    return min_index;
}

void bfs(int graph[MAX][MAX], int start, int n) {
    bool visited[MAX] = {false};
    int queue[MAX];
    int front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    cout<<"BFS: ";
    while(front!=rear) {
        int u = queue[front++];
        cout<<u<<" ";

        for(int v=0;v<n;v++) {
            if(graph[u][v]&&!visited[v]) {
                visited[v] = true;
                queue[rear++] = v;
            }
        }
    }
    cout<<"\n";
}

void dfsUtil(int graph[MAX][MAX], int v, bool visited[], int n) {
    visited[v] = true;
    cout<<v<<" ";

    for(int i=0;i<n;i++)
        if(graph[v][i]&&!visited[i])
            dfsUtil(graph, i, visited, n);
}

void dfs(int graph[MAX][MAX], int start, int n) {
    bool visited[MAX] = {false};
    cout<<"DFS: ";
    dfsUtil(graph, start, visited, n);
    cout<<"\n";
}

int find(int parent[], int i) {
    if(parent[i]==-1)
        return i;
    return find(parent, parent[i]);
}

void unionSets(int parent[], int x, int y) {
    parent[x] = y;
}

void kruskalMST(int graph[MAX][MAX], int n) {
    Edge edges[MAX*MAX];
    int k = 0;
    for(int i=0;i<n;i++) {
        for(int j=i+1;j<n;j++) {
            if(graph[i][j]) {
                edges[k].src = i;
                edges[k].dest = j;
                edges[k].weight = graph[i][j];
                k++;
            }
        }
    }

    for(int i=0;i<k-1;i++) {
        for(int j=0;j<k-i-1;j++) {
            if(edges[j].weight>edges[j+1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j+1];
                edges[j+1] = temp;
            }
        }
    }

    int parent[MAX];
    for(int i=0;i<n;i++)
        parent[i] = -1;

    cout<<"Kruskal MST:\n";
    int count = 0, i = 0;
    while(count<n-1&&i<k) {
        Edge next = edges[i++];
        int x = find(parent, next.src);
        int y = find(parent, next.dest);

        if(x!=y) {
            cout<<next.src<<" - "<<next.dest<<" : "<<next.weight<<"\n";
            unionSets(parent, x, y);
            count++;
        }
    }
}

void primMST(int graph[MAX][MAX], int n) {
    int parent[MAX];
    int key[MAX];
    bool mstSet[MAX];

    for(int i=0;i<n;i++)
        key[i] = INF, mstSet[i] = false;

    key[0] = 0;
    parent[0] = -1;

    for(int count=0;count<n-1;count++) {
        int u = minVertex(key, mstSet, n);
        mstSet[u] = true;

        for(int v=0;v<n;v++)
            if(graph[u][v]&&mstSet[v]==false&&graph[u][v]<key[v])
                parent[v] = u, key[v] = graph[u][v];
    }

    cout<<"Prim MST:\n";
    for(int i=1;i<n;i++)
        cout<<parent[i]<<" - "<<i<<" : "<<graph[i][parent[i]]<<"\n";
}

void dijkstra(int graph[MAX][MAX], int src, int n) {
    int dist[MAX];
    bool sptSet[MAX];

    for(int i=0;i<n;i++)
        dist[i] = INF, sptSet[i] = false;

    dist[src] = 0;

    for(int count=0;count<n-1;count++) {
        int u = minVertex(dist, sptSet, n);
        sptSet[u] = true;

        for(int v=0;v<n;v++)
            if(!sptSet[v]&&graph[u][v]&&dist[u]!=INF&&dist[u]+graph[u][v]<dist[v])
                dist[v] = dist[u] + graph[u][v];
    }

    cout<<"Dijkstra from "<<src<<":\n";
    for(int i=0;i<n;i++)
        cout<<i<<"\t"<<dist[i]<<"\n";
}

int main() {
    int graph[MAX][MAX] = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };
    int n = 5;

    bfs(graph, 0, n);
    dfs(graph, 0, n);
    kruskalMST(graph, n);
    primMST(graph, n);
    dijkstra(graph, 0, n);

    return 0;
}