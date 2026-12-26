
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int T; cin >> T;
    while(T--)
    {
        int n; cin >> n;
        int o0 = 0, o1 = 0, o2 = 0;
        for(int i = 1; i <= n; i++)
        {
            int x; cin >> x;
            if(x == 0) o0++;
            else if(x == 1) o1++;
            else if(x == 2) o2++;
        }
        int ans = 0;
        ans += o0;
        ans += min(o1, o2);
        int k = min(o1, o2);
        o1 -= k;
        o2 -= k;
        ans += o1 / 3;
        ans += o2 / 3;
        cout << ans << "\n";
    }

    return 0;
}
