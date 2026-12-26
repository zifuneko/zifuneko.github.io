
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1005;
int n, m, r, c, l, s;
long long ans, f[MAX][MAX], g[MAX][MAX];
void add1(int x, int y, int s) {if(x<=n && y<=n) f[x][y] += s;}
void add2(int x, int y, int s) {if(x<=n && y<=n) g[x][y] += s;}

int main()
{
    freopen("xor.in", "r", stdin);
    freopen("xor.out", "w", stdout);
    cin >> n >> m;
    while(m--)
    {
        cin >> r >> c >> l >> s;
        add1(r, c, s);
        add1(r+l, c+l, -s);
        add2(r+l, c, -s);
        add2(r+l, c+l, s);
    }
    for(int i = 1; i < n+1; i++)
        for(int j = 1; j < n+1; j++)
        {
            if(i>1)f[i][j] -= f[i-2][j-1];
            f[i][j] += f[i-1][j-1] + f[i-1][j];
            g[i][j] += g[i-1][j] + g[i][j-1] - g[i-1][j-1];
            ans ^= f[i][j]+g[i][j];
        }
    cout << ans;
    return 0;
}
