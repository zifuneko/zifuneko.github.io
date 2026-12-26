
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAX = 1e5 + 5;

int n, m, k, len, val[MAX], ans[MAX], cnt[MAX], res;
struct Query { int l, r, id; } q[MAX];

bool cmp(Query a, Query b) {
    if(a.l / len != b.l / len) return a.l / len < b.l / len; // 按块排序
    else return (a.l / len + 1) % 2 == 1 ? a.r < b.r : a.r > b.r; // 奇数块按右端点升序，偶数块按右端点降序
}
void add(int u) { ??? }
void del(int u) { ??? }
void mo() {
    len = sqrt(n);
    sort(q + 1, q + m + 1, cmp);
    int l = 1, r = 0; // [l, r] 
    for(int i = 1; i <= m; i++) {
        // 先扩后缩，保证过程中区间合法
        while(l > q[i].l) add(val[--l]);
        while(r < q[i].r) add(val[++r]);
        while(l < q[i].l) del(val[l++]); // 保证闭区间 [l, r]
        while(r > q[i].r) del(val[r--]);
        ans[q[i].id] = res;
    }
}

signed main()
{
    cin >> n >> m >> k;
    for(int i = 1; i <= n; i++) cin >> val[i];
    for(int i = 1; i <= m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    mo();
    for(int i = 1; i <= m; i++) cout << ans[i] << endl;

    return 0;
}