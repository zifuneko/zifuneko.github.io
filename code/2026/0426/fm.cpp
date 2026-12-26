#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() 
{
    int T; cin >> T;
    while(T--)
    {
        int n, x, y;
        cin >> n >> x >> y;
        if(n == 1) cout << (x == y ? "YES" : "NO") << endl;
        else {
            if(y > 0) cout << (x >= n * y ? "YES" : "NO") << endl;
            else if(x < 0) cout << (y <= n * x ? "YES" : "NO") << endl;
            else cout << "YES" << endl;
        }
    }
    return 0;
}