
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
int d[MAX];
vector<int> ans1, ans2;
int main()
{
	int n, m;
	cin >> n >> m;
	for(int i = 1; i <= m; i++)
	{
		int u, v;
		cin >> u >> v;
		d[u]++, d[v]++;
	}
	int pre = 0, k = 0;
	for(int i = 1; i <= n; i++)
	{
		if(d[i] % 2 == 1)
		{
			if(pre)
			{
				k++;
				ans1.push_back(pre);
				ans2.push_back(i);
				pre = 0;
			}
			else pre = i;
		}
	}
	cout << k << endl;
	for(int i = 0; i < ans1.size(); i++)
		cout << ans1[i] << ' ' << ans2[i] << endl; 
	
	return 0;
}