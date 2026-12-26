#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    cin.tie(0)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int a, b, x;
        cin >> a >> b >> x;
        vector<int> fa, fb;
        int tmp = a; while(tmp) fa.push_back(tmp), tmp /= x;
        tmp = b; while(tmp) fb.push_back(tmp), tmp /= x;
        fa.push_back(0), fb.push_back(0);
        int ans = 1e18;
        for(int i = 0; i < fa.size(); i++) 
        for(int j = 0; j < fb.size(); j++) 
            ans = min(ans, i + j + abs(fa[i] - fb[j]));
        cout << ans << endl;
    }
    return 0;
}