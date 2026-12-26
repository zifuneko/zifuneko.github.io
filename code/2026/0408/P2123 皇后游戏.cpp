#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1001000
int t,n;
struct Minster {int l,r;} minster[N];
bool cmp(Minster x,Minster y) 
{
    if(min(x.r,y.l) != min(y.r,x.l)) return min(x.r,y.l) > min(y.r,x.l);
    else return x.l < y.l;
}
int work()
{
    sort(minster + 1,minster + n + 1,cmp);

    int maxx = 0,sum = 0;
    for(int i = 1;i <= n;++i) {
        sum += minster[i].l;
        maxx = max(maxx,sum) + minster[i].r;
    }
    return maxx;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n;
        for(int i = 1;i <= n;++i) cin>>minster[i].l>>minster[i].r;
        cout<<work()<<endl;
    }

    return 0;
}
