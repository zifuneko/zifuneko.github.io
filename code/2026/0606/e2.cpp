#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 300000 + 5;

int N, Q;
int row[MAX], col[MAX];
int rowbit[MAX], colbit[MAX];
int LIM;

int lowbit(int x) { return x & -x; }

void add(int *t, int x, int k)
{
    while(x <= LIM)
    {
        t[x] += k;
        x += lowbit(x);
    }
}

int sum(int *t, int x)
{
    int ans = 0;
    while(x)
    {
        ans += t[x];
        x -= lowbit(x);
    }
    return ans;
}

signed main()
{
    cin >> N >> Q;

    LIM = Q + 2;

    // 时间0映射到下标1
    add(rowbit, 1, N);
    add(colbit, 1, N);

    fill(row, row + N + 1, 0);
    fill(col, col + N + 1, 0);

    long long ans = 0;

    for(int tim = 1; tim <= Q; tim++)
    {
        int op, rc;
        cin >> op >> rc;

        if(op == 1)
        {
            int old = row[rc];

            // 贡献变化：
            // # { col < tim } - # { col < old }
            ans += sum(colbit, tim) - sum(colbit, old);

            add(rowbit, old + 1, -1);
            add(rowbit, tim + 1, 1);

            row[rc] = tim;
        }
        else
        {
            int old = col[rc];

            // 减去 old < row <= tim 的行数
            ans -= sum(rowbit, tim + 1)
                 - sum(rowbit, old + 1);

            add(colbit, old + 1, -1);
            add(colbit, tim + 1, 1);

            col[rc] = tim;
        }

        cout << ans << '\n';
    }

    return 0;
}