
#include<bits/stdc++.h>
using namespace std;

struct Edge
{
    int to,w;
};

const int MAX = 100005;
const long long INF = 2147483647;
long long vis[MAX],dis[MAX];
long long n,m,k;
int s,t;
vector<Edge> mp[MAX];

int _min()
{
    int num = 1, mn=INF;
    for(int i=0; i<n; i++)
    {
        if(dis[i] < mn && vis[i] == 0)
        {
            mn = dis[i];
            num = i;
        }
    }
    return num;
}

void dij()
{
    for(int i=0;i<=n;i++) dis[i] = INF;
    memset(vis,0,sizeof(vis));

    dis[s] = 0;
    for(int i=0;i<n;i++)
    {
        int now = _min();
        vis[now] = 1;
        for(int j=0;j<mp[now].size();j++)
        {

            Edge temp = mp[now][j];
            if(vis[temp.to] == 0 && dis[temp.to] > dis[now]+temp.w)
            {
                dis[temp.to] = dis[now] + temp.w;
            }
        }
    }
}

int main()
{
    cin >> n >> m >> k;
    cin >> s >> t;
    for(int i=0;i<m;i++)
    {
        int a,b,c;
        cin >> a >> b >> c;
        mp[a].push_back((Edge){b, c});
        mp[b].push_back((Edge){a, c});
    }

    if(k == 0)
    {
        dij();
        cout << dis[t];
        return 0;
    }

    long long ans = INF;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<mp[i].size();j++)
        {
            int temp = mp[i][j].w;
            mp[i][j].w = 0;
            dij();
            ans = min(ans,dis[t]);
            mp[i][j].w = temp;
        }
    }
    cout << ans;
    return 0;
}