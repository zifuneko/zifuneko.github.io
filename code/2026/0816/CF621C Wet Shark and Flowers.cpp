#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 100010
int n,p,l[N],r[N];
double cal(int l1,int r1,int l2,int r2)
{
    int num1 = r1 / p - (l1 - 1) / p,len1 = r1 - l1 + 1;
    int num2 = r2 / p - (l2 - 1) / p,len2 = r2 - l2 + 1;
    return 2000.0 * (num1 * len2 + len1 * num2 - num1 * num2) / (len1 * len2);
}
double work()
{
    l[0] = l[n];
    r[0] = r[n];

    double ans = 0;
    for(int i = 1;i <= n;++i) ans += cal(l[i - 1],r[i - 1],l[i],r[i]);
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>p;
    for(int i = 1;i <= n;++i) cin>>l[i]>>r[i];
    cout<<fixed<<setprecision(7)<<work()<<endl;
    
    return 0;
}