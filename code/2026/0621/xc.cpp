#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e6 + 5;
int n, len, val[MAX], pos[MAX], sum[MAX], add[MAX];
int front(int x) { return (pos[x] - 1) * len + 1; }
int back(int x) { return min(n, pos[x] * len); }
void change(int x, int k) { val[x] += k; }

vector<int> sk[MAX];
void update(int x) {
    sk[pos[x]].clear();
    for(int i = front(x); i <= back(x); i++) sk[pos[x]].push_back(val[i]);
    sort(sk[pos[x]].begin(),sk[pos[x]].end());
}
int find(int i, int x) { return lower_bound(sk[i].begin(), sk[i].end(), x - add[i]) - sk[i].begin(); }
void modify(int l, int r, int x) {
    if(pos[l] == pos[r]) {
        for(int i = l; i <= r; i++) change(i, x);
        update(l);
    } else {
        for(int i = l; i <= back(l); i++) change(i, x);
        for(int i = pos[l] + 1; i <= pos[r] - 1; i++) add[i] += x;
        for(int i = front(r); i <= r; i++) change(i, x);
        update(l), update(r);
    }
}
int query(int l, int r, int x) {
    int ans = 0;
    if(pos[l] == pos[r]) {
        for(int i = l; i <= r; i++) 
            ans += (val[i] + add[pos[i]] >= x);
    } else {
        for(int i = l; i <= back(l); i++) ans += (val[i] + add[pos[i]] >= x);
        for(int i = pos[l] + 1; i <= pos[r] - 1; i++) ans += len - find(i, x);
        for(int i = front(r); i <= r; i++) ans += (val[i] + add[pos[i]] >= x);
    }
    return ans;
}
void init() {
    len = sqrt(n);
    for(int i = 1; i <= n; i++) pos[i] = (i - 1) / len + 1;
    for(int i = 1; i <= n; i += len) update(i);
}
signed main()
{
    ios::sync_with_stdio(false);
    int q, l, r, x; char op;
    cin >> n >> q;
    for(int i = 1; i <= n; ++i) cin >> val[i];
    init();
    for(int i = 1; i <= q; ++i) {
        cin >> op >> l >> r >> x;
        if (op == 'M') modify(l, r, x);
        else cout << query(l, r, x) << endl;
    }

    return 0;
}
