#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int n,m;
    cin>>n>>m;
    vector<vector<pair<int,int>>> G(n+1);
    for(int i=0;i<m;i++)
    {
        int u,v,w;
        cin>>u>>v>>w;
        G[u].emplace_back(v,w);
        G[v].emplace_back(u,w);
    }
    vector<unordered_map<int,ll>> dis(n+1);
    auto dijkstra = [&](int s)
    {
        priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
        pq.emplace(0,s);
        while(!pq.empty())
        {
            auto [d,u] = pq.top();
            pq.pop();
            if(dis[s][u]<d) continue;
            for(auto [v,w] : G[u])
            {
                if(v<s) continue;
                auto it = dis[s].find(v);
                auto t = dis[s][u]+w;
                if(it==dis[s].end()||t<it->second)
                {
                    dis[s][v] = t;
                    pq.emplace(t,v);
                }
            }
        }
    };
    for(int s=1;s<=n;s++) dijkstra(s);
    int q;
    cin>>q;
    while(q--)
    {
        int u,v;
        cin>>u>>v;
        stack<int> stu, stv;
        for(int i=u;i;i>>=1) stu.push(i);
        for(int i=v;i;i>>=1) stv.push(i);
        ll ans = 1e18;
        while(!stu.empty()&&!stv.empty()&&stu.top()==stv.top())
        {
            auto itu=dis[stu.top()].find(u), itv=dis[stv.top()].find(v);
            if(itu!=dis[stu.top()].end()&&itv!=dis[stv.top()].end())
                ans = min(ans, itu->second+itv->second);
            stu.pop();
            stv.pop();
        }
        cout<<(ans==1e18?-1:ans)<<'\n';
    }
    return 0;
}