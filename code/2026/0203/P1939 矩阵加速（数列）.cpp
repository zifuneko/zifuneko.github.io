#include<bits/stdc++.h>
using namespace std;
#define int long long
#define M 3
#define mod 1000000007
int t,n;
struct Mat
{
    array<array<int,M>,M> w;
    int W;
    Mat(int x,int op = 0) {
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
} sk(3);
signed main()
{
    ios::sync_with_stdio(false);
     
    cin>>t;
    while(t--) {
        cin>>n;
        sk.w = {{{1,0,1},{1,0,0},{0,1,0}}};
        cout<<sk.qpow(n - 1).w[0][0]<<endl;
    }

    return 0;
}