#include <bits/stdc++.h>
using namespace std;

struct Edge { int u, v, w; };

class DSU {
    vector<int> p, sz;
public:
    DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) {
        if (p[x] != x) p[x] = find(p[x]);
        return p[x];
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main() {
    const int n = 10;
    const vector<char> name = {'A','B','C','D','E','F','G','H','I','J'};
    // Q2 and Q3 use the same graph from the assignment diagrams.
    const vector<Edge> original = {
        {0,1,5}, {1,2,9}, {2,3,4}, {0,4,3}, {0,5,2}, {4,1,2},
        {1,5,1}, {4,5,2}, {5,6,7}, {6,7,3}, {2,6,8}, {2,7,7},
        {6,3,7}, {3,7,5}, {4,8,8}, {8,5,5}, {5,9,4}, {9,6,9}, {8,9,6}
    };
    vector<Edge> edges = original;
    sort(edges.begin(), edges.end(), [&](const Edge& a, const Edge& b) {
        if (a.w != b.w) return a.w < b.w;
        if (name[a.u] != name[b.u]) return name[a.u] < name[b.u];
        return name[a.v] < name[b.v];
    });

    DSU dsu(n);
    vector<Edge> mst;
    int total = 0;
    cout << "Kruskal's Algorithm\n";
    cout << "Sorted edges (equal weights ordered alphabetically):\n";
    cout << "Edge  Weight  Decision\n";
    for (auto e : edges) {
        bool take = dsu.unite(e.u, e.v);
        cout << name[e.u] << "-" << name[e.v] << "     " << e.w << "       "
             << (take ? "ACCEPT" : "REJECT (cycle)") << "\n";
        if (take) {
            mst.push_back(e);
            total += e.w;
        }
    }

    cout << "\nMST edges: ";
    for (auto e : mst) cout << name[e.u] << "-" << name[e.v] << "(" << e.w << ") ";
    cout << "\nTotal MST weight / minimum installation cost = " << total << "\n";
    cout << "Vertices = " << n << ", MST edges = " << mst.size()
         << ", edges excluded = " << original.size() - mst.size() << "\n";
    cout << "Q3 cost in dollars = $" << total * 10000LL << "\n";
    return 0;
}