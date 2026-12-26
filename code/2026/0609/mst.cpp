#include <bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
int n, m, fa[MAX];
// 并查集
int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
void merge(int a, int b) { fa[find(a)] = find(b); }
void init(int n) { for(int i = 0; i <= n; i++) fa[i] = i; }

struct Edge { int u, v, w; };
vector<Edge> e;
int kruskal()
{
    sort(e.begin(), e.end(), [](Edge a, Edge b) {
        return a.w < b.w;
    }); // 将所有边按从小到大排序
    init(n);
    int sum = 0, tot = 0; // sum 是 答案；tot 是已经选的边数
    for(auto [u, v, w] : e) { // 遍历所有边
        if(find(u) != find(v)) // 不在同一棵树上
            merge(u, v), sum += w, tot++; // 将两棵树连起来
        if(tot == n - 1) return sum; // 如果边数等于等于点数 -1，找到最小生成树
    }
    return -1; // 图不连通
}

int val[MAX];
signed main()
{
    cin.tie(0)->ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> val[i];
    for(int i = 1; i <= m; i++) {
        int u, v, w; cin >> u >> v >> w;
        e.push_back({u, v, 2 * w + val[u] + val[v]});
    }
    cout << kruskal() + *min_element(val + 1, val + n + 1) << endl;
    return 0;
}