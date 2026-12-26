#include <bits/stdc++.h>
using namespace std;

map<vector<int>, int> s;
int main() {
    int n; cin >> n;
    for(int t = 1; t <= n; t++) {
        vector<int> a(5);
        for(int i = 0; i < 5; i++) cin >> a[i];
        for(int i = 0; i < 5; i++)
            for(int k = 1; k <= 9; k++) {
                int pre = a[i];
                a[i] = (a[i] + k) % 10;
                s[a]++;
                a[i] = pre;
            }
        for(int i = 0; i < 4; i++)
            for(int k = 1; k <= 9; k++) {
                int pre1 = a[i], pre2 = a[i + 1];
                a[i] = (a[i] + k) % 10;
                a[i + 1] = (a[i + 1] + k) % 10;
                s[a]++;
                a[i] = pre1; a[i + 1] = pre2;
            }
    }
    int ans = 0;
    for(auto [v, t] : s) if(t == n) ans++;
    cout << ans;
    return 0;
}