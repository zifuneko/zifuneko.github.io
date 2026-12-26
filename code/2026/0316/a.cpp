#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e5+5;
int s[MAX], temp[MAX], n, q, ans = 0;

void dfs(int id, int atk, int def, int time)
{
	atk += s[id], def += 
	if(atk > 1)
	{
		dfs()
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