#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int t,n,val[N],basis[N],maxx[N],ans;
struct Stone {int val,w;} stone[N];
bool cmp(Stone a,Stone b) {return a.w > b.w;}
void add(int x,int w)
{
    for(int i = 60;i >= 0;--i)
        if((x & (1ll << i)) == 0) continue;
        else if(basis[i] > 0) x ^= basis[i];
        else {basis[i] = x;maxx[i] = w;break;}
}
int work()
{
    sort(stone + 1,stone + n + 1,cmp);
    for(int i = 1;i <= n;++i) add(stone[i].val,stone[i].w);

    for(int i = 60;i >= 0;--i) 
        if(basis[i] > 0) ans += maxx[i];
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n;
    for(int i = 1;i <= n;++i) cin>>stone[i].val>>stone[i].w;
    cout<<work()<<endl;
    
    return 0;
}