#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 5;
int t[700][N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        vector<int> a(n), b(n);
        for(int i = 0; i < n; i++) cin >> a[i];
        for(int i = 0; i < n; i++) {
            cin >> b[i]; 
            if(a[i] < 700) t[a[i]][b[i]]++;
        }
        // vector<pair<int, int>> tmp(n);
        // for(int i = 0; i < n; i++) tmp[i] = {a[i], i};
        // sort(tmp.begin(), tmp.end());
        int ans = 0;
        // a[i] * a[j] = b[i] + b[j] -> b[i] = a[i] * a[j] - b[j]
        for(int i = 0; i * i <= 2 * n; i++) // i : a[i];
            for(int j = 0; j < n; j++) // a[j], b[j];
                ans += t[i][i * a[j] - b[j]];
        cout << ans << endl;
        memset(t, 0, sizeof t);
    }
    return 0;
}