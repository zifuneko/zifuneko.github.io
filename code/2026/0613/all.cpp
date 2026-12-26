
#include <bits/stdc++.h>
using namespace std;
#define int long long

namespace ver1 {
    vector<int> p(11, 0);
    bool judge(int a, int b) {
        int x = b, len = 0; while(x) len++, x /= 10;
        a = a * p[len] + b;
        int y = a, c = 0;
        while(y) c = c * 10 + y % 10, y /= 10;
        if(a == c) return 1;
        return 0;
    }

    void main(int T)
    {
        ios::sync_with_stdio(false);
        p[0] = 1; for(int i = 1; i <= 10; i++) p[i] = p[i - 1] * 10;
        // int l, r; cin >> l >> r; cout << judge(l, r);
        while(T--) {
            int n; cin >> n;
            vector<int> a(n + 1);
            for(int i = 1; i <= n; i++) cin >> a[i];
            int ans = 0;
            for(int i = 1; i <= n; i++)
                for(int d = 1; d < p[a[i]]; d++)
                    if(judge(i, d)) ans++;
            cout << ans << endl;
        }
    }
}

namespace ver2 {
    vector<int> p(11, 0);
    int lenx(int x) { int len = 0; while(x) len++, x /= 10; return len; }

    bool judge(int a, int b) {
        int x = b, len = 0; while(x) len++, x /= 10;
        a = a * p[len] + b;
        int y = a, c = 0;
        while(y) c = c * 10 + y % 10, y /= 10;
        if(a == c) return 1;
        return 0;
    }

    // bool judgel(int u, int l) {
    //     int siz = lenx(u) - l;
    //     int i = lenx(u) - l;
    //     int a = u, b = 0;
    //     while(i) b = b * 10 + a % 10, a /= 10, i--;
    //     if(lenx(b) < siz) return 0;
    //     int c = b, d = 0;
    //     while(c) d = d * 10 + c % 10, c /= 10;
    //     if(b == d) return 1;
    //     else return 0;
    // }

    bool judgel(int u, int le)
    {
        string s = to_string(u);
        int siz = s.size();
        if (s[siz - le] == '0') return false;
        int l = 0, r = siz - le - 1;
        while (l < r) {
            if (s[l] != s[r]) return false;
            l++; r--;
        }
        return true;
    }

    void main(int T)
    {
        ios::sync_with_stdio(false);
        p[0] = 1; for(int i = 1; i <= 10; i++) p[i] = p[i - 1] * 10;
        // int l, r; cin >> l >> r; cout << judgel(l, r);
        while(T--) {
            int n; cin >> n;
            vector<int> a(n + 1);
            for(int i = 1; i <= n; i++) cin >> a[i];
            int ans = 0;
            for(int i = 1; i <= n; i++)
                for(int j = 1; j <= a[i]; j++)
                    if(lenx(i) >= j) ans += judgel(i, j);
                    else ans += 9 * p[(j - lenx(i) - 1) / 2];
            cout << ans << endl;
        }
    }
}

signed main() {
    int T, c; cin >> T >> c;
    if(c == 1) ver1::main(T);
    else ver2::main(T);
    return 0;
}