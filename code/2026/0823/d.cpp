#include <bits/stdc++.h>
#define int long long
using namespace std;

struct Node { int x, l; };
signed main() {
    freopen("contest.in", "r", stdin);
    freopen("contest.out", "w", stdout);
    int n; cin >> n;
    vector<Node> v(n);
    for(int i = 0; i < n; i++) cin >> v[i].x;
    for(int i = 0; i < n; i++) cin >> v[i].l;
    sort(v.begin(), v.end(), [](Node a, Node b) { return a.x + a.l < b.x + b.l; });
    int ans = 0, lev = 0;
    priority_queue<int> q;
    for(auto [x, l] : v) {
        if(lev > l) if(!q.empty() && q.top() > x)
            ans--, lev -= q.top(), q.pop();
        if(lev <= l) ans++, lev += x, q.push(x);
    }
    cout << ans;
    return 0;
}