
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
const int M = 1e5 + 5;
int n, tot, p[N], in_num[N];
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
    void get_edge() {
        for(int id = 1; id <= tot; id++) 
            for(int i = head[2 * id + 1]; i > 0; i = next[i]) {
                int v = to[i];
                if(limit[i] == 0 && v > 2) 
                    p[id] = v / 2 - 1, 
                    in_num[v / 2 - 1]++;
            }
    }
} sk;

bool judge(int x) { return (int)sqrt(x) * (int)sqrt(x) == x; }
void node_add(int x) {
    sk.add(1, 2 * x + 1, 1);
    sk.add(2 * x + 2, 2, 1); 
    for(int i = 1; i < x; i++) if(judge(x + i))
        sk.add(2 * i + 1, 2 * x + 2, 1);
} int match = 0;
int work() {
    for(int i = 1; ; i++){
        node_add(i);
        match += sk.maxflow(1, 2);
        if(i - match > n) return i - 1;
    }
}

signed main() {
    ios::sync_with_stdio(false);
	cin >> n;
    cout << (tot = work()) << endl;
    sk.get_edge();
    for(int i = 1; i <= tot; i++) if(in_num[i] == 0) {
        int w = i;
        while(w) cout << w << ' ', w = p[w];
        cout << endl;
    }
	return 0;
}