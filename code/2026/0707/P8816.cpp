
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
const int INF = 1e18;
int n, m, q, lb[N], A[N], B[N];
void preLog() { lb[1] = 0; lb[2] = 1; for(int i = 3; i < N; i++) lb[i] = lb[i / 2] + 1; }
struct ST {
    int minNeg[N][30], minPos[N][30], maxNeg[N][30], maxPos[N][30], st[N][30];
    void init(int n, int *a) {
        for(int i = 1; i <= n; i++) 
            minNeg[i][0] = (a[i] < 0 ? a[i] : INF),
            maxNeg[i][0] = (a[i] < 0 ? a[i] : -INF),
            minPos[i][0] = (a[i] >= 0 ? a[i] : INF),
            maxPos[i][0] = (a[i] >= 0 ? a[i] : -INF),
            st[i][0] = a[i];
        for(int j = 1; (1 << j) <= n; j++)
            for(int i = 1; i + (1 << (j - 1)) - 1 <= n; i++)
                minNeg[i][j] = min(minNeg[i][j - 1], minNeg[i + (1 << j)][j - 1]),
                maxNeg[i][j] = max(maxNeg[i][j - 1], maxNeg[i + (1 << j)][j - 1]),
                minPos[i][j] = min(minPos[i][j - 1], minPos[i + (1 << j)][j - 1]),
                maxPos[i][j] = max(maxPos[i][j - 1], maxPos[i + (1 << j)][j - 1]),
                st[i][j] = max(st[i][j - 1], st[i + (1 << j)][j - 1]);
    }

    vector<int> query(int l, int r) { 
        int s = lb[r - l + 1];
        return { min(minNeg[l][s], minNeg[r - (1 << s) + 1][s]), (max(maxNeg[l][s], maxNeg[r - (1 << s) + 1][s])), min(minPos[l][s], minPos[r - (1 << s) + 1][s]), max(maxPos[l][s], maxPos[r - (1 << s) + 1][s]) }; 
    }
    int query1(int l, int r) { return min(minNeg[l][lb[r - l + 1]], minNeg[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
    int query2(int l, int r) { return max(maxNeg[l][lb[r - l + 1]], maxNeg[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
    int query3(int l, int r) { return min(minPos[l][lb[r - l + 1]], minPos[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
    int query4(int l, int r) { return max(maxPos[l][lb[r - l + 1]], maxPos[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
} sta, stb;

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> m >> q;
    for(int i = 1; i <= n; i++) cin >> A[i];
    for(int i = 1; i <= m; i++) cin >> B[i];
    preLog();
    sta.init(n, A);
    stb.init(m, B);
    while(q--) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        int ans = -INF;
        for(int i : sta.query(l1, r1))
            for(int j : stb.query(l2, r2))
                if(i != -INF && j != -INF && i != INF && j != INF)
                    ans = max(ans, i * j);
        cout << ans << endl;
    }
    return 0;
}




