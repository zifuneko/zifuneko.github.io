#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;

    vector<string> S(H);
    for (int i = 0; i < H; i++) cin >> S[i];

    const long long INF = 1e18;

    vector<vector<long long>> dist(H, vector<long long>(W, INF));
    queue<pair<int,int>> q;

    int dx[8] = {-1,-1,-1,0,0,1,1,1};
    int dy[8] = {-1,0,1,-1,1,-1,0,1};

    // 所有与异色格相邻的点作为 BFS 源点
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {

            bool source = false;

            for (int k = 0; k < 8; k++) {
                int ni = i + dx[k];
                int nj = j + dy[k];

                if (ni < 0 || ni >= H || nj < 0 || nj >= W) continue;

                if (S[ni][nj] != S[i][j]) {
                    source = true;
                    break;
                }
            }

            if (source) {
                dist[i][j] = 0;
                q.push({i, j});
            }
        }
    }

    // 多源 BFS
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int k = 0; k < 8; k++) {
            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx < 0 || nx >= H || ny < 0 || ny >= W) continue;

            if (dist[nx][ny] > dist[x][y] + 1) {
                dist[nx][ny] = dist[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }

    // T = 10^100，是偶数
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {

            char cur = S[i][j];

            if (dist[i][j] != INF) {
                // 最终是否翻色只看 dist 奇偶
                if ((dist[i][j] & 1) == 0) {
                    cur = (cur == '#') ? '.' : '#';
                }
            }

            cout << cur;
        }
        cout << '\n';
    }

    return 0;
}