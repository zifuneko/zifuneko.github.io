
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int a[N], f[N]; 
signed main()
{
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    for(int i = 1; i <= n; i++) cin >> a[i], f[i] = f[i - 1] ^ a[i];
    while(q--) {
        int op, k, l, r;
        cin >> op >> k >> l >> r;
        if(op == 0) {
            cout << ((f[r] ^ f[l - 1]) & k) << endl;
        } else {
            if(((r - l + 1) & 1) == 0) cout << ((f[r] ^ f[l - 1]) & (~k)) << endl;
            else cout << ((f[r] ^ f[l - 1]) | (k)) << endl;
        }
    }
    return 0;
}