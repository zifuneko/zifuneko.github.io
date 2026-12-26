#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e6 + 5;
int c[MAX];
signed main()
{
    ios::sync_with_stdio(false);
    int N, D; cin >> N >> D;
    for(int i = 1; i <= N; i++) {
        int s, t; cin >> s >> t;
        if(s > t - D) continue;
        c[s]++, c[t - D + 1]--;
    }
    int ans = 0, cnt = 0;
    for(int i = 1; i <= MAX - 5; i++)
        cnt += c[i], ans += cnt * (cnt - 1) / 2;
    cout << ans;
    
    return 0;
}

