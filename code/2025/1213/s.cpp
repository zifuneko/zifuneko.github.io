#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 505;
bool vis[MAX]; 
int res[MAX], n, m, e;
vector<int> edge[MAX];

// 增廣路尋找算法 O(n + m)
// `res[v] == 0` 沒有伴，直接組隊
// `match(res[v]) == true` 有伴，並之前的老慫也可以找到新的伴
bool match(int u)
{
	// 走過
	if (vis[u] == true) return false; vis[u] = true;
	for(auto v : edge[u])
		if(res[v] == 0 || match(res[v]) == true)
			{res[v] = u; return true;} // 左u又v，v 為當前匹配的點
	return false;
}

// 匈牙利核心算法 O(min(n, m)*(n + m))
int hungarian()
{
	int cnt = 0; // 最大匹配
	for(int i=1; i<=n; i++) // 一個集合中的點，找到增廣路修改匹配
		memset(vis, 0, sizeof(vis)), cnt += match(i);
	return cnt;
}

signed main()
{
	cin >> n >> m >> e;
	for(int i=1; i<=e; i++)
	{
		int u, v; cin >> u >> v;
		edge[u].push_back(v);
	}
	cout << hungarian();
	return 0;
}