#include <bits/stdc++.h>
#define int long long
using namespace std;

struct frac {
    int s, m;
    bool operator< (const frac x) const { return s * x.m < x.s * m; }
};
signed main() {
    int n; cin >> n;
    vector<int> a(n + 1), pre(n + 1), suf(n + 2);
    vector<frac> p;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) if(a[i] == 0) pre[i] = pre[i - 1] + 1;
    for(int i = n; i >= 1; i--) if(a[i] == 0) suf[i] = suf[i + 1] + 1;
    for(int i = 1; i <= n; i++)
        if(a[i]) p.push_back({a[i], pre[i - 1] + suf[i + 1] + 1});
    sort(p.begin(), p.end());
    int g = __gcd(p[0].s, p[0].m);
    cout << p[0].s / g << ' ' << p[0].m / g;
    return 0;
}