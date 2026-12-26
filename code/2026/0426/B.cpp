#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main() 
{
    int T; cin >> T;
    while(T--)
    {
        int n; cin >> n;
        string a, b, c;
        cin >> a >> b >> c;
        if(c[0] == '1' || c[n - 1] == '1') { cout << -1 << endl; continue; }

        vector<int> f;
        for(int i = 1; i <= n; i++) f.push_back(i);

        int tolf = 0;
        do {
            vector<int> l(n), r(n);
            // l 表示從左邊數最高的，r 表示從右邊數最高的
            l[0] = f[0], r[n - 1] = f[n - 1];
            for(int i = 1; i < n; i++) l[i] = max(l[i - 1], f[i]);
            for(int i = n - 2; i >= 0; i--) r[i] = max(r[i + 1], f[i]);


            int flag = 0;
            for(int i = 0; i < n; i++) 
            {
                if(i != 0 && a[i] == '1' && l[i - 1] >= f[i]) { flag = 1; break; }
                if(i != n - 1 && b[i] == '1' && r[i + 1] >= f[i]) { flag = 1; break; }
                if(i != 0 && i != n - 1 && c[i] == '1' && (l[i - 1] < f[i] || r[i + 1] < f[i]))  { flag = 1; break; }
            }
            if(flag == 0) {
                for(int i : f) cout << i << ' ';
                cout << endl; tolf = 1;
                break;
            }
        } while(next_permutation(f.begin(), f.end()));
        if(tolf == 0) cout << -1 << endl;
    }
    return 0;
}