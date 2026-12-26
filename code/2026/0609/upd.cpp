#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e4 + 5;
int n, p, rk[MAX], cnt[30], st[30], lf[MAX];
string s;

int main()
{
    cin >> n >> s >> p;
    for(int i = 0; i < n; i++) rk[i] = ++cnt[s[i] - 'a'];
    st[0] = 0;
    for(int i = 1; i < 26; i++) st[i] = st[i - 1] + cnt[i - 1];
    for(int i = 0; i < n; i++) lf[i] = st[s[i] - 'a'] + rk[i] - 1;
    string ans(n, ' '); int cur = p - 1;
    for(int i = n - 1; i >= 0; i--) ans[i] = s[cur], cur = lf[cur];
    cout << ans;
    return 0;
}