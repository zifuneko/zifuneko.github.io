#include<bits/stdc++.h>
using namespace std;
#define int long long

int n;
struct pwp { int t, w; } job[(int)2e5+5];

int work()
{
	priority_queue<int, vector<int>, greater<int>> sk;
	sort(job+1, job+n+1, [](pwp a, pwp b) {return a.t < b.t;});

	int sum = 0;
	for(int i=1; i<=n; i++)
		if(sk.size() < job[i].t) sum += job[i].w, sk.push(job[i].w);
		else if(sk.top() < job[i].w) sum += job[i].w - sk.top(), sk.pop(), sk.push(job[i].w);
	return sum;
}

signed main()
{
	cin >> n; 
	for(int i=1; i<=n; i++) cin >> job[i].t;
	for(int i=1; i<=n; i++) cin >> job[i].w;
	cout << work();
	return 0;
}