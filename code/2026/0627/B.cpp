
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 3e5 + 5;
int t[MAX], ans = 0;
struct Node { int a, b; }; 
vector<Node> ev[MAX];
signed main() {
    cin.tie(0)->ios::sync_with_stdio(false);
    int n, m; cin >> n >> m;
    for(int i = 1; i <= n; i++) {
        int a, d, b; cin >> a >> d >> b;
        if(t[a]++ == 0) ans++;
        ev[d].push_back({a, b});
    }
    for(int i = 1; i <= m; i++) {
        for(auto v : ev[i]) {
            if(--t[v.a] == 0) ans--;
            if(t[v.b]++ == 0) ans++;
        } cout << ans << '\n';
    }
    return 0;
}

