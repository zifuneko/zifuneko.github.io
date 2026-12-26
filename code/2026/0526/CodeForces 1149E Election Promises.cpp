#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int t,n,m,x,y,val[N],in_num[N],xor_sum[N],sg[N];
bool sk[N];
vector<int> edge[N],ans;
int SG(int u)
{
    int num = edge[u].size();
    for(int i = 0;i <= num;++i) sk[i] = true;
    for(auto v : edge[u]) sk[sg[v]] = false;
    for(int i = 0;i <= num;++i)
        if(sk[i] == true) return i;
}
int kahn() 
{
    queue<int>sk;
    for(int i = 1;i <= n;++i)
        if(in_num[i] == 0) sk.push(i);
    
    while(sk.empty() == false) {
        int u = sk.front();
        sk.pop();

        ans.push_back(u);

        for(auto v : edge[u]) 
            if(--in_num[v] == 0) sk.push(v);
    }

    reverse(ans.begin(),ans.end());
    for(auto u : ans) sg[u] = SG(u),xor_sum[sg[u]] ^= val[u];

    int maxx = *max_element(sg + 1,sg + n + 1);
    for(int i = maxx;i >= 0;--i)
        if(xor_sum[i] > 0) return i;
    return -1;
}
bool work()
{
    int maxx = kahn();
    if(maxx == -1) return false;
    for(int u = 1;u <= n;++u)
        if(sg[u] == maxx && (val[u] ^ xor_sum[maxx]) < val[u]) {
            val[u] ^= xor_sum[maxx];
            for(auto v : edge[u]) val[v] ^= xor_sum[sg[v]],xor_sum[sg[v]] = 0;
            return true;
        }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= m;++i) cin>>x>>y,edge[x].push_back(y),in_num[y]++;
        
    if(work() == false) cout<<"LOSE"<<endl;
    else {
        cout<<"WIN"<<endl;
        for(int i = 1;i <= n;++i) cout<<val[i]<<" ";
        cout<<endl;
    }
    
    return 0;
}