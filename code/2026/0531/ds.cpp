#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e5 + 10;

int n, dfn[MAX], low[MAX];
int tar_index; // dfs 访问次序
int Vbcc_cnt; // 点双连通分量数量
int tar_stack[MAX]; // Tarjan 栈
int top; // 栈顶指针
vector<pair<int, int>> tar_edge[MAX]; // Tarjan 图的邻接表（存储邻接点和边的编号）
vector<int> ans[MAX]; // 每个点双连通分量中的所有结点的列表

void tarjan(int u, int e_id)
{
    low[u] = dfn[u] = ++tar_index;
    tar_stack[++top] = u;

    int son = 0;
    for(auto [v, id] : tar_edge[u]) {
        if(dfn[v] == 0) { // 树边：新点没有设置 dfn
            son++; 
            tarjan(v, id);
            low[u] = min(low[u], low[v]); // 回溯更新
            if(low[v] >= dfn[u]) { // 发现 u 是割点，u 和 v 以及 v 的子树构成一个点双连通分量！
                ++Vbcc_cnt; // 新点双连通分量编号
                int x;
                do {x = tar_stack[top--]; ans[Vbcc_cnt].push_back(x);} while(v != x); // 栈内保留 u，割点会属于多个点双
                ans[Vbcc_cnt].push_back(u); // 栈里是 v 所在的子树，u 是割点，属于这个点双
            }
        }
        else if(id != e_id) low[u] = min(low[u],dfn[v]);
    }
    if(e_id == 0 && son == 0) ans[++Vbcc_cnt].push_back(u); // 特殊情况：孤立点，自己是一个点双
}
