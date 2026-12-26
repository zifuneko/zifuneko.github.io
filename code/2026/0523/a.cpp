
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int x; cin >> x;
    string s = "HelloWorld";
    for(int i = 0; i < s.size(); i++) {
        if(i == x - 1) continue;
        cout << s[i];
    }
    return 0;
}