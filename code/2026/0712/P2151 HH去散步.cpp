#include<bits/stdc++.h>
using namespace std;
#define int long long
#define M 130
#define mod 45989
int n,m,t,a,b,u,v,cnt;
pair<int,int> e[M];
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
     
    cin>>n>>m>>t>>a>>b;

    e[++cnt] = {-1,a};
    for(int i = 1;i <= m;++i) {
        cin>>u>>v;
        e[++cnt] = {u,v};
        e[++cnt] = {v,u};
    }

    sk.set(cnt + 1);
    for(int i = 1;i <= cnt;++i)
        for(int j = 1;j <= cnt;++j)
            if(i != j && i != (j ^ 1) && e[i].second == e[j].first) sk.w[i][j] = 1;

    sk = sk.qpow(t);

    int ans = 0;
    for(int i = 1;i <= cnt;++i)
        if(e[i].second == b) ans += sk.w[1][i]; 
    cout<<ans % mod<<endl;

    return 0;
} 