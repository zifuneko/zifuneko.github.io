#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e5 + 10;

int n, dfn[MAX], low[MAX];
int tar_index; // dfs 访问次序
int scc_cnt; // 强连通分量数量
int scc_color[MAX]; // 每个点所属的强连通分量编号
int scc_num[MAX]; // 每个强连通分量的结点数量
int tar_stack[MAX]; // Tarjan 栈
int top; // 栈顶指针
vector<int> tar_edge[MAX]; // Tarjan 图的邻接表

void tarjan(int u)
{
    low[u] = dfn[u] = ++tar_index; // 设置其 dfn 与 low
    tar_stack[++top] = u; // 入栈

    for(auto v : tar_edge[u])
        if(dfn[v] == 0) // 树边：新点没有设置 dfn
            tarjan(v), // 继续搜索
            low[u] = min(low[u], low[v]); // 回溯时用儿子的 low 维护。
        else if(scc_color[v] == 0) // 返祖边：祖先的 dfn 没有被标记。如果是前向边或横叉边，已经有强连通分量或者没有被标记。
            low[u] = min(low[u], dfn[v]); // 用祖先的 dfn 维护。
        //非树边没标记：统一的操作方法。

    if(dfn[u] == low[u]) { // 找到一个强连通分量的顶点。
        ++scc_cnt; // 新强连通分量编号
        int x;
        do {
            x = tar_stack[top--]; // 弹出的点。
            scc_color[x] = scc_cnt; // 编号
        } while(u != x); // 如果弹出的点不等于 u，继续。
    }
}

int m; // 边数
int x[MAX]; // 边的起点（输入时记录）
int y[MAX]; // 边的终点（输入时记录）
int scc_in[MAX]; // 每个强连通分量的入度
int scc_out[MAX]; // 每个强连通分量的出度
vector<int> edge[MAX]; // 缩点后的图的邻接表
void tar_get()
{
    // tarjan 主体（可能不连通），给每个点染色，找到所有强连通分量
    for(int i = 1; i <= n; ++i) if(scc_color[i] == 0) tarjan(i);
    // 统计每一个强连通分量的结点数量。
    for(int i = 1; i <= n; ++i) scc_num[scc_color[i]]++;
    // 统计每一个强连通分量的入度和出度
    for(int i = 1; i <= m; ++i) // 遍历每一条边
        if(scc_color[x[i]] != scc_color[y[i]]) // 当边的两点不在同一个强连通分量时会增加入度和出度。
            scc_in[scc_color[y[i]]]++, scc_out[scc_color[x[i]]]++;
    // 缩点重新构图
    for(int i = 1; i <= m; ++i)
        if(scc_color[x[i]] != scc_color[y[i]])
            edge[scc_color[x[i]]].push_back(scc_color[y[i]]); // 可能会有重边，可以用 set 去重，但会增加一个 log。
}


void tar_clear()
{
    tar_index = scc_cnt = 0; // 访问次序和强连通分量数量清零
    for(int i = 1; i <= n; ++i) {
        scc_color[i] = scc_num[i] = low[i] = dfn[i] = 0; // 每个点的强连通分量编号、强连通分量内结点数量、low 和 dfn 清零
        tar_edge[i].clear(); // Tarjan 图的邻接表清空
        edge[i].clear(); // 缩点后的图的邻接表清空
    }
}

