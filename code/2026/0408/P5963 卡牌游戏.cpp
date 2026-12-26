#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1001000
int n;
struct Card {int a,b;} card[N];
int work()
{
    sort(card + 1,card + n + 1,[](Card x,Card y){return x.a + x.b > y.a + y.b;});
    
    int ans = 0;
    for(int i = 1;i <= n;++i)
        if(i <= (n + 1) / 2) ans -= max(card[i].a,card[i].b);
        else ans += min(card[i].a,card[i].b);
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>card[i].a>>card[i].b;
    cout<<work()<<endl;

    return 0;
}
