#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 110 
int n,m,c,r,val[N],sg[N][3][3];
char s[N];
int SG(int x,int a,int b)
{    
    set<int> sk;
    for(int i = 0;i <= 1e2;++i) sk.insert(i);
    for(int i = 1;i <= x;++i) 
        for(int w = 1;w <= 2;++w) 
            if((i > 1 || w + a != 3) && (i < x || w + b != 3)) sk.erase(sg[i - 1][a][w] ^ sg[x - i][w][b]);
    return *sk.begin();
}
void init(int m)
{
    for(int i = 1;i <= m;++i) 
        for(int a = 0;a <= 2;++a)
            for(int b = 0;b <= 2;++b) sg[i][a][b] = SG(i,a,b);
}
bool work()
{
    int ans = 0,pre = 0,num = 0;
    for(int i = 1;i <= n;++i)
        if(val[i] == 0) num++;
        else ans ^= sg[num][pre][val[i]],pre = val[i],num = 0;
    return ans ^ sg[num][pre][0];
}
signed main()
{
    ios::sync_with_stdio(false);

    init(1e2);

    cin>>n>>m;
    for(int i = 1;i <= m;++i) cin>>r>>c,val[r] = c;
    cout<<(work() == true ? "WIN" : "LOSE")<<endl;
   
    return 0;
} 