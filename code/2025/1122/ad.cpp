#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
    int n, m; cin >>n >> m;
    for(int i=m-n+1; i<=m; i++) cout << i << " \n"[i == m];
    return 0;
}