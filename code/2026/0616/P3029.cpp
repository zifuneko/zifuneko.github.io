
#include<bits/stdc++.h>
using namespace std;

const int N = 5e4 + 5;
struct Node { int x, id; } a[N];
int tmp[N], cnt[N], kind = 0;
int main() {
    int n; cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >> a[i].x >> a[i].id;
        tmp[i] = a[i].id;
    }
    sort(tmp + 1, tmp + n + 1);
    int len = unique(tmp + 1, tmp + n + 1) - (tmp + 1);
    for(int i = 1; i <= n; i++)
        a[i].id = lower_bound(tmp + 1, tmp + len + 1, a[i].id) - tmp;
    sort(a + 1, a + n + 1, [](Node f, Node m) {
        return f.x < m.x;
    });
    int ans = INT_MAX;
    for(int l = 1, r = 1; r <= n; r++) {
        if(++cnt[a[r].id] == 1) kind++;
        while(kind == len) {
            ans = min(ans, a[r].x - a[l].x);
            if(--cnt[a[l++].id] == 0) kind--;
        }
    }
    cout << ans;
    return 0;
}

