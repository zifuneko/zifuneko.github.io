#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1001000
int n,m,num;
string s[N],w;
map<string,set<int>> sk;
void work() 
{
    for(int i = 1;i <= m;++i) {
        set<int> &tmp = sk[s[i]];
        for(auto x : tmp) cout<<x<<" ";
        cout<<endl;
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) {
        cin>>num;
        while(num--) cin>>w,sk[w].insert(i);
    }
    cin>>m;
    for(int i = 1;i <= m;++i) cin>>s[i];
    
    work();

    return 0;
}