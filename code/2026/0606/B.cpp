#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main()
{
    int n; cin >> n;
    vector<int> a(n + 1);
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) {
        int b; cin >> b;
        if(a[b] != i) { cout << "No"; return 0; }
    }
    cout << "Yes";
    return 0;
}