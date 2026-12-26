
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
const int M = 1e5 + 5;
int n, k, m, tot = 0;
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
	cin >> k >> n;
    for(int i = 1; i <= k; i++) {
        int g; cin >> g;
        sk.add(i, n + k + 1, g);
        m += g;
    } // 1 - k 类型
    for(int i = 1; i <= n; i++) sk.add(0, k + i, 1);
    // k+1 - k+n 题目
    for(int i = 1; i <= n; i++) {
        int p; cin >> p;
        for(int j = 1; j <= p; j++) {
            int g; cin >> g;
            sk.add(k + i, g, 1);
        } 
    }
    if(sk.maxflow(0, n + k + 1) < m) cout << "No Solution!";
    else {
        for(int i = 1; i <= k; i++) {
            cout << i << ": ";
            for(int j = sk.head[i]; j; j = sk.next[j]) {
                if(sk.to[j] > k && sk.to[j] <= k + n && sk.limit[j] == 1)
                    cout << sk.to[j] - k << " ";
            }
            cout << '\n';
        }
    }
	return 0;
}