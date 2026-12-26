#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
#define M 110
#define mod 1000000007
int n,k,val[N];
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
} sk(100);
bool judge(int x,int y)
{
    int w = x ^ y,num = 0;
    while(w > 0) num += w % 2,w /= 2;
    return num % 3 == 0;
}
int work()
{
    for(int i = 1;i <= n;++i)
        for(int j = 1;j <= n;++j)
            sk.w[i - 1][j - 1] = sk.w[j - 1][i - 1] = judge(val[i],val[j]);

    sk = sk.qpow(k - 1);

    int ans = 0;
    for(int i = 0;i < n;++i)
        for(int j = 0;j < n;++j) ans = (ans + sk.w[i][j]) % mod;
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);
     
    cin>>n>>k;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cout<<work()<<endl;

    return 0;
}