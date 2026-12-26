#include <bits/stdc++.h>
using namespace std;
struct sl
{
    int a1;
    int w1;
    int k;
}a[5001];
int main()
{
    freopen("sale.in","r",stdin);
    freopen("sale.out","w",stdout);
    int c,t;
    cin>>c>>t;
    for(int q=1;q<=t;q++)
    {
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i].a1;
        }
        cout<<pow(2,n);
    }
    return 0;
}
