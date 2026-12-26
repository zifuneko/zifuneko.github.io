
#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    int n; cin >> n;
    int x[105], y[105];
    for(int i=0; i<n; i++) cin >> x[i] >> y[i];

    long long s=0;
    for(int i=0; i<n; i++) {int j=(i+1)%n; s += x[i]*y[j] - x[j]*y[i];}
    cout << s/2;

    return 0;
}
