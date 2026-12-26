#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int k,w[N],dis[N],m;
bool vis[N];
void Dijkstra(int start)
{
    priority_queue<pair<int,int>,vector<pair<int,int>>, greater<pair<int,int>>> sk;

    for(int i = 0;i < k;++i) dis[i] = 1e17,vis[i] = false;
    dis[start] = 0;

    sk.push({1,start});
    while(sk.empty() == false) {
        auto [tmp,u] = sk.top();
        sk.pop();
        
        if(vis[u] == true) continue;
        else vis[u] = true;

        int v = (u * 10) % k;
        if(vis[v] == false && dis[v] > dis[u]) {
            dis[v] = dis[u];
            sk.push({dis[v],v});
        }

        v = (u + 1) % k;
        if(vis[v] == false && dis[v] > dis[u] + 1) {
            dis[v] = dis[u] + 1;
            sk.push({dis[v],v});
        }
    }
}
int work()
{
    Dijkstra(1);
    return dis[0] + 1;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>k;
    cout<<work()<<endl;
    
    return 0;
}