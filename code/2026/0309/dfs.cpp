#include<bits/stdc++.h>
using namespace std;

int dp[205][10];
int n, k, ans = 0; 

void dfs(int id, int ks)
{
	if(id == n && ks == 0) { ans ++; return; }
	if(ks == 0) return;
	for(int i = id + 1; i <= n; i++)
		dfs(i, ks - 1);
}


int main()
{
	cin >> n >> k;
	dfs(0, k);
	cout << ans;
	return 0;
}