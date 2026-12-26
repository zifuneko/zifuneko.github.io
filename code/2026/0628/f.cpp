#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 200100
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
#define mid ((l + r) >> 1)
int n, u, d, l, r, val[N];
struct Line
{
    int x, d, u, w;
} line[N];
struct Seg_tree
{
    int cover[N << 3], len[N << 3], lpos[N << 3], rpos[N << 3];
    void pushup(int now)
    {
        if (cover[now] > 0)
            len[now] = rpos[now] - lpos[now];
        else
            len[now] = len[ls(now)] + len[rs(now)];
    }
    void build(int now, int l, int r)
    {
        lpos[now] = val[l];
        rpos[now] = val[r];
        if (r - l <= 1)
            return;
        build(ls(now), l, mid);
        build(rs(now), mid, r);
    }
    void modify(int now, int ql, int qr, int val)
    {
        if (ql <= lpos[now] && rpos[now] <= qr)
        {
            cover[now] += val;
            pushup(now);
            return;
        }

        if (ql < rpos[ls(now)])
            modify(ls(now), ql, qr, val);
        if (lpos[rs(now)] < qr)
            modify(rs(now), ql, qr, val);
        pushup(now);
    }
} sk;
int work()
{
    sort(val + 1, val + 2 * n + 1);
    sort(line + 1, line + 2 * n + 1, [](Line a, Line b)
         { return a.x < b.x; });

    int len = unique(val + 1, val + 2 * n + 1) - val - 1;
    sk.build(1, 1, len);

    int ans = 0;
    for (int i = 1; i <= 2 * n; ++i)
    {
        ans += sk.len[1] * (line[i].x - line[i - 1].x);
        sk.modify(1, line[i].d, line[i].u, line[i].w);
    }
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> d >> l >> u >> r;
        val[i] = d;
        val[n + i] = u;
        line[i] = {l, d, u, 1};
        line[n + i] = {r, d, u, -1};
    }

    cout << work() << endl;

    return 0;
}
