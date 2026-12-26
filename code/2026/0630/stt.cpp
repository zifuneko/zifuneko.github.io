#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e6 + 5;
const int MOD = 19930726;

int d[N], num[N], diff[N];

void manacher(string f, int n)
{
    string s = "(#";
    for(auto c : f) s += c, s += '#';
    s += ')';
    for(int i = 1, l = 0, r = 0; i < s.size() - 1; i++) {
        int len = (i < r) ? min(d[l + r - i], r - i + 1) : 1;
        while(s[i - len] == s[i + len]) ++len;
        d[i] = --len;
        if(i + len > r) r = i + len, l = i - len;
        
        if(i % 2 == 0) {  // 对应原字符串中的字符位置
            diff[1]++;
            diff[d[i] + 2]--;
        }
    }
    
    // 计算每个长度的回文串数量
    int cnt = 0;
    for(int i = 1; i <= n; i += 2) {  // 只考虑奇数长度
        cnt += diff[i];
        num[i] = cnt;
    }
}

int qpow(int a, int p) {
    int res = 1;
    a %= MOD;
    for(; p; p >>= 1, a = (a * a) % MOD) 
        if(p & 1) res = (res * a) % MOD;
    return res;
}

signed main() {
    cin.tie(0)->ios::sync_with_stdio(0);
    
    int n, K;
    cin >> n >> K;
    string s; 
    cin >> s;
    
    manacher(s, n);
    
    int ans = 1;
    // 从大到小遍历奇数长度
    for(int i = n; i >= 1 && K > 0; i -= 2) {
        if(!num[i]) continue;
        int take = min(K, num[i]);
        ans = ans * qpow(i, take) % MOD;
        K -= take;
    }
    
    if(K > 0) cout << -1;
    else cout << ans;
    
    return 0;
}