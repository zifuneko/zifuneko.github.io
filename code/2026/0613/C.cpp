#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T, c;
    cin >> T >> c;

    while (T--) {
        int n, m, q;
        cin >> n >> m >> q;

        vector<long long> len(n);
        for (int i = 0; i < n; i++) cin >> len[i];

        vector<long long> a(m);
        for (int i = 0; i < m; i++) cin >> a[i];

        vector<long long> stride(n);
        stride[n - 1] = 1;
        for (int i = n - 2; i >= 0; i--) {
            stride[i] = stride[i + 1] * len[i + 1];
        }

        while (q--) {
            int op;
            cin >> op;

            if (op == 1) {
                long long v;
                cin >> v;

                long long id = 0;
                for (int i = 0; i < n; i++) {
                    long long x;
                    cin >> x;
                    id += x * stride[i];
                }

                a[id] = v;
            }
            else {
                int k;
                cin >> k;

                vector<long long> x(n - 1);
                for (int i = 0; i < n - 1; i++) cin >> x[i];

                long long base = 0;

                for (int i = 0; i < n - 1; i++) {
                    if (i < k)
                        base += x[i] * stride[i];
                    else
                        base += x[i] * stride[i + 1];
                }

                long long ans = 0;
                long long pos = base;

                for (int i = 0; i < len[k]; i++) {
                    ans += a[pos];
                    pos += stride[k];
                }

                cout << ans << '\n';
            }
        }
    }

    return 0;
}