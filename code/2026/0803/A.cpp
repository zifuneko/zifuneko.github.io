#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e6 + 5;
struct frac { 
    int son, mother; 
    bool operator< (const frac &a) const { return son * a.mother < mother * a.son; }
} a[N];
signed main() {
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i].son >> a[i].mother;
    sort(a + 1, a + n + 1);
    
    frac ans = {a[1].son * a[n].mother, a[1].mother * a[n].son};
    // ans = min({ans, a[1]});
    int gcd = __gcd(ans.son, ans.mother); 
    ans.son /= gcd; ans.mother /= gcd;
    cout << ans.son << ' ' << ans.mother;
    return 0;
}
