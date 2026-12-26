#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1000100
#define mod 1000000009
#define lowbit(x) (x & -x)
int n,val[N],sum[N],b[N];
struct BIT
{
    int M;
    vector<int> node;
    BIT(int x): M(x) {
        node.assign(M + 1,0);
    }
    void upd(int pos,int k) {
        for(int i = pos;i <= M;i += lowbit(i)) (node[i] += k) %= mod;
    }
    int qry(int pos) {
        int res = 0;
        for(int i = pos;i > 0;i -= lowbit(i)) (res += node[i]) %= mod;
        return res;
    }
};
void Discretize(int *a,int n) 
{
    for(int i = 0;i <= n;++i) b[i] = a[i];
            
    sort(b,b + n + 1);
    int len = unique(b,b + n + 1) - b;
    for(int i = 0;i <= n;++i) a[i] = lower_bound(b,b + n + 1,a[i]) - b + 1;
}
int work()
{
    Discretize(sum,n);

    BIT sk(n + 10);
    sk.upd(sum[0],1);
    for(int i = 1;i < n;++i) sk.upd(sum[i],sk.qry(sum[i]));
    return sk.qry(sum[n]) % mod;
}
signed main()
{
    ios::sync_with_stdio(false);
 
    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i],sum[i] = sum[i - 1] + val[i];
    cout<<work()<<endl;

    return 0;
}