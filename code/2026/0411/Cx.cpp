#include<bits/stdc++.h>
#define int long long
using namespace std;

int n, l[30] = {0}, ans = 0;
void dfs(int i, int pos, int c)
{
	if(i > n) ans = max(ans, c);
	else
	{
		if(pos > 0 && pos - l[i] < 0) dfs(i + 1, pos - l[i], c + 1);
		else dfs(i + 1, pos - l[i], c);

		if(pos < 0 && pos + l[i] > 0) dfs(i + 1, pos + l[i], c + 1);
		else dfs(i + 1, pos + l[i], c);
	}
}

signed main()
{
	cin >> n;
	for(int i = 1; i <= n; i ++) cin >> l[i], l[i] *= 2;
	dfs(1, 1, 0);
	cout << ans << endl;
	return 0;
}
