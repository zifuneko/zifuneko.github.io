#include <bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
struct Edge { 
    int v, w; 
    bool operator>(const Edge &e) const { 
        return w > e.w; 
    }
};
priority_queue<Edge, vector<Edge>, greater<Edge>> q;
vector<Edge> e[MAX];
int n, m, s, vis[MAX], dis[MAX];

void dijkstra() {
    memset(dis, 0x3f, sizeof dis);
    dis[s] = 0;
    q.push({s, 0});
    while (!q.empty()) {
        auto u = q.top().v; q.pop();
        if(vis[u]) continue;
        vis[u] = 1;
        for(auto [v, w] : e[u])
            if(dis[u] + w < dis[v]) 
                dis[v] = min(dis[v], dis[u] + w),
                q.push({v, dis[u] + w});
    }
}

int main()