
#include<bits/stdc++.h>
using namespace std;

long long n, q, a[1005][1005], qi[1005][1005];
// O(nq + n^2)
void solve()
{
    long long r, c, l, s;
    cin >> r >> c >> l >> s;
    for(int i=r, j=0; i<=min(r+l-1, n); i++, j++)
    {
        a[i][c] += s;
        a[i][min(c+j+1, n+1)] -= s;
    }
}

void out()
{
    for(int i=1; i<=n; i++) {
        for(int j=1; j<=n; j++) cout << qi[i][j] << ' ';
        cout << endl;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    freopen("xor.in", "r", stdin);
    freopen("xor.out", "w", stdout);
    cin >> n >> q;
    while(q--) solve();

    long long ans=a[1][1];
    qi[1][1] = a[1][1];
    for(int i=1; i<=n+1; i++)
        for(int j=1; j<=n+1; j++)
        {
            if(i == 1 && j == 1) continue;
            qi[i][j] = qi[i][j-1] + a[i][j];
            if(i != n+1 && j != n+1) ans ^= qi[i][j];
        }
//    out();
    cout << ans;

    return 0;
}
