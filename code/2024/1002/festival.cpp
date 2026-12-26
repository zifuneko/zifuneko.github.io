
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
int n, m;
struct Node {int a, b; string s;} fes[MAX];
bool cmp(Node a, Node b) {return a.s < b.s;}
bool vis[MAX];

string ans;
void dfs(int hot, int len)
{
    if(len >= n) return;
    for(int i=1; i<=n; i++)
    {
        if(hot>=fes[i].a && vis[i] == 0)
        {
            vis[i] = 1;
            ans += fes[i].s;
            dfs(hot+fes[i].b, len+1);
            break;
        }
    }
    return;
}

int main()
{
    freopen("festival.in", "r", stdin);
    freopen("festival.out", "w", stdout);
    cin >> n >> m;

    for(int i=1; i<=n; i++)
    {
        int ai, bi;
        string si;
        cin >> ai >> bi >> si;
        fes[i].a = ai;
        fes[i].b = bi;
        fes[i].s = si;
    }
    sort(fes+1, fes+n+1, cmp);
//    for(int i=0; i<=n; i++) cout << fes[i].a << ' ' << fes[i].b << ' ' << fes[i].s << endl;
    dfs(m, 0);
    cout << ans;

    return 0;
}
