
#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main()
{
    ios::sync_with_stdio(false);
    string s; cin >> s;
    for(auto t : s)
        if(t >= '0' && t <= '9') cout << t;
    return 0;
}
