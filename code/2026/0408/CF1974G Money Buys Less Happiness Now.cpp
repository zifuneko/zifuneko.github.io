#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
int t,n,x,val[N];
int work()
{
    priority_queue<int,vector<int>,less<int>> sk;

    int ans = 0,sum = 0;
    for(int i = 1;i <= n;++i,sum += x)
        if(val[i] <= sum) sum -= val[i],ans++,sk.push(val[i]);
        else if(sk.empty() == false && sk.top() > val[i]) sum += sk.top() - val[i],sk.pop(),sk.push(val[i]);
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n>>x;
        for(int i = 1;i <= n;++i) cin>>val[i];
        cout<<work()<<endl;
    }
    
    return 0;
}