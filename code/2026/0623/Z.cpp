
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e7 + 5;
int z[2 * N];
void get_z(string s, int *z) {
    for (int i = 1, l = 0, r = 0; s[i]; ++i) {
        if (i <= r && z[i - l] < r - i + 1) z[i] = z[i - l];
        else {
            z[i] = max(0ll, r - i + 1);
            while (s[i + z[i]] != 0 && s[i + z[i]] == s[z[i]]) ++z[i];
        } if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
    }
}

signed main() {
    ios::sync_with_stdio(false);
    string a, b; cin >> a >> b;
    get_z(b + '#' + a, z);
    z[0] = b.size();
    int ans1 = 0, ans2 = 0;
    for(int i = 0; i < b.size(); i++) ans1 ^= (z[i] + 1) * (i + 1);
    for(int i = 1; i <= a.size(); i++) ans2 ^= (z[i + b.size()] + 1) * i;
    cout << ans1 << endl << ans2;
    return 0;
}