#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2010
int n,m,x,ans;
char s[N];
bitset<N> val[N];
int gauss(int n,int m)
{
    int cur = 1;
    for(int i = 1;i <= n;++i) {
        for(int j = cur;j <= m;++j)
            if(val[j][i] == true) {ans = max(ans,j);swap(val[cur],val[j]);break;}
        if(val[cur][i] == false) continue;

        for(int j = 1;j <= m;++j)
            if(j != cur && val[j][i] == true) val[j] ^= val[cur];
        cur++;
    }

    for(int i = cur;i <= m;++i)
        if(val[i][n + 1] == true) return 0;
    return (cur <= n ? 2 : 1);
}
signed main()
{
    ios::sync_with_stdio(false);    

    cin>>n>>m;
    for(int i = 1;i <= m;++i) {
        cin>>s + 1>>x;
        for(int j = 1;j <= n;++j) val[i][j] = s[j] - '0';
        val[i][n + 1] = x;
    }

    if(gauss(n,m) != 1) cout<<"Cannot Determine"<<endl;
    else {
        cout<<ans<<endl;
        for(int i = 1;i <= n;++i) cout<<(val[i][n + 1] == false ? "Earth" : "?y7M#")<<endl;
    }

    return 0;
}