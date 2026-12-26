#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 505;
int a[MAX][MAX], f[MAX][MAX];
signed main()
{
    int H, W, K; cin >> H >> W >> K;
    for(int i = 1; i <= H; i++)
        for(int j = 1; j <= W; j++) {
            char c; cin >> c;
            a[i][j] = c - '0';
        }
    int ans = 0;
    for(int top = 1; top <= H; top++)
    {
        vector<int> col(W + 1, 0);
        for(int bottom = top; bottom <= H; bottom++)
        {
            for(int j = 1; j <= W; j++) col[j] += a[bottom][j];
            unordered_map<int, int> cnt;
            cnt.reserve(W + 1);
            cnt[0] = 1;
            int q = 0;
            for(int j = 1; j <= W; j++) {
                q += col[j];
                if(cnt.find(q - K) != cnt.end()) ans += cnt[q - K];
                cnt[q]++;
            }
        }
    }
        
    cout << ans;
    return 0;
}