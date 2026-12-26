#include <bits/stdc++.h>
using namespace std;

const int MAX = 1005;
int f[MAX][MAX];
int main()
{
    int n, m;
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        f[a][b] += 1;
        f[a][d + 1] -= 1;
        f[c + 1][b] -= 1;
        f[c + 1][d + 1] += 1;
    }
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            f[i][j] += f[i - 1][j];
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            f[i][j] += f[i][j - 1];
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            cout << f[i][j] << " \n"[j == n];
    
    return 0;
}