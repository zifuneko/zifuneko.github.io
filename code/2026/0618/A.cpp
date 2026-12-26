
#include<bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while(t--) {
        int n; cin >> n;
        int ans = 0, mins = INT_MAX;
        while(n--) {
            int a; cin >> a;
            mins = min(mins, a);
            ans += mins;
        }
        cout << ans << endl;
    }
    return 0;
}