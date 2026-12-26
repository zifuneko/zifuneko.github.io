#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 610
int t,n,m,x,y,e[N][N],f[N];
void init(int m) {for(int i = 1;i <= m;++i) f[i] = i;}
int find(int x) {return (x == f[x]) ? x : (f[x] = find(f[x]));}
void merge(int x,int y) {f[find(x)] = find(y);}
bool work()
{
    init(2 * n + 2);
    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= n;++j)
            if(e[i][j] == true) merge(i + n,j);
    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= n;++j)
            if(e[i][j] == false && find(i + n) == find(j)) return false;
    return true;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n>>m;
        for(int i = 1;i <= m;++i) cin>>x>>y,e[x + 1][y + 1] = true;
        cout<<(work() == true ? "Yes" : "No")<<endl;

        for(int i = 1;i <= n;++i)
            for(int j = 1;j <= n;++j) e[i][j] = false;
    }

    return 0;
}