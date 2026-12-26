#include<bits/stdc++.h>
using namespace std;
const int INF = INT_MAX;
const int MAX = 1e4+5;

int n;
inline double cal(double x)
{
	for(int )
}

int ternary_search_max(int left, int right)
{
    while(right - left > 3)
    {
        int lmid = left + (right - left) /3;
        int rmid = right - (right - left) /3;
        if(cal(lmid) < cal(rmid)) left = lmid;
        else right = rmid;
    }

    int ans = left;
    for(int i=left; i<=right; i++)
        if(cal(ans) < cal(i)) ans = i;
    return ans;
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
