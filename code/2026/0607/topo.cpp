#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
int n, m, in[MAX];
vector<int> G[MAX], ans;

bool kahn() {
    queue<int> q;
    for(int i = 1; i <= n; i++) if(in[i] == 0) q.push(i);
    int cnt = 0;
    while(!q.empty()) {
        int u = q.front(); q.pop(); cnt++; ans.push_back(u);
        for(int v : G[u]) if(--in[v] == 0) q.push(v);
    }
    return cnt == n;
}

signed main()
{
    int a; cin >> n;
    for(int i = 1; i <= n; i++)
        while(cin >> a && a)
            G[i].push_back(a), in[a]++;
    kahn();
    for(int i : ans) cout << i << ' ';
    return 0;
}