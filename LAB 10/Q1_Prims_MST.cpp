#include <bits/stdc++.h>
using namespace std;

struct Edge { int u, v, w; };

int main() {
    const int n = 10;
    vector<char> name = {'A','B','C','D','E','F','G','H','I','J'};
    vector<Edge> edges = {
        {0,1,4}, {1,2,3}, {0,3,2}, {0,4,7}, {1,4,6}, {1,5,4},
        {2,5,1}, {2,6,8}, {3,4,5}, {3,7,4}, {4,5,2}, {4,7,1},
        {4,8,5}, {5,6,6}, {5,8,3}, {5,9,9}, {6,9,4}, {7,8,3}, {8,9,7}
    };

    vector<vector<pair<int,int>>> adj(n);
    for (auto e : edges) {
        adj[e.u].push_back({e.v, e.w});
        adj[e.v].push_back({e.u, e.w});
    }

    const int INF = 1e9;
    vector<int> key(n, INF), parent(n, -1);
    vector<bool> used(n, false);
    key[0] = 0;
    int total = 0, visited = 0;

    cout << "Prim's Algorithm (start vertex A)\n";
    cout << "Step  Vertex  Edge added  Weight\n";
    while (visited < n) {
        int u = -1;
        for (int i = 0; i < n; ++i) {
            if (!used[i] && (u == -1 || key[i] < key[u] ||
                (key[i] == key[u] && name[i] < name[u]))) u = i;
        }
        if (u == -1 || key[u] == INF) {
            cout << "Graph is disconnected; an MST does not exist.\n";
            return 0;
        }
        used[u] = true;
        ++visited;
        if (parent[u] == -1) {
            cout << setw(4) << visited << "  " << name[u] << "       -           -\n";
        } else {
            cout << setw(4) << visited << "  " << name[u] << "       "
                 << name[parent[u]] << "-" << name[u] << "         " << key[u] << "\n";
            total += key[u];
        }
        for (auto [v, w] : adj[u]) {
            if (!used[v] && (w < key[v] ||
                (w == key[v] && (parent[v] == -1 || name[u] < name[parent[v]])))) {
                key[v] = w;
                parent[v] = u;
            }
        }
    }

    cout << "Total MST weight = " << total << "\n";
    cout << "Vertices = " << n << ", MST edges = " << n - 1
         << ", edges excluded = " << edges.size() - (n - 1) << "\n";
    return 0;
}