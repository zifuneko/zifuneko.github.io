
#include<bits/stdc++.h>
using namespace std;
#define int long long

char c[55][55];
signed main() {
    cin.tie(0)->ios::sync_with_stdio(false);
    int H, W; cin >> H >> W;
    int minx = INT_MAX, miny = INT_MAX, maxx = 0, maxy = 0;
    for(int i = 1; i <= H; ++i)
        for(int j = 1; j <= W; j++) {
            cin >> c[i][j];
            if(c[i][j] == '#') {
                minx = min(minx, i);
                miny = min(miny, j);
                maxx = max(maxx, i);
                maxy = max(maxy, j);
            }
        }
    for(int i = minx; i <= maxx; ++i){
        for(int j = miny; j <= maxy; j++) cout << c[i][j];
        cout << endl;
    }
    return 0;
}

