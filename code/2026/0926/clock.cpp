#include<bits/stdc++.h>
using namespace std;
#define int long long
ifstream fin("clock.in");
ofstream fout("clock.out");

const int N = 1e3 + 5;
int a[N][N], q[N][N];

int query(int x_1, int y_1, int x_2, int y_2) {
    return q[x_2][y_2] ^ q[x_2][y_1] ^ q[x_1][y_2] ^ q[x_1][y_1];
}

signed main() {
    // int t0 = clock();
    int n, m, Q;
    fin >> n >> m >> Q;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            fin >> a[i][j];
            q[i][j] = q[i - 1][j] ^ q[i][j - 1] ^ q[i - 1][j - 1] ^ a[i][j];
        }
    while(Q--) {
        int x_1, y_1, x_2, y_2;
        fin >> x_1 >> y_1 >> x_2 >> y_2;
        int ans = 0;
        for(; (x_2 - x_1) >= 0 && (y_2 - y_1) >= 0; x_1++, x_2--, y_1++, y_2--)
            ans ^= query(x_1 - 1, y_1 - 1, x_2, y_2);
        fout << ans << "\n";
    }
    // cout << (clock() - t0) * 1.0 / CLOCKS_PER_SEC;
    return 0;
}