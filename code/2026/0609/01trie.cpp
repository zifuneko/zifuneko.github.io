#include <bits/stdc++.h>
using namespace std;

const int MAX = 31e5 + 5;
struct Trie {
    int next[MAX][2], num[MAX], cnt = 1; // cnt 从 1 开始
    void insert(int x) {
        int pos = 1;
        for(int i = 30; i >= 0; i--) { // int 0-30 位，共 31 位有效位
            int c = (x >> i) & 1;
            if(next[pos][c] == 0) next[pos][c] = ++cnt;
            pos = next[pos][c];
            num[pos]++;
        }
    }
    int query(int x) {
        int pos = 1, res = 0;
        for(int i = 30; i >= 0; i--) {
            int c = (x >> i) & 1;
            if(next[pos][c ^ 1] == 0) pos = next[pos][c];
            else res |= 1 << i, pos = next[pos][c ^ 1]; // 贪心走相反位
        }
        return res;
    }
}sk;

struct Edge { int u, w; };
vector<Edge> G[MAX];
int _xor[MAX];
void dfs(int u, int pre) {
    for(auto [v, w] : G[u])
        if(v != pre) _xor[v] = _xor[u] ^ w, dfs(v, u);
}

signed main()
{
    cin.tie(0)->ios::sync_with_stdio(false);
    int n; cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        G[u].push_back({v, w});
        G[v].push_back({u, w});
    }

    dfs(1, 0);
    int ans = 0;
    sk.insert(_xor[1]);
    for(int i = 2; i <= n; i++) {
        ans = max(ans, sk.query(_xor[i]));
        sk.insert(_xor[i]);
    }
    cout << ans;
    return 0;
}