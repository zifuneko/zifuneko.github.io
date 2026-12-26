#include <bits/stdc++.h>
#define int unsigned
using namespace std;

const int N = 1000005;
const int M = 5000005;
const int SZ = 1 << 20;

char ibuf[SZ], obuf[SZ];
int ip, ilen, op;

inline char gc() {
    if (ip == ilen) {
        ilen = (int)fread(ibuf, 1, SZ, stdin);
        ip = 0;
        if (!ilen) return 0;
    }
    return ibuf[ip++];
}

inline int read() {
    char ch = gc();
    while (ch < '0' || ch > '9') ch = gc();
    int x = 0;
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + (ch ^ 48);
        ch = gc();
    }
    return x;
}

inline void flush() {
    fwrite(obuf, 1, op, stdout);
    op = 0;
}

inline void pc(char ch) {
    if (op == SZ) flush();
    obuf[op++] = ch;
}

inline void write(int x) {
    if (!x) {
        pc('0');
        pc('\n');
        return;
    }
    static char st[12];
    int top = 0;
    while (x) st[top++] = char('0' + x % 10), x /= 10;
    while (top) pc(st[--top]);
    pc('\n');
}

inline int gcd(int u, int v) {
    int k = __builtin_ctz(u | v);
    u >>= __builtin_ctz(u);
    v >>= __builtin_ctz(v);
    while (u != v) {
        if (u > v) {
            u -= v;
            u >>= __builtin_ctz(u);
        } else {
            v -= u;
            v >>= __builtin_ctz(v);
        }
    }
    return u << k;
}

struct Query {
    int l, nxt;
} q[M];

int n, m;
int a[N], b[N], c[N];
int val[N], add[N], tim[N], head[N];
int ans[M];

inline int query(int x, int now) {
    return val[x] + (now - tim[x]) * add[x];
}

signed main() {
    n = read();
    m = read();

    for (int i = 1; i <= n; i++) a[i] = read();
    for (int i = 1; i <= n; i++) b[i] = read();
    for (int i = 1; i <= n; i++) c[i] = read();

    for (int i = 1; i <= m; i++) {
        int l = read(), r = read();
        q[i].l = l;
        q[i].nxt = head[r];
        head[r] = i;
    }

    for (int i = 1; i <= n; i++) {
        int x = a[i], y = b[i], z = c[i];
        int p = (int)i - 1;

        while (p) {
            int A = a[p] & x;
            int B = b[p] | y;
            int C;

            if (c[p] == 1 || z == 1) {
                C = 1;
            } else {
                int d = z % c[p];
                C = d ? gcd(d, c[p]) : c[p];
            }

            if (A == a[p] && B == b[p] && C == c[p]) break;

            a[p] = A;
            b[p] = B;
            c[p] = C;
            p--;
        }

        val[i] = query(i - 1, i - 1);

        for (int j = p + 1; j <= (int)i; j++) {
            val[j] = query(j, i - 1);
            add[j] = add[j - 1] + a[j] * b[j] * c[j];
            tim[j] = i - 1;
        }

        int tot = query(i, i);

        for (int id = head[i]; id; id = q[id].nxt) {
            ans[id] = tot - query(q[id].l - 1, i);
        }
    }

    for (int i = 1; i <= m; i++) write(ans[i]);
    flush();
    return 0;
}
