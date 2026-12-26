
#include<bits/stdc++.h>
using namespace std;

long long s[2505];
vector<int> mp[2505];

int b[2505][2505];

long long ans=0;
int n, m, k;
struct qq{int p, step;};
void bfs(int x)
{
    queue<qq> q;
    bool vis[2505] = {0};
    q.push((qq){x, 0});
    while(!q.empty())
    {
        qq temp = q.front();
        q.pop();
        if(temp.step <= k)
        {
            for(int i=0; i<mp[temp.p].size(); i++)
            {
                int to = mp[temp.p][i];
                if(vis[to] == 0)
                {
                    q.push((qq){to, temp.step+1});
                    b[x][to] = 1;
                    vis[to] = 1;
                }
            }
        }
    }
}

void out()
{
    for(int i=1; i<=n; i++)
    {
        for(int j=1; j<=n; j++) cout << b[i][j] << ' ';
        cout << endl;
    }
}

void solve()
{
    for(int a1=2; a1<=n; a1++){
        if(b[1][a1])
        for(int a2=2; a2<=n; a2++){
            if(a1!=a2 && b[a1][a2])
            for(int a3=2; a3<=n; a3++){
                if(a1!=a2 && a2!=a3 && a1!=a3 && b[a2][a3])
                for(int a4=2; a4<=n; a4++){
                    if(a1!=a2 && a2!=a3 && a3!=a4 && a1!=a3 && a2!=a4 && a1!=a4 && b[a3][a4] && b[a4][1])
                        ans = max(ans, s[a1]+s[a2]+s[a3]+s[a4]);}}}}
}

int main()
{
    freopen("P8817.in", "r", stdin);
    cin >> n >> m >> k;
    for(int i=2; i<=n; i++) cin >> s[i];
    for(int i=1; i<=m; i++)
    {
        int x, y;
        cin >> x >> y;
        mp[x].push_back(y);
        mp[y].push_back(x);
    }
    for(int i=1; i<=n; i++) bfs(i);
//    out();
    solve();
    cout << ans;
    return 0;
}
