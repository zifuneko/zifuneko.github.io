#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,val[N],num[N],sg[N],l = 1,r;
void init(int m)
{
    for(int i = 1;i <= m;++i) {
        while(l * l * l * l < i) num[sg[l++]]--;
        while((r + 1) * (r + 1) <= i && r < i - 1) num[sg[++r]]++;
        while(num[sg[i]] > 0) sg[i]++;
    }
}
bool work()
{
    sort(val + 1,val + n + 1);

    int ans = 0;
    for(int i = 1;i <= n;++i)
        if(val[i] <= 1e6) ans ^= sg[val[i]];
        else {
            while(l * l * l * l < val[i]) num[sg[l++]]--;
            while((r + 1) * (r + 1) <= val[i]) num[sg[++r]]++;
            
            int w = 0;
            while(num[w] > 0) w++;
            ans ^= w;
        }
    return ans > 0;
}
signed main()
{
    ios::sync_with_stdio(false);

    init(1e6);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cout<<(work() == true ? "Furlo" : "Rublo")<<endl;

    return 0;
}