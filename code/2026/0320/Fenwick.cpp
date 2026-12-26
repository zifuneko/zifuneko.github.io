#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5 + 5;
int trs[MAX], trt[MAX], a[MAX], c[MAX], n, m;
int lowbit(int x) { return x & (-x); }
void add(int x, int k) {
    int k1 = x * k;
    while(x <= n)
        trs[x] += k,
        trt[x] += k1,
        x += lowbit(x);
}
void add(int l, int r, int k) { add(l, k), add(r + 1, -k); }

int sum(int *t, int x) {
    int ans = 0;
    while(x)
        ans += t[x],
        x -= lowbit(x);
    return ans;
}
int query(int x) { return (x + 1) * sum(trs, x) - sum(trt, x); }
int query(int l, int r) { return query(r) - query(l - 1); }

signed main() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) 
        cin >> a[i],
        c[i] = a[i] - a[i - 1];
    for(int i = 1; i <= n; i++) add(i, c[i]);
    while(m--) {
        int op; cin >> op;
        if(op == 1) {
            int x, y, k; cin >> x >> y >> k;
            add(x, y, k);
        } else {
            int x, y; cin >> x >> y;
            cout << query(x, y) << endl;
        }
    }
    return 0;
}