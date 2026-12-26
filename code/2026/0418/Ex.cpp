#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; cin >> T;
    while (T--) {
        int N, A, B;
        cin >> N >> A >> B;

        // 判无解
        if (N % 2 == 1 && (A + B) % 2 == 0) {
            cout << "No\n";
            continue;
        }

        cout << "Yes\n";

        vector<pair<int,int>> path;

        // 当前坐标
        int x = 1, y = 1;
        path.push_back({x, y});

        auto go = [&](int nx, int ny) {
            x = nx; y = ny;
            path.push_back({x, y});
        };

        // ========= 偶数 N =========
        if (N % 2 == 0) {

            for (int j = 1; j <= N; j++) {
                if (j % 2 == 1) {
                    // 上 -> 下
                    for (int i = (j == 1 ? 2 : 1); i <= N; i++) {
                        if (i == A && j == B) {
                            // 绕开
                            if (j < N) {
                                go(i, j+1);
                                go(i+1 <= N ? i+1 : i-1, j+1);
                                go(i+1 <= N ? i+1 : i-1, j);
                            }
                            continue;
                        }
                        go(i, j);
                    }
                } else {
                    // 下 -> 上
                    for (int i = N; i >= 1; i--) {
                        if (i == A && j == B) {
                            if (j < N) {
                                go(i, j+1);
                                go(i-1 >= 1 ? i-1 : i+1, j+1);
                                go(i-1 >= 1 ? i-1 : i+1, j);
                            }
                            continue;
                        }
                        go(i, j);
                    }
                }
            }

        } 
        // ========= 奇数 N =========
        else {

            // 先处理前 N-1 列
            for (int j = 1; j <= N-1; j++) {
                if (j % 2 == 1) {
                    for (int i = (j == 1 ? 2 : 1); i <= N; i++) {
                        if (i == A && j == B) continue;
                        go(i, j);
                    }
                } else {
                    for (int i = N; i >= 1; i--) {
                        if (i == A && j == B) continue;
                        go(i, j);
                    }
                }
            }

            // 最后一列直接走
            if (y != N) go(x, N);

            if (x <= N) {
                for (int i = x+1; i <= N; i++) {
                    if (i == A && N == B) continue;
                    go(i, N);
                }
            }
        }

        // 输出方向
        for (int i = 1; i < (int)path.size(); i++) {
            int dx = path[i].first - path[i-1].first;
            int dy = path[i].second - path[i-1].second;

            if (dx == 1) cout << 'D';
            if (dx == -1) cout << 'U';
            if (dy == 1) cout << 'R';
            if (dy == -1) cout << 'L';
        }
        cout << '\n';
    }
}