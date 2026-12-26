
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5 + 5;
const double eps = 1e-3;
int n, k, a[MAX], c[MAX];
double b[MAX];
bool check(double v)
{
    for(int i = 1; i <= n; i++) b[i] = a[i] * c[i] - a[i] * v;
    sort(b + 1, b + 1 + n);
    int sum = 0, l = 1, r = n;
    while(l < r)
        if(b[l] + b[r] >= 0) sum += (r - l), r--;
        else l++;
    return sum >= k;
}

signed main()
{
    cin >> n >> k;
    for(int i = 1; i <= n; i++) cin >> a[i] >> c[i];
    double l = 0, r = 1e10;
    while(r - l > eps)
    {
        double mid = (l + r) / 2;
        if(check(mid)) l = mid;
        else r = mid;
    }
    cout << fixed << setprecision(3) << l << endl;
    return 0;
}