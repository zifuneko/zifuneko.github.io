#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 5e5 + 5;
// dp[i][j] means X before i terms, Y before j terms is it exist true array.
vector<int> x, y;
int c, n, m, q, inp;
struct Node { int max, min; } preX[N], sufX[N], preY[N], sufY[N];
bool check1(int i, int j) {
    if(i == 1 || j == 1) return true;
    Node X = preX[i - 1], Y = preY[j - 1];
    if(x[X.min] < y[Y.min]) return check1(X.min, j);
    if(x[X.max] < y[Y.max]) return check1(i, Y.max);
    return false;
}

bool check2(int i, int j) {
    if(i == n || j == m) return true;
    Node X = sufX[i + 1], Y = sufY[j + 1];
    if(x[X.min] < y[Y.min]) return check2(X.min, j);
    if(x[X.max] < y[Y.max]) return check2(i, Y.max);
    return false;
}

Node updX(Node a, int i) { return { (x[a.max] > x[i] ? a.max : i), (x[a.min] < x[i] ? a.min : i) }; }
Node updY(Node a, int i) { return { (y[a.max] > y[i] ? a.max : i), (y[a.min] < y[i] ? a.min : i) }; }
void solve() {
    int nn = n, mm = m;
    if(x[1] > y[1]) { swap(n, m), swap(x, y); }
    if((x[1] - y[1]) * (x[n] - y[m]) <= 0) { cout << 0; n = nn, m = mm; return; }

    preX[1] = preY[1] = {1, 1};
    for(int i = 2; i <= n; i++) preX[i] = updX(preX[i - 1], i);
    for(int i = 2; i <= m; i++) preY[i] = updY(preY[i - 1], i);
    sufX[n] = {n, n}, sufY[m] = {m, m}; 
    for(int i = n - 1; i >= 1; i--) sufX[i] = updX(sufX[i + 1], i);
    for(int i = m - 1; i >= 1; i--) sufY[i] = updY(sufY[i + 1], i);

    Node X = preX[n], Y = preY[m];
	if (x[X.min] >= y[Y.min] || x[X.max] >= y[Y.max]) cout << 0;
	else cout << (check1(X.min, Y.max) && check2(X.min, Y.max));
    n = nn, m = mm;
}

signed main() {
    // freopen("expand4.in", "r", stdin);
    // // freopen("expand.out", "w", stdout);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> c >> n >> m >> q;
    x.push_back(0), y.push_back(0);
    for(int i = 1; i <= n; i++) cin >> inp, x.push_back(inp);
    for(int i = 1; i <= m; i++) cin >> inp, y.push_back(inp);
    vector<int> tmpx = x, tmpy = y;
    solve();
    
    while(q--) {
        int kx, ky, p, v; cin >> kx >> ky;
        while(kx--) cin >> p >> v, x[p] = v;
        while(ky--) cin >> p >> v, y[p] = v;
        solve();
        x = tmpx, y = tmpy;
    }
    return 0;
}