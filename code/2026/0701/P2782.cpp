
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
struct Node { int n, w; } a[N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i].n >> a[i].w;
    sort(a + 1, a + n + 1, [](Node x, Node y) { return x.n < y.n; });
    vector<int> lis;
    for(int i = 1; i <= n; i++) {
        auto it = lower_bound(lis.begin(), lis.end(), a[i].w);
        if(it == lis.end()) lis.push_back(a[i].w);
        else *it = a[i].w;
    }
    cout << lis.size();
    
    return 0;
}