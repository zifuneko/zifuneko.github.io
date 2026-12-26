#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 2e5+5;
priority_queue<int> maxH;
priority_queue<int, vector<int>, greater<int>> minH;
int a[MAX];
signed main() 
{
	int m, n; cin >> m >> n;
	for(int i = 1; i <= m; i ++) cin >> a[i];
	int i = 1, k = 0; 
	while(n--)
	{
		++k;
		int u; cin >> u;
		for(i; i <= u; i++)
			if(maxH.empty() || a[i] <= maxH.top()) maxH.push(a[i]);
			else minH.push(a[i]);
		if(maxH.size() > k)
			while(maxH.size() > k)
				minH.push(maxH.top()), maxH.pop();
		else
			while(maxH.size() < k)
				maxH.push(minH.top()), minH.pop();
		cout << maxH.top() << endl;
	}
	return 0;
}