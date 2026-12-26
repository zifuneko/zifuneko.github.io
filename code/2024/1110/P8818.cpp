
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5+5;
int n, m, q;
int st1[MAX][30], st2[MAX][30];
int a[MAX], b[MAX];

void inita()
{
    for(int i=1; i<=n; i++) st1[i][0] = a[i];
    for(int j=1; (1<<j) <= n; j++)
        for(int i=1; i+(1<<j)-1<=n; i++)
            st1[i][j] = max(st1[i][j-1], st1[i+(1<<(j-1))][j-1]);
    return;
}

void initb()
{
    for(int i=1; i<=m; i++) st2[i][0] = b[i];
    for(int j=1; (1<<j) <= m; j++)
        for(int i=1; i+(1<<j)-1<=m; i++)
            st2[i][j] = min(st2[i][j-1], st2[i+(1<<(j-1))][j-1]);
    return;
}

int ask1(int l, int r)
{
    int x = log2(r-l+1);
    return max(st1[l][x] ,st1[r-(1<<x)+1][x]);
}

int ask2(int l, int r)
{
    int x = log2(r-l+1);
    return min(st2[l][x] ,st2[r-(1<<x)+1][x]);
}

void solve()
{
    int l1, l2, r1, r2;
    cin >> l1 >> r1 >> l2 >> r2;
    cout << ask1(l1, r1) * ask2(l2, r2) << endl;
    return;
}

signed main()
{
    //freopen("P8818.in", "r", stdin);
    cin >> n >> m >> q;
    for(int i=1; i<=n; i++) cin >> a[i];
    for(int i=1; i<=m; i++) cin >> b[i];
    inita(); initb();
    while (q--) solve();
    return 0;
}
