#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int fa[N], id, T, n, m, x, y, from[N];
int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
void merge(int a, int b) { fa[find(a)] = find(b); }
void init(int x) { for(int i = 1; i <= x; i++) fa[i] = i, from[i] = i; }
signed main() {
    cin.tie(0)->ios::sync_with_stdio(false);
    cin >> id >> T;
    while(T--) {
        cin >> n >> m;
        int num = n + 2;
        init(2 * num); merge(num, 2 * num);
        for(int i = 1; i <= m; i++) {
            char op; cin >> op;
            if(op == '+') cin >> x >> y, from[x] = from[y];
            else if(op == '-') cin >> x >> y, from[x] = -from[y];
            else if(op == 'T') cin >> x, from[x] = n + 1;
            else if(op == 'F') cin >> x, from[x] = -(n + 1);
            else cin >> x, from[x] = n + 2;
        }
        for(int i = 1; i <= n; i++) 
            if(from[i] < 0) merge(i, num - from[i]), merge(num + i, -from[i]);
            else merge(i, from[i]), merge(num + i, num + from[i]);
        int ans = 0; for(int i = 1; i <= n; i++) ans += (find(i) == find(num + i)) || (find(i) == find(2 * num));
        cout << ans << "\n";
    }
    return 0;
}
