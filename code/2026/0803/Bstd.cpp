#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int Q; cin >> Q;
    while(Q--) {
        int x, y, z;
        cin >> x >> y >> z;
        if(z < x) { cout << "NO" << endl; continue; }
        int a = x, b = 0, flag = 0;
        for(int i = 30; i >= 0; i--) {
            if(abs(a - b) <= y && a + b <= z && a != b) { flag = 1; break; }
            if(abs(a - b) > y && (x & (1 << i))) {
                if(a + b + (1 << i) <= z) b += (1 << i);
                else a -= (1 << i), b += (1 << i);
            }
        }
        cout << (flag ? "YES" : "NO") << endl;
    }
    return 0;
}