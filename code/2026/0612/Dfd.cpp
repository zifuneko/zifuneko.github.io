#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; cin >> T;
    while(T--) {
        int n, k; cin >> n >> k;
        vector<int> a(n); int maxs = 0;
        for(int i = 0; i < n; i++) cin >> a[i], maxs = max(maxs, a[i]);
        vector<int> cnt(maxs + 2, 0);
        for(int t : a) cnt[t]++;

        vector<int> q(maxs + 2, 0);
        bool flag = 0;
        for(int v = maxs; v >= 1; v--) {
            if(cnt[v] == 0) {q[v] = q[v + 1]; continue;}
            int cntx = 0, l = v + 1, r = min(v + k, maxs);
            if(l <= r) cntx = q[l] - q[r + 1];

            int w = 0;
            if(cntx > 0) w = 1;
            else w = (cnt[v] - 1) % 2;
            if(w) flag = w;
            q[v] = q[v + 1] + !w;
        }
        cout << (flag ? "Yes" : "No") << endl;
    }
    return 0;
}