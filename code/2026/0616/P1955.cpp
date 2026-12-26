
#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
struct Node { int u, v, e; } a[N];
int tmp[2 * N], fa[N];

int find(int u) { return fa[u] == u ? u : fa[u] = find(fa[u]); }
void merge(int x, int y) { fa[find(x)] = find(y); }
void init(int n) { for(int i = 1; i <= n; i++) fa[i] = i; }

int main() {
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        for(int i = 1, j = 1; i <= n; i++, j += 2) 
            cin >> a[i].u >> a[i].v >> a[i].e, 
            tmp[j] = a[i].u, tmp[j + 1] = a[i].v;
        sort(tmp + 1, tmp + 2 * n + 1);
        int len = unique(tmp + 1, tmp + 2 * n + 1) - (tmp + 1);
        for(int i = 1; i <= n; i++)
            a[i].u = lower_bound(tmp + 1, tmp + len + 1, a[i].u) - tmp,
            a[i].v = lower_bound(tmp + 1, tmp + len + 1, a[i].v) - tmp;
        init(len);
        sort(a + 1, a + n + 1, [](Node x, Node y) {
            return x.e > y.e;
        });
        int flag = 1;
        for(int i = 1; i <= n; i++) 
            if(a[i].e == 1) merge(a[i].u, a[i].v);
            else if(find(a[i].u) == find(a[i].v)) {flag = 0; break;}
        cout << (flag ? "YES" : "NO") << endl;
    }
    return 0;
}