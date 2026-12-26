
#include<bits/stdc++.h>
using namespace std;

signed main()
{
    int a, b, c, d, e, f;
    cin >> a >> b >> c >> d >> e >> f;
    if(a * d + b * e + c * f == 0) cout << "Orthogonal";
    else cout << "Non-Orthogonal";
    return 0;
}