#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,m[N],x[N];
int cal(int x)
{
    if(x % 4 == 1) return 1;
    else if(x % 4 == 2) return x + 1;
    else if(x % 4 == 3) return 0;
    else return x;
}
bool work()
{
    int sumxor = 0;
    for(int i = 1;i <= n;++i) sumxor ^= cal(x[i] + m[i] - 1) ^ cal(x[i] - 1);
    return sumxor != 0;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>x[i]>>m[i];
    cout<<(work() == true ? "tolik" : "bolik")<<endl;

    return 0;
}