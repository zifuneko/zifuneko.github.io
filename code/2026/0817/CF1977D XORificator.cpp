#include<bits/stdc++.h>
using namespace std; 
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
#define N 1000100
int t,n,m,w[N],hval[N];
string ma[N];
void work() 
{
    for(int i = 1;i <= n;++i) w[i] = rnd();
    for(int i = 1;i <= m;++i) hval[i] = 0;
    
    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= m;++j) hval[j] ^= (ma[i][j] == '1' ? w[i] : 0);

    map<int,int> sk;

    int maxx = 0,posx,posy;
    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= m;++j)
            if(++sk[hval[j] ^ w[i]] > maxx) maxx = sk[hval[j] ^ w[i]],posx = i,posy = j;
    
    cout<<maxx<<endl;
    for(int i = 1;i <= n;++i)
        if(i != posx) cout<<(char)ma[i][posy];
        else cout<<(char)('0' + '1' - ma[i][posy]);
    cout<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n>>m;
        for(int i = 1;i <= n;++i) cin>>ma[i],ma[i] = '#' + ma[i];
        work();
    }

    return 0;
}