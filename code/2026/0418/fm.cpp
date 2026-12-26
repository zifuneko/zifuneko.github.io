#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;

        vector<int> A(N);
        for (int i = 0; i < N; i++) cin >> A[i];

        int K = N / 2;
        vector<int> d(K);

        for (int i = 0; i < K; i++) {
            int j = N - 1 - i;
            d[i] = (A[j] - A[i] + M) % M;
        }

        int ans = d[0];
        for (int i = 1; i < K; i++) {
            if (d[i] > d[i - 1])
                ans += d[i] - d[i - 1];
        }

        cout << ans << "\n";
    }

    return 0;
}