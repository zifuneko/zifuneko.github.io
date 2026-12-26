#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    string s; cin >> s;
    int n = s.size();
    for(int i = 0; i < n; i++) {
        if((i & 1) == 0) {
            for(int j = 0; j < n - i; j++)
                cout << s[j];
        } else {
            for(int j = n - 1; j >= i; j--)
                cout << s[j];
        }
    }
    return 0;
}