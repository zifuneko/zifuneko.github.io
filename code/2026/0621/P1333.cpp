
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 2.5e5;
vector<int> G[MAX + 5];
unordered_map<string, int> w;
int deg[MAX + 5], num = 0, fa[MAX + 5];
stack<int> st;

void dfs(int u) {
    while(!G[u].empty()) {
        int v = G[u][0];
        G[u].erase(G[u].begin());
        for (auto t = G[v].begin(); t != G[v].end(); ++t) 
            if(*t == u) { G[v].erase(t); break; }
        dfs(v);
    }
    st.push(u);
}

int get(string s) {
    if(!w.count(s)) {
        w[s] = ++num;
    } return w[s];
}
int find(int u) { return (fa[u] == u ? u : fa[u] = find(fa[u])); }
void merge(int a, int b) { fa[find(a)] = find(b); }
void init(int n) { for(int i = 1; i <= n; i++) fa[i] = i; }

signed main()
{
    ios::sync_with_stdio(false);
    string a, b;
    init(MAX); 
    while(cin >> a >> b) {
        int u = get(a);
        int v = get(b);
        deg[u]++, deg[v]++;
        merge(u, v);
    }
    int odd = 0;
    for (int i = 1; i <= num; i++) odd += (deg[i] & 1);
    if (odd != 0 && odd != 2) { cout << "Impossible"; return 0; }
    for(int i = 1; i <= num; ++i) if(find(i) != find(1)) { cout << "Impossible"; return 0; }
    dfs(find(1));
    while(!st.empty()) { cout << st.top() << endl; st.pop(); }
    return 0;
}