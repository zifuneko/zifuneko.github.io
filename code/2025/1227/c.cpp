#include<bits/stdc++.h>
using namespace std;
#define int long long

int n, val[(int)2e5+5];
void work()
{
	priority_queue<int, vector<int>, less<int>> sk, tmp;
	int sum = 0;
	for(int i=1; i<=n; i++)
		if(sum + val[i] <= m) sum += val[i],
}

signed main()
{
	cin >> n; for(int i=1; i<=n; i++) cin >> val[i];
	cout << work();
	return 0;
}