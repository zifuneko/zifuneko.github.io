
#include<bits/stdc++.h>
using namespace std;

struct Node {int id, coin;};
bool cmp(Node a, Node b) {return a.coin > b.coin;}
Node t[(int)1e5+5];

int main()
{
    int n, m;
    cin >> n >> m;
    for(int i=0; i<m; i++)
    {
        int a;
        cin >> a;
        t[a].id = a;
        t[a].coin ++;
    }
    sort(t+1, t+n+1, cmp);
    for(int i=0; i<=n; i++) cout << t[i].id << ' ' << t[i].coin << endl;
}
