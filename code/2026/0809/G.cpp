#include<bits/stdc++.h>
#define int long long
using namespace std;

// dp[i][j] 表示前 i 个
int dfs(int a, int b, int dep) {
    if(a == 0 || b == 0) return 1;
    if(dep > 20) return 1e9;
    return min(dfs(a - __gcd(a, b), b, dep + 1), dfs(a, b - __gcd(a, b), dep + 1)) + 1;
}
signed main() {
    int T; cin >> T;
    while(T--) {
        int a, b; cin >> a >> b;
        cout << dfs(a, b, 0) << "\n";
    }
    return 0;
}