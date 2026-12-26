
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int INF = 1e18;
signed main()
{
    int H, W; cin >> H >> W;
    vector<string> S(H);
    for(int i = 0; i < H; i++) cin >> S[i];
    vector<vector<int>> d(H, vector<int>(W, INF));
    queue<pair<int, int>> q;
    int dx[8] = {-1,-1,-1,0,0,1,1,1};
    int dy[8] = {-1,0,1,-1,1,-1,0,1};
    int wtflag = 0;
    for(int i = 0; i < H; i++) {
        for(int j = 0; j < W; j++) {
            if(S[i][j] == '.') wtflag++;
            bool flag = false;
            for(int k = 0; k < 8; k++) {
                int nx = i + dx[k], ny = j + dy[k];
                if(nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
                if(S[nx][ny] != S[i][j]) {
                    flag = true;
                    break;
                }
            }
            if(flag) d[i][j] = 0, q.push({i, j});
        }
    }
    if(wtflag == 0) {
        for(int i = 0; i < H; i++) {
            for(int j = 0; j < W; j++) cout << '.';
            cout << endl;
        }
        return 0;
    }
    
    while(!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for(int k = 0; k < 8; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if(nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
            if(d[nx][ny] > d[x][y] + 1) {
                d[nx][ny] = d[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }
    for(int i = 0; i < H; i++) {
        for(int j = 0; j < W; j++) 
        {
            char c = S[i][j];
            if(d[i][j] != INF && d[i][j] % 2 == 1)
                c = (c == '#' ? '.' : '#');
            cout << c;
        }
        cout << endl;
    }
        
    return 0;
}