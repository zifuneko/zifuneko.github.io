
#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main()
{
    ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int A, B, X, Y;
        cin >> A >> B >> X >> Y;
        X = abs(X);
        Y = abs(Y);
        if(A > B) swap(A, B), swap(X, Y);
        int ans = 0;
        if(3 * A < B) // 折返
        {
            if(X % 2 == Y % 2) ans = max(X, Y) * A * 2;
            else {
                if(X > Y) ans = (X - 1) * A * 2 + A;
                else ans = (Y - 1) * A * 2 + 3 * A;
            }
            // else if(X % 2 == 1 && Y % 2 == 0 && X > Y) ans = (X - 1) * A * 2 + B;
            // else if(X % 2 == 1 && Y % 2 == 0 && X < Y) ans = (Y - 1) * A * 2 + A;
            // else if(X % 2 == 0 && Y % 2 == 1 && X > Y) ans = (Y - 1) * A * 2 + A;
        } else {
            if(X > Y) ans = 2 * Y * A + (X - Y) / 2 * (A + B) + A * ((X - Y) % 2);
            else ans = 2 * X * A + (Y - X) / 2 * (A + B) + B * ((Y - X) % 2);
        }
        cout << ans << endl;
    }
    return 0;
}
