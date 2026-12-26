#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e5 + 5; 
// f 统计每个数字最后出现的位置
// fek 维护最后出现位置的频数
// ans 记录中间有多少数字
int ans[MAX], fek[MAX], f[MAX], n, t[MAX];
int lowbit(int x) { return x & (-x); }
void add(int u, int x) { for(int i = u; i <= n; i += lowbit(i)) fek[i] += x; }
int sum(int u) { int tot = 0; for(int i = u; i >= 1; i -= lowbit(i)) tot += fek[i]; return tot; }
int query(int l, int r) { return sum(r) - sum(l - 1); }

signed main()
{
    int T; cin >> T;
    while(T--)
    {
        int num = 0; cin >> n;
        vector<int> a(n + 1);
        for(int i = 1; i <= n; i++) {
            cin >> a[i];
            if(!t[a[i]]) t[a[i]] = 1, num++;
        }
        for(int i = 1; i <= n; i++) {
            if(f[a[i]] == 0) {
                ans[i] = n;
                add(i, 1);
                f[a[i]] = i;
            } else {
                ans[i] = query(f[a[i]] + 1, i);
                add(f[a[i]], -1);
                add(i, 1);
                f[a[i]] = i;
            }
        }
        vector<int> c(n + 2, 0), q(n + 1, 0);
        for(int i = 1; i <= n; i++) c[1]++, c[ans[i] + 1]--;
        for(int i = 1; i <= n; i++) q[i] = q[i - 1] + c[i];
        for(int i = 1; i <= n; i++) cout << q[i] << " \n"[i == n];

        memset(f, 0, sizeof(f));
        memset(ans, 0, sizeof(ans));
        memset(fek, 0, sizeof(fek));
        memset(t, 0, sizeof(t));
    }
}