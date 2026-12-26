#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int t,n,m,val[N],basis[N],ans,num;
char x;
void add(int x)
{
    for(int i = m;i >= 0;--i)
        if((x & (1ll << i)) == 0) continue;
        else if(basis[i] > 0) x ^= basis[i];
        else {basis[i] = x;num++;break;}
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>m>>n;
    for(int i = 1;i <= n;++i) {
        for(int j = 1;j <= m;++j) {
            cin>>x;
            val[i] = 2 * val[i] + (x == 'O');
        }
        add(val[i]);
    }
    cout<<(1ll << num) % 2008<<endl;
    
    return 0;
}