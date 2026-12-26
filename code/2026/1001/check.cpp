
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int st[N][30], a[N], n, q[N];
void init() {
    memset(st, 0xcf, sizeof st);
    for(int i = 1; i <= n; i++) st[i][0] = a[i];
    for(int j = 1; (1 << j) <= n; j++)
        for(int i = 1; i + (1 << j) - 1 <= n; i++)
            st[i][j] = max(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
}
int ask(int l, int r) {
    int x = log2(r - l + 1);
    return max(st[l][x], st[r - (1 << x) + 1][x]);
}
void solve1() {
    for(int i = 1; i <= n; i++) cin >> a[i], q[i] = q[i - 1] + a[i];
    init();
    int flag = 0;
    for(int l = 1; l <= n; l++)
        for(int r = l; r <= n; r++) {
            int maxs = ask(l, r), sum = q[r] - q[l - 1];
            if(sum - maxs > 0) { flag = 1; break; }
        }
    cout << (flag ? "NO" : "YES") << "\n";
}

void solve2() {
    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];
    int flag = 0, pre = -1e10, sum = 0;
    for(int i = 0; i < n; i++) {
        if(i != n - 1 && a[i] > 0 && a[i + 1] > 0) { flag = 1; break;}
        if(a[i] <= 0) sum += a[i];
        else {
            if(pre == -1e10) pre = a[i];
            else if(-sum < min(pre, a[i])) { flag = 1; break; }
            pre = a[i], sum = 0;
        }
    }
    cout << (flag ? "NO" : "YES") << "\n";
}

signed main() {
    freopen("check.in", "r", stdin);
    freopen("check.out", "w", stdout);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        cin >> n;
        if(n <= 2000) solve1();
        else solve2();
    }
    return 0;
}