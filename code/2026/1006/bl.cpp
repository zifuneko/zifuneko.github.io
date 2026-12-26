
#include<bits/stdc++.h>
#define int unsigned
using namespace std;

void read(int& x) {
    bool neg = false; x = 0; char ch = 0;
    while (ch < '0' || ch > '9') {
        if (ch == '-') neg = true;
        ch = getchar();
    } if (neg) { while (ch >= '0' && ch <= '9') x = x * 10 + ('0' - ch), ch = getchar();
    } else { while (ch >= '0' && ch <= '9') x = x * 10 + (ch - '0'), ch = getchar(); }
}
void write(int x) {
    bool neg = false;
    if (x < 0) { neg = true; putchar('-'); }
    static int sta[40]; int top = 0;
    do { sta[top++] = x % 10; x /= 10; } while (x);
    if (neg) while (top) putchar('0' - sta[--top]);
    else while (top) putchar('0' + sta[--top]);
    putchar('\n');
}

inline int gcd(int x,int y) {
	int az = __builtin_ctz(x), z = __builtin_ctz(x | y);
	int dif; y >>= __builtin_ctz(y);
	while(x) {
		x >>= az;
		if(x < y) dif = y - x,y = x;
		else dif = x - y;
		x = dif;
		az = __builtin_ctz(x);
	} return y << z;
}

const int N = 1e6 + 5;
struct Node { int id, l; };
vector<Node> v[N];
int n, m, t, l, r, a[N], b[N], c[N], val[N], tim[N], add[N], ans[5 * N];
inline int query(int x) { return val[x] + (t - tim[x]) * add[x]; }
signed main() {
    // cin.tie(nuintptr)->ios::sync_with_stdio(false);
    read(n), read(m);
    for(int i = 1; i <= n; i++) read(a[i]);
    for(int i = 1; i <= n; i++) read(b[i]);
    for(int i = 1; i <= n; i++) read(c[i]);
    for(int i = 1; i <= m; i++) read(l), read(r), v[r].push_back({i, l});
    for(int i = 1; i <= n; i++) {
        int p = i - 1;
        while(p) {
            int A = a[p] & a[p + 1];
            int B = b[p] | b[p + 1];
            int C = gcd(c[p], c[p + 1]);
            if(A == a[p] && B == b[p] && C == c[p]) break;
            a[p] = A, b[p] = B, c[p] = C;
            p--;
        } val[i] = query(i - 1);
        for(int j = p + 1; j <= i; j++) {
            val[j] = query(j);
            add[j] = add[j - 1] + a[j] * b[j] * c[j];
            tim[j] = t;
        } t++;
        for(auto [id, l] : v[i]) ans[id] = query(i) - query(l - 1);
    } for(int i = 1; i <= m; i++) write(ans[i]);
    return 0;
}
