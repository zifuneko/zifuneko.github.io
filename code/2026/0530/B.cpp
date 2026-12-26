
#include <bits/stdc++.h>
using namespace std;
// |R1 - R2| \le d \le R1 + R2
#define int long long
signed main()
{
    int T; cin >> T;
    while(T--){
        int X1, Y1, R1, X2, Y2, R2; 
        cin >> X1 >> Y1 >> R1 >> X2 >> Y2 >> R2;
        int d = (X1 - X2) * (X1 - X2) + (Y1 - Y2) * (Y1 - Y2);
        if(abs(R1 - R2) * abs(R1 - R2) <= d && d <= (R1 + R2) * (R1 + R2)) 
            cout << "Yes" << endl;
        else cout << "No" << endl;
    }
    return 0;
}