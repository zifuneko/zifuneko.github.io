#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n, q, l, r, x, op, len, val[N], pos[N], sum[N], add[N];
int back(int x) { return min(n, pos[x] * len); }    // 计算 x 所在块的右边界
int front(int x) { return (pos[x] - 1) * len + 1; } // 计算 x 所在块的左边界
void change(int x, int k)
{
    val[x] += k;
    sum[pos[x]] += k;
} // 将第 x 项加上 k
void update(int x)
{
    for (int i = front(x); i <= back(x); ++i)
        change(i, add[pos[x]]); // 暴力修改块中每一项 O(sqrt(n))
    add[pos[x]] = 0;            // 重置 add[]
} // 块更新：将 add[] 更新到块中。
void modify(int l, int r, int x)
{
    if (pos[l] == pos[r])
    {
        for (int i = l; i <= r; ++i)
            change(i, x);
    } // 如果是在一个块中，那么暴力修改查询区间 O(sqrt(n))
    else
    {
        for (int i = l; i <= back(l); ++i)
            change(i, x); // 修改左边散块
        for (int i = pos[l] + 1; i <= pos[r] - 1; ++i)
            add[i] += x; // 块处理
        for (int i = front(r); i <= r; ++i)
            change(i, x); // 修改右边散块
    } // 如果不在一个块中，那么分成三段：左边界所在段、中间完成块所在的段、右边界所在的段 O(sqrt(n))
} // 修改
int query(int l, int r)
{
    int ans = 0;
    if (pos[l] == pos[r])
    {
        update(l);
        for (int i = l; i <= r; ++i)
            ans += val[i];
    } // 如果是在一个块中，那么更新块后，暴力计算查询区间 O(sqrt(n))
    else
    {
        update(l);
        update(r);
        for (int i = l; i <= back(l); ++i)
            ans += val[i]; // 查询左边散块
        for (int i = pos[l] + 1; i <= pos[r] - 1; ++i)
            ans += sum[i] + add[i] * len; ////查询中间整块
        for (int i = front(r); i <= r; ++i)
            ans += val[i]; // 查询右边散块
    } // 如果不在一个块中，那么分成三段：左边界所在段、中间完成块所在的段、右边界所在的段 O(sqrt(n))
    return ans;
} // 查询
void init()
{
    len = sqrt(n); // 块的长度为 sqrt(n)
    for (int i = 1; i <= n; ++i)
        pos[i] = (i - 1) / len + 1;
    // pos[] 记录每一个下标所在的块编号
    for (int i = 1; i <= n; ++i)
        sum[pos[i]] += val[i];
    // sum[] 记录块中元素和
} // 初始化
signed main()
{
    ios::sync_with_stdio(false);

    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> val[i];

    init();

    while (q--)
    {
        cin >> op;
        if (op == 1)
            cin >> l >> r >> x, modify(l, r, x);
        else
            cin >> l >> r, cout << query(l, r) << endl;
    }

    return 0;
}
