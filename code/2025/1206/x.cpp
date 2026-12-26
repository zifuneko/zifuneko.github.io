#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 2e6+5;
int n, m, dfn[MAX], low[MAX]; // low: 能到达的最小dfn序
int vbcc_cnt, tar_index, bcc_id[MAX], tar_stack1[MAX], tar_stack2[MAX], top1, top2;
struct Node {int v, id;};
vector<Node> edge[MAX];
vector<int> bcc_node[MAX];
set<int> bcc_edge[MAX], ans;

void tarjan(int u, int e_id)
{
    low[u] = dfn[u] = ++tar_index;
    tar_stack1[++top1] = u;

    int son = 0;
    for(auto [v,id] : edge[u]) {
        if(dfn[v] == 0) 
        {
            son++;
            tar_stack2[++top2] = id;
            tarjan(v, id);
            low[u] = min(low[u], low[v]);
            if(low[v] >= dfn[u])  
            {
                ++vbcc_cnt;
                int x;
                do {x = tar_stack1[top1--]; bcc_node[vbcc_cnt].push_back(x);} while(v != x);
                bcc_node[vbcc_cnt].push_back(u);
                do {x = tar_stack2[top2--]; bcc_edge[vbcc_cnt].insert(x);} while(id != x);
            }
        }
        else if(id != e_id) 
        {
        	if(dfn[v] < dfn[u]) tar_stack2[++top2] = id;
        	low[u] = min(low[u], dfn[v]);
        }
    }
    if(e_id == 0 && son == 0) bcc_node[++vbcc_cnt].push_back(u);
}

// tarjan 主体
void target() 
{ 
	for(int i=1; i<=n; i++) if(!dfn[i]) tarjan(i, 0); 
	for(int i=1; i<=vbcc_cnt; i++)
		if(bcc_node[i].size() == bcc_edge[i].size())
			for(auto x : bcc_edge[i]) ans.insert(x);
}

signed main()
{
	cin >> n >> m;
	for(int i=1; i<=m; i++)
	{
		int u, v; cin >> u >> v;
		edge[u].push_back({v, i});
		edge[v].push_back({u, i});
	}
	target();
	cout << ans.size() <<endl;
	for(auto x : ans) cout << x << ' ';

	return 0;
}
