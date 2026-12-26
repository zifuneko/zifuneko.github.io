
#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main()
{
    int H, W; cin >> H >> W;
    vector<vector<int>> S(H, vector<int>(W));
    vector<vector<int>> db(H, vector<int>(W, 1e9));
    vector<vector<int>> dw(H, vector<int>(W, 1e9));
    queue<pair<int, int>> qb;
    queue<pair<int, int>> qw;
    for(int i = 0; i < H; i++)
        for(int j = 0; j < W; j++) {
            char x; cin >> x;
            if(x == '#') S[i][j] = 1, qb.push({i, j}), db[i][j] = 0;
            else S[i][j] = 0, qw.push({i, j}), dw[i][j] = 0;
        }
    if(qb.empty() || qw.empty()) {
        for(int i = 0; i < H; i++) {
            for(int j = 0; j < W; j++) cout << '.';
            cout << endl;
        }
        return 0;
    }
    vector<int> dx = {-1, -1, -1, 0, 0, 1, 1, 1};
    vector<int> dy = {-1, 0, 1, -1, 1, -1, 0, 1};
    while(!qb.empty()) {
        auto [x, y] = qb.front(); qb.pop();
        for(int i = 0; i < 8; i++) {
            int tx = x + dx[i], ty = y + dy[i];
            if(tx < 0 || tx >= H || ty < 0 || ty >= W) continue;
            if(db[tx][ty] > db[x][y] + 1) {
                db[tx][ty] = db[x][y] + 1;
                qb.push({tx, ty});
            }
        }
    }
    while(!qw.empty()) {
        auto [x, y] = qw.front(); qw.pop();
        for(int i = 0; i < 8; i++) {
            int tx = x + dx[i], ty = y + dy[i];
            if(tx < 0 || tx >= H || ty < 0 || ty >= W) continue;
            if(dw[tx][ty] > dw[x][y] + 1) {
                dw[tx][ty] = dw[x][y] + 1;
                qw.push({tx, ty});
            }
        }
    }
    for(int i = 0; i < H; i++) {
        for(int j = 0; j < W; j++) 
            if(S[i][j] == 1) cout << (dw[i][j] % 2 == 0 ? '#' : '.');
            else cout << (db[i][j] % 2 == 0 ? '#' : '.');
        cout << endl;
    }
        
    return 0;
}