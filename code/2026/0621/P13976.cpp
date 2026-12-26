#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e6 + 5;
int n, len, val[MAX], pos[MAX], sum[MAX], add[MAX];
int front(int x) { return (pos[x] - 1) * len + 1; }
int back(int x) { return min(n, pos[x] * len); }
void change(int x, int k) {
    val[x] += k;
    sum[pos[x]] += k;
}
void pushdown(int x) {
    for(int i = front(x); i <= back(x); i++) change(i, add[pos[x]]);
    add[pos[x]] = 0;
}
void modify(int l, int r, int x) {
    if(pos[l] == pos[r]) for(int i = l; i <= r; i++) change(i, x);
    else {
        for(int i = l; i <= back(l); i++) change(i, x);
        for(int i = pos[l] + 1; i <= pos[r] - 1; i++) add[i] += x;
        for(int i = front(r); i <= r; i++) change(i, x);
    }
}
int query(int l, int r, int mod) {
    int ans = 0;
    if(pos[l] == pos[r]) {
        pushdown(l);
        for(int i = l; i <= r; i++) ans += val[i];
    } else {
        pushdown(l); pushdown(r);
        for(int i = l; i <= back(l); i++) ans += val[i];
        for(int i = pos[l] + 1; i <= pos[r] - 1; i++) ans += sum[i] + add[i] * len;
        for(int i = front(r); i <= r; i++) ans += val[i];
    }
    ans %= mod;
    if(ans < 0) ans += mod;
    return ans;
}
void init() {
    len = sqrt(n);
    for(int i = 1; i <= n; i++) pos[i] = (i - 1) / len + 1;
    for(int i = 1; i <= n; i++) sum[pos[i]] += val[i];
}
signed main()
{
    ios::sync_with_stdio(false);
    int l, r, x, op;
    cin >> n;
    for(int i = 1; i <= n; ++i) cin >> val[i];
    init();
    for(int i = 1; i <= n; ++i) {
        cin >> op >> l >> r >> x;
        if (op == 0) modify(l, r, x);
        else cout << query(l, r, x + 1) << endl;
    }

    return 0;
}
