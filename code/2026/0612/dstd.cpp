#include <bits/stdc++.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        int max_a = 0;
        for (int i = 0; i < n; ++i)
        {
            cin >> a[i];
            max_a = max(max_a, a[i]);
        }
        vector<int> cnt(max_a + 2, 0);
        for (int num : a)
        {
            cnt[num]++;
        }
        vector<int> sum_false(max_a + 2, 0);
        bool has_yes = false;
        for (int v = max_a; v >= 1; --v)
        {
            if (cnt[v] == 0)
            {
                sum_false[v] = sum_false[v + 1];
                continue;
            }
            int l = v + 1;
            int r = min(v + k, max_a);
            int false_cnt = 0;
            if (l <= r)
            {
                false_cnt = sum_false[l] - sum_false[r + 1];
            }
            bool sg_v;
            if (false_cnt > 0)
            {
                sg_v = true;
            }
            else
            {
                sg_v = ((cnt[v] - 1) % 2 == 1);
            }
            if (sg_v)
            {
                has_yes = true;
            }
            sum_false[v] = sum_false[v + 1] + (sg_v ? 0 : 1);
        }
        cout << (has_yes ? "YES" : "NO") << '\n';
    }
    return 0;
}
