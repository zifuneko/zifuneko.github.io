
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e3 + 5;
int a[N], b[N], vis[N], dis[N];
vector<int> G[N];
bool check(int x) {
    if((int)sqrt(x) * (int)sqrt(x) == x) return 1;
    else return 0;
}
void bfs(int s) {
    memset(vis, 0, sizeof(vis));
    memset(dis, 0x3f, sizeof(dis));
    queue<int> q;
    q.push(s); vis[s] = 1; dis[s] = 1;
    while(!q.empty()) {
        int u = q.front(); q.pop();
        for(int v : G[u]) {
            if(vis[v] == 0) {
                vis[v] = 1;
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
}
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        for(int i = 1; i <= n; i++) cin >> a[i] >> b[i];
        for(int i = 1; i <= n; i++) 
            for(int j = 1; j <= n; j++) if(i != j) {
                if(check(a[j] * b[i])) G[i].push_back(j);
            }
        int ans = 1e9;
        for(int i = 1; i <= n; i++) if(check(a[i])) {
            bfs(i); 
            for(int j = 1; j <= n; j++) 
                if(i != j && check(b[j])) {
                ans = min(ans, dis[j]);
            }
        }
        cout << (ans == 1e9 ? -1 : ans) << '\n';
        for(int i = 1; i <= n; i++) G[i].clear();
    }
    return 0;
}