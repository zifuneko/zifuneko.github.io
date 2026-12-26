#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long D;
    cin >> N >> D;

    const int MAXT = 1000000;

    vector<long long> diff(MAXT + 3, 0);

    for (int i = 0; i < N; i++) {
        long long S, T;
        cin >> S >> T;

        long long L = S;
        long long R = T - D;

        if (L > R) continue;

        diff[L]++;
        diff[R + 1]--;
    }

    long long ans = 0;
    long long cnt = 0;

    for (int x = 1; x <= MAXT; x++) {
        cnt += diff[x];
        ans += cnt * (cnt - 1) / 2;
    }

    cout << ans << '\n';
    return 0;
}