
#include<bits/stdc++.h>
using namespace std;

const int N = 45;
int n, l[N], C, ans = 0;
bool dp[N][N * N / 3][N * N / 3];
int S(int a, int b, int c) {
    double p = (a + b + c) * 1.0 / 2;
    return sqrt(p * (p - a) * (p - b) * (p - c)) * 100;
}
// O(3^n) -> O(n C^2)
void dfs(int i, int a, int b) {
    if(i == n + 1) return;
    if(dp[i][a][b]) return;
    dp[i][a][b] = 1;
    int c = C - a - b;
    if(a + b > c && a + c > b && b + c > a)  ans = max(ans, S(a, b, c));
    dfs(i + 1, a + l[i], b);
    dfs(i + 1, a, b + l[i]);
    dfs(i + 1, a, b);
}
int main() {
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> l[i], C += l[i];
    dfs(1, 0, 0);
    cout << (ans == 0 ? -1 : ans);
    return 0;
}