#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define mod 1000000007
int n,q,op,x,v,k,lpos[N],rpos[N],dep[N],dfn;
vector<int> edge[N];
#define lowbit(x) (x & -x)
struct BIT
{
    int M;
    vector<int> node;
    BIT(int x): M(x) {
        node.assign(M + 1,0);
    }
    void upd(int pos,int k) {
        for(int i = pos;i <= M;i += lowbit(i)) node[i] = (node[i] + k) % mod;
    }
    void reg_add(int l,int r,int k){upd(l,k);upd(r + 1,-k);}
    int qry(int pos) {
        int res = 0;
        for(int i = pos;i > 0;i -= lowbit(i)) res = (res + node[i]) % mod;
        return res;
    }
} sk(N),num(N);
void dfs(int u)
{
    lpos[u] = ++dfn;
    for(auto v : edge[u]) dep[v] = dep[u] + 1,dfs(v);
    rpos[u] = dfn;
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n;
    for(int i = 2;i <= n;++i) {
        cin>>x;
        edge[x].push_back(i);
    }

    dfs(1);

    cin>>q;
    while(q--) {
        cin>>op;
        if(op == 1) {
            cin>>v>>x>>k;
            num.reg_add(lpos[v],rpos[v],k % mod);
            sk.reg_add(lpos[v],rpos[v],(x + dep[v] * k) % mod);
        }
        else {
            cin>>v;
            cout<<((sk.qry(lpos[v]) - dep[v] * num.qry(lpos[v])) % mod + mod) % mod<<endl;
        }
    }

    return 0;
}