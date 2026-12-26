#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 100010
int n,sg[N] = {0,1,2,1,4,3,2,1,5,6,2,1,8,7,5,9,8,7,3,4,7,4,2,1,10,9,3,6,11,12,14};
bool used[N];
int get_sg(int x,int &sum)
{
    int num = 0;
    for(int w = x;w <= n;w *= x,++num,--sum)
        if(w <= 1e5) used[w] = true;
    return sg[num]; 
}
int work()
{
    int ans = 0,sum = n;
    for(int i = 2;i * i <= n;++i) 
        if(used[i] == false) ans ^= get_sg(i,sum);
    return (ans ^ (sum % 2)) > 0;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    cout<<(work() == true ? "Vasya" : "Petya")<<endl;

    return 0;
}