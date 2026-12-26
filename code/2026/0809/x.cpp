#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 5;
const int M = 200005;

int cnt[700][200005];

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);

    int T;
    cin >> T;

    while(T--) {
        int n;
        cin >> n;

        vector<int> a(n), b(n);
        for(int i = 0; i < n; i++) cin >> a[i];
        for(int i = 0; i < n; i++) cin >> b[i];

        int lim = sqrt(2 * n);

        int ans = 0;

        for(int j = 0; j < n; j++) {

            // 查询之前的 i
            for(int x = 1; x <= lim; x++) {
                int need = x * a[j] - b[j];

                if(need + M >= 0 && need + M < 400005)
                    ans += cnt[x][need + M];
            }

            // 加入当前元素
            if(a[j] <= lim)
                cnt[a[j]][b[j] + M]++;
        }

        cout << ans << '\n';

        // 清空
        for(int i = 1; i <= lim; i++)
            memset(cnt[i], 0, sizeof(cnt[i]));
    }

    return 0;
}