#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e6+5;
const int LOGMAX = 25;
int st[MAX][LOGMAX];

int main()
{
    // freopen("a.in", "r", stdin);

    cin.tie(nullptr)->sync_with_stdio(false);
    int n, m;
    cin >> n >> m;
    for(int i=1; i<=n; i++) cin >> st[i][0];
    // 递推构建ST表:
    for(int j=1; (1<<j) <= n; j++)
        for(int i=1; i+(1<<j)-1 <= n; i++)
            st[i][j] = __gcd(st[i][j-1], st[i+(1<<(j-1))][j-1]);

    for(int i=1; i<=m; i++)
    {
        int l, r; cin >> l >> r;
        int s = log2(r - l + 1);
        cout << __gcd(st[l][s] ,st[r-(1<<s)+1][s]) << endl;
    }
    return 0;
}