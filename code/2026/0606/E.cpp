#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 3e5 + 5;
int N, Q, col[MAX], row[MAX], colbit[MAX], rowbit[MAX];
int lowbit(int x) { return x & (-x); }
void add(int* t, int x, int k) { while(x <= Q + 2) t[x] += k, x += lowbit(x); }
int sum(int* t, int x) {
    int ans = 0; while(x) ans += t[x], x -= lowbit(x);
    return ans;
}
int query(int* t, int l, int r) { return sum(t, r) - sum(t, l - 1); }

signed main()
{
    cin >> N >> Q;
    add(rowbit, 1, N);
    add(colbit, 1, N);
    
    int ans = 0;
    for(int i = 1; i <= Q; i++) {
        int op, rc; cin >> op >> rc;
        if(op == 1) {
            ans += sum(colbit, i) - sum(colbit, row[rc]);
            add(rowbit, row[rc] + 1, -1);
            add(rowbit, i + 1, 1);
            row[rc] = i;
        } else {
            ans -= sum(rowbit, i + 1) - sum(rowbit, col[rc] + 1);
            add(colbit, col[rc] + 1, -1);
            add(colbit, i + 1, 1);
            col[rc] = i;
        }
        cout << ans << '\n';
    } 
    return 0;
}