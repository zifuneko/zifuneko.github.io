#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1001000
int n;
string w[N];
void work()
{
    sort(w + 1,w + n + 1,[](string a,string b){return a + b < b + a;});
    for(int i = n;i >= 1;--i) cout<<w[i];
    cout<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>w[i];
    work();

    return 0;
}
