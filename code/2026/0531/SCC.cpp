int n, dfn[MAX], low[MAX];
int tar_index; // dfs 访问次序
int scc_cnt; // 强连通分量数量
int scc_color[MAX]; // 每个点所属的强连通分量编号
int scc_num[MAX]; // 每个强连通分量的结点数量
int tar_stack[MAX]; // Tarjan 栈
int top; // 栈顶指针
vector<int> tar_edge[MAX]; // Tarjan 图的邻接表

void tarjan(int u) // tarjan 主体
{
    low[u] = dfn[u] = ++tar_index; // 设置其 dfn 与 low
    tar_stack[++top] = u; // 入栈

    for(auto v : tar_edge[u])
        if(dfn[v] == 0) // 树边：新点没有设置 dfn
            tarjan(v), // 继续搜索
            low[u] = min(low[u], low[v]); // 回溯时用儿子的 low 维护。
        else if(scc_color[v] == 0) // 非树边没标记：统一的操作方法。返祖边/前向边：祖先或子孙的 dfn 维护；横叉边：如果没有强连通分量或者没有被标记，用该点的 dfn 维护。
            low[u] = min(low[u], dfn[v]); // 用祖先或子孙的 dfn 维护。

    if(dfn[u] == low[u]) { // 找到一个强连通分量的顶点。
        ++scc_cnt; // 新强连通分量编号
        int x;
        do {
            x = tar_stack[top--]; // 弹出的点。
            scc_color[x] = scc_cnt; // 编号
        } while(u != x); // 如果弹出的点不等于 u，继续。
    }
}