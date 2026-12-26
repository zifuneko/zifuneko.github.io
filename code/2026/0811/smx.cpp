#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5e5 + 5;
const int M = 1e7 + 5;
vector<int> v[N]; // v[i] 存储 y 坐标为 i 的所有树的 x 坐标
int n, m, cnt = 0, c[M], ans[N];
struct Segment { int l, r, y, w, id; } a[N << 1];

int lowbit(int x) { return x & (-x); }
void add(int x, int y) { while(x < M) c[x] += y, x += lowbit(x);} 
int sum(int x) { int res = 0; while(x) res += c[x], x -= lowbit(x); return res; }
signed main() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) {
        int x, y;
        cin >> x >> y; ++x, ++y;
        v[y].push_back(x);
    }
    for(int i = 1; i <= m; i++) {
        int lx, ly, rx, ry;
        cin >> lx >> ly >> rx >> ry;
        ++lx, ++rx, ++ly, ++ry;
        a[++cnt] = {lx, rx, ly - 1, -1, i}; // [lx, rx] -1;
        a[++cnt] = {lx, rx, ry, +1, i};
    }
    sort(a + 1, a + cnt + 1, [](Segment x, Segment y) { return x.y < y.y; });
    int pos = -1;
    for(int i = 1; i <= cnt; i++) {
        while(pos < a[i].y) {
            pos++;
            for(int j : v[pos]) add(j, 1);
        }
        ans[a[i].id] += a[i].w * (sum(a[i].r) - sum(a[i].l - 1));
    }
    for(int i = 1; i <= m; i++) cout << ans[i] << '\n';
    return 0;
}