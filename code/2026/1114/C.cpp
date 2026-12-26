#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5; 
int n, a[N], b[N], tA[N], tB[N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i], tA[a[i]]++;
    for(int i = 1; i <= n; i++) cin >> b[i], tB[b[i]]++;
    for(int i = 1; i <= n; i++) if(tA[i] != tB[i]) { cout << "No"; return 0; }

    int s = n + 1, e = 0, flag1 = 0, flag2 = 0;
    for(int i = 1; i <= n; i++) 
        if(a[i] != b[i]) s = min(s, i), e = max(e, i);

    for(int i = s + 1; i <= e; i++) if(a[i] != b[i - 1]) flag1 = 1;
    if(a[s] != b[e]) flag1 = 1;
    for(int i = s + 1; i <= e; i++) if(b[i] != a[i - 1]) flag2 = 1;
    if(b[s] != a[e]) flag2 = 1;

    if(flag1 && flag2) cout << "No";
    else cout << "Yes";
    return 0;
}