#include <bits/stdc++.h>
using namespace std;

vector<char> name = {'A','B','C','D','E','F','G','H','I','J'};
vector<vector<int>> adj(10);
vector<int> color(10, 0), tin(10, -1), tout(10, -1);
vector<int> order, st, parent(10, -1);
int timerValue = 0;

string colorName(int c) {
    if (c == 0) return "WHITE";
    if (c == 1) return "GRAY";
    return "BLACK";
}

void printStack() {
    cout << "[";
    for (int i = 0; i < (int)st.size(); ++i) {
        if (i) cout << ", ";
        cout << name[st[i]];
    }
    cout << "]";
}

void printColors() {
    cout << "[";
    for (int i = 0; i < 10; ++i) {
        if (i) cout << ", ";
        cout << name[i] << ":" << colorName(color[i]);
    }
    cout << "]";
}

void dfs(int u) {
    color[u] = 1;
    tin[u] = ++timerValue;
    st.push_back(u);
    order.push_back(u);

    cout << "Discover " << name[u] << " | Stack: ";
    printStack();
    cout << " | Visited: ";
    printColors();
    cout << "\n";

    for (int v : adj[u]) {
        if (color[v] == 0) {
            parent[v] = u;
            cout << "Tree edge " << name[u] << " -> " << name[v] << "\n";
            dfs(v);
        } else if (color[v] == 1) {
            cout << "Back edge " << name[u] << " -> " << name[v] << "\n";
        } else {
            cout << "Edge to finished vertex " << name[u] << " -> " << name[v]
                 << " (cross/forward classification by timestamps)\n";
        }
    }

    color[u] = 2;
    tout[u] = ++timerValue;
    st.pop_back();

    cout << "Finish " << name[u] << " | Stack: ";
    printStack();
    cout << " | Visited: ";
    printColors();
    cout << "\n";
}

int main() {
    // Directed edges read from the arrows in the supplied graph.
    vector<pair<int,int>> edges = {
        {0,1},{0,4},{0,5},
        {1,2},
        {2,3},{2,6},
        {3,7},
        {4,1},{4,5},{4,8},
        {5,1},{5,4},{5,8},
        {6,3},{6,5},{6,7},{6,9},
        {7,2},
        {8,9},
        {9,5}
    };
    for (auto [u,v] : edges) adj[u].push_back(v);
    for (auto& v : adj) sort(v.begin(), v.end());

    cout << "DFS starting from A (alphabetical outgoing neighbours)\n";
    dfs(0);

    cout << "\nDFS discovery order: ";
    for (int x : order) cout << name[x] << " ";
    cout << "\n\nEdge classification using DFS timestamps:\n";
    for (auto [u,v] : edges) {
        string type;
        if (parent[v] == u) {
            type = "tree";
        } else if (tin[u] < tin[v] && tout[v] < tout[u]) {
            type = "forward";
        } else if (tin[v] < tin[u] && tout[u] < tout[v]) {
            type = "back";
        } else {
            type = "cross";
        }
        cout << name[u] << " -> " << name[v] << ": " << type << "\n";
    }
    cout << "\nA directed cycle exists because DFS encountered a back edge.\n";
    return 0;
}