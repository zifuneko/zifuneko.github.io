#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<long long> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        vector<pair<long long, long long>> st; // (fst, sum)

        for (int i = n - 1; i >= 0; i--) {
            long long fst = a[i];
            long long sum = a[i];

            while (!st.empty() && sum > st.back().first) {
                sum += st.back().second;
                st.pop_back();
            }

            st.push_back({fst, sum});
        }

        long long ans = 0;
        for (auto &[fst, sum] : st) {
            ans = max(ans, sum);
        }

        cout << ans << '\n';
    }

    return 0;
}