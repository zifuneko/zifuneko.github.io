#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

struct SparseTable {
    int n, LG;
    vector<vector<int>> st;
    vector<int> lg;

    SparseTable() {}

    SparseTable(const vector<int>& a, bool isMax) {
        n = (int)a.size() - 1;

        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++)
            lg[i] = lg[i >> 1] + 1;

        LG = lg[n] + 1;
        st.assign(LG, vector<int>(n + 1));

        for (int i = 1; i <= n; i++)
            st[0][i] = a[i];

        for (int k = 1; k < LG; k++) {
            for (int i = 1; i + (1 << k) - 1 <= n; i++) {
                if (isMax)
                    st[k][i] =
                        max(st[k - 1][i],
                            st[k - 1][i + (1 << (k - 1))]);
                else
                    st[k][i] =
                        min(st[k - 1][i],
                            st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    int queryMax(int l, int r) {
        int k = lg[r - l + 1];
        return max(st[k][l],
                   st[k][r - (1 << k) + 1]);
    }

    int queryMin(int l, int r) {
        int k = lg[r - l + 1];
        return min(st[k][l],
                   st[k][r - (1 << k) + 1]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> a[i];

        vector<int> pre(n + 1, 0);
        vector<int> last(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            pre[i] = last[a[i]];
            last[a[i]] = i;
        }

        SparseTable stMin(a, false);
        SparseTable stMax(a, true);
        SparseTable stPre(pre, true);

        int answer = 0;

        for (int len = n / 2; len >= 1; len--) {

            vector<int> minPos(n + 2, INF);
            vector<int> maxPos(n + 2, -INF);

            for (int l = 1; l + len - 1 <= n; l++) {
                int r = l + len - 1;

                int mn = stMin.queryMin(l, r);
                int mx = stMax.queryMax(l, r);

                if (mx - mn + 1 != len)
                    continue;

                if (stPre.queryMax(l, r) >= l)
                    continue;

                minPos[mn] = min(minPos[mn], l);
                maxPos[mn] = max(maxPos[mn], l);
            }

            bool ok = false;

            for (int mn = 1; mn + 2 * len - 1 <= n; mn++) {

                if (maxPos[mn] == -INF)
                    continue;

                if (maxPos[mn + len] == -INF)
                    continue;

                if (maxPos[mn] - minPos[mn + len] >= len ||
                    maxPos[mn + len] - minPos[mn] >= len) {
                    ok = true;
                    break;
                }
            }

            if (ok) {
                answer = len;
                break;
            }
        }

        cout << answer << '\n';
    }
}