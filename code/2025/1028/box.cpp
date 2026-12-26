#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 1e5+5;
int a[N];
ll pre[N];
int main()
{
    int n, q;
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=n;i++) pre[i] = pre[i-1]+a[i];
    while(q--)
    {
        int l, r;
        cin>>l>>r;
        cout<<pre[r]-pre[l-1]<<'\n';
    }
}
