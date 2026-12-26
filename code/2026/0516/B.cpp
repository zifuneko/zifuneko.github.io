
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int T; cin >> T;
    while(T--)
    {
        int n, x1, x2, k;
        cin >> n >> x1 >> x2 >> k;
        if(n <= 3) cout << 1 << "\n";
        else cout << min(abs(x1 - x2), n - abs(x1 - x2)) + k << "\n";
    }

    return 0;
}