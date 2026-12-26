#include<bits/stdc++.h>
using namespace std;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
#define N 1000100
#define lowbit(x) (x & -x)
#define get(w,x) ((w >> x) & 1)
int n,q,val[N],op[N],p[N],v[N],l[N],r[N],k[N],node[N],tmp_val[N];
bool ans[N];
set<int> ww;
void upd(int pos,int k) 
{
    for(int i = pos;i <= n;i += lowbit(i)) node[i] += k;
}
int qry(int pos)
{
    int res = 0;
    for(int i = pos;i > 0;i -= lowbit(i)) res += node[i];
    return res;
}
void cal(int x)
{
    memset(node,0,(n + 1) * sizeof(int));

    for(int i = 1;i <= n;++i) {
        tmp_val[i] = get(val[i],x);
        if(tmp_val[i] == 1) upd(i,tmp_val[i]);
    }

    for(int i = 1;i <= q;++i) 
        if(op[i] == 2) ans[i] &= ((qry(r[i]) - qry(l[i] - 1)) % k[i] == 0);
        else if(tmp_val[p[i]] != get(v[i],x)) tmp_val[p[i]] = get(v[i],x),upd(p[i],tmp_val[p[i]] == 1 ? 1 : -1);
}
void work()
{
    map<int,int> tmp;
    for(auto x : ww) tmp[x] = rnd();
    for(int i = 1;i <= n;++i) val[i] = tmp[val[i]];
    for(int i = 1;i <= q;++i) 
        if(op[i] == 1) v[i] = tmp[v[i]];

    for(int i = 1;i <= q;++i) ans[i] = true;
    for(int i = 1;i <= 30;++i) cal(i - 1);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i],ww.insert(val[i]);
    for(int i = 1;i <= q;++i) {
        cin>>op[i];
        if(op[i] == 1) cin>>p[i]>>v[i],ww.insert(v[i]);
        else cin>>l[i]>>r[i]>>k[i];
    }

    work();

    for(int i = 1;i <= q;++i) 
        if(op[i] == 2) cout<<(ans[i] == true ? "YES" : "NO")<<'\n';
    
    return 0;
}