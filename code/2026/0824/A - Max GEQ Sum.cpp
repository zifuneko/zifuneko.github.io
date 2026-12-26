#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200001
int t,n,val[N],sum[N];
stack<int> sk;
bool work()
{
    while(sk.empty() == false) sk.pop();
    for(int i = 1;i <= n;++i) {
        int maxx = 0;
        while(sk.empty() == false && val[sk.top()] <= val[i]) {
            maxx = max(maxx,sum[i - 1] - sum[sk.top() - 1]);
            sk.pop();
        }
        if(maxx > 0) return false;
        sk.push(i);
    }

    while(sk.empty() == false) sk.pop();
    for(int i = n;i >= 1;--i) {
        int maxx = 0;
        while(sk.empty() == false && val[sk.top()] <= val[i]) {
            maxx = max(maxx,sum[sk.top()] - sum[i]);
            sk.pop();
        }
        if(maxx > 0) return false;
        sk.push(i);
    }

    return true;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n;
        for(int i = 1;i <= n;++i) cin>>val[i],sum[i] = sum[i - 1] + val[i];
        cout<<(work() == true ? "YES" : "NO")<<endl;
    }

    return 0;
}