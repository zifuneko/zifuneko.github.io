#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 998244353;

int qpow(int a, int k) { int res = 1; for(; k; k >>= 1, a = a * a % MOD) if(k & 1) res = res * a % MOD; return res;}
int inv(int a) { return qpow(a, MOD - 2); }
void read(int& x) {
    bool neg = false; x = 0; char ch = 0;
    while (ch < '0' || ch > '9') {
        if (ch == '-') neg = true;
        ch = getchar();
    } if (neg) { while (ch >= '0' && ch <= '9') x = x * 10 + ('0' - ch), ch = getchar();
    } else { while (ch >= '0' && ch <= '9') x = x * 10 + (ch - '0'), ch = getchar(); }
}

void write(int x) {
    bool neg = false;
    if (x < 0) { neg = true; putchar('-'); }
    static int sta[40]; int top = 0;
    do { sta[top++] = x % 10; x /= 10; } while (x);
    if (neg) while (top) putchar('0' - sta[--top]);
    else while (top) putchar('0' + sta[--top]);
}
const int N = 5e6 + 5;
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n; read(n);
    vector<int> a(n + 1);
    for(int i = 0; i <= n; i++) read(a[i]);

    vector<int> p = {1, inv(2), 0};
    int pre = p[a[0]];
    int sum = 0;
    for(int i = 1, pw = 1; i <= n; i++, (pw <<= 1) %= MOD) 
        sum = (sum + pre * p[a[i]]) % MOD,
        pre = (pre + (pre + p[a[i]] * pw) % MOD * p[1]) % MOD;

    int cnt = (qpow(2, n) - 1 + MOD) % MOD;
    write((cnt - sum + MOD) % MOD * qpow(cnt, MOD - 2) % MOD);
    return 0;
}