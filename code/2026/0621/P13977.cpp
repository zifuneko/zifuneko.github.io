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
int find(int i, int x) { 
    auto ans = lower_bound(sk[i].begin(), sk[i].end(), x - add[i]);
    if(ans == sk[i].begin() || ans - sk[i].begin() == 0) return -1;
    return ans - sk[i].begin() - 1; 
}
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
    int ans = LLONG_MIN;
    if(pos[l] == pos[r]) {
        for(int i = l; i <= r; i++) 
            if(val[i] + add[pos[i]] < x) ans = max(ans, val[i] + add[pos[i]]);
    } else {
        for(int i = l; i <= back(l); i++) if(val[i] + add[pos[i]] < x) ans = max(ans, val[i] + add[pos[i]]);
        for(int i = pos[l] + 1; i <= pos[r] - 1; i++) if(find(i, x) != -1) ans = max(ans, sk[i][find(i, x)] + add[i]);
        for(int i = front(r); i <= r; i++) if(val[i] + add[pos[i]] < x) ans = max(ans, val[i] + add[pos[i]]);
    }
    return (ans == LLONG_MIN ? -1 : ans);
}
void init() {
    len = sqrt(n);
    for(int i = 1; i <= n; i++) pos[i] = (i - 1) / len + 1;
    for(int i = 1; i <= n; i += len) update(i);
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
        else cout << query(l, r, x) << endl;
    }

    return 0;
}
