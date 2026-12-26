#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 4e6 + 5;
const int MAX = 2e8;
struct Node {
    int val, a, b;
    bool operator < (const Node &x) const {
        return val < x.val;
    }
} s[N];
int a[N], cnt;
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    int maxs = *max_element(a + 1, a + n + 1);
    for(int i = 1; i <= n; i++)
        for(int j = i + 1; j <= n; j++)
            s[++cnt] = (Node){a[i] + a[j], i, j};
    sort(s + 1, s + cnt + 1);
    int ans = 0;
    for(int k = 1; k <= n; k++)
        for(int i = 1; i * a[k] <= maxs + maxs; i++) {
            auto it = lower_bound(s + 1, s + cnt + 1, (Node){i * a[k], 0, 0});
            while(it != s + 1) {
                --it;
                if(it->a != k && it->b != k) {
                    ans = max(ans, it->val % a[k]);
                    break;
                }
            }
        }
    cout << ans;
    return 0;
}