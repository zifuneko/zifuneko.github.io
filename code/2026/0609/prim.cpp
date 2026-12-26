#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e5+5;   // 最大节点数
const int INF = 0x3f3f3f3f; // 无穷大，代表初始距离

// 边的结构体：v 是相连的点，w 是边权
struct Edge{
    int v, w;
    // 重载大于号，让优先队列变成 小根堆（权值小的优先）
    bool operator>(const Edge& a) const {return w > a.w;}
};

// 小根堆：每次取出 当前权值最小的边
priority_queue<Edge, vector<Edge>, greater<Edge>> q;

// 邻接表存图：e[u] 存 u 点连出去的所有边 {v, w}
vector<Edge> e[MAX];

int n, m;             // n 点数，m 边数
int vis[MAX];         // 标记点是否已经加入 MST
int dis[MAX];         // dis[x]：x 点到 MST 集合的最小距离
int cnt = 0;          // 已经加入 MST 的点数量
long long ans = 0;    // MST 总权值和（一定要开 long long）

// 堆优化 Prim 算法求最小生成树
void prim()
{
    // 初始化所有点到 MST 的距离为无穷大
    memset(dis, 0x3f, sizeof(dis));

    // 从 1 号点开始建 MST，自己到自己距离为 0
    dis[1] = 0;
    q.push({1, 0}); // 把起点加入堆

    // 堆不为空就继续扩展 MST
    while(!q.empty())
    {
        // 已经选够 n 个点，MST 构建完成，直接退出
        if(cnt >= n) break;

        // 取出堆顶：当前离 MST 最近的点 u，边权 w
        int u = q.top().v;
        int w = q.top().w;
        q.pop();

        // 如果 u 已经在 MST 里，跳过
        if(vis[u]) continue;

        // 标记 u 加入 MST
        vis[u] = 1;
        cnt++;          // 已选点数 +1
        ans += w;       // 把这条边的权值加入答案

        // 遍历 u 连出去的所有边，尝试松弛（更新距离）
        for(auto t : e[u])
        {
            // 如果 t.v 没选过，且这条边更短
            if (t.w < dis[t.v]) 
            {
                dis[t.v] = t.w;               // 更新最短距离
                q.push({t.v, t.w});           // 把新状态加入堆
            }
        }
    }
}

signed main()
{
    cin >> n >> m; // 输入点数 n，边数 m

    // 输入 m 条无向边
    for(int i=1; i<=m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back((Edge){v, w});  // 加正向边
        e[v].push_back((Edge){u, w});  // 加反向边（无向图）
    }

    prim(); // 跑 Prim 求 MST

    // 如果选够了 n 个点，输出总权值
    if(cnt == n) cout << ans;
    // 否则图不连通，没有 MST
    else cout << "No MST";

    return 0;
}