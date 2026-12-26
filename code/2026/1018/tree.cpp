#include<bits/stdc++.h>
using namespace std;
#define int long long

// 枚举它的先序遍历全排列 n! 显然接受不了。考虑 dfs 枚举每个节点的先序遍历的编号，经行记忆化。
// ：发现中序遍历是 1, 2, ..., n，也就是说确定了根之后，左右子树的编号是有序且已知的。
// f[u][l][r] 表示以 u 为根节点使用中序遍历编号在 [l, r] 中的可以得到的最大二叉树的值。()

const int N = 35;
int a[N], f[N][N], rt[N][N];
int dfs(int l, int r) {
    if(l > r) return 1;
    if(l == r) return f[l][r] = a[l];
    if(f[l][r]) return f[l][r];
    int ans = 0;
    for(int mid = l; mid <= r; mid++) {
        int res = dfs(l, mid - 1) * dfs(mid + 1, r) + a[mid];
        if(res > ans) ans = res, rt[l][r] = mid;
    } return f[l][r] = ans;
}

void out(int l, int r) {
    if(l > r) return;
    if(l == r) { cout << l << ' '; return; }
    cout << rt[l][r] << ' ';
    out(l, rt[l][r] - 1);
    out(rt[l][r] + 1, r);
}

signed main() {
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    cout << dfs(1, n) << endl; out(1, n);
    return 0;
}