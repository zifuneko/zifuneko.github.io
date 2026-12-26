#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int a[N], cnt[N], need[N];
vector<int> t[N];
signed main() {
    // freopen("string.in", "r", stdin);
    // freopen("string.out", "w", stdout);
    int n, k, R; cin >> n >> k >> R;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= R; i++) {
        int b, q; cin >> b >> q;
        need[b] = q;
    }
    for(int i = 0; i < k; i++) sort(t[i].begin(), t[i].end());
    int now = 0, ans = 1e9;
    for(int l = 1, r = 1; r <= n; r++) { // (l, r]
        if(need[a[r]] == ++cnt[a[r]]) now++;
        if(now == R) {
            while(l < r && cnt[a[l]] > need[a[l]]) --cnt[a[l]], l++;
            ans = min(ans, r - l + 1);
        }
    }
    if(ans == 1e9) cout << "impossible";
    else cout << ans;
    return 0;
}