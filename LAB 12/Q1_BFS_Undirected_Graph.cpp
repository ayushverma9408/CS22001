#include <bits/stdc++.h>
using namespace std;

void printQueue(queue<int> q, const vector<char>& name) {
    cout << "[";
    bool first = true;
    while (!q.empty()) {
        if (!first) cout << ", ";
        cout << name[q.front()];
        q.pop();
        first = false;
    }
    cout << "]";
}

void printVisited(const vector<bool>& vis, const vector<char>& name) {
    cout << "[";
    for (int i = 0; i < (int)vis.size(); ++i) {
        if (i) cout << ", ";
        cout << name[i] << ":" << (vis[i] ? "1" : "0");
    }
    cout << "]";
}

int main() {
    vector<char> name = {'A','B','C','D','E','F','G','H','I','J'};
    vector<vector<int>> adj(10);
    vector<pair<int,int>> edges = {
        {0,1},{0,3},{0,4},{1,2},{1,4},{1,5},{2,5},{2,6},
        {3,4},{3,7},{4,5},{4,7},{4,8},{5,6},{5,8},{5,9},
        {6,9},{7,8},{8,9}
    };
    for (auto [u,v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (auto& v : adj) sort(v.begin(), v.end());

    vector<bool> vis(10, false);
    vector<int> parent(10, -1), dist(10, -1);
    queue<int> q;
    vis[0] = true;
    dist[0] = 0;
    q.push(0);

    cout << "BFS starting from A (alphabetical neighbours)\n";
    vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (int v : adj[u]) {
            if (!vis[v]) {
                vis[v] = true;
                parent[v] = u;
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }

        cout << "Dequeued " << name[u] << " | Queue: ";
        printQueue(q, name);
        cout << " | Visited: ";
        printVisited(vis, name);
        cout << "\n";
    }

    cout << "\nBFS traversal: ";
    for (int x : order) cout << name[x] << " ";
    cout << "\nBFS tree edges: ";
    for (int i = 1; i < 10; ++i)
        cout << name[parent[i]] << "-" << name[i] << " ";
    cout << "\nShortest distance A to J: " << dist[9] << " edges\n";
    return 0;
}