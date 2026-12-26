#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() 
{
    int T; cin >> T;
    while(T--)
    {
        int n; cin >> n;
        int l = 0, r = 0;
        for(int i = 1; i <= n; i++)
        {
            char a; cin >> a;
            if(a == '(') l++;
            else r++;
        }
        cout << (l == r ? "Yes" : "No") << endl;
    }
    return 0;
}
