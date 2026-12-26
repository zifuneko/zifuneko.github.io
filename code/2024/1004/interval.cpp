
#include<bits/stdc++.h>
using namespace std;
#define int long long

int t[15];
void solve(int n)
{
    while(n)
    {
        t[n%10]++;
        n /= 10;
    }
}

signed main()
{
    freopen("interval.in", "r", stdin);
    freopen("interval.out", "w", stdout);
    int l, r;
    cin >> l >> r;
    for(int i=l; i<=r; i++) solve(i);
    for(int i=0; i<=9; i++) cout << t[i] << ' ';
    return 0;
}
