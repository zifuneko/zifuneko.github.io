#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<int> A(N + 1), B(N + 1);

        for (int i = 1; i <= N; i++) {
            cin >> A[i];
        }

        B[N] = A[N];

        for (int i = N - 1; i >= 1; i--) {
            B[i] = min(A[i], B[i + 1] - 1);
        }

        int ans = 0;
        int pref = 0;

        for (int i = 1; i < N; i++) {
            pref += A[i] - B[i];
            ans += pref;
        }

        cout << ans << '\n';
    }
}