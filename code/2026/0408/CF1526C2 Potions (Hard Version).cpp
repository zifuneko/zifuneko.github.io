#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int t,n,val[N];
int work()
{
    priority_queue<int,vector<int>,greater<int> > sk;

    int sum = 0,num = 0;
    for(int i = 1;i <= n;++i) {
        if(val[i] >= 0) sum += val[i],num++;
        else if(sum + val[i] >= 0) sum += val[i],num++,sk.push(val[i]);
        else if(sk.empty() == false && sk.top() < val[i]) sum += val[i] - sk.top(),sk.pop(),sk.push(val[i]);
    }
    return num;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cout<<work()<<endl;

    return 0;
}