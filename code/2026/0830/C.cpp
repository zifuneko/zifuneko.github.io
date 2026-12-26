#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e6 + 5;
int n, flag = 0;
vector<int> a, tmp;
void dfs(int u, int k) {
    if(flag) return;
    if(u == n + 1) {
        int res = a[1];
        for(int i = 2; i <= n; i++) res = __gcd(res, a[i]);
        if(res == 1) flag = 1;
        return;
    }
    for(int i = 0; i <= k; i++) {
        if(flag) return;
        a[u] += i;
        dfs(u + 1, k - i);
        a[u] -= i;
    }
}
signed main() {
    freopen("cookie.in", "r", stdin);
    freopen("cookie.out", "w", stdout);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n;
    tmp.push_back(0);
    for(int i = 1; i <= n; i++) {int x; cin >> x; tmp.push_back(x);}
    int i = 0;
    for(i; !flag; i++) a = tmp, dfs(1, i);
    cout << i - 1 << endl;
    return 0;
}