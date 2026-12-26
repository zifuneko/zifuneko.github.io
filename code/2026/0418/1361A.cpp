#include<bits/stdc++.h>
using namespace std;

const int MAX = 5e5 + 5;
vector<int> e[MAX];
int t[MAX], x[MAX], q[MAX];
int main()
{
	int n, m;
	cin >> n >> m;
	while(m--)
	{
		int a, b;
		cin >> a >> b;
		e[a].push_back(b);
		e[b].push_back(a);
	}
	for(int i = 1; i <= n; i++)
		cin >> t[i];
	for(int i = 1; i <= n; i++)
	{
		int flag = 0;
		for(auto v : e[i])
			if(t[i] == t[v]) { flag = 1; break; }
		if(flag) cout << -1, exit(0);
	}
	for(int i = 1; i <= n; i++) x[t[i]]++;
	for(int i = 1; i <= n; i++) q[i] = q[i - 1] + x[i];
	for(int i = 1; i <= n; i++)
		cout << n - q[t[i]]-- + 1 << ' ';

	return 0;
}