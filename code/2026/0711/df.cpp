#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 205;
int a[N], n, m, k;
// [u, v]
int choose[N];
void dfs(int u, int p, int kind) {
    for(int v = u; v <= n - p + 1; v++) {

    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin >> n >> m >> k;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= min(i, k); j++)
            for(int l = 1; i <= n; i++)
                if(a[i])
    }

    return 0;
}
