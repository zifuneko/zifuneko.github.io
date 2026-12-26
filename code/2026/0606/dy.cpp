#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 505;
int a[MAX][MAX], q[MAX][MAX];
signed main()
{
    int H, W, K; cin >> H >> W >> K;
    for(int i = 1; i <= H; i++)
        for(int j = 1; j <= W; j++) {
            char c; cin >> c;
            a[i][j] = c - '0';
            q[i][j] = q[i - 1][j] + q[i][j - 1] - q[i - 1][j - 1] + a[i][j];
        }
    int ans = 0, siz = 0;
    while(++siz <= min(H, W))
        for(int i = 1; i <= H; i++) 
            for(int j = 1; j <= W; j++) {
                int x = i + siz - 1, y = j + siz - 1;
                if(x > H || y > W) continue;
                int sum = q[x][y] - q[i - 1][y] - q[x][j - 1] + q[i - 1][j - 1];
                if(sum == K) ans++;
            }
        
    cout << ans;
    return 0;
}