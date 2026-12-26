#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 2e5 + 5; // 因为一个矩形有两边所以数据范围要乘 2
int v[N];              // 存放所有横边的 y 坐标
struct L               // 四元组
{
    int x;                                      // 竖边的 x 坐标
    int y1, y2;                                 // 竖边的 y 坐标，y1 较小
    int state;                                  // 是左边还是右边
    bool operator<(L oth) { return x < oth.x; } // 排序时使用 x 坐标排序
} line[N];
struct Node // 线段树
{
    int l, r;      // 结点区间左右
    int cover;     // 被覆盖次数
    long long len; // 区间真实长度
} sgt[N << 3];     // 8 倍空间
int ls(int k) { return k << 1; }
int rs(int k) { return k << 1 | 1; }
void pushup(int k)
{
    if (sgt[k].cover)
        sgt[k].len = sgt[k].r - sgt[k].l;
    else
        sgt[k].len = sgt[ls(k)].len + sgt[rs(k)].len;
}
void build(int l, int r, int k = 1)
{
    sgt[k].l = v[l], sgt[k].r = v[r];
    if (r - l <= 1)
        return;
    int m = (l + r) >> 1;
    build(l, m, ls(k));
    build(m, r, rs(k));
}
void add(int x, int y, int z, int k = 1)
{
    int l = sgt[k].l, r = sgt[k].r;
    if (x <= l && y >= r)
    {
        sgt[k].cover += z;
        pushup(k);
        return;
    }
    if (x < sgt[ls(k)].r)
        add(x, y, z, ls(k));
    if (y > sgt[rs(k)].l)
        add(x, y, z, rs(k));
    pushup(k);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        v[i] = b, v[n + i] = d;
        line[i] = {a, b, d, 1}, line[n + i] = {c, b, d, -1};
    }
    sort(v + 1, v + 1 + (n << 1));
    sort(line + 1, line + 1 + (n << 1));
    build(1, n << 1);
    ll ans = 0;
    for (int i = 1; i <= n << 1; i++)
    {
        ans += sgt[1].len * (line[i].x - line[i - 1].x);
        add(line[i].y1, line[i].y2, line[i].state);
    }
    cout << ans << '\n';
    return 0;
}
