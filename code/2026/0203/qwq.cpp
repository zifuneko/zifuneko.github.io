
#include<bits/stdc++.h>
#define int long long
using namespace std; 

const int MAX = 105;
const int MOD = 1e8;

int n, k;
struct Mat
{
    int w[MAX][MAX], W; 
    // op = 0：构造全 0 阵
    // op = 1：构造单位阵
    Mat(int x, int op = 0) { // 声明 + 初始化
        W = x; 
        for(int i = 0; i < W; ++i)
            for(int j = 0; j < W; ++j) 
                w[i][j] = (i == j) * op; 
    }

    void set(int x, int op = 0) {
        W = 2;
        w[0][0] = 1;
        w[0][1] = 1;
        w[1][0] = 1;
        w[1][1] = 0;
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

} sk(1); 

signed main()
{
    int a, b; cin >> a >> b;
    n = __gcd(a, b);
    sk.set(n, 0);
    cout << sk.qpow(n-1).w[0][0];

    return 0;
}