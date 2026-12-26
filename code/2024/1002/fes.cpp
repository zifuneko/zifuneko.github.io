
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
int n, m;
struct Node {int a, b; string s;} fes[MAX];
bool vis[MAX];
bool cmp(Node a, Node b) {return a.a < b.a;}

priority_queue<int> q[30];
int show()
{
    for(int i=0; i<=25; i++)
    {
        if(q[i].size() >=1)
        {
            cout << (char)(i+'a');
            int k = q[i].top();
            q[i].pop();
            return k;
        }
    }
}

int main()
{
    freopen("festival.in", "r", stdin);
    freopen("festival.out", "w", stdout);
    cin >> n >> m;

    for(int i=1; i<=n; i++)
        cin >> fes[i].a  >> fes[i].b >> fes[i].s;
    sort(fes+1, fes+n+1, cmp);
    int r=1, sy=n;
    while(sy > 0)
    {
        while(r<=n && fes[r].a <= m) q[fes[r].s-'a'].push(fes[r].b), r++;
        m += show();
        sy--;
    }
    return 0;
}
