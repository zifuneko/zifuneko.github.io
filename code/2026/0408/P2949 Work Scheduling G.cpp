#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1001000
int n;
struct Job {int t,w;} job[N];
priority_queue<int,vector<int>,greater<int>> sk;
int work()
{
    sort(job + 1,job + n + 1,[](Job a,Job b){return a.t < b.t;});

    int sum = 0;
    for(int i = 1;i <= n;++i)
        if(sk.size() < job[i].t) sum += job[i].w,sk.push(job[i].w);
        else if(sk.top() < job[i].w) sum += job[i].w - sk.top(),sk.pop(),sk.push(job[i].w);
    return sum;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>job[i].t>>job[i].w;
    cout<<work()<<endl;

    return 0;
}
