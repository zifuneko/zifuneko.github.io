#include<bits/stdc++.h>
using namespace std;

/*
由于 N \le 9，要记录哪些被选过了，考虑直接将哪些被选过了记入一维（想错）
问题弱化，如果只走一次，那么 dp[i][j] 表示走到 (i, j) 获得的最大和。
走两次就升两维，dp[i][j][k][l] 表示第一次走到 (i, j)，第二次走到 (k, l) 获得的最大和。
如果出现走到同一个点，那么就将第二次走的时候的权值删除
*/

const int N = 10;
int dp[N][N][N][N], v[N][N];
int main() {
    int n; cin >> n;
    int x, y, w; cin >> x >> y >> w;
    while(x || y || w) {
        v[x][y] = w;
        cin >> x >> y >> w;
    }
    for(int i = 1; i <= n; i++)
    for(int j = 1; j <= n; j++)
    for(int k = 1; k <= n; k++)
    for(int l = 1; l <= n; l++)
    dp[i][j][k][l] = max({dp[i - 1][j][k - 1][l], dp[i][j - 1][k - 1][l], dp[i - 1][j][k][l - 1], dp[i][j - 1][k][l - 1]}) + v[i][j] + (i == k && j == l ? 0 : v[k][l]);
    cout << dp[n][n][n][n];
    return 0;
}