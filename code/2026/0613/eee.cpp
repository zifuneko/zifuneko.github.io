#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main()
{
    ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int A, B, X, Y;
        cin >> A >> B >> X >> Y;
        X = abs(X);
        Y = abs(Y);
        // 修改点1：交换代价的同时交换坐标，保证横纵模型匹配
        if(A > B) {
            swap(A, B);
            swap(X, Y);
        }
        int ans = 0;
        // 修改点2：折返阈值从 2*A 改为 3*A
        if(3 * A < B) // 折返更划算
        {
            if(X % 2 == Y % 2) { // 同奇偶
                ans = max(X, Y) * A * 2;
            } else { // 奇偶不一致
                if(X > Y) {
                    // 修改点3：长轴横向剩余1步代价为A，不是B
                    ans = (X - 1) * A * 2 + A;
                } else {
                    // 修改点4：长轴纵向剩余1步折返代价为3A，不是A
                    ans = (Y - 1) * A * 2 + 3 * A;
                }
            }
        } else { // 直达更划算
            if(X > Y) {
                // 修改点5：组数从 (X - X%2 - Y)/2 改为 (X - Y)/2
                ans = 2 * Y * A + (X - Y) / 2 * (A + B) + A * ((X - Y) % 2);
            } else {
                // 修改点6：组数从 (Y - Y%2 - X)/2 改为 (Y - X)/2
                ans = 2 * X * A + (Y - X) / 2 * (A + B) + B * ((Y - X) % 2);
            }
        }
        cout << ans << '\n';
    }
    return 0;
}