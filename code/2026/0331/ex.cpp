#include<bits/stdc++.h>
using namespace std;

int MOD;
int qpow(int base, int power) {
    int res = 1;
    for(; power > 0; base = (base * base) % MOD, power >>= 1)
        if(power & 1) res = (res * base) % MOD;
    return res;
}
int inv1(int p) { return qpow(p, MOD - 2); }

int exgcd(int a, int b, int &x, int &y) 
{
    if(b == 0) { x = 1; y = 0; return a; }
    int d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}

int inv2(int a)
{
    int x, y;
    exgcd(a, MOD, x, y);
    return (x + MOD) % MOD;
}

int main() {
    int a, b;
    cin >> a >> b; MOD = b;

    cout << inv2(a);
    return 0;
}