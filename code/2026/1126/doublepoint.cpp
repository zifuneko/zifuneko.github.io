#include<bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    int l = 1, mins = -2e9, ans = 0;
    for(int r = 1; r <= n; r++) {
        int x, y; cin >> x >> y;
        if(y >= mins) mins = max(mins, x);
        else mins = x, l = r;
        ans = max(ans, r - l + 1);
    } cout << ans;

    return 0;
}