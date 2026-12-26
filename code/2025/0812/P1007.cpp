
#include<bits/stdc++.h>
using namespace std;

int p[(int)5e3+5];
int main()
{
    int l, n, mx=0;
    cin >> l >> n;
    for(int i=1; i<=n; i++) cin >> p[i];
    sort(p+1, p+n+1);

    if(n == 0) {cout << "0 0"; return 0;}
    for(int i=1; i<=n; i++)
        mx = max(mx, min(l-p[i]+1, p[i]));
    cout << mx << ' ' << max(l-p[1]+1, p[n]) << endl;
    return 0;
}
