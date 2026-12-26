#include<bits/stdc++.h>
#define int long long
using namespace std;

int exgcd(int a, int b, int &x, int &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    int d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}

int CRT(int k, int *a, int *r) {
    __int128 n = 1, ans = 0;
    for(int i = 1; i <= k; i++) n *= r[i];
    for(int i = 1; i <= k; i++) {
        __int128 m = n / r[i]; int b, y;
        exgcd((int)m, r[i], b, y);
        b = (b % r[i] + r[i]) % r[i];
        ans = (ans + (__int128)(a[i] * m * b) % n) % n;
    }
    return (int)(ans % n + n) % n;
}

signed main() {
    int n; cin >> n;
    int a[15], r[15];
    for(int i = 1; i <= n; i++) cin >> r[i] >> a[i];
    cout << CRT(n, a, r) << endl;
    return 0;
}