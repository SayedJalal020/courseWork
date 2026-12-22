#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

struct DSU {
    vector<int> p, r;
    DSU(int n): p(n), r(n,0) {
        for(int i=0;i<n;i++) p[i]=i;
    }
    int find(int x){
        if(p[x]!=x) p[x]=find(p[x]);
        return p[x];
    }
    bool unite(int a,int b){
        a=find(a); b=find(b);
        if(a==b) return false;
        if(r[a]<r[b]) swap(a,b);
        p[b]=a;
        if(r[a]==r[b]) r[a]++;
        return true;
    }
};

pair<vector<Edge>,int> primMST(int n, const vector<vector<Edge>>& adj){
    vector<bool> used(n,false);
    vector<Edge> mst;
    int total=0;

    auto cmp = [](Edge a, Edge b){ return a.w > b.w; };
    priority_queue<Edge, vector<Edge>, decltype(cmp)> pq(cmp);

    used[0]=true;
    for(auto& e:adj[0]) pq.push(e);

    while(!pq.empty() && mst.size() < n-1){
        Edge e = pq.top(); pq.pop();
        if(used[e.u] && used[e.v]) continue;
        int nxt = used[e.u] ? e.v : e.u;
        used[nxt]=true;
        mst.push_back(e);
        total += e.w;
        for(auto& ne:adj[nxt]) pq.push(ne);
    }
    return {mst,total};
}

pair<vector<Edge>,int> kruskalMST(int n, vector<Edge> edges){
    sort(edges.begin(), edges.end(), [](Edge a, Edge b){ return a.w < b.w; });
    DSU dsu(n);
    vector<Edge> mst;
    int total=0;

    for(auto& e:edges){
        if(dsu.unite(e.u,e.v)){
            mst.push_back(e);
            total += e.w;
            if(mst.size() == n-1) break;
        }
    }
    return {mst,total};
}

char id(int i){ return 'a' + i; }

int main(){
    int n = 5;
    vector<vector<Edge>> adj(n);
    vector<Edge> edges;

    auto add = [&](int u,int v,int w){
        Edge e1{u,v,w}, e2{v,u,w};
        adj[u].push_back(e1);
        adj[v].push_back(e2);
        edges.push_back(e1);
    };

    add(0,1,5);
    add(0,2,7);
    add(2,3,4);
    add(1,3,6);
    add(0,4,2);
    add(1,4,3);
    add(2,4,4);
    add(3,4,5);

    auto pr = primMST(n, adj);
    cout << "Prim MST:\n";
    for(auto& e:pr.first) cout << id(e.u) << " - " << id(e.v) << "  " << e.w << "\n";
    cout << "Total = " << pr.second << "\n\n";

    auto kr = kruskalMST(n, edges);
    cout << "Kruskal MST:\n";
    for(auto& e:kr.first) cout << id(e.u) << " - " << id(e.v) << "  " << e.w << "\n";
    cout << "Total = " << kr.second << "\n";
}

