#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() 
{
    int T; cin >> T;
    while(T--)
    {
        int n; cin >> n;
        vector<int> a, b, c, d;
        for(int i = 1; i <= n; i++)
        {
            int x; cin >> x;
            if(x % 6 == 0) a.push_back(x);
            else if(x % 3 == 0) b.push_back(x);
            else if(x % 2 == 0) c.push_back(x);
            else d.push_back(x);
        }
        for(int t : a) cout << t << ' ';
        for(int t : b) cout << t << ' ';
        for(int t : d) cout << t << ' ';
        for(int t : c) cout << t << ' ';
        cout << endl;
    }
    return 0;
}
