
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
// st[i][j] 表示以 i 开头的 2^j 个数据的最大值
int n, m, a[N], Log[N];

void preLog(int n) {
    Log[2] = 1;
    for(int i = 3; i <= n; i++) Log[i] = Log[i / 2] + 1;
}

struct ST {
    int st[N][30];
    int best(int x, int y) { return max(x, y); }
    void init(int n) {
        preLog(n);
        for(int i = 1; i <= n; i++) st[i][0] = a[i];
        for(int j = 1; (1 << j) <= n; j++)
            for(int i = 1; i + (1 << j) - 1 <= n; i++)
                st[i][j] = best(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
    }
    int query(int l, int r) {
        int x = Log[r - l + 1];
        return best(st[l][x], st[r - (1 << x) + 1][x]);
    }
} sk;

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    sk.init(n);
    while(m--) {
        int l, r; cin >> l >> r;
        cout << sk.query(l, r) << '\n';
    } return 0;
}