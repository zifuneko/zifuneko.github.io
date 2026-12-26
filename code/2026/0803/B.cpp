#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    int Q; cin >> Q;
    while(Q--) {
        int x, y, z;

        cin >> x >> y >> z;
        if(z < x) {cout << "NO" << endl; continue;}
        int flag = 0;
        for(int a = 0; a <= x; a++)
            for(int b = 0; b <= x; b++)
                if(((a | b) == x) && abs(a - b) <= y && a + b <= z)
                    { flag = 1; break; }
        cout << (flag ? "YES" : "NO") << endl;
    }
    return 0;
}