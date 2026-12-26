
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 2 * 3e5 + 5;
// cnt[v] 代表当前值为 v - 1 的元素个数
int cnt[MAX], val[MAX], N, Q, tag = 1;

int lowbit(int x) { return x & (-x); }
void add(int x, int k) { for(int i = x; i < MAX; i += lowbit(i)) cnt[i] += k; }
int sum(int x) {
    int ans = 0;
    while(x) ans += cnt[x], x -= lowbit(x);
    return ans;
}
signed main() {
    cin >> N >> Q;
    add(1, N);
    while (Q--) {
        int opt, x;
        cin >> opt >> x;
        if(opt == 1) {
            add(++val[x], -1);
            add(val[x] + 1, 1);
            if(sum(tag) == 0) tag++;
        } else {
            cout << sum(MAX - 1) - sum(x + tag - 1) << endl;
        }
    }
    return 0;
}