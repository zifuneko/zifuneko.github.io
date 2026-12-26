#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200100
int n,k,val[N],mex[3] = {1,2,1};
int SG(int x)
{
    if(x <= 1) return x;
    else if(x == 2) return (k % 2 == 1 ? 0 : 2);
    else if(x == 3) return (k % 2 == 1 ? 1 : 0);
    else if(x == 4) return (k % 2 == 1 ? 2 : 1);
    else if(x % 2 == 0) return (k % 2 == 1 ? mex[SG(x / 2)] : 1);
    else return 0;
}
bool work()
{
    int sumxor = 0;
    for(int i = 1;i <= n;++i) sumxor ^= SG(val[i]);
    return sumxor != 0;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>k;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cout<<(work() == true ? "Kevin" : "Nicky")<<endl;

    return 0;
}