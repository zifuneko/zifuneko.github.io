#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
#define M 102
int t,n,sg[N];
char s[N];
int SG(int x)
{
    set<int> sk;
    for(int i = 0;i <= M;++i) sk.insert(i);
    for(int i = 1;i < x;++i) sk.erase(sg[i - 1] ^ sg[x - i - 1]);
    return *sk.begin();
}
void init(int m) 
{
    for(int i = 1;i <= M;++i) sg[i] = SG(i);
    for(int i = M + 1;i <= m;++i) sg[i] = sg[i - 34];
}
bool work()
{
    if(2 * count(s + 1,s + n + 1,'R') > n) return true;
    else if(2 * count(s + 1,s + n + 1,'B') > n) return false;

    int ans = 0,num = 0;
    for(int i = 1;i <= n;++i)
        if(s[i] != s[i - 1]) num++;
        else ans ^= sg[num],num = 1; 
    return ans ^ sg[num];
}
signed main()
{
    ios::sync_with_stdio(false);

    init(1e6);

    cin>>t;
    while(t--) {
        cin>>n>>s + 1;
        cout<<(work() == true ? "Alice" : "Bob")<<endl;
    }

    return 0;
}