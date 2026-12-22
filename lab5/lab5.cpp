#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ifstream fin("lab5_graph_edges.txt");
    if (!fin) {
        cout << "File not found\n";
        return 1;
    }

    int u, v, maxNode = 0;
    vector<pair<int,int>> edges;
    while (fin >> u >> v) {
        edges.push_back({u, v});
        if (u > maxNode) maxNode = u;
        if (v > maxNode) maxNode = v;
    }
    fin.close();

    vector<vector<int>> adj(maxNode + 1);
    for (size_t i = 0; i < edges.size(); i++) {
        u = edges[i].first;
        v = edges[i].second;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int i = 1; i <= maxNode; i++) {
        sort(adj[i].begin(), adj[i].end(), greater<int>());
        adj[i].erase(unique(adj[i].begin(), adj[i].end()), adj[i].end());
    }

    vector<bool> visited(maxNode + 1, false);
    vector<int> st, order;
    vector<int> idx(maxNode + 1, 0);

    st.push_back(1);
    while (!st.empty()) {
        int cur = st.back();
        if (!visited[cur]) {
            visited[cur] = true;
            order.push_back(cur);
        }
        bool pushed = false;
        while (idx[cur] < (int)adj[cur].size()) {
            int nxt = adj[cur][idx[cur]++];
            if (!visited[nxt]) {
                st.push_back(nxt);
                pushed = true;
                break;
            }
        }
        if (!pushed) st.pop_back();
    }

    for (size_t i = 0; i < order.size(); i++) {
        if (i) cout << ", ";
        cout << order[i];
    }
    cout <<endl;
}

