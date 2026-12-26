#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define forl(i,a,b) for(ll i=a;i<=b;i++)
ll n,q;
ll a[1000010];
#define mid ((l+r)>>1)
struct SegTree{
    struct node{
        ll l,r,tag,sum;
    }tree[4000010];
    void pushdown(ll x)
    {
        if(tree[x].tag)
        {
            tree[x*2].tag+=tree[x].tag;
            tree[x*2+1].tag+=tree[x].tag;
            tree[x*2].sum+=tree[x].tag*(tree[x*2].r-tree[x*2].l+1);
            tree[x*2+1].sum+=tree[x].tag*(tree[x*2+1].r-tree[x*2+1].l+1);
            tree[x].tag=0;
        }
    }
    void pushup(ll x){
        tree[x].sum=tree[x*2].sum+tree[x*2+1].sum;
    }
    void build(ll x,ll l,ll r)
    {
        tree[x]={l,r,0,0};
        if(l==r)
        {
            tree[x].sum=a[l];
            return ;
        }
        build(x*2,l,mid);
        build(x*2+1,mid+1,r);
        pushup(x);
    }
    void upd(ll x,ll l,ll r,ll y)
    {
        if(l<=tree[x].l && tree[x].r<=r)
        {
            tree[x].tag+=y;
            tree[x].sum+=(tree[x].r-tree[x].l+1)*y;
            return ;
        }
        pushdown(x);
        ll Mid=(tree[x].l+tree[x].r)/2;
        if(l<=Mid)
            upd(x*2,l,r,y);
        if(Mid<r)
            upd(x*2+1,l,r,y);
        pushup(x);
    }
    ll query(ll x,ll l,ll r)
    {
        if(l<=tree[x].l && tree[x].r<=r)
            return tree[x].sum;
        pushdown(x);
        ll S=0,Mid=(tree[x].l+tree[x].r)/2;
        if(l<=Mid)
            S+=query(x*2,l,r);
        if(Mid<r)
            S+=query(x*2+1,l,r);
        return S;
    }
}T;
int main()
{
    cin>>n>>q;
    forl(i,1,n)
        cin>>a[i];
    T.build(1,1,n);
    while(q--)
    {
        ll opt,x,y,z;
        cin>>opt;
        if(opt==1)
            cin>>x>>y>>z,
            T.upd(1,x,y,z);
        else
            cin>>x>>y,
            cout<<T.query(1,x,y)<<endl;    
    }
}