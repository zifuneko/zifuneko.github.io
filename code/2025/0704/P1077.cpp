#include<bits/stdc++.h>
using namespace std;
const int MOD = 1000007;

int a[105], j[105][105];
int n, m;

int dfs(int x, int total)
{

    if(x > n+1 || total > m) return 0;
//    cout << "*" << total << ' ' << x << ' ' << m << endl;
    if(j[x][total]) return j[x][total];
	if(total == m) {j[x][total] = 1; return j[x][total];}

	for(int i=0; i<=a[x]; i++)
		{j[x][total] += dfs(x+1, total+i); j[x][total] %= MOD;}
//    cout << x << ' ' << j[x] << endl;
    return j[x][total];
}

int main()
{
	cin >> n >> m;
	for(int i=1; i<=n; i++) cin >> a[i];

	cout << dfs(1, 0) << endl;
	return 0;
}
