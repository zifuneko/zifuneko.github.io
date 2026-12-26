
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 55;
string s[MAX];

const int N = 2e6 + 5;
int n, m, scc_cnt, dfn[N], low[N], tar_index, scc_color[N], tar_stack[N], top;
vector<int> tar_edge[N];
void tarjan(int u)
{
    low[u] = dfn[u] = ++tar_index;
    tar_stack[++top] = u;

    for (auto v : tar_edge[u])
        if (dfn[v] == 0) tarjan(v), low[u] = min(low[u], low[v]);
        else if (scc_color[v] == 0) low[u] = min(low[u], dfn[v]);

    if (dfn[u] == low[u]) {
        ++scc_cnt;
        int x; do { x = tar_stack[top--]; scc_color[x] = scc_cnt; } while (u != x);
    }
}
void work()
{
    for (int i = 1; i <= 2 * n; ++i)
        if (dfn[i] == 0) tarjan(i);

    for (int i = 1; i <= n; ++i)
        if (scc_color[i] == scc_color[i + n]) /* 无解 */
            cout << "Impossible" << endl, exit(0);
    /* 有解,构造解 */
    for(int i = 1; i <= n; ++i)
        if(scc_color[i] < scc_color[i + n]) 
            cout << s[i].substr(0, 1) << ' ' << s[i].substr(1, 2) << endl;
        else cout << s[i].substr(0, 2) << ' ' << s[i].substr(2, 1) << endl;
}

signed main()
{
    freopen("st.in", "r", stdin);
    freopen("st.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin >> n;
    if(n > 52) { cout << "Impossible"; return 0; }
    for(int i = 1; i <= n; i++) cin >> s[i];
    for(int i = 1; i <= n; i++)
        for(int j = 1; j < i; j++) // s[i] vs s[j]
            for (int wi = 0; wi < 2; wi++)
                for (int wj = 0; wj < 2; wj++)
                {
                    vector<string> vi, vj;

                    if (wi == 0)
                        vi.push_back(s[i].substr(0, 1)),
                        vi.push_back(s[i].substr(1, 2));
                    else
                        vi.push_back(s[i].substr(0, 2)),
                        vi.push_back(s[i].substr(2, 1));

                    if (wj == 0)
                        vj.push_back(s[j].substr(0, 1)),
                        vj.push_back(s[j].substr(1, 2));
                    else
                        vj.push_back(s[j].substr(0, 2)),
                        vj.push_back(s[j].substr(2, 1));
                    bool bad = false;
                    for (auto a : vi) for (auto b : vj) if (a == b) bad = true;
                    if (bad)
                        tar_edge[i + n * wi].push_back(j + n * (1 - wj)),
                        tar_edge[j + n * wj].push_back(i + n * (1 - wi));
                }
    work();

    return 0;
}