#include<bits/stdc++.h>
using namespace std;
#define int long long
#define M 110
#define mod 1000000007
int t,n,k;
struct Mat
{
    int w[M][M],W;
    Mat(int x,int op = 0) {
        W = x;
        for(int i = 1;i <= W;++i)
            for(int j = 1;j <= W;++j) w[i][j] = (i == j) * op;
    }    
    Mat operator * (const Mat& b) const {
        Mat res(W,0);
        for(int i = 1;i <= W;++i)
            for(int j = 1;j <= W;++j) 
                for(int k = 1;k <= W;++k)
                    res.w[i][j] = (res.w[i][j] + w[i][k] * b.w[k][j]) % mod;
        return res;
    }
    Mat qpow(int y) {
        Mat res(W,1),x = (*this);
        for(;y > 0;x = x * x,y >>= 1)
            if(y & 1) res = res * x;
        return res;
    }
    friend auto& operator>>(istream& is,Mat &A) {
        for(int i = 1;i <= A.W;++i)
            for(int j = 1;j <= A.W;++j) is>>A.w[i][j];
        return is;
    }
    friend auto& operator<<(ostream& os,const Mat &A) {
        for(int i = 1;i <= A.W;++i) {
            for(int j = 1;j <= A.W;++j) os<<A.w[i][j]<<" ";
            cout<<endl;
        }
        return os;
    }
};
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>k;
    Mat sk(n);
    cin>>sk;
    cout<<sk.qpow(k)<<endl;

    return 0;
}