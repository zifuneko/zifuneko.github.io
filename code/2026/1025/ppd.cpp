#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ls(u) (u << 1)
#define rs(u) (u << 1 | 1)

const int N = 2e5 + 5;
int n, v[N];

struct Line {
    int x, l, r, w;
} line[N];

struct Segment {
    int cover[N << 3], len[N << 3];

    void pushup(int u, int l, int r) {
        if(cover[u]) {
            len[u] = v[r + 1] - v[l];
        } else if(l == r) {
            len[u] = 0;
        } else {
            len[u] = len[ls(u)] + len[rs(u)];
        }
    }

    void modify(int u, int l, int r,
                int ql, int qr, int val) {
        if(ql <= l && r <= qr) {
            cover[u] += val;
            pushup(u, l, r);
            return;
        }

        int m = (l + r) >> 1;

        if(ql <= m)
            modify(ls(u), l, m, ql, qr, val);

        if(qr > m)
            modify(rs(u), m + 1, r, ql, qr, val);

        pushup(u, l, r);
    }
} sk;

int work() {
    sort(v + 1, v + 2 * n + 1);

    int len = unique(v + 1, v + 2 * n + 1) - (v + 1);

    sort(line + 1, line + 2 * n + 1,
         [](Line a, Line b) {
             return a.x < b.x;
         });

    int ans = 0;
    int lastx = line[1].x;

    for(int i = 1; i <= 2 * n; i++) {
        ans += sk.len[1] * (line[i].x - lastx);
        lastx = line[i].x;

        int L = lower_bound(v + 1, v + len + 1, line[i].l) - v;
        int R = lower_bound(v + 1, v + len + 1, line[i].r) - v;

        sk.modify(1, 1, len - 1, L, R - 1, line[i].w);
    }

    return ans;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    for(int i = 1; i <= n; i++) {
        int a1, b1, a2, b2;
        cin >> a1 >> b1 >> a2 >> b2;

        v[i] = b1;
        v[i + n] = b2;

        line[i] = {a1, b1, b2, 1};
        line[i + n] = {a2, b1, b2, -1};
    }

    cout << work() << '\n';
    return 0;
}