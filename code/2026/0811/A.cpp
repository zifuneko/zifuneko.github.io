#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;
const int N = 1e6 + 5;
int n, dp[N], t[105];

struct Mat {
    int w[100][100], W; 
    // op = 0：构造全 0 阵
    // op = 1：构造单位阵
    Mat(int x, int op = 0) { // 声明 + 初始化
        W = x; 
        for(int i = 0; i < W; ++i)
            for(int j = 0; j < W; ++j) 
            	w[i][j] = (i == j) * op; 
    }

    Mat operator * (const Mat& b) const { // 乘法
        Mat res(W, 0); 
        for(int i = 0; i < W; ++i) // 行
            for(int j = 0; j < W; ++j) // 列 
                for(int k = 0; k < W; ++k)
                    res.w[i][j] = (res.w[i][j] + w[i][k] * b.w[k][j]) % MOD; 
        return res; 
    }

    Mat qpow(int y) { // 快速幂
        Mat res(W, 1), x = (*this); 
        for(; y > 0; x = x * x, y >>= 1)
            if(y & 1) res = res * x;
        return res; 
    }

    friend auto& operator>>(istream& is, Mat &A) {
        for(int i = 0; i < A.W; ++i)
            for(int j = 0; j < A.W; ++j) 
            	is >> A.w[i][j]; 
        return is; 
    }

    friend auto& operator<<(ostream& os, const Mat &A) {
        for(int i = 0; i < A.W; ++i) {
            for(int j = 0; j < A.W; ++j) 
            	os << A.w[i][j] << " "; 
            cout << endl; 
        }
        return os; 
    }
} sk(100, 0); 

signed main() {
    cin >> n;
    int S; cin >> S; for(int i = 1; i <= S; i++) { int a; cin >> a; t[a]++; } 
    int F; cin >> F; for(int i = 1; i <= F; i++) { int a; cin >> a; if(t[a]) t[a] = 200; }
    vector<int> v; for(int i = 1; i <= 100; i++) if(t[i] == 200) v.push_back(i);

    // 设 dp[i] 表示长度为 i 的块的方案数
    if(n <= 100) {
        dp[0] = 1;
        for(int i = 1; i <= n; i++) 
            for(int t : v) if(i - t >= 0) 
                dp[i] = (dp[i] + dp[i - t]) % MOD;
        cout << dp[n];
        return 0;
    }
    dp[0] = 1;
    for(int t : v) sk.w[0][t - 1]++;
    for(int i = 1; i < 100; i++) sk.w[i][i - 1] = 1;
    for(int i = 0; i < 100; i++) 
        for(int t : v) if(i - t >= 0) 
            dp[i] = (dp[i] + dp[i - t]) % MOD;
    Mat res = sk.qpow(n - 99);
    int ans = 0;
    for(int i = 0; i < 100; i++)
        ans = (ans + res.w[0][i] * dp[99 - i]) % MOD;
    cout << ans;

    return 0;
}