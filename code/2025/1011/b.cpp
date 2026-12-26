#include<bits/stdc++.h>
using namespace std;

int st[(int)1e5][20];
int main()
{
    freopen("a.in", "r", stdin);
    cin.tie(nullptr)->sync_with_stdio(0);
    int m, n;
    cin >> m >> n;
    memset(st, 0x3f3f3f3f, sizeof(st));
    for(int i=1; i<=m; i++) cin >> st[i][0];

    for(int j=1; (1<<j) <= m; j++)
        for(int i=1; i+(1<<j)-1 <= m; i++)
            st[i][j] = min(st[i][j-1], st[i+(1<<(j-1))][j-1]);
    
    for(int i=1; i<=n; i++)
    {
        int l, r; cin >> l >> r;
        int s = log2(r-l+1);
        cout << min(st[l][s], st[r-(1<<s)+1][s]) << ' ';
    }
    
    return 0;
}