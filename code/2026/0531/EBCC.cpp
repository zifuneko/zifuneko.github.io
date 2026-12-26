#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e5 + 10;

int n, dfn[MAX], low[MAX];
int tar_index; // dfs 访问次序
int Ebcc_cnt; // 边双连通分量数量
int bcc_color[MAX]; // 每个点所属的边双连通分量编号
int tar_stack[MAX]; // Tarjan 栈
int top; // 栈顶指针
vector<pair<int, int>> tar_edge[MAX]; // Tarjan 图的邻接表
void tarjan(int u, int e_id) 
{
    dfn[u] = low[u] = ++tar_index;
    tar_stack[++top] = u;

    for(auto [v, id] : tar_edge[u]) {
        if(dfn[v] == 0) tarjan(v,id),low[u] = min(low[u],low[v]);
        else if(id != e_id) low[u] = min(low[u],dfn[v]); // 非回边
    }

    if(dfn[u] == low[u]) {
        ++Ebcc_cnt; // 新边双连通分量编号
        int x;
        do {x = tar_stack[top--]; bcc_color[x] = Ebcc_cnt;} while(u != x);
    }
}
