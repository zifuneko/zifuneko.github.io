#include<bits/stdc++.h>
using namespace std;

const int MAX = 105;
queue<int> q;
vector<int> g[MAX], ans;
int rd[MAX], n;

void kahn()
{
	for(int i=1; i<=n; i++)
		if(rd[i] == 0) q.push(i);
	while(!q.empty())
	{
		int t = q.front(); q.pop();
		ans.push_back(t);
		for(auto v : g[t])
		{
			rd[v]--;
			if(rd[v] == 0) q.push(v);
		}
	}
	if(ans.size() != n) cout << "有环" << endl;
	else for(auto v : ans) cout << v << ' ';
}

int main()
{
	cin >> n;
	for(int i=1; i<=n; i++)
	{
		int a; cin >> a;
		while(a) {g[i].push_back(a), rd[a]++; cin >> a;}
	}
	kahn();
	return 0;
}