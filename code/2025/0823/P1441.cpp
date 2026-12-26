
#include<bits/stdc++.h>
using namespace std;

int a[25], f[25][15];
bool vis[2005];

int n, m;
int dfs(int num, int yu, int wgh)
{
    if(num > n) return 0;
    if(yu == 0 && vis[wgh] == 0) {vis[wgh] = 1; return 1;}
    else return 0;
    if(n-num+1 < yu) return 0;
    if(f[num][yu]) return f[num][yu];

    for(int i=num; i<=n; i++)
        f[num][yu] += dfs(i+1, yu-1, wgh+a[i]);
    return f[num][yu];
}

int main()
{
    cin >> n >> m;
    for(int i=1; i<=n; i++) cin >> a[i];
    cout << dfs(1, m, 0);

    return 0;
}
