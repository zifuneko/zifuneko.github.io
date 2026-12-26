
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

const int N = 1e5 + 5;
const int M = 1e5 + 5;
int n, m, s, t, tot = 2, sum = 0;
struct Dinic {
    int head[N], dis[N], cur[N], cnt = 1, next[M], limit[M], to[M];
    void add(int u, int v, int w) {
        next[++cnt] = head[u]; head[u] = cnt; to[cnt] = v; limit[cnt] = w;
        next[++cnt] = head[v]; head[v] = cnt; to[cnt] = u; limit[cnt] = 0;
    }
    int dfs(int u, int res, int t) {
        if(u == t) return res;
        int flow = 0;
        for(int &i = cur[u]; i && res > 0; i = next[i]) {
            int c = min(res, limit[i]), v = to[i];
            if(dis[u] + 1 == dis[v] && c > 0) {
                int w = dfs(v, c, t);
                flow += w; res -= w;
                limit[i] -= w, limit[i ^ 1] += w;
            }
        }
        if(flow == 0) dis[u] = -1;
        return flow;
    }
    int maxflow(int s, int t) {
        int flow = 0;
        while(1) {
            memcpy(cur, head, sizeof(head));
            memset(dis, -1, sizeof(dis));
            dis[s] = 0;
            queue<int> tmp;
            tmp.push(s);
            while(!tmp.empty()) {
                int u = tmp.front();
                tmp.pop();
                for(int i = head[u]; i; i = next[i]) {
                    int v = to[i];
                    if(dis[v] == -1 && limit[i] > 0) 
                        dis[v] = dis[u] + 1, tmp.push(v);
                }
            }
            if(dis[t] == -1) return flow;
            else flow += dfs(s, 1e18, t);
        }
    }
} sk;

signed main()
{
    ios::sync_with_stdio(false);
	cin >> m >> n;
    for(int i = 1; i <= m; i++) {
        int r; cin >> r; sum += r;
        sk.add(1, ++tot, r);
    }
    for(int i = 1; i <= n; i++) {
        int c; cin >> c;
        sk.add(++tot, 2, c);
    }
    for(int i = 3; i < 3 + m; i++)
        for(int j = 3 + m; j < 3 + m + n; j++)
            sk.add(i, j, 1);
    if(sk.maxflow(1, 2) < sum) { cout << 0; return 0; }
    cout << 1 << endl;
    for(int i = 3; i < 3 + m; i++) {
        for(int j = sk.head[i]; j; j = sk.next[j]) {
            int v = sk.to[j];
            if(v >= 3 + m && v < 3 + m + n && sk.limit[j] == 0)
                cout << v - m - 2 << ' ';
        } cout << endl;
    }
	return 0;
}