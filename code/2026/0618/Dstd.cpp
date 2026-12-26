#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        string s;
        cin >> n >> s;

        unordered_map<long long,long long> cnt[2];

        long long pref = 0;
        long long ans = 0;

        cnt[0][0] = 1; // p_0

        for (int i = 1; i <= n; i++) {
            int a = (s[i - 1] == '0' ? 1 : -1);

            if ((i - 1) & 1) pref -= a;
            else pref += a;

            int parity = i & 1;
            int needParity = parity ^ 1;

            ans += cnt[needParity][pref - 1];
            ans += cnt[needParity][pref + 1];

            cnt[parity][pref]++;
        }

        cout << ans << '\n';
    }

    return 0;
}