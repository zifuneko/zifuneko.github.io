#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll solve() {
    int N; ll M;
    cin >> N >> M;
    vector<ll> A(N+1);
    for (int i = 1; i <= N; ++i) cin >> A[i];
    
    // 差分 D[1..N+1]，模 M 调整到 [0, M-1]
    vector<ll> D(N+2);
    D[1] = A[1] % M;
    for (int i = 2; i <= N; ++i)
        D[i] = (A[i] - A[i-1]) % M, D[i] = (D[i] + M) % M;
    D[N+1] = (-A[N]) % M, D[N+1] = (D[N+1] + M) % M;
    
    ll total_abs = 0, S0 = 0;
    vector<ll> cheap_inc, cheap_dec;  // 廉价增加/减少操作的成本
    
    int half = (N+1)/2;
    for (int i = 1; i <= half; ++i) {
        int j = N + 2 - i;
        if (i == j) {  // 中间节点
            ll C = (-D[i]) % M; C = (C + M) % M;
            ll v = (C * 2 <= M) ? C : C - M;
            total_abs += abs(v);
            S0 += v;
            if (v < 0) cheap_inc.push_back(M - 2 * (-v));
            else if (v > 0) cheap_dec.push_back(M - 2 * v);
        } else {
            ll S = (D[i] + D[j]) % M;
            ll C = (-S) % M; C = (C + M) % M;
            ll v = (C * 2 <= M) ? C : C - M;
            total_abs += abs(v);
            S0 += v;
            if (v < 0) cheap_inc.push_back(M - 2 * (-v));
            else if (v > 0) cheap_dec.push_back(M - 2 * v);
        }
    }
    
    // S0 必须是 M 的倍数（由数学保证）
    ll Q = S0 / M;
    ll D_adj = -Q;
    ll extra = 0;
    
    if (D_adj > 0) {
        sort(cheap_inc.begin(), cheap_inc.end());
        ll K = D_adj;
        for (int i = 0; i < min(K, (ll)cheap_inc.size()); ++i)
            extra += cheap_inc[i];
        if (K > (ll)cheap_inc.size())
            extra += (K - cheap_inc.size()) * M;
    } else if (D_adj < 0) {
        sort(cheap_dec.begin(), cheap_dec.end());
        ll K = -D_adj;
        for (int i = 0; i < min(K, (ll)cheap_dec.size()); ++i)
            extra += cheap_dec[i];
        if (K > (ll)cheap_dec.size())
            extra += (K - cheap_dec.size()) * M;
    }
    
    ll final_abs = total_abs + extra;
    return final_abs / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) cout << solve() << "\n";
    return 0;
}