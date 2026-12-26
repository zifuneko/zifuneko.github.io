#include<bits/stdc++.h>
#define ll long long int
using namespace std;
string a1, b1;
// const int m = 10007;
long long a, b, c, M, ans;
int k[11000];
int main()
{
    int K;
    cin >> K >> M;
    long long m = M * 10007;
    for(int i = 1 ; i <= K; i++)
    {
        int c; string l; cin >> l >> c;
        for(int i = 1; i <= c; i ++) a1 += l;
    }
    long long N = 0;
    for(char v : a1)
        N = (N * 10 + (v - '0')) % m;

    // for(int i = 0; i <= a1.size(); i++) a = ((a * 10) % m + a1[i] - '0') % m;
    // for(int i = 0; i <= b1.size(); i++) b = ((b * 10) % m + b1[i] - '0') % m;
    // b = m * M;
    // k[1] = 1;
    // for(int i = 2; i <= b; i++)
    //     k[i] = (((-m / i + m) % m) * k[m % i] + m) % m;
    // ans = (a * k[b]) % m;
    // cout << ans;
    cout << N / M;
    return 0;
}
