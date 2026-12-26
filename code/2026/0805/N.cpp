#include <bits/stdc++.h>
using namespace std;

string s, b = "000100100000";
int p[4];
int main()
{
    int T; cin >> T;
    while(T--) {
        int e; cin >> e;
        cin >> s;
        s = s + s;
        for(int i = 0; i < s.size(); i++) {
            int flag = 0;
            for(int j = 0; j < 12; j++)
                if(s[i + j] != b[j]) { flag = 1; break; }
            if(flag == 0) p[i % 4] = 1;
        }
        int ans = 0;
        for(int i = 0; i < 4; i++) if(p[i]) ans += e;
        cout << ans << endl;
        memset(p, 0, sizeof(p));
    }
    return 0;
}