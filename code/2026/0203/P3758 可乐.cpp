#include<bits/stdc++.h>
using namespace std;
#define int long long
#define M 32
#define mod 2017
int t,n,m,x,y,k;
struct Mat
{
    array<array<int,M>,M> w;
    int W;
    Mat(int x,int op = 0) {
        W = x;
        for(int i = 0;i < W;++i)
            for(int j = 0;j < W;++j) w[i][j] = (i == j) * op;
    }  
    void set(int x,int op = 0) {
        W = x;
        for(int i = 0;i < W;++i)
            for(int j = 0;j < W;++j) w[i][j] = (i == j) * op;
    }      
    Mat operator * (const Mat& b) const {
        Mat res(W,0);
        for(int i = 0;i < W;++i)
            for(int j = 0;j < W;++j) 
                for(int k = 0;k < W;++k)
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
        for(int i = 0;i < A.W;++i)
            for(int j = 0;j < A.W;++j) is>>A.w[i][j];
        return is;
    }
    friend auto& operator<<(ostream& os,const Mat &A) {
        for(int i = 0;i < A.W;++i) {
            for(int j = 0;j < A.W;++j) os<<A.w[i][j]<<" ";
            cout<<endl;
        }
        return os;
    }
} sk(1);
signed main()
{
    ios::sync_with_stdio(false);
     
    cin>>n>>m;
    sk.set(n + 1,1);
    for(int i = 0;i <= n;++i) sk.w[i][0] = 1;
    for(int i = 1;i <= m;++i) {
        cin>>x>>y;
        sk.w[x][y] = sk.w[y][x] = 1;
    }
    cin>>k;

    cout<<sk.qpow(k + 1).w[1][0]<<endl;

    return 0;
}