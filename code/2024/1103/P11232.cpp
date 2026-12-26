
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
struct Node{int d, v, a, s;} c[MAX]; // s means this car out speed location.
int p[MAX];
void solve()
{
    int n, m, L, V;
    cin >> n >> m >> L >> V;

    int ans=0;
    for(int i=1; i<=n; i++)
    {
        cin >> c[i].d >> c[i].v >> c[i].a;
        if(c[i].a > 0)
        {
            if(c[i].v > V) c[i].s = c[i].d;
            else c[i].s = c[i].d + (V*V-c[i].v*c[i].v) / (2*c[i].a)+1;
        }
    }
    for(int i=1; i<=m; i++) cin >> p[i];

    sort(p+1, p+m+1);
    for(int i=1; i<=n; i++)
    {
        if(c[i].a == 0 && c[i].d <= p[m] &&  c[i].v > V) ans++;
        if(c[i].a > 0 && c[i].s <= p[m]) ans ++;
    }


    if(ans > 0) cout << ans << ' ' << m-1 << endl;
    else cout << ans << ' ' << m << endl;
    memset(c, 0, sizeof(c));
}

int main()
{
    int T;
    cin >> T;
    while(T--) solve();
    return 0;
}
