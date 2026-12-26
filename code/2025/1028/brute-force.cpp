#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 1e5+5;
int a[N];
int main()
{
    int n, q;
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    while(q--)
    {
        int l, r;
        cin>>l>>r;
        ll sum = 0;
        for(int i=l;i<=r;i++) sum += a[i];
        cout<<sum<<'\n';
    }
}
