
#include<bits/stdc++.h>
#include<chrono>
using namespace std;

int dir[2] = {-1, 1};
signed main() {
    // freopen("gen.out", "w", stdout);
    mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
    cout << 10 << '\n';
    for(int i = 1; i <= 10; i++) {
        int n = rnd() % 107;
        cout << n << '\n';
        for(int i = 1; i <= n; i++) cout << int(rnd() % 19937) * dir[rnd() % 2] << ' ';
        cout << '\n';
    }
    return 0;
}