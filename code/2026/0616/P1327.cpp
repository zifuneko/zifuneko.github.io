
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5;
map<int, int> t;
int a[N], b[N], n, ans = 0;
signed main() {
    ios::sync_with_stdio(false);
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i], b[i] = a[i], t[a[i]] = i;
    sort(b + 1, b + n + 1);
    for(int i = 1; i <= n; i++) {
        if(a[i] != b[i]) {
            ans++;
            t[a[i]] = t[b[i]];
            a[t[b[i]]] = a[i];
        }
    }
    cout << ans;
    return 0;
}