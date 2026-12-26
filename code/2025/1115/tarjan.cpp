#include<bits/stdc++.h>
using namespace std;
#define N 1000010
#define int long long
int n, dfn[N], low[N], tar_index;
int scc_cnt, scc_color[N], scc_num[N], scc_val[N], tar_stack[N], top;
int val[N], dp[N];
vector<int> tar_edge[N], edge[N];

void tarjan(int u)
{
	low[u] = dfn[u] = ++tar_index; // dfn序编号
	tar_stack[++top] = u;

	for(auto v : edge[u])
		if(dfn[v] == 0) tarjan(v), low[u] = min(low[u], low[v]); // 树边
		else if(scc_color[v] == 0) low[u] = min(low[u], dfn[v]); // 返祖边或未标记边

	if(dfn[u] == low[u]) // 找至高点
	{
		++scc_cnt; 
		int x;
		do {x = tar_stack[top--]; scc_color[x] = scc_cnt; scc_val[scc_cnt] += val[x];} while(u != x);
	}

}

int m, scc_in[N], scc_out[N];
void tar_get()
{
    for(int i = 1; i <= n; ++i)
        if(scc_color[i] == 0) tarjan(i);
}

void get_graph()
{
	for(int i = 1; i <= n; ++i) scc_num[scc_color[i]]++;
    //统计每一个强连通分量的结点数量

    for(int u = 1; u <= n; ++u) 
    	for(auto v : edge[u])
	        if(scc_color[u] != scc_color[v])
	        	tar_edge[scc_color[u]].push_back(scc_color[v]),
	            scc_in[scc_color[v]]++, scc_out[scc_color[u]]++;
    //统计每一个强连通分量的入度和出度
    //缩点重新构图
}

// 状态：dp[i] 表示所有到 i 终止的路径中，最大点权和
// 转移：dp[u] + val[v] --max-> dp[v]
// 初始：dp[i] = val[i]
void kahn()
{
	queue<int> sk;
	for(int i=1; i<=scc_cnt; i++)
	{
		dp[i] = scc_val[i];
		if(scc_in[i] == 0) sk.push(i);
	}
	while(!sk.empty())
	{
		int u = sk.front();
		sk.pop();

		for(auto v : tar_edge[u])
		{
			dp[v] = max(dp[v], dp[u] + scc_val[v]);
			if(--scc_in[v] == 0) sk.push(v);
		}
	}
}


void tar_clear()
{
    tar_index = scc_cnt = 0;
    for(int i = 1; i <= n; ++i) {
        scc_color[i] = scc_num[i] = low[i] = dfn[i] = 0;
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
	tar_get();
	get_graph();
	kahn();
	int ans=0; for(int i=1; i<=scc_cnt; i++) ans = max(ans, dp[i]);
	cout << ans;
	return 0;
}