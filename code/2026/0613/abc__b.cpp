
#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<int> p[105];
signed main()
{
    ios::sync_with_stdio(false);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) {
        int k; cin >> k;
        while(k--) {
            int a; cin >> a;
            p[a].push_back(i);
        }
    }
    for(int i = 1; i <= n; i++)
        if(p[i].size() == 0) cout << 0 << endl;
        else { cout << p[i].size() << ' '; for(int j : p[i]) cout << j << ' '; cout << endl; }
    return 0;
}
