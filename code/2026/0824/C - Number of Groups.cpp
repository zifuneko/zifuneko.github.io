#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 100010
int t,n,col,l,r;
struct Reg {int l,r;};
vector<Reg> red,blue;
int work()
{
    sort(blue.begin(),blue.end(),[](Reg a,Reg b) {return a.l < b.l;});
    sort(red.begin(),red.end(),[](Reg a,Reg b) {return a.r < b.r;});

    priority_queue<int> sk;
    int ans = blue.size(),pos = 0;
    for(auto [l,r] : red) {
        while(pos < blue.size() && blue[pos].l <= r) sk.push(blue[pos++].r);
        int maxr = 0;
        while(sk.empty() == false && l <= sk.top()) ans--,maxr = max(maxr,sk.top()),sk.pop();
        if(maxr > 0) sk.push(maxr);
        ans++;
    }
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>t;
    while(t--) {
        cin>>n;
        for(int i = 1;i <= n;++i) {
            cin>>col>>l>>r;
            (col == 1) ? blue.push_back({l,r}) : red.push_back({l,r});
        }
        cout<<work()<<endl;

        blue.clear();
        red.clear();
    }

    return 0;
}