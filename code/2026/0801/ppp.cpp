#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> d(n), t(n + 1);
    for (int i = 1; i < n; i++) cin >> d[i];
    for (int i = 1; i <= n; i++) cin >> t[i];

    // 计算前缀和：pref[i] 表示第 i 个人的绝对坐标（第1个人在0处）
    vector<int> pref(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        pref[i] = pref[i - 1] + d[i - 1];
    }

    int s = 0, end = 1, num = 0, ans = 0;  // end 记录上一个固定点索引，初始为1

    // 遍历所有同学，遇到固定点就处理前一段区间
    for (int i = 2; i <= n; i++) {
        if (t[i] == 0) {   // 当前是固定点
            // 区间 [end, i] 的总长度
            s = pref[i] - pref[end];
            // 中间可动人数量
            num = i - end - 1;

            if (num > 0) {
                // 检查每个可动人是否在期望位置
                for (int j = end + 1; j <= i - 1; j++) {
                    int actual = pref[j] - pref[end];           // 实际到左端点的距离
                    int parts = num + 1;                        // 应等分的段数
                    // 期望距离 = (j - end) * s / parts
                    // 使用交叉乘法避免浮点误差
                    if (actual * parts != (j - end) * s) {
                        ans++;
                    }
                }
            }
            end = i;  // 更新上一个固定点
        }
    }

    cout << ans << endl;
    return 0;
}