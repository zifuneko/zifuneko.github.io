#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,sg[N],xorsum[N];
vector<pair<int,int>> edge[N];
int SG(int u)
{
    bitset<15> sk;
    sk.set();
    for(auto [val,num] : edge[u]) 
        sk[xorsum[val + num - 1] ^ xorsum[val - 1]] = false;
    return sk._Find_first();
}
void init()
{
    for(int i = 1;i <= 1e5;++i)
        for(int j = 1,sum = i;sum <= 1e5;++j)
            if((sum += i + j) <= 1e5) edge[sum].push_back({i,j + 1});
}
int work()
{
    for(int i = 1;i <= n;++i) sg[i] = SG(i),xorsum[i] = xorsum[i - 1] ^ sg[i];

    if(sg[n] == 0) return -1;

    int minn = 1e15;
    for(auto [val,num] : edge[n]) 
        if((xorsum[val + num - 1] ^ xorsum[val - 1]) == 0) minn = min(minn,num);
    return minn;
}
signed main()
{
    ios::sync_with_stdio(false);

    init();

    cin>>n;
    cout<<work()<<endl;

    return 0;
}