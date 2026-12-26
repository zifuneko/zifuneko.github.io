#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e5 + 5;
int N, K, A[MAX], S[MAX], T[MAX];
int lowbit(int x) { return x & (-x); }
void add(int *t, int u, int x) { for(int i = u; i <= N; i += lowbit(i)) t[i] += x; }
int sum(int *t, int u) { int tol = 0; for(int i = u; i; i -= lowbit(i)) tol += t[i]; return tol; }
int sum(int *t, int l, int r) { return sum(t, r) - sum(t, l - 1); }

signed main()
{
    cin >> N >> K;
    for(int i = 1; i <= N; i++) {
        cin >> A[i];
        add(S, i, A[i]);
        add(T, i, i * A[i]);
    }
    int Q; cin >> Q;
    while(Q--) {
        int opt; cin >> opt;
        if(opt == 1) {
            vector<int> pos(K), old(K);
            for(int i = 0; i < K; i++) cin >> pos[i], old[i] = A[pos[i]];
            for(int i = 0; i < K; i++) {
                int delta = old[(i + 1) % K] - old[i];
                add(S, pos[i], delta);
                add(T, pos[i], delta * pos[i]);
                A[pos[i]] = old[(i + 1) % K];
            }
        } else {
            int l, r, m; cin >> l >> r >> m;
            int ans = (m * sum(S, l, r))
                    + (sum(T, l, l + m - 1) - (l + m - 1) * sum(S, l, l + m - 1))
                    + ((r - m + 1) * sum(S, r - m + 1, r) - sum(T, r - m + 1, r));
            cout << ans << endl;
        }
    }
    return 0;
}