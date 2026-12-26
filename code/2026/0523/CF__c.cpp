
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> a(n);
        for(int i = 0; i < n; i++) cin >> a[i];

        // 【细节】统计总数量是否少于 2
        int sum = accumulate(a.begin(), a.end(), 0LL);
        if(sum <= 2) { cout << 0 << endl; continue; }

        // ans 统计答案，cnt 统计卡牌数量为 1 的个数，cat 统计可以夹入的数量
        int ans = 0, cnt = 0, cat = 0;
        for(int i = 0; i < n; i++) { // 见【小结】
            if(a[i] == 1) cnt++;
            else if(a[i] == 2 || a[i] == 3) ans += a[i];
            else ans += a[i], cat += a[i] / 2 - 1;
        }
        
        if(cnt == n - 1) cat++; // 解决【问题】环是否影响可以夹入的数量
        cout << ans + min(cnt, cat) << endl; // 可以夹入的数量可能比 cnt 多，取 min
    }

    return 0;
}