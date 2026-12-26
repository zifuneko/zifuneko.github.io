#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 60010
#define M 676
int n,q,l,r,dis[M][N];
char s[N];
struct Edge {int v,w;};
vector<Edge> edge[N];
int cal(char x,char y) {return n + (x - 'a') * 26 + (y - 'a');}
void bfs01(int id,int start) 
{
    for(int i = 1;i < n + M;++i) dis[id][i] = 1e15;
    dis[id][start] = 0;

    deque<int> sk;
    sk.push_back(start); 
    while(sk.empty() == false) {
        auto u = sk.front();
        sk.pop_front();

        for(auto [v,w] : edge[u]) 
            if(dis[id][v] < 1e15) continue;
            else if(w == 0) sk.push_front(v),dis[id][v] = dis[id][u];
            else sk.push_back(v),dis[id][v] = dis[id][u] + 1;
    }
}
void init()
{
    n = strlen(s + 1);
    for(int i = 1;i < n;++i) {
        if(i > 1) edge[i].push_back({i - 1,1});
        if(i < n - 1) edge[i].push_back({i + 1,1});
        edge[i].push_back({cal(s[i],s[i + 1]),0});
        edge[cal(s[i],s[i + 1])].push_back({i,1});
    }
    for(int i = 0;i < M;++i) bfs01(i,i + n);
}
int work()
{
    int ans = abs(r - l);
    for(int i = 0;i < M;++i) ans = min(ans,dis[i][l] + dis[i][r] - 1);
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>s + 1;

    init();
    
    cin>>q;
    while(q--) cin>>l>>r,cout<<work()<<'\n';

    return 0;
}