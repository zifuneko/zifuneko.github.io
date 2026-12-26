#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e5+5;
int s[MAX], temp[MAX], n, q, ans = 0;

void dfs(int id, int att0, int att1, int time)
{
	if(ans) return;
	if(temp[++id]) att1++; else att0++;
	if(temp[++id]) att1++; else att0++;
	if(id >= n) ans = 1;
	if(!(att0 && att1)) return;
	att0--, att1--;
	dfs(id, att0, att1, max(time - 1, 0));
	if(time == 0)
		for(int i = id + 1; i <= n; i++)
		{
			temp[i] = !temp[i];
			dfs(id, att0, att1, 2);
			temp[i] = !temp[i];
		}
}

void solve()
{
	cin >> n >> q;
	for(int i = 1; i <= n; i++)
	{
		char a; cin >> a;
		s[i] = a - '0';
	}
	
	
	while(q--)
	{
		int x; cin >> x;
		s[x] = !s[x];
	}


	for(int i = 1; i <= n; i++) s[i] = 0;
}

int main()
{
	int c, t;
	cin >> c >> t;
	while(t--) solve();
	return 0;
}