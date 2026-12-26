
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
const int INF = 0x3f3f3f3f3f3f3f3f;
int n, m, q, lb[N], A[N], B[N];
void preLog() { lb[1] = 0; lb[2] = 1; for(int i = 3; i < N; i++) lb[i] = lb[i / 2] + 1; }
struct ST {
    int minNeg[N][30], minPos[N][30], maxNeg[N][30], maxPos[N][30], stp[N][30], stn[N][30];
    void init(int n, int *a) {
        memset(minNeg, 0x3f, sizeof minNeg);
        memset(minPos, 0x3f, sizeof minPos);
        memset(stn, 0x3f, sizeof stn);
        fill(&maxNeg[0][0], &maxNeg[0][0] + N * 30, -INF);
        fill(&maxPos[0][0], &maxPos[0][0] + N * 30, -INF);
        fill(&stp[0][0],    &stp[0][0]    + N * 30, -INF);
        for(int i = 1; i <= n; i++) 
            minNeg[i][0] = (a[i] < 0 ? a[i] : INF),
            maxNeg[i][0] = (a[i] < 0 ? a[i] : -INF),
            minPos[i][0] = (a[i] >= 0 ? a[i] : INF),
            maxPos[i][0] = (a[i] >= 0 ? a[i] : -INF),
            stp[i][0] = a[i],
            stn[i][0] = a[i];
        for(int j = 1; (1 << j) <= n; j++)
            for(int i = 1; i + (1 << j) - 1 <= n; i++)
                minNeg[i][j] = min(minNeg[i][j - 1], minNeg[i + (1 << (j - 1))][j - 1]),
                maxNeg[i][j] = max(maxNeg[i][j - 1], maxNeg[i + (1 << (j - 1))][j - 1]),
                minPos[i][j] = min(minPos[i][j - 1], minPos[i + (1 << (j - 1))][j - 1]),
                maxPos[i][j] = max(maxPos[i][j - 1], maxPos[i + (1 << (j - 1))][j - 1]),
                stp[i][j] = max(stp[i][j - 1], stp[i + (1 << (j - 1))][j - 1]),
                stn[i][j] = min(stn[i][j - 1], stn[i + (1 << (j - 1))][j - 1]);
    }

    vector<int> query(int l, int r) { 
        int s = lb[r - l + 1];
        return { min(minNeg[l][s], minNeg[r - (1 << s) + 1][s]), (max(maxNeg[l][s], maxNeg[r - (1 << s) + 1][s])), min(minPos[l][s], minPos[r - (1 << s) + 1][s]), max(maxPos[l][s], maxPos[r - (1 << s) + 1][s]) }; 
    }
    int query1(int l, int r) { return min(minNeg[l][lb[r - l + 1]], minNeg[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
    int query2(int l, int r) { return max(maxNeg[l][lb[r - l + 1]], maxNeg[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
    int query3(int l, int r) { return min(minPos[l][lb[r - l + 1]], minPos[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
    int query4(int l, int r) { return max(maxPos[l][lb[r - l + 1]], maxPos[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
    int qp(int l, int r) { return max(stp[l][lb[r - l + 1]], stp[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
    int qn(int l, int r) { return min(stn[l][lb[r - l + 1]], stn[r - (1 << lb[r - l + 1]) + 1][lb[r - l + 1]]); }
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

        if(sta.qn(l1, r1) >= 0) {
            if(stb.qn(l2, r2) >= 0) cout << sta.qp(l1, r1) * stb.qn(l2, r2) << '\n';
            else cout << sta.qn(l1, r1) * stb.qn(l2, r2) << '\n';
        } else if(sta.qp(l1, r1) < 0) {
            if(stb.qp(l2, r2) < 0) cout << sta.qn(l1, r1) * stb.qp(l2, r2) << '\n';
            else cout << sta.qp(l1, r1) * stb.qn(l2, r2) << '\n';
        } else {
            if(stb.qn(l2, r2) >= 0) cout << sta.qp(l1, r1) * stb.qn(l2, r2) << '\n';
            else if(stb.qp(l2, r2) < 0) cout << sta.qn(l1, r1) * stb.qp(l2, r2) << '\n';
            else {
                int ans = -INF;
                if(sta.query2(l1, r1) != -INF) ans = max(ans, sta.query2(l1, r1) * stb.qp(l2, r2));
                if(sta.query3(l1, r1) != INF) ans = max(ans, sta.query3(l1, r1) * stb.qn(l2, r2));
                cout << ans << "\n";
            }
        }
        // if(sta.query3(l1, r1) == 0 || stb.query3(l2, r2) == 0) cout << 0 << '\n';
        // if(sta.qn(l1, r1) > 0 && stb.qn(l2, r2) > 0) cout << sta.query4(l1, r1) * stb.query3(l2, r2) << '\n';
        // else if(sta.qn(l1, r1) < 0 && stb.qn(l2, r2) < 0) cout << sta.query1(l1, r1) * stb.query2(l2, r2) << '\n';
        // else cout << min(sta.query1(l1, r1) * stb.query2(l2, r2), sta.query4(l1, r1) * stb.query3(l2, r2)) << '\n';
    }
    return 0;
}
