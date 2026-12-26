#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e6+5;
const int LOGMAX = 25;
int st[MAX][LOGMAX], logn[MAX];

void preLog()
{
    logn[1] = 0;
    logn[2] = 1;
    for(int i=3; i<MAX; i++) logn[i] = logn[i/2]+1; 
}

int main()
{
    // freopen("a.in", "r", stdin);
    cin.tie(nullptr)->sync_with_stdio(false);
    cout.tie(nullptr);
    int n, m;
    cin >> n >> m;

    for(int i=1; i<=n; i++) cin >> st[i][0];
    for(int j=1; (1<<j) <=n; j++)
        for(int i=1; i+(1<<j)-1 <= n; i++)
            st[i][j] = min(st[i][j-1], st[i+(1<<(j-1))][j-1]);
    
    for(int i=1; i<=n; i++)
    {
        if(i == 1) {cout << 0 << endl; continue;}
        int l, r; 
        if(i <= m) l = 1, r = i-1;
        else l = i - m, r = i-1;
        int s = log2(r - l + 1);
        cout << min(st[l][s], st[r-(1<<s)+1][s]) << endl;
    }
    return 0;
}