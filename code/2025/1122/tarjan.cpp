#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e6+5;
int n, m, val[MAX], dfn[MAX], low[MAX]; // low: 能到达的最小dfn序
int scc_cnt, tar_index, scc_id[MAX], scc_val[MAX], scc_num[MAX], tar_stack[MAX], top;
vector<int> tar_edge[MAX], edge[MAX];

void tarjan(int u)
{
	low[u] = dfn[u] = ++tar_index;
	tar_stack[++top] = u; // 入栈

	for(auto v : edge[u])
		//树边：新点没有设置 dfn
		if(dfn[v] == 0) tarjan(v), low[u] = min(low[u], low[v]);
		// 非树边没标记：统一的操作方法
		else if(scc_id[v] == 0) low[u] = min(low[u], low[v]);

    /*
    本质上就是在 DFS 中维护 low 值：
     - 树边：继续搜索，然后用儿子的 low 维护。 
     - 返祖边：用祖先的 dfn 维护。
     - 前向边：用子孙的 dfn 维护。
     - 横叉边：如果没有被标记，用该点的 dfn 维护。
    */

	if(dfn[u] == low[u]) // 找到一个强连通分量的顶点。
	{
		++scc_cnt; // 强连通分量编号
		int x; do
		{
			x = tar_stack[top--]; // 弹出的点
			scc_id[x] = scc_cnt; // 编号
			scc_val[scc_cnt] += val[x];
		}
		while(u != x); // 如果弹出的点不是 u 就继续
	}
}

// tarjan 主体
void target()
{
	for(int i=1; i<=n; i++)
		if(scc_id[i] == 0) tarjan(i);
}

int rd[MAX], cd[MAX];
void get_graph()
{
	// 统计每一个强连通分量的结点数量。
	for(int i=1; i<=n; i++) scc_num[scc_id[i]]++;
	//统计每一个强连通分量的入度和出度并重新构图
	for(int u=1; u<=n; u++)
		for(auto v : edge[u])
			if(scc_id[u] != scc_id[v])
				tar_edge[scc_id[u]].push_back(scc_id[v]),
				rd[scc_id[v]] ++, cd[scc_id[u]] ++;
}

// 状态：dp[i] 表示所有到 i 终止的路径中，最大点权和
// 转移：dp[u] + val[v] --max-> dp[v]
// 初始：dp[i] = val[i]
int dp[MAX];
void kahn()
{
	queue<int> sk;
	for(int i=1; i<=scc_cnt; i++)
	{
		dp[i] = scc_val[i];
		if(rd[i] == 0) sk.push(i);
	}
	while(!sk.empty())
	{
		int u = sk.front();
		sk.pop();

		for(auto v : tar_edge[u])
		{
			dp[v] = max(dp[v], dp[u] + scc_val[v]);
			if(--rd[v] == 0) sk.push(v);
		}
	}
}

void tar_clear()
{
    tar_index = scc_cnt = 0;
    for(int i=1; i<=n; ++i) 
    {
        scc_id[i] = scc_num[i] = low[i] = dfn[i] = 0;
        tar_edge[i].clear();
    }
}

signed main()
{
	cin >> n >> m;
	for(int i=1; i<=n; i++) cin >> val[i];
	for(int i=1; i<=m; i++)
	{
		int u, v; cin >> u >> v;
		edge[u].push_back(v);
	}
	target();
	get_graph();
	kahn();
	int ans=0; for(int i=1; i<=scc_cnt; i++) ans = max(ans, dp[i]);
	cout << ans;
	return 0;
}