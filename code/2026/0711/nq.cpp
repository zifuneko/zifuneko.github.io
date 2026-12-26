#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int N = 1e6 + 5;
ll a[N];

int main() {
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    for(int i = 1; i <= n; i++) cin >> a[i];
    while(q--) {
        int l, r; cin >> l >> r;
        vector<ll> p;
        for(int i = l; i <= r; i++) p.push_back(a[i]);
        vector<ll> tmp = p;
        int flag = 0;
        do {
            flag = 0;
            for(int i = 1; i < p.size() - 1; i++)
                if(p[i - 1] > p[i] && p[i + 1] > p[i])
                    tmp[i] = max(p[i - 1], p[i + 1]), flag = 1;
            p = tmp;
            for(int v : p) cout << v << ' '; cout << endl;
        } while(flag);
        cout << accumulate(p.begin(), p.end(), 0ll) << endl;
    }
    return 0;
}
