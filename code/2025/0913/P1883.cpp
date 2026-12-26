#include<bits/stdc++.h>
using namespace std;
const int INF = INT_MAX;
const int MAX = 1e4+5;

int a[MAX], b[MAX], c[MAX], n;
inline double cal(double x)
{
	double maxn = -INF;
	for(int i=1; i<=n; i++) {maxn = max(maxn, a[i]*x*x + b[i]*x + c[i]);}
	return maxn;
}

double ternary_search_min(double left, double right, double eps)
{
    while(right - left > eps)
    {
        double lmid = left + (right - left) / 3;
        double rmid = right - (right - left) / 3;
        if(cal(lmid) > cal(rmid)) left = lmid;
        else right = rmid;
    }
    return cal(left);
}

void solve()
{
    cin >> n;
    for(int i=1; i<=n; i++) cin >> a[i] >> b[i] >> c[i];
    cout << fixed << setprecision(4) << ternary_search_min(0, 1000, 1e-9) << endl;
}

int main()
{
    int T; cin >> T;
    while(T--) solve();
    return 0;
}
