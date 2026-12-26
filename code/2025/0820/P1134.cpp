
#include<bits/stdc++.h>
using namespace std;

int kick_zero(int a)
{
    int n=a;
    if(n < 10) return n;
    while(!(n%10)) n /= 10;
    return n;
}

int main()
{
    int n, ans=1; cin >> n;
    for(int i=2; i<=n; i++) ans = (kick_zero(ans) % 100) * (kick_zero(i) % 100), cout << ans << ' ';
    cout << kick_zero(ans) % 10;
    return 0;
}
