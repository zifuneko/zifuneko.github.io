
int lowbit(int x) { return x & (-x); }
void add(int x, int k) { while(x <= n) tr[x] += k, x += lowbit(x); }
int sum(int x) {
    int ans = 0; while(x) ans += tr[x], x -= lowbit(x);
    return ans;
}
int query(int l, int r) { return sum(r) - sum(l - 1); }