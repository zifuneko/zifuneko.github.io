#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define mod 1000000007ll
 
int n,m,x,y,val[N],minn[N],low[N],gar_index;
int scc_cnt,scc_color[N],scc_num[N];
vector<int> gar_edge[N];
stack<int> gar_stack1,gar_stack2;

void garbow(int u)
{
    gar_stack1.push(u);
    gar_stack2.push(u);

    low[u] = ++gar_index;
    for(auto v : gar_edge[u]) {
        if(low[v] == 0) garbow(v);
        else if(scc_color[v] == 0) while(low[gar_stack2.top()] > low[v]) gar_stack2.pop();
    }

    if(gar_stack2.top() == u) {
        gar_stack2.pop();
        int x;
        scc_cnt++;
        do {
            scc_color[gar_stack1.top()] = scc_cnt;
            x = gar_stack1.top();
            gar_stack1.pop();
        } while(x != u);
    }
}
 
signed main()
{
    ios::sync_with_stdio(false);
 
    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i],minn[i] = 2e9;
    cin>>m;
    while(m--) {
        cin>>x>>y;
        gar_edge[x].push_back(y);
    }
 
    for(int i = 1;i <= n;++i)
    	if(scc_color[i] == 0) garbow(i);
 
    for(int i = 1;i <= n;++i) {
    	int x = scc_color[i];
    	if(minn[x] == val[i]) scc_num[x]++;
    	else if(minn[x] > val[i]) minn[x] = val[i],scc_num[x] = 1;
    }
 
    int ans = 0,pro = 1;
    for(int i = 1;i <= scc_cnt;++i) ans += minn[i],pro = (pro * scc_num[i]) % mod;
    cout<<ans<<" "<<pro<<endl;
 
    return 0;
}