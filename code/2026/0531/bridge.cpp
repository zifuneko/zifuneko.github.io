#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e5 + 10;

int n, dfn[MAX], low[MAX];
bool is_cut[MAX]; // 标记每条边是否是割边
int tar_index; // dfs 访问次序
int tar_stack[MAX]; // Tarjan 栈
int top; // 栈顶指针
vector<pair<int, int>> tar_edge[MAX]; // Tarjan 图的邻接表（存储邻接点和边的编号）
void tarjan(int u, int e_id) 
{
    dfn[u] = low[u] = ++tar_index;

    for(auto [v, id] : tar_edge[u])
        if(dfn[v] == 0) {
            tarjan(v, id), // 继续搜索
            low[u] = min(low[u], low[v]); // 回溯时用儿子的 low 维护。
            if(low[v] > dfn[u]) is_cut[id] = true; // v 无法绕回 u 或更早 -> 这条边是割边！
        }
        // v 已经访问过，且不是来的那条边（父边），走其他边（可能有重边），用祖先的 dfn 维护。
        else if(e_id != id) low[u] = min(low[u], dfn[v]); 
}
