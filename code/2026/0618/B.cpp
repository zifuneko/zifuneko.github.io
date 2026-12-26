
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 2e3 + 5;
struct Node { int x, id; } tmp[MAX];
signed main() {
    ios::sync_with_stdio(false);
    // freopen("x.out", "w", stdout);
    int t; cin >> t;
    while(t--) {
        int n; cin >> n;
        vector<int> a(n + 1), b(n + 1);
        for(int i = 1; i <= n; i++) cin >> a[i]; 
        for(int i = 1; i <= n; i++) cin >> b[i];
        // sort(tmp + 1, tmp + n + 1, [](Node x, Node y) {
        //     if(x.x != y.x) return x.x < y.x;
        //     return x.id < y.id;
        // });
        set<int> o;
        for(int i = 1; i <= n; i++) o.insert(i);

        int flag = 0;
        vector<int> p(n + 1);
        for(int i = 1; i <= n; i++) {
            int mj = lower_bound(b.begin() + 1, b.end(), a[i]) - b.begin();
            auto it = o.lower_bound(mj);
            if(it == o.end()) { flag = 1; break; }
            p[i] = *it;
            o.erase(it);
        }
        if(flag) { cout << -1 << endl; continue; }
        
        int ans = 0;
        for(int i = 1; i <= n; i++)
            for(int j = i + 1; j <= n; j++)
                if(p[i] > p[j]) ans++;
        cout << ans << endl;

        // memset(tmp, 0, sizeof(tmp));
    }
    return 0;
}