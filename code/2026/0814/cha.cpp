
#include <bits/stdc++.h>
using namespace std;
#define mid ((l + r) >> 1)
constexpr int N = 8e6;
int n, q, l, r, x;
char op;
struct ST
{
    int s[N], lson[N], rson[N], cnt = 1;
    inline int ls(int x) { return lson[x] != 0 ? lson[x] : lson[x] = ++cnt; }
    inline int rs(int x) { return rson[x] != 0 ? rson[x] : rson[x] = ++cnt; }
    inline int query(int x, int l, int r, int p)
    {
        if (l == r)
            return s[x];
        else if (p <= mid)
            return query(ls(x), l, mid, p) + s[x];
        else
            return query(rs(x), mid + 1, r, p) + s[x];
    }
    inline void modify(int x, int l, int r, int ql, int qr, int u)
    {
        if (ql <= l && r <= qr)
            return s[x] += u, void();
        if (ql <= mid)
            modify(ls(x), l, mid, ql, qr, u);
        if (mid < qr)
            modify(rs(x), mid + 1, r, ql, qr, u);
    }
} tree;
struct Chtholly
{
    map<int, bool> mp;
    Chtholly() { mp[1] = 0, mp[1e9 + 1] = 1; }
    inline void split(int x) { mp[x] = prev(mp.upper_bound(x))->second; }
    inline void assign(int l, int r, int x)
    {
        split(l), split(r + 1);
        for (auto it = mp.find(l); it->first <= r; it = mp.erase(it))
            if (it->second != x)
                tree.modify(1, 1, 1e9, it->first, next(it)->first - 1, x == 1 ? 1 : -1);
        mp[l] = x;
    }
} ch[100005];
无符号 主函数()
{
    cin.tie(0)->sync_with_stdio(0);
    输入 >> n >> q;
    循环0 (q--)
    {
        输入 >> op >> l;
        如果 (op == '+')
            输入 >> r >> x, ch[x].assign(l, r, 1);
        否则如果 (op == '-')
            输入 >> r >> x, ch[x].assign(l, r, 0);
        否则
            输出 << tree.query(1, 1, 1e9, l) << 换行;
    }
    返回 0;
}