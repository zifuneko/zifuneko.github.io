#include<bits/stdc++.h>
using namespace std;
#define int long long

int n, val[(int)2e5+5];
int work()
{
	priority_queue<int, vector<int>, greater<int>> sk;
	int hp = 0, ans = 0;
	for(int i=1; i<=n; i++)
	{
		if(val[i] >= 0) hp += val[i], ans++;
		else if(hp + val[i] >= 0) hp += val[i], ans++, sk.push(val[i]);
		else if(!sk.empty() && sk.top() < val[i]) hp -= sk.top(), sk.pop(), hp += val[i], sk.push(val[i]);
	}

	return ans;
}

signed main()
{
	cin >> n; for(int i=1; i<=n; i++) cin >> val[i];
	cout << work();
	return 0;
}