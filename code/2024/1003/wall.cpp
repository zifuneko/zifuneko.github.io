
#include<bits/stdc++.h>
using namespace std;

int a[105][105];
int rq[105][105];
int cq[105][105];
void solve()
{
    int n, m;
    cin >> n >> m;
    for(int i=1; i<=n; i++)
        for(int j=1; j<=m; j++)
        {
            char c;
            cin >> c;
            if(c == 'X') a[i][j] = 1;
            else a[i][j] = 0;
            rq[i][j] = rq[i][j-1] + a[i][j];
            cq[i][j] = cq[i-1][j] + a[i][j];
        }


    int ans=0;
    for(int i=1; i<=min(n,m); i++) // shortest long, used to choose how big is the wall.
        for(int j=1; j<=n-i+1; j++) // row, j= 1 to (n-i)
            for(int k=1; k<=m-i+1; k++) // col, k= 1 to (m-i)
            {
                /*
                    rq[j+i] - rq[j+1-1]
                    cq[k+i-1] - cq[k-1]
                    rq[j+i-1] - rq[j-1]
                    cq[k+i] - cq[k-1-1]
                */

//                cout << (rq[k][j+i-1] - rq[k][j-1]) << ' ' << (cq[j][k+i-1] - cq[j][k-1])  << ' ' << (rq[k+i-1][j+i-1] - rq[k+i-1][j-1]) << ' ' << (cq[j+i-1][k+i-1] - cq[j+i-1][k-1])  << endl;
                int temp = (rq[k][j+i-1] - rq[k][j-1]) + (cq[j][k+i-1] - cq[j][k-1]) + (rq[k+i-1][j+i-1] - rq[k+i-1][j-1]) + (cq[j+i-1][k+i-1] - cq[j+i-1][k-1]) - a[j][k] - a[j][k+i-1] - a[j+i-1][k] -a[j+i-1][k+i-1];
                ans = max(ans, temp);
            }
    cout << ans << endl;

    memset(a, 0, sizeof(a));
    memset(rq, 0, sizeof(rq));
    memset(cq, 0, sizeof(cq));
}

int main()
{
    freopen("wall3.in", "r", stdin);
    //freopen("wall.out", "w", stdout);
    int t;
    cin >> t;
    while(t--) solve();
}
