#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)

const int N = 2e5 + 5;
struct Node { 
    int a, b, c, id, cnt; 
    bool operator!= (const Node x) const {
        return a != x.a || b != x.b || c != x.c;
    }
} e[N], s[N];
int n, k, c[N], ans[N], res[N], cnt[N];

void update(int x, int v) { for(; x <= k; x += x&-x) c[x] += v; }
int query(int x) { int res = 0; while(x) res += c[x], x -= x&-x; return res; } 
void cdq_sort(int l, int r) {
    if(l == r) return;
    cdq_sort(l, mid); cdq_sort(mid + 1, r);

    vector<Node> t;
    int i = l, j = mid + 1;
    for(; j <= n; j++) {
        while(i <= mid && s[i].b <= s[j].b) 
            t.push_back(s[i]), update(s[i].c, s[i].cnt), ++i;
        ans[s[j].id] += query(s[j].c);
        t.push_back(s[j]);
    } 
    for(int k = i; k <= mid; k++) t.push_back(s[k]); 
    for(int k = l; k < i; k++) update(s[k].c, -s[k].cnt);
    for(int k = l, v = 0; k <= r; k++, v++) s[k] = t[v]; 
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> k;
    for(int i = 1; i <= n; i++)
        cin >> e[i].a >> e[i].b >> e[i].c, e[i].id = i;
    sort(e + 1, e + n + 1, [](Node x, Node y) {
        if(x.a != y.a) return x.a < y.a;
        if(x.b != y.b) return x.b < y.b;
        return x.c < y.c;
    });

    int now = 0, m = 0; // 去重
    for(int i = 1; i <= n; i++) {
        now++;
        if(e[i] != e[i + 1]) {
            s[++m] = e[i]; s[m].cnt = now; s[m].id = m;
            cnt[m] = now; now = 0;
        }
    }
    cdq_sort(1, m);
    for(int i = 1; i <= m; i++) res[ans[i] + cnt[i] - 1] += cnt[i];
    for(int i = 0; i < n; i++) cout << res[i] << '\n';
    return 0;
}