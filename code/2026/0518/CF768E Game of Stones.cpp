#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,val[N],sg[N],cnt;
void init()
{
    for(int i = 1;i <= 60;++i)
        for(int j = 1;j <= i + 1;++j)
            if(cnt < 60) sg[++cnt] = i;
            else return;
}
bool work()
{
    int xorsum = 0;
    for(int i = 1;i <= n;++i) xorsum ^= sg[val[i]];
    return xorsum == 0;
}
signed main()
{
    ios::sync_with_stdio(false);

    init();

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cout<<(work() == true ? "YES" : "NO")<<endl;

    return 0;
}