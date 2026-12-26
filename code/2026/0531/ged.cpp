#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e5 + 10;

int n, dfn[MAX], low[MAX];
int cut_num; // 割点数量
bool is_cut[MAX]; // 标记每个点是否是割点
int tar_index; // dfs 访问次序
int tar_stack[MAX]; // Tarjan 栈
int top; // 栈顶指针
vector<int> tar_edge[MAX]; // Tarjan 图的邻接表

void tarjan(int u, int root) 
{
    dfn[u] = low[u] = ++tar_index; // 设置其 dfn 与 low

    int son = 0; // 以 u 为根的 DFS 树的儿子数量
    for(int v : tar_edge[u]) // 遍历 u 的每一个邻接点 v
        if(dfn[v] == 0) { // 树边：新点没有设置 dfn
            son++, // 以 u 为根的 DFS 树的儿子数量增加
            tarjan(v, root), // 继续搜索
            low[u] = min(low[u], low[v]); // 回溯时用儿子的 low 维护。
            if(low[v] >= dfn[u] && u != root) // 儿子 v 怎么都跑不出 u 的子树，必须依靠 u 才能连外面 -> u 是割点！
                cut_num += 1 - is_cut[u], is_cut[u] = true; // 多个儿子，去重：如果 u 之前不是割点，cut_num 增加 1，并标记 u 是割点。
        }
        else low[u] = min(low[u], dfn[v]); // 不会有前向边或横叉边，因为是无向图，只有返祖边！用祖先的 dfn 维护。
    // 根节点特殊：如果根节点有两个或以上的儿子，那么它也是割点。
    if(son >= 2 && u == root) cut_num += 1 - is_cut[u],is_cut[u] = true;
}
// 入口函数，遍历每一个点，如果没有设置 dfn，就以它为根进行 tarjan。
void target() { for(int i = 1; i <= n; i++) if(!dfn[i]) tarjan(i, i); }