#include<bits/stdc++.h>
using namespace std;
#define int long long

int n, m, val[(int)1e6+5];
void work()
{
	priority_queue<int, vector<int>, less<int>> sk, tmp;
	int sum = 0;
	for(int i=1; i<=n; i++)
		if(sum + val[i] <= m) sum += val[i], sk.push(val[i]), cout << i - sk.size() << ' ';
		else
		{
			while(sum + val[i] > m) sum -= sk.top(), tmp.push(sk.top()), sk.pop();
			cout << i - sk.size() - 1 << ' ';
			while(tmp.empty() == false) sum += tmp.top(), sk.push(tmp.top()), tmp.pop();
			if(sk.top() > val[i]) sum -= sk.top() - val[i], sk.pop(), sk.push(val[i]);
		}
}

signed main()
{
	cin >> n >> m; for(int i=1; i<=n; i++) cin >> val[i];
	work();
	return 0;
}