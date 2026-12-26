#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,val[N],prime[N],cnt;
bool isprime[N];
map<int,int> sg;
int cal(int x,int y) {return (x >> y) | (x & ((1ll << (y - 1)) - 1));}
void sieve(int m)
{
    for(int i = 2;i <= m;++i) isprime[i] = true;
    for(int i = 2;i <= m;++i)
        if(isprime[i] == true) {
            prime[++cnt] = i;
            for(int j = 2;i * j <= m;++j) isprime[i * j] = false;
        }
}
int SG(int x)
{
    if(sg.find(x) != sg.end()) return sg[x];

    set<int> sk;
    for(int i = 0;i <= 30;++i) sk.insert(i);
    for(int i = 1;cal(x,i) < x;++i) sk.erase(SG(cal(x,i)));
    return sg[x] = *sk.begin();
}
bool work()
{
    int xorsum = 0;
    for(int i = 1;i <= cnt;++i) {
        int w = 0;
        for(int j = 1;j <= n;++j) {
            int num = 0;
            while(val[j] % prime[i] == 0) val[j] /= prime[i],num++;
            if(num > 0) w |= (1ll << (num - 1));
        }
        xorsum ^= SG(w);
    }

    sort(val + 1,val + n + 1);
    
    for(int i = 1;i <= n;++i)
        if(val[i] > 1 && val[i] != val[i - 1]) xorsum ^= 1;
    return xorsum > 0;
}
signed main()
{
    ios::sync_with_stdio(false);

    sieve(1e5);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cout<<(work() == true ? "Mojtaba" : "Arpa")<<endl;

    return 0;
}