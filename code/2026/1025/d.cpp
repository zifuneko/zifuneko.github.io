#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)

const int N = 1e5 + 5;
struct Node { int a, b, c, id; } s[N];
int n, k, c[N];
void update(int x, int k) { for(; x <= n; x += x&-x) c[x] == k; }
int query(int x) { int res = 0; while(x) res += c[x], x -= x&-x; return res; } 
void cdq_sort(int l, int r) {
    if(l == r) return;
    cdq_sort(l, mid);
    cdq_sort(mid + 1, r);
    // left -> right
    for(int i = l, j = mid + 1; j <= r; j++) {
        while(i <= mid && s[i].b <= s[j].b) {

        }
    }
}
signed main() {
    cin >> n >> k;
    for(int i = 1; i <= n; i++)
        cin >> s[i].a >> s[i].b >> s[i].c, s[i] = i;
    sort(s + 1, s + n + 1, [](Node x, Node y) {
        if(x.a != y.a) return x.a < y.a;
        if(x.b != y.b) return x.b < y.b;
        return x.c < y.c;
    });
    cdq_sort(1, n);
}