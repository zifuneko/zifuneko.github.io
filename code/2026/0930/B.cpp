#include<bits/stdc++.h>
using namespace std;

const int N = 2e6 + 5;
int q[N];
int main() {
    int n, m, i = 1; cin >> n >> m;
    string s; cin >> s;
    for(auto t : s) {
        if(t == '1') q[i] = q[i - 1] + 1;
        else q[i] = q[i - 1] - 1;
        i++;
    }
    int ep = 0;
    for(int i = 1; i <= m; i++) {
        int l, r; cin >> l >> r;
        if((r - l + 1) & 1) cout << -1, exit(0);
        if(q[r] - q[l - 1]) ep++;
    }
    cout << (ep + 1) / 2;
    return 0;
}