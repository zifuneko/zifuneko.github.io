#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5 + 5;
int a[2 * MAX], fir[MAX], sec[MAX];
signed main() 
{
    int T; cin >> T;
    while(T--)
    {
        memset(fir, -1, sizeof(fir));
        memset(sec, -1, sizeof(sec));
        int n; cin >> n;
        for(int i = 1; i <= 2 * n; i++) cin >> a[i];
        for(int i = 1; i <= 2 * n; i++)
            if(fir[a[i]] == -1) fir[a[i]] = i;
            else sec[a[i]] = i;

        int l = 2 * n, r = 0, ans = 0;
        for(int mex = 0; mex < n; mex++)
        {
            l = min(l, fir[mex]);
            r = max(r, sec[mex]);
            if(r - l + 1 == 2 * (mex + 1)) ans = mex + 1;
        }
        cout << ans << endl;
    }
    return 0;
}
