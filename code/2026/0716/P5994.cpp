
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e3 + 5;
struct Edge { int u, v, w; };
vector<Edge> G;
int fa[N];
int find(int i) { return (fa[i] == i ? i : fa[i] = find(fa[i])); }
void merge(int a, int b) { fa[find(a)] = find(b); }
void init(int n) { for(int i = 1; i <= n; i++) fa[i] = i; }
signed main() {
    int n; cin >> n;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n - i + 1; j++) {
            int w; cin >> w;
            G.push_back({i - 1, i + j - 1, w});
        }
    init(n);
    sort(G.begin(), G.end(), [](Edge a, Edge b) { return a.w < b.w; });
    int ans = 0, node = 0;
    for(auto [u, v, w] : G) {
        if(find(u) != find(v)) ans += w, merge(u, v), node++;
        if(node == n) break;
        // cout << node << ' ' << ans << endl;
    }
    cout << ans;
    return 0;
}
