
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
struct Node
{
    int c;
    int opt1, w1;
    int opt2, w2;
};
Node damn[MAX];

int acc[MAX];
int dfs(int i, int v)
{
    if(damn[i].opt1 == 0 || damn[i].opt2 == 0)
    {
        return damn[i].w1 (damn[i].c ? (|) : (&)) damn[i].w2;
    }
    acc[i] = dfs(damn[i].opt1, v+1);
}


int main()
{
    int n;
    cin >> n;
    for(int i=1; i<=n; i++)
    {
        int a,b,c,d,e;
        cin >> a >> b >> c >> d >> e;
        damn[i].c = a;
        damn[i].opt1 = b;
        damn[i].w1 = c;
        damn[i].opt2 = d;
        damn[i].w2 = e;
    }

    return 0;
}
